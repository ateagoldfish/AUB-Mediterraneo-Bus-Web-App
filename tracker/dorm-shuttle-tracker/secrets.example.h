// Copy this file to "secrets.h" in the same folder and fill it in.
// secrets.h is listed in .gitignore, so it never goes into the repository.

// The tracker key: the exact text used when setting device_key_hash in Supabase (SETUP.md step 4).
#define TRACKER_KEY "PASTE-THE-TRACKER-KEY-HERE"

// The SIM's PIN, needed only if the SIM's PIN lock is on (Cyta's default PIN is on the SIM's card).
// Leave as "" if the PIN lock is off.
#define SIM_PIN "1234"

// The mobile data APN. Leave "" to let the network decide; if mobile data won't turn on,
// ask Cyta for the APN of the soeasy pay-as-you-go plan and put it here.
#define NETWORK_APN ""
