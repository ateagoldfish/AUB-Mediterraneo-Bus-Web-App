# Site text for review

> A snapshot of `src/strings/en.json` for reviewing the wording (D-029). After changes are made, this file is regenerated, so the numbers can change.

> A snapshot of `src/strings/en.json` for reviewing the wording (D-029). After changes are made, this file is regenerated, so the numbers can change.

Every piece of text on the site (from `src/strings/en.json`), numbered and grouped by screen.

**How to use:** reply with the number and your new wording, e.g. `#20: Can't find the bus right now.` Anything you don't mention stays as it is.

- ✍️ = a longer sentence: the ones most worth putting in your own words.
- Words in `{curly brackets}` are filled in by the site (a time, a number, a stop name). Keep them, but you can move them around in the sentence.
- The privacy page (#91) should match your Privacy Policy document; you can just say "use my policy" and send it.


## Everywhere (header, footer)

**#1** Dorm Shuttle  

**#2** Campus ⇄ Dorms  

**#3 ✍️** Student project — not an official university service.  

**#4** Privacy  

**#5** Loading…  


## Student page — section titles

**#6** Live map  

**#7** Next bus  

**#8** Today's timetable  

**#9** Service hours  


## Student page — connection problems

**#10** You're offline.  

**#11 ✍️** Can't reach the bus service right now. Retrying…  

**#12** Showing information saved {time}.  

**#13 ✍️** No saved information yet — connect to the internet to load it.  


## Student page — alerts

**#14** Delayed  

**#15** Cancelled  

**#16** Notice  

**#17** ~{min} min late  

**#18** Until {time}  

**#19** Affects all remaining runs today  


## Student page — map and live bus

**#20 ✍️** Map unavailable right now. The timetable below still works.  

**#21** Bus  

**#22** © OpenStreetMap contributors  

**#23** Updated {ago} ago  

**#24** Last seen {ago} ago — live signal weak  

**#25 ✍️** Live location unavailable right now. The timetable is still valid.  

**#26** Bus not in service right now.  

**#27** Bus not in service. Service resumes {when}.  

**#28** Live tracking is unavailable right now.  

**#29** Checking for the bus…  

**#30 ✍️** Runs marked “not on map” use a different vehicle and won't show on the live map.  


## Student page — passcode box

**#31** Enter the passcode to see the bus  

**#32 ✍️** The passcode was sent to students by the registrar.  

**#33** Passcode  

**#34** Show the bus  

**#35 ✍️** That passcode isn't right. Check the registrar's email.  

**#36 ✍️** The passcode has changed. Enter the new one from the registrar's email.  

**#37 ✍️** Too many wrong passcodes from this network. Try again in {min} min.  

**#38** Forget passcode on this device  

**#39** Show passcode  

**#40** Hide passcode  


## Student page — next bus and timetable

**#41** To campus  

**#42** To dorms  

**#43** No more runs today.  

**#44** from {stop}  

**#45** in {min} min  

**#46** in {h} h {min} min  

**#47** now  

**#48** Delayed ~{min} min (was {time})  

**#49** Cancelled  

**#50** not on map  

**#51 ✍️** No fixed timetable at the moment. Use the live map to see where the bus is.  

**#52** No runs scheduled today.  

**#53** Other days  

**#54** To campus  

**#55** To dorms  


## Student page — service hours

**#56** No service  

**#57** Service hours have not been set.  


## Day names and time words

**#58** Sunday  

**#59** Monday  

**#60** Tuesday  

**#61** Wednesday  

**#62** Thursday  

**#63** Friday  

**#64** Saturday  

**#65** Sun  

**#66** Mon  

**#67** Tue  

**#68** Wed  

**#69** Thu  

**#70** Fri  

**#71** Sat  

**#72** {n} s  

**#73** {n} min  

**#74** today at {time}  

**#75** tomorrow at {time}  

**#76** {day} at {time}  


## Demo mode bar (only shown in demo mode)

**#77** Demo mode  

**#78** Simulate  

**#79** Bus running (live)  

**#80** Use real service hours  

**#81** Weak signal (2 min old)  

**#82** Signal lost (15 min old)  

**#83** Outside service hours  

**#84** Server unreachable  

**#85 ✍️** Student passcode: {student} · Admin page: /admin, passcode: {admin}  

**#86** Reset demo data  


## Page not found and privacy pages

**#87** Page not found  

**#88** That page doesn't exist.  

**#89** Go to the timetable  

**#90** Privacy  

**#91 ✍️** The whole privacy page (paragraphs):

  This site collects **no personal data about students**. There are no accounts, no email addresses, no analytics and no tracking cookies.

  **Passcode.** The passcode you enter is saved only in your own browser so you don't have to type it again. It is sent to our server only to check it.

  **Bus location.** A GPS device on the bus sends its position. Only the latest position is stored — no history of where the bus has been. The position is shown only during service hours and never while live tracking is switched off.

  **Travel times.** To estimate arrival times, the site keeps an average of how long the bus takes between stops, and how many trips that average is based on. Individual trips are not stored.

  **Map.** Map images are loaded from OpenStreetMap, which receives your IP address when loading them, as with any website.

  **Hosting.** The site is hosted on Cloudflare and its data is stored with Supabase in the EU.

**#92** Back to the timetable  


## Admin page — general, login and connection

**#93** Admin  

**#94** Log out  

**#95** Admin login  

**#96** Admin passcode  

**#97** Log in  

**#98** That admin passcode isn't right.  

**#99 ✍️** The passcode is right, but the admin account isn't confirmed yet. Confirm it in Supabase (Authentication → Users).  

**#100** Too many attempts. Try again in {min} min.  

**#101 ✍️** You've been logged out. Log in again — your unsaved changes are still on the page.  

**#102 ✍️** Not saved — check your connection and try again. Your changes are still on the page.  

**#103** Saved.  

**#104 ✍️** Can't reach the server. Retrying every 30 seconds…  

**#105 ✍️** You're offline. Changes can't be saved until the connection is back.  

**#106 ✍️** Can't reach the server. Check your connection and try again.  

**#107** Saving…  

**#108** View student page  

**#109** Alerts  

**#110** Hours  

**#111** Timetable  

**#112** Passcodes  


## Admin page — tracker status

**#113** Tracker reported {ago} ago.  

**#114** Tracker hasn't reported for {ago}.  

**#115** The tracker hasn't reported yet.  

**#116** Battery {pct}%.  

**#117 ✍️** Tracker battery low ({pct}%) — charge it soon.  


## Admin page — live tracking ON/OFF switch

**#118** Live tracking  

**#119** ON  

**#120** OFF  

**#121 ✍️** On: students can see the bus during service hours.  

**#122 ✍️** Off: students can't see the bus, and its location isn't being recorded.  

**#123 ✍️** Off until {when}: students can't see the bus, and its location isn't being recorded.  

**#124 ✍️** If you turn it off, turn it back on automatically at (optional)  

**#125 ✍️** Use this in an emergency, or when the bus is rented out. Students stop seeing the bus within about 10 seconds.  


## Admin page — alerts

**#126** Active alerts  

**#127** No active alerts.  

**#128** Publish an alert  

**#129** Type  

**#130** Delay (minutes)  

**#131** Message to students  

**#132 ✍️** e.g. Traffic on the coast road — running about 15 minutes late.  

**#133** Which runs?  

**#134** All remaining runs today  

**#135** No runs today to choose from.  

**#136** Remove automatically at  

**#137** Publish  

**#138** Clear  

**#139** Write a message for students.  

**#140** Enter the delay in minutes.  


## Admin page — service hours

**#141** Service hours  

**#142 ✍️** The live bus is only shown during these hours. Leave a day empty if there is no service.  

**#143** From  

**#144** To  

**#145** Save service hours  

**#146 ✍️** {day}: enter both times, with “From” before “To”.  


## Admin page — timetable editor

**#147 ✍️** Optional. Pick a day to see its runs, and tap a run to change it. For each run, tap the stops in the order the bus visits them and type the time at the first stop. The other times are estimated from the travel times further down, and you can type over any of them.  

**#148 ✍️** No timetable entered. Students see the live map and service hours instead.  

**#149** Days  

**#150** Note  

**#151** On live map  

**#152** Add a run  

**#153** No runs on {day}.  

**#154** No stops chosen yet  

**#155 ✍️** This run happens on every ticked day. Changes apply to all of them.  

**#156 ✍️** Stops: tap them in the order the bus visits them  

**#157** Times  

**#158 ✍️** Grey times are estimates from the travel times. Type over one to set it yourself.  

**#159** Done  

**#160 ✍️** The highlighted run needs at least two stops.  

**#161** Duplicate  

**#162** Delete  

**#163** Save timetable  

**#164 ✍️** You have unsaved changes — press “Save timetable”.  

**#165** Clear whole timetable  

**#166** Delete every run in the timetable?  

**#167** The highlighted run needs at least one day.  

**#168 ✍️** Type the time at {stop} for the highlighted run.  

**#169** “{value}” isn't a time like 08:30.  

**#170 ✍️** In the highlighted run, the time at {stop} is earlier than at the stop before it.  


## Admin page — travel times

**#171** Travel times  

**#172 ✍️** How many minutes the bus takes from one stop to the next. These are used to estimate times in the timetable. Once the tracker has timed a trip {n} times, its average replaces your number.  

**#173** Your estimate (min)  

**#174 ✍️** Measured: about {min} min, from {count} trips. This is in use.  

**#175 ✍️** Measured {count} of {n} trips so far. Your number is in use.  

**#176** Not measured yet. Your number is in use.  

**#177** Save travel times  

**#178 ✍️** {from} → {to}: enter minutes from 1 to 180, or leave it empty.  


## Admin page — passcodes and blocks

**#179** Student passcode  

**#180 ✍️** After changing it, ask the registrar to send the new passcode to students. The old one stops working immediately.  

**#181** Admin passcode  

**#182** Your own login passcode. Keep it private.  

**#183** New passcode  

**#184** Repeat new passcode  

**#185** Change passcode  

**#186 ✍️** Use at least {n} characters — a few words works well.  

**#187** The two passcodes don't match.  

**#188** Passcode changed.  

**#189** No networks are blocked for wrong passcodes.  

**#190 ✍️** {n} network(s) blocked after too many wrong passcodes (for example a dorm's Wi-Fi). Blocks lift by themselves within 10 minutes.  

**#191** Unblock now  
