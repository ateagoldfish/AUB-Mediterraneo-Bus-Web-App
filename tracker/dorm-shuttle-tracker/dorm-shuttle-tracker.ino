// Dorm Shuttle tracker for the LilyGO T-SIM7670G-S3 (D-015). How it fits in: docs/TRACKER.md.
//
// About every 10 seconds it reads the GPS and sends the position and battery level to the
// server (report_position). The server's answer says when to report next: every 10 s while
// tracking, every 5 min outside service hours or while tracking is switched off.
//
// Before uploading: copy secrets.example.h to secrets.h (same folder) and fill it in.
// Board setup and libraries: docs/TRACKER.md, "Installing the program".

#define TINY_GSM_MODEM_SIM7670G
#define TINY_GSM_RX_BUFFER 1024
#include <TinyGsmClient.h>
#include "secrets.h"  // TRACKER_KEY, SIM_PIN, NETWORK_APN (never in the repository)

// Board pins, from LilyGO's utilities.h (LILYGO_T_SIM7670G_S3)
#define MODEM_TX_PIN 11
#define MODEM_RX_PIN 10
#define MODEM_DTR_PIN 9
#define MODEM_PWRKEY_PIN 18
#define MODEM_RESET_PIN 17
#define MODEM_RESET_LEVEL LOW
#define MODEM_POWERON_PULSE_MS 100
#define BATTERY_ADC_PIN 4          // reads 0 while USB power is connected (LilyGO's note)
#define GPS_ENABLE_GPIO 4          // modem GPIO that powers the GPS antenna
#define GPS_ENABLE_LEVEL 1
#define SerialAT Serial1

// Where reports go. The publishable key is public (it is also in src/config.js).
const char *REPORT_URL = "https://iktqbnnzhdcmyxwuugre.supabase.co/rest/v1/rpc/report_position";
const char *PUBLISHABLE_KEY = "sb_publishable_rwnJp_UfY78nMDSFROb3jQ_althKJEv";

// If the server answers 401 ("No API key found"), the modem didn't send the apikey header.
// Set this to true: the key then goes in the address instead (confirmed to work, D-037).
const bool KEY_IN_ADDRESS = false;

TinyGsm modem(SerialAT);
int failuresInARow = 0;

// ---------- Modem start-up ----------

void powerOnModem() {
  pinMode(MODEM_RESET_PIN, OUTPUT);
  digitalWrite(MODEM_RESET_PIN, !MODEM_RESET_LEVEL); delay(100);
  digitalWrite(MODEM_RESET_PIN, MODEM_RESET_LEVEL); delay(2600);
  digitalWrite(MODEM_RESET_PIN, !MODEM_RESET_LEVEL);

  pinMode(MODEM_DTR_PIN, OUTPUT);
  digitalWrite(MODEM_DTR_PIN, LOW);  // keep the modem awake

  pinMode(MODEM_PWRKEY_PIN, OUTPUT);
  digitalWrite(MODEM_PWRKEY_PIN, LOW); delay(100);
  digitalWrite(MODEM_PWRKEY_PIN, HIGH); delay(MODEM_POWERON_PULSE_MS);
  digitalWrite(MODEM_PWRKEY_PIN, LOW);

  Serial.print("Starting modem");
  int tries = 0;
  while (!modem.testAT(1000)) {
    Serial.print(".");
    if (++tries > 30) {  // no answer for ~30 s: press the power key again
      digitalWrite(MODEM_PWRKEY_PIN, HIGH); delay(MODEM_POWERON_PULSE_MS);
      digitalWrite(MODEM_PWRKEY_PIN, LOW);
      tries = 0;
    }
  }
  Serial.println(" OK");
}

void unlockSim() {
  for (int i = 0; i < 30; i++) {
    SimStatus sim = modem.getSimStatus();
    if (sim == SIM_READY) { Serial.println("SIM: ready"); return; }
    if (sim == SIM_LOCKED) {
      if (strlen(SIM_PIN) == 0) { Serial.println("SIM: locked, and no SIM_PIN in secrets.h"); }
      else {
        Serial.println("SIM: locked, entering PIN");
        modem.simUnlock(SIM_PIN);
      }
    } else {
      Serial.println("SIM: not detected yet (is it inserted?)");
    }
    delay(1000);
  }
  Serial.println("SIM: still not ready, restarting");
  ESP.restart();
}

// Registers on the mobile network and turns on mobile data. Returns false if it gave up.
bool connectNetwork() {
  if (strlen(NETWORK_APN) > 0) modem.setNetworkAPN(NETWORK_APN);

  Serial.print("Registering on the network");
  unsigned long start = millis();
  while (true) {
    RegStatus status = modem.getRegistrationStatus();
    if (status == REG_OK_HOME || status == REG_OK_ROAMING) break;
    if (status == REG_DENIED) {
      Serial.println("\nNetwork: registration refused. Is the SIM activated, with credit/data? Is the APN right?");
      return false;
    }
    if (millis() - start > 180000) {
      Serial.printf("\nNetwork: not registered after 3 min (status %d, signal %d)\n", status, modem.getSignalQuality());
      return false;
    }
    Serial.print(".");
    delay(2000);
  }
  Serial.printf(" OK (signal %d)\n", modem.getSignalQuality());

  for (int i = 0; i < 5; i++) {
    if (modem.setNetworkActive(NETWORK_APN)) {
      Serial.print("Mobile data: on, IP ");
      Serial.println(modem.getLocalIP());
      return true;
    }
    delay(3000);
  }
  Serial.println("Mobile data: could not turn on. Does the SIM have a data plan? Is the APN right?");
  return false;
}

void enableGps() {
  Serial.print("Turning on GPS");
  for (int i = 0; i < 20 && !modem.enableGPS(GPS_ENABLE_GPIO, GPS_ENABLE_LEVEL); i++) {
    Serial.print(".");
    delay(500);
  }
  Serial.println(" OK (a first fix can take a few minutes; needs a view of the sky)");
}

// ---------- Readings ----------

// Battery in percent, or -1 when unknown (e.g. while powered over USB the reading is 0).
int batteryPercent() {
  int mv = (int)analogReadMilliVolts(BATTERY_ADC_PIN) * 2;  // the board halves the voltage
  if (mv < 2500) return -1;
  int pct = (mv - 3300) * 100 / (4200 - 3300);  // 3.3 V = empty, 4.2 V = full
  return constrain(pct, 0, 100);
}

// ---------- Sending a report ----------

// Sends one report. Returns how many seconds to wait before the next one.
int sendReport() {
  uint8_t fixMode = 0;
  float lat = 0, lon = 0, speedKnots = 0;
  bool hasFix = modem.getGPS(&fixMode, &lat, &lon, &speedKnots);
  int battery = batteryPercent();

  // No fix: send null so the site shows "Live location unavailable" instead of an old position.
  char body[200];
  char latText[16] = "null", lonText[16] = "null", batteryText[8] = "null";
  if (hasFix) {
    snprintf(latText, sizeof latText, "%.6f", lat);
    snprintf(lonText, sizeof lonText, "%.6f", lon);
  }
  if (battery >= 0) snprintf(batteryText, sizeof batteryText, "%d", battery);
  snprintf(body, sizeof body, "{\"device_key\":\"%s\",\"lat\":%s,\"lng\":%s,\"battery\":%s}",
           TRACKER_KEY, latText, lonText, batteryText);

  String url = REPORT_URL;
  if (KEY_IN_ADDRESS) url += String("?apikey=") + PUBLISHABLE_KEY;

  modem.https_begin();
  int code = -1;
  String answer;
  if (modem.https_set_url(url)) {
    modem.https_set_content_type("application/json");
    modem.https_set_accept_type("application/json");
    if (!KEY_IN_ADDRESS) modem.https_add_header("apikey", PUBLISHABLE_KEY);
    code = modem.https_post(String(body));
    if (code > 0) answer = modem.https_body();
  }
  modem.https_end();

  Serial.printf("Report: %s, battery %s -> HTTP %d %s\n",
                hasFix ? (String(latText) + "," + lonText).c_str() : "no GPS fix yet",
                batteryText, code, answer.c_str());

  if (code == 200) {
    failuresInARow = 0;
    int at = answer.indexOf("next_report_seconds");
    if (at >= 0) {
      int seconds = answer.substring(answer.indexOf(':', at) + 1).toInt();
      if (seconds >= 5 && seconds <= 600) return seconds;
    }
    return 10;
  }
  failuresInARow++;
  if (code == 401) Serial.println("  -> 401: the apikey didn't arrive. Set KEY_IN_ADDRESS to true.");
  if (code == 403) Serial.println("  -> 403: wrong tracker key. Check TRACKER_KEY in secrets.h.");
  if (code == 401 || code == 403) return 300;  // keys wrong: don't hammer the server
  // No connection or server error: wait longer each time (30 s, 60 s, ... up to 5 min).
  return min(30 * failuresInARow, 300);
}

// ---------- Main ----------

void setup() {
  Serial.begin(115200);
  delay(2000);
  Serial.println("\nDorm Shuttle tracker starting");
  SerialAT.begin(115200, SERIAL_8N1, MODEM_RX_PIN, MODEM_TX_PIN);
  powerOnModem();
  unlockSim();
  while (!connectNetwork()) {
    Serial.println("Trying again in 30 s");
    delay(30000);
  }
  enableGps();
}

void loop() {
  if (!modem.isNetworkConnected() || failuresInARow >= 3) {
    Serial.println("Connection lost, reconnecting");
    if (!connectNetwork()) { delay(30000); return; }
  }
  // After many failures in a row, start over completely (fixes most stuck-modem cases).
  if (failuresInARow >= 10) {
    Serial.println("Too many failures, restarting");
    ESP.restart();
  }
  int waitSeconds = sendReport();
  delay(waitSeconds * 1000UL);
}
