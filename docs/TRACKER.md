# GPS tracker → server

How the tracker (LilyGO T-SIM7670G, D-015) sends the bus position. Everything is one HTTPS request.

## Installing the program (`tracker/`)

The program for the LilyGO T-SIM7670G-S3 (the "with 18650 battery holder" version, not "Standard") is in
`tracker/dorm-shuttle-tracker/`, built from LilyGO's own examples with ESP32 core 2.0.17 (the version LilyGO uses).
A ready-built copy is `tracker/firmware/dorm-shuttle-tracker.bin`, so **nothing needs installing on a laptop**.
**Tested on the real board on 2026-12-03:** SIM ready, registered on Cyta (signal 20), mobile data on, reports
accepted (HTTP 200), GPS fix outdoors, and the bus shown live on the student map at Campus.

**Install it from Chrome (no Arduino needed):**
1. Download the file:
   <https://github.com/ateagoldfish/AUB-Mediterraneo-Bus-Web-App/raw/main/tracker/firmware/dorm-shuttle-tracker.bin>
2. Plug the tracker into the laptop with a USB-C **data** cable.
3. In **Chrome** (Safari can't do this), open <https://espressif.github.io/esptool-js/>.
   Set **Baudrate 115200**, click **Connect**, and pick the tracker. It's listed as "USB JTAG/serial debug
   unit" or "usbmodem…".
   - If it doesn't connect: unplug the tracker, **hold its BOOT button**, plug it back in, release, and try
     Connect again. The BOOT button is on the board, so this may mean opening the case.
4. Under **Flash Address** type **`0x0`**, choose the downloaded file, and click **Program**. Wait for "Leaving…".
5. Click **Disconnect**, then unplug the tracker and plug it back in. This restarts it with the new program.

**First start: save the tracker key on the board.**
6. In Terminal: `ls /dev/cu.*` to find the port, then `screen /dev/cu.usbmodemXXXX 115200`.
7. It prints "No tracker key saved yet" and asks for it. Type the key exactly as set in Supabase (it shows `*`
   for each letter) and press **Enter**. It stays saved on the board, even without power; it's never in this
   repository. To change it later, restart the tracker and type `key` + Enter within 10 seconds.
8. Watch the messages: "SIM: ready" → "Registering … OK" → "Mobile data: on" → "Report: … HTTP 200". Any message
   that stops there says what to check (SIM activation and data, APN, keys). To leave `screen`: `Ctrl-A`, `K`, `Y`.

**Changing the program later** needs Arduino IDE (1.8.19 is lighter) with **esp32 by Espressif Systems 2.0.17** and
LilyGO's libraries (copy the folders in `lib` of
[LilyGo-Modem-Series](https://github.com/Xinyuan-LilyGO/LilyGo-Modem-Series) into Documents/Arduino/libraries; don't
let Arduino update them). Tools: Board **ESP32S3 Dev Module**, USB CDC On Boot **Enabled**, Flash Size **16MB**,
Partition Scheme **16M Flash (3MB APP/9.9MB FATFS)**, PSRAM **OPI PSRAM**. If a report says **HTTP 401**, set
`KEY_IN_ADDRESS` to `true` at the top of the program.

## Connecting it: step by step

Work through these in order; each step proves one piece before adding the next.

**0. Before you start (5 min, on the website)**
- The Supabase project must be **active**. Free projects pause after about a week without activity; in the Supabase
  dashboard, press **Restore** if it says paused. Once the tracker reports regularly, it stays awake.
- Admin page → **Hours**: set service hours that include *now*, or every report answers `tracking: false` and
  nothing appears on the map.
- Admin page → **Live tracking** is **ON**.
- The person programming the tracker needs three values:
  - the address `https://iktqbnnzhdcmyxwuugre.supabase.co/rest/v1/rpc/report_position`;
  - the **publishable key** (public, in `src/config.js`);
  - the **tracker key**, the exact text used in SETUP.md step 4. It is secret: send it privately and never put it in
    this repository. If nobody kept it, set a new one with the same SQL.

**1. Test the server from a laptop (2 min).** Use the `curl` command under "Test it without the tracker" below,
from Terminal on a Mac. Expected answer: `{"tracking" : true, ...}`. Then open the student page, enter the
passcode, and the bus should appear at Tepak Dorms. The admin page should say "Tracker reported … ago". If this
doesn't work, the problem is in the settings, not the tracker. See "Troubleshooting".

**2. Get the board online.** Start from LilyGO's own examples in the
[LilyGo-Modem-Series](https://github.com/Xinyuan-LilyGO/LilyGo-Modem-Series) repository, with the board set to
**T-SIM7670G-S3** (the plain and "Standard" versions have different pins, so pick the one you have). First run
their network example with the SIM's **APN** (from the SIM operator) and check it connects.

**3. Get a GPS fix.** Run their GPS example (`modem.enableGPS()`, then read latitude, longitude, speed and
direction). Do this **outdoors or by a window**: a first fix can take a few minutes, and it rarely works indoors.

**4. Send one report.** Use their HTTPS **POST** example, changed to send the request under "The request" below,
with the two headers `apikey` and `Content-Type: application/json`. Print the answer on the serial monitor;
it should match step 1.
- If the server answers **401** ("No API key found"), the modem didn't send the `apikey` header. Some SIMCom
  firmware drops custom headers. Put the key in the address instead:
  `…/rpc/report_position?apikey=<publishable key>`. **Confirmed to work** (tested 2026-12-01); then only the
  `Content-Type` header is needed.

**5. Put it in a loop.**
```
setup:  start modem → connect to the network (APN) → turn GPS on
loop:   read GPS (if no fix: lat/lng = null)
        read battery → percent (18650: about 4.2 V = 100 %, 3.3 V = 0 %; the board's examples show how to read it)
        send the report
        if answer has next_report_seconds → wait that long (10 s while tracking, 300 s otherwise;
                                            during the 300 s it may sleep to save battery)
        if 401/403 → wrong keys: wait 5 min, don't hammer the server
        if no network / 5xx → wait 30 s, then 60, 120 … up to 5 min
```

**6. Desk test → walk test → bus.** Leave it running for an hour at a window and watch the admin page (last seen,
battery). Then carry it between two stops and check the map follows, and that "Travel times" counts a trip if you
go from one stop to another. Only then mount it on the bus: high near a side window with a view of the sky, out of
direct sun (heat, D-015), secured so it can't slide.

## The request

```
POST https://iktqbnnzhdcmyxwuugre.supabase.co/rest/v1/rpc/report_position
apikey: <anon / publishable key>          (the same public key as in src/config.js)
Content-Type: application/json

{
  "device_key": "<tracker key>",          (secret — set in SETUP.md step 4, never in the repository)
  "lat": 34.776953,
  "lng": 32.434246,
  "speed": 32.5,                           (km/h, optional)
  "heading": 180,                          (degrees, optional)
  "battery": 81                            (percent, optional but useful)
}
```

- If there is **no GPS fix** yet, send `"lat": null, "lng": null` (still send the battery). The site then shows
  "Live location unavailable" rather than an old position.
- The server records its **own** time, so the tracker's clock doesn't matter.

## The answer

```json
{ "tracking": true, "next_report_seconds": 10 }
```

- `tracking: true` → in service hours and not paused: the position was stored. Report again after
  `next_report_seconds` (10).
- `tracking: false` → outside service hours or paused: **only the battery and "last seen" time were stored, not the
  location** (privacy, SPEC §9). Wait `next_report_seconds` (300) and ask again — the tracker can sleep in between
  to save battery.
- HTTP **401/403** → wrong tracker key. Don't retry quickly; check the key.
- Network error / HTTP 5xx → retry after 30 s, then back off (60 s, 120 s, …, max 5 min).

## Travel times (nothing extra for the tracker to do)

The server also uses the reports to time trips between stops (D-031): when the bus leaves one stop (more than 150 m
away) and later reaches another, it adds the trip's duration to that pair's average. The tracker doesn't need to do
anything for this — just keep reporting every ~10 s while tracking.

## Test it without the tracker

From any computer, during service hours (replace the tracker key):

```
curl -X POST "https://iktqbnnzhdcmyxwuugre.supabase.co/rest/v1/rpc/report_position" \
  -H "apikey: sb_publishable_rwnJp_UfY78nMDSFROb3jQ_althKJEv" -H "Content-Type: application/json" \
  -d '{"device_key":"<tracker key>","lat":34.776953,"lng":32.434246,"battery":90}'
```

The bus should appear at Tepak Dorms on the student page (after entering the passcode).

## Troubleshooting

| What you see | Likely cause |
|---|---|
| `401` / "No API key found" | The `apikey` header is missing (see step 4) |
| `403` / "invalid device key" | The tracker key doesn't match the one set in SETUP.md step 4 |
| `{"tracking": false}` | Outside service hours, or Live tracking switched OFF in the admin page |
| Admin says "reported" but no bus on the map | No GPS fix (lat/lng sent as null), or you're outside service hours |
| No connection at all | APN, SIM credit/data, antenna not attached, or the Supabase project is paused |
| Bus jumps around | Weak GPS (indoors, metal roof); move the tracker closer to a window |

## Practical notes

- Use HTTPS (the SIM7670G supports it). Plain HTTP is refused.
- Data use: one request is roughly 1–2 KB including HTTPS overhead. Every 10 s for 14 h/day ≈ 5–10 MB/day. Check this
  against the SIM's data plan; reporting every 15–20 s halves it, at the cost of a slightly jumpier marker.
- The admin page warns when the tracker hasn't reported for 3 minutes during service hours, and when the battery is
  at 20 % or less.
