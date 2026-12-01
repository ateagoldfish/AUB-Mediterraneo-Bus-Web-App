# Legal documents: what each one should say

> Outlines only: the team writes the final wording (D-029). These points describe what the system **actually does**,
> so the documents stay accurate. This is not legal advice. Before launch, ask the university's Data Protection
> Officer (DPO) to read the privacy notice and the permission letter. The Cyprus supervisory authority is the
> **Commissioner for Personal Data Protection**.

_Last updated: 2026-12-01_

---

## 0. The facts (use these in every document)

### What is collected, where it's kept, and when it's deleted

| Data | Whose | Where | Kept for | Deleted / cleared when |
|---|---|---|---|---|
| Bus position: latitude, longitude, speed, direction | The bus, and indirectly **the driver** | Supabase database, EU (Frankfurt, Germany) | **Only the latest one.** Each report (~every 10 s) overwrites the previous one. No history. | Overwritten by the next report. With `supabase/cleanup.sql`: cleared within 5 min once older than 15 min, outside service hours, or when tracking is switched off. |
| Positions outside service hours or while tracking is off | Driver | Not stored | — | Not recorded at all. Only "last seen" time and battery are kept. |
| Tracker battery level and "last seen" time | Device | Same database | Latest value only | Overwritten each report |
| "Left stop X at time T" note | Driver (indirectly) | Same row as the position | Minutes (until the next stop is reached) | Overwritten constantly; cleared when tracking stops |
| Travel-time averages per pair of stops, plus trip count | Not linked to any person or day | Same database | Until reset by the admin, or at handover | No individual trips are ever stored |
| Network (IP) address of **wrong** passcode attempts (correct ones are not recorded) | Student's network (shared Wi-Fi) | Same database | **20 minutes** (a job runs every 5 min, so at most 25) | Deleted automatically by `supabase/cleanup.sql` (D-038); also when the admin presses "Unblock now" or changes the passcode |
| Student passcode (entered by the student) | — | **Only on the student's own phone** (browser storage); checked by the server, never stored there | Until the student taps "Forget passcode" or clears browser data | Student controls it |
| Last downloaded timetable and alerts (offline copy) | — | Student's own phone | Until the next download replaces it | Student controls it |
| Admin login (project email + passcode) | Admin account, not a person's details | Supabase login service; password stored scrambled (hashed) | While the account exists | At handover / deletion |
| Timetable, alerts, service hours (university operational data) | No personal data, as long as alert messages don't name people. The admin should avoid that. | Same database | Alerts: hidden after their end time and kept until cleared; the rest until changed | Admin |
| Technical request logs (IP address, browser type) | Every visitor | Cloudflare (hosting) and Supabase (database) | Per their own policies, typically days | Automatically by the provider |
| Map images request (IP address) | Every visitor who opens the map | OpenStreetMap (later possibly CARTO, D-034) | Per their policies | — |

### What is *not* collected

- No student names, student IDs, email addresses or phone numbers.
- No student location. The site never asks for the phone's location.
- No accounts for students, no analytics, no advertising, no tracking cookies. Only the browser storage listed above,
  which is needed for the site to work, so no cookie banner should be needed. Confirm with the DPO.

### Who can see what

- **Students with the passcode:** the bus's current position, only during service hours, never while tracking is off.
- **Everyone:** the timetable, alerts and service hours (D-013: to confirm with the dean whether these stay public).
- **Admin:** the above, plus tracker status (last seen, battery) and travel-time averages.
- **The team (developers):** database access through the Supabase account, for maintenance only.

### Who is involved (roles in GDPR terms — confirm with the DPO)

- **Data controller** (who decides why and how data is used): most likely **the university**, since it owns the bus
  and employs the driver. During the pilot this could be the student team. **The permission letter should say
  which.**
- **Processors** (services that handle data on the controller's behalf): **Supabase** (database, EU region),
  **Cloudflare** (hosting; a US company with a data processing agreement), **Proton** (project email).
- **Map provider:** **OpenStreetMap Foundation** (receives visitors' IP addresses when map images load).

### Purpose and legal basis (to confirm with the DPO)

- **Purpose:** to let students see where the campus shuttle is, and the current timetable and alerts.
- **Likely basis:** the university's **legitimate interest** in running the shuttle efficiently, with the safeguards
  above, plus the **driver's informed agreement**. For employees, consent alone is a weak basis, so the
  safeguards and the "not used to evaluate drivers" commitment matter.

---

## 1. Privacy notice (on the website, `privacy.html`)

Short, plain language. A draft is already on the site; rewrite it to cover:

1. **Who runs the site** and how to contact them (`dormshuttle@proton.me`); say it's a student project, and who the
   controller is (see §0).
2. **What we collect about students:** nothing that identifies them. Mention the passcode stays on their phone, the
   offline copy, and wrong-passcode network addresses kept 20 minutes for security.
3. **The bus location:** what it is, that only the latest position is kept, when it is shown (service hours, never
   while switched off), and when it is cleared.
4. **Travel-time averages:** averages only, no individual trips.
5. **Where data is kept:** Supabase (EU, Frankfurt); hosted on Cloudflare; map images from OpenStreetMap.
6. **No tracking:** no analytics, ads or tracking cookies.
7. **Your rights** under GDPR: to ask what's held, to correct or delete it, and to complain to the Commissioner for
   Personal Data Protection (Cyprus). Contact address.
8. **Date** of the notice, and that it may be updated.

## 2. Terms of use (short, on the website)

1. A **student project**, not an official university service, unless and until the university adopts it.
2. Information is a **guide**: times marked "~" are estimates; the live location can be delayed, inaccurate or
   unavailable; always allow extra time. No guarantee the service is available.
3. The passcode is for students. Don't share it publicly; it may be changed at any time.
4. Don't misuse the site (e.g. try to break in, overload it, or guess passcodes).
5. The service may change or stop at any time.
6. Liability: the team and university are not responsible for missed buses or other loss from relying on the site.
   Keep this modest and plain.
7. Contact address; the privacy notice applies.

## 3. Disclaimer (one or two lines, already in the footer)

- "Student project, not an official university service." Change once the university adopts it.
- "Times are a guide; live location may be delayed or unavailable." Could go on the student page near the map.

## 4. University permission letter (to be signed)

**Format:** one or two pages, on paper or as a signed PDF. Title, e.g. *"Permission to operate the Dorm Shuttle live
bus information service (pilot)"*.

1. **Parties:** the university (name, department, e.g. Office of the Dean of Engineering / Transport) and the
   student team (names, programme, course and supervisor).
2. **What the project is:** a website showing the shuttle timetable, alerts, and the live bus location to students
   with a passcode. Give the address.
3. **What the university permits:**
   - fitting a small GPS tracker in **[vehicle: AUB electric bus, plate …]**, powered from the bus's 12/24 V supply
     (e.g. a socket) through a small converter, with a backup battery; no permanent changes to the bus;
   - using the bus's position as described in §0;
   - distribution of the student passcode by the **Registrar**;
   - the transport coordinator acting as **admin** (timetable, alerts, switching tracking off).
4. **Safeguards the team commits to** (from §0): latest position only; tracking only in service hours; ON/OFF
   switch; nothing recorded while off; averages only; no student data; EU storage; passcode protection.
5. **Driver:** location data **will not be used to monitor or evaluate the driver's performance**. The driver(s) are
   informed and sign the consent note (§5).
6. **Who is responsible:** the data controller (§0); the contact person on each side; who keeps the passcodes and
   accounts; who pays any running costs (SIM data plan, ~€… per month).
7. **Duration:** a pilot from [date] to [date] (e.g. end of semester). Then the university decides to adopt it
   (handover of accounts and device, SPEC §10) or to stop it (data deleted, device removed).
8. **Ending it:** the university can ask for tracking to be switched off or the service stopped at any time; the
   team will then delete the location data within [x] days.
9. **No warranty:** a student project provided as is; the information is a guide.
10. **Attachments:** the privacy notice, and this outline's §0 table as a technical summary.
11. **Signatures:** authorised university representative (name, title, date); optionally the DPO ("reviewed"); team
    members.

## 5. Driver consent note (one per driver)

Short, plain, one page. The driver keeps a copy.

1. What is tracked: the **bus's** position while it runs the shuttle, not the driver personally.
2. When: only during service hours. Nothing is recorded when tracking is off or outside those hours.
3. Who can see it: students with the passcode (current position only), the transport coordinator, and the team for
   maintenance.
4. What is kept: only the latest position, no history; and an **average** of how long trips between stops take,
   without individual trips (D-031).
5. What it is **not** used for: evaluating or disciplining the driver.
6. The tracker can be switched off at any time; who to ask (contact).
7. The driver's rights (§1 point 7) and that agreeing is voluntary.
8. Signature, name, date.

---

## Open points to settle with the university

- [ ] Who is the data controller during the pilot, and after adoption?
- [ ] Should the timetable and alerts be public, or behind the passcode too (D-013)?
- [ ] Who pays the SIM data plan?
- [ ] Pilot end date, and what happens at handover.
- [ ] DPO review of the privacy notice.
