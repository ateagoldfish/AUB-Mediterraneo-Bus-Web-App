-- Dorm Shuttle — load the timetable from BUS_TRANSFERS.xlsx (D-041).
-- Run in the Supabase SQL Editor. It REPLACES the whole timetable (removes the test runs).
-- Only first-stop times (and the other times the spreadsheet gives) are entered;
-- the remaining stops are estimated by the site from the travel times.
--
-- Check before running:
--  * Mon–Thu evening run: the sheet says "21:05 Anavargos, 20:15 Tepak" (a typo). Entered as
--    20:05 / 20:15 below. If it should be 21:05 / 21:15, change both times on that line.
--  * Runs marked 'Coach' are a second vehicle without the tracker (shown as "Not on map").

begin;

delete from trips where true;

insert into trips (days, stop_ids, direction, times, note, tracked) values
  -- Monday–Thursday
  ('{1,2,3,4}', '{anavargos,tepak,campus}', 'to_campus', '{"anavargos":"08:30"}', 'Coach', false),
  ('{1,2,3,4}', '{tepak,campus}',           'to_campus', '{"tepak":"08:40"}', '', true),
  ('{1,2,3,4}', '{campus,tepak,anavargos}', 'to_dorms',  '{"campus":"12:10"}', '', true),
  ('{1,2,3,4}', '{anavargos,tepak,campus}', 'to_campus', '{"anavargos":"12:30","tepak":"12:40"}', '', true),
  ('{1,2,3,4}', '{anavargos,tepak,campus}', 'to_campus', '{"anavargos":"14:00","tepak":"14:10"}', '', true),
  ('{1,2,3,4}', '{campus,tepak,anavargos}', 'to_dorms',  '{"campus":"14:40"}', '', true),
  ('{1,2,3,4}', '{campus,tepak,anavargos}', 'to_dorms',  '{"campus":"16:20"}', 'Coach', false),
  ('{1,2,3,4}', '{campus,tepak,anavargos}', 'to_dorms',  '{"campus":"16:20"}', '', true),
  ('{1,2,3,4}', '{anavargos,tepak,campus}', 'to_campus', '{"anavargos":"17:20","tepak":"17:30"}', '', true),
  ('{1,2,3,4}', '{campus,tepak,anavargos}', 'to_dorms',  '{"campus":"17:45"}', '', true),
  ('{1,2,3,4}', '{anavargos,tepak,campus}', 'to_campus', '{"anavargos":"18:15","tepak":"18:25"}', '', true),
  ('{1,2,3,4}', '{campus,tepak,anavargos}', 'to_dorms',  '{"campus":"19:10"}', '', true),
  ('{1,2,3,4}', '{anavargos,tepak,campus}', 'to_campus', '{"anavargos":"20:05","tepak":"20:15"}', '', true),
  ('{1,2,3,4}', '{campus,tepak,anavargos}', 'to_dorms',  '{"campus":"21:30"}', '', true),
  -- Friday (AUB electric bus)
  ('{5}', '{anavargos,tepak,campus}', 'to_campus', '{"anavargos":"08:30","tepak":"08:40"}', '', true),
  ('{5}', '{anavargos,tepak,campus}', 'to_campus', '{"anavargos":"10:00","tepak":"10:10"}', '', true),
  ('{5}', '{campus,tepak,anavargos}', 'to_dorms',  '{"campus":"10:40"}', '', true),
  ('{5}', '{campus,tepak,anavargos}', 'to_dorms',  '{"campus":"12:10"}', '', true),
  ('{5}', '{anavargos,tepak,campus}', 'to_campus', '{"anavargos":"12:40","tepak":"12:50"}', '', true),
  ('{5}', '{campus,tepak,anavargos}', 'to_dorms',  '{"campus":"14:20"}', '', true),
  ('{5}', '{anavargos,tepak,campus}', 'to_campus', '{"anavargos":"15:00","tepak":"15:10"}', '', true),
  ('{5}', '{campus,tepak,anavargos}', 'to_dorms',  '{"campus":"17:00"}', '', true),
  -- Saturday–Sunday (via Old Town)
  ('{6,0}', '{anavargos,tepak,oldtown,campus}', 'to_campus', '{"anavargos":"14:00","tepak":"14:10"}', '', true),
  ('{6,0}', '{campus,tepak,anavargos}',         'to_dorms',  '{"campus":"14:30"}', '', true),
  ('{6,0}', '{anavargos,tepak,oldtown,campus}', 'to_campus', '{"anavargos":"15:30","tepak":"15:40"}', '', true),
  ('{6,0}', '{campus,oldtown,tepak,anavargos}', 'to_dorms',  '{"campus":"17:30","oldtown":"17:35"}', '', true),
  ('{6,0}', '{anavargos,tepak,oldtown,campus}', 'to_campus', '{"anavargos":"18:00","tepak":"18:10"}', '', true),
  ('{6,0}', '{campus,oldtown,tepak,anavargos}', 'to_dorms',  '{"campus":"20:45","oldtown":"20:50"}', '', true),
  ('{6,0}', '{anavargos,tepak,oldtown,campus}', 'to_campus', '{"anavargos":"21:30","tepak":"21:40"}', '', true),
  ('{6,0}', '{campus,oldtown,tepak,anavargos}', 'to_dorms',  '{"campus":"22:00","oldtown":"22:05"}', '', true);

commit;

-- Optional: service hours matching this timetable (first departure to last departure; the site
-- adds 15 minutes either side by itself). Run separately if you want them; otherwise set hours
-- in the admin page.
-- update settings set service_hours = '{
--   "1": {"start": "08:30", "end": "21:45"}, "2": {"start": "08:30", "end": "21:45"},
--   "3": {"start": "08:30", "end": "21:45"}, "4": {"start": "08:30", "end": "21:45"},
--   "5": {"start": "08:30", "end": "17:15"},
--   "6": {"start": "14:00", "end": "22:15"}, "0": {"start": "14:00", "end": "22:15"}
-- }' where id = 1;
