# Handing the project over to the university

Two stages:

1. **Now (pilot):** the transport coordinator uses the admin page; the team keeps the accounts.
2. **Later (full handover),** if the university adopts it: every account and the tracker move to the university, and
   the team keeps no access (as promised in the permission letter).

_Menu names below are how the services label things today; they move around occasionally._

---

## Stage 1: the admin starts using it (pilot)

- [ ] Show the coordinator the admin page (`…/admin/`). Cover:
  - the **Live tracking ON/OFF** switch (rentals, emergencies);
  - alerts;
  - the timetable editor, and checking the timetable together;
  - service hours.
- [ ] Give her the admin password in person, and have her change it under **Reset passwords → Admin password**
      so only she knows it.
- [ ] Agree the student password, and how students get it.
- [ ] Tell her what to do if the tracker stops reporting (the admin page says "Tracker has not reported for …"):
      check it's plugged in, unplug and replug it, then contact the team.

## Stage 2: full handover

Do the steps in this order: the email account first, because the others send their emails there.

### 1. Project email (Proton): hand over the whole account
`dormshuttle@proton.me` was made only for this project.
- [ ] With the university's IT person present: change the password, replace the recovery email and phone with the
      university's, and turn 2-step verification off and back on with their phone.
- [ ] Note: Proton may delete free accounts unused for over a year, so someone should log in now and then.

### 2. Cloudflare (the website): hand over the whole account
The Cloudflare account was also created with the project email, so it goes with it.
- [ ] Log in, change the password, and set 2-step verification to the university's device.
- [ ] Optional: under **Manage Account → Members**, add the university's own Cloudflare user as **Super
      Administrator** first, then remove the project login.
- [ ] To use a university address (e.g. `bus.<university domain>`): open the `dorm-shuttle` project →
      **Settings → Domains & Routes**. The university's IT adds the DNS record Cloudflare asks for.

### 3. GitHub (the code): transfer the repository
The repository lives on a team member's personal GitHub account, so **transfer** it rather than share a login.
- [ ] The university creates a GitHub account or organisation.
- [ ] Turn off the GitHub Pages preview (repository → **Settings → Pages → Source: None**).
- [ ] Repository → **Settings → General → Danger Zone → Transfer ownership**, to the university's account.
- [ ] **After the transfer, reconnect Cloudflare:** in Cloudflare, the project → **Settings → Build** → connect the
      repository again from the university's GitHub (Cloudflare's GitHub app has to be installed there). Until
      then, the site keeps running but won't update.

### 4. Supabase (the database): transfer only this project
The team member's Supabase login also holds an unrelated personal project, so **don't hand over the login**.
Move this one project instead:
- [ ] The Dorm Shuttle project must sit in its **own organisation**. If it's in the same organisation as the
      personal project, create a new organisation (free) and move it there first: project → **Project Settings →
      General → Transfer project**.
- [ ] The university creates a Supabase account. In the Dorm Shuttle organisation → **Settings → Team → Invite**,
      invite them with the **Owner** role.
- [ ] Once they've accepted, remove the team member from that organisation (or the university removes them).
- [ ] Nothing in the website needs changing: the project address and keys stay the same. The admin login
      (`dormshuttle@proton.me` inside the project's Authentication) moves with the project.

### 5. The tracker and SIM: hand over in person
- [ ] The device, the 12/24 V converter cable, and the case.
- [ ] The **SIM** (Cyta soeasy, pay-as-you-go): move the registration and top-ups to the university, or swap in a
      university SIM. A new SIM may need its PIN/APN set in the program (`tracker/`). The SIM card's PIN/PUK card
      goes with it.
- [ ] The **tracker key** is saved on the board. Give it to the university privately, in case it ever needs
      re-entering (`docs/TRACKER.md`). Changing it means updating Supabase (SETUP.md step 4) and the board together.

### 6. Afterwards
- [ ] The university changes the **student password** and the **admin password**.
- [ ] Confirm the team has no remaining access: Proton, Cloudflare, GitHub, Supabase.
- [ ] Hand over the documents: permission letter, driver consent, Privacy Policy and Terms (to be reviewed by the
      university's DPO), and this repository's `docs/` folder.

## Day-to-day running (for whoever looks after it)

| Task | Where |
|---|---|
| Timetable, alerts, service hours, tracking ON/OFF | Admin page |
| Student password, unblock a dorm's Wi-Fi after wrong passwords | Admin page → Reset passwords |
| Forgotten admin password | Supabase → Authentication → Users → the admin user |
| Tracker not reporting | Check power; unplug and replug; see `docs/TRACKER.md` → Troubleshooting |
| Supabase project paused (after a week with no activity) | Supabase dashboard → Restore |
| Changing the tracker program | `docs/TRACKER.md` → "Changing the program later" |
