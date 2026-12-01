-- Dorm Shuttle — optional clean-up job (D-037). Run once in the SQL Editor, after schema.sql.
--
-- Without it, if the tracker is switched off or loses power, its last position stays in the
-- database (never shown to anyone) until it reports again. With it, the stored position is
-- cleared within 5 minutes once it is older than 15 minutes, outside service hours, or while
-- live tracking is switched off. That lets the privacy notice say exactly that.
--
-- Uses pg_cron, which Supabase includes. If the first line fails, turn it on under
-- Database → Extensions → pg_cron, then run this again.

create extension if not exists pg_cron;

create or replace function public.clear_stale_position() returns void
language sql security definer set search_path = public as $$
  update bus_position
  set lat = null, lng = null, speed = null, heading = null,
      at_stop = null, last_stop = null, left_at = null
  where id = 1
    and (lat is not null or last_stop is not null)
    and (recorded_at < now() - interval '15 minutes' or not in_service() or is_paused());
$$;

-- Only the scheduled job may run it, not visitors.
revoke execute on function public.clear_stale_position() from public, anon, authenticated;

-- Every 5 minutes. (To stop it later: select cron.unschedule('clear-stale-bus-position');)
select cron.schedule('clear-stale-bus-position', '*/5 * * * *', 'select public.clear_stale_position()');
