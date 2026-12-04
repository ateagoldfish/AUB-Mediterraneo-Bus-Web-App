# Site text for review

> A snapshot of `src/strings/en.json` for reviewing the wording (D-029). After changes are made, this file is regenerated, so the numbers can change.

Every piece of text on the site (from `src/strings/en.json`), numbered and grouped by screen.

**How to use:** reply with the number and your new wording, e.g. `#20: Can't find the bus right now.` Anything you don't mention stays as it is.

- ✍️ = a longer sentence: the ones most worth putting in your own words.
- Words in `{curly brackets}` are filled in by the site (a time, a number, a stop name). Keep them, but you can move them around in the sentence.
- The Privacy Policy and Terms pages show your own documents; send updated versions to replace them.


## Everywhere (header, footer)

**#1** Dorm Shuttle  

**#2** Campus ⇄ Dorms  

**#3 ✍️** This service is a student-built platform, not an official university resource  

**#4** Privacy Policy  

**#5** Terms of Service  

**#6** Loading…  


## Student page — section titles

**#7** Live map  

**#8** Next bus  

**#9** Today’s bus schedule  

**#10** Service hours  


## Student page — connection problems

**#11** You are offline  

**#12** The bus service cannot be reached. Retrying…  

**#13** Displayed data saved {time}  

**#14 ✍️** No connection. Connect to the internet to load data onto your device  


## Student page — alerts

**#15** Delayed  

**#16** Cancelled  

**#17** Attention  

**#18** Running ~{min} minutes late  

**#19** Until {time}  

**#20** Change applies to all remaining routes today  


## Student page — map and live bus

**#21 ✍️** Map unavailable. Refer to the timetable to plan your journey  

**#22** Bus  

**#23** © OpenStreetMap contributors  

**#24** Updated {ago} ago  

**#25** Weak signal | Last seen {ago} ago  

**#26 ✍️** Live location unavailable. Refer to the timetable to plan your journey  

**#27** Bus not in service right now.  

**#28 ✍️** Bus currently not in service. Service will resume {when}  

**#29** Live tracking unavailable  

**#30** Checking for bus…  

**#31 ✍️** Routes marked ‘Not on map’ will not appear on the live map, as they are completed on another vehicle  


## Student page — passcode box

**#32** Enter student password  

**#33 ✍️** Check emails from the registrar for the student password  

**#34** Student password  

**#35** See bus  

**#36 ✍️** Password incorrect. Contact the registrar if you cannot find the student password  

**#37** Password incorrect  

**#38 ✍️** The student password has been changed. The new password can be found in an email from the registrar  

**#39** The student password has been changed  

**#40 ✍️** You have reached the limit of access attempts. This timeout will be lifted in {min} min  

**#41** Forget password  

**#42** View password  

**#43** Hide password  


## Student page — next bus and timetable

**#44** Route to campus  

**#45** Route to dorms  

**#46** No more routes today  

**#47** from {stop}  

**#48** in {min} min  

**#49** in {h} h {min} min  

**#50** Arriving  

**#51** Delayed ~{min} min (was {time})  

**#52** Route cancelled  

**#53** not on map  

**#54** No fixed schedule available at the moment  

**#55** No routes scheduled for today  

**#56** See schedule for next few days  

**#57** To campus  

**#58** To dorms  


## Student page — service hours

**#59** No service  

**#60** No service hours set  


## Day names and time words

**#61** Sunday  

**#62** Monday  

**#63** Tuesday  

**#64** Wednesday  

**#65** Thursday  

**#66** Friday  

**#67** Saturday  

**#68** Sun  

**#69** Mon  

**#70** Tue  

**#71** Wed  

**#72** Thu  

**#73** Fri  

**#74** Sat  

**#75** {n} sec  

**#76** {n} min  

**#77** {h} h {m} min  

**#78** 1 day  

**#79** {n} days  

**#80** today at {time}  

**#81** tomorrow at {time}  

**#82** {day} at {time}  


## Demo mode bar (only shown in demo mode)

**#83** Demo mode  

**#84** Simulate  

**#85** Tracker is live  

**#86** Use real service hours  

**#87** Weak signal (2 min old)  

**#88** Signal lost (15 min old)  

**#89** Outside of service hours  

**#90** Server cannot be reached  

**#91 ✍️** Student password: {student} · Admin password: /admin, {admin}  

**#92** Reset demo data  


## Page not found, Privacy Policy and Terms pages

**#93** Page not found  

**#94** This page does not exist  

**#95** Go to timetable  

**#96** Privacy Policy  

**#97 ✍️** The whole privacy page (paragraphs):

  <em>Last edited 02 December 2026</em>

  In the following document are listed the limitations, clarifications and data collection and outreach information concerning the Dorm Shuttle Tracking WebApp.<h2>1. Brief WebApp overview</h2>The Dorm Shuttle Tracking WebApp is an online resource built by students at AUB Mediterraneo to reduce difficulties associated with student transportation between the campus and student dorms. This project entails a live bus tracker placed on the shuttle, helping students see a dynamic map of any potential delays, or deviations from the usual schedule. The WebApp will additionally include an updated timetable of future bus trips, as well as on-platform notifications for when said schedule gets altered.<h2>2. Data collected</h2><h3>2.1 Student data</h3>The following data is collected/not collected:<ul><li>Technical request logs for WebApp access, and map viewing (IP address, browser type)</li><li>IP addresses of incorrect password logs stored for 20 minutes</li><li>Names, IDs, email addresses or phone numbers are NOT stored, or collected</li></ul><h3>2.2 Bus data</h3><ul><li>Latest bus position submitted by the tracker, retained and displayed on the WebApp interface when tracking is enabled. This includes latitude, longitude, speed and direction</li><li>Time at which said position record was taken</li><li>Tracker battery level, and ‘last seen’ timestamp, at last record</li></ul><h3>2.3 University data</h3><ul><li>Added administrator email and associated password, stored hashed and unreadable</li><li>University-set student password, stored hashed and unreadable</li><li>Offline copies of the timetable, and password are saved to students’ devices</li><li>Admin-added schedule details:<ul><li>Timetable</li><li>Update alerts</li><li>Service hours</li></ul></li></ul><h3>2.4 Storage of derived data</h3><ul><li>Non-identifying records:<ul><li>Travel-time averages per stop pair</li><li>Trip count</li></ul></li></ul><h2>3. Storage location</h2>Third-party resources:<ul><li>Supabase: Database in EU, Frankfurt</li><li>Hosted by CloudFlare</li><li>OpenStreetMap: Online map utilised for purposes of this project</li></ul><h2>4. User rights</h2>Users may request all data held on them, for the purposes of correction and deletion. If a user believes their data has been misused, they may complain to the Commissioner for Personal Data Protection (Cyprus).<h2>5. Contact and changes</h2>Contact address: <a href="mailto:dormshuttle@proton.me">dormshuttle@proton.me</a>

  The Privacy Policy or the Terms and Conditions may be updated according to the services provided, or in the case of the change of ownership.

**#98** Back to timetable  

**#99** Terms of Service  

**#100 ✍️** <p><em>Last edited 02 December 2026</em></p><h2>1. Disclaimer</h2><ul><li>This service is as of now a student project, rather than an official university resource. In the case of the university’s adoption of this platform, these conditions are subject to change to reflect the university’s updated guidelines.</li><li>All information displayed on the platform is tentative and may be delayed, unavailable, or not entirely accurate. The university does not take liability for the quality of the data displayed</li></ul><h2>2. Limitations</h2><ul><li>This service may be discontinued at any point</li><li>Errors, delays, or unavailability are all possible in data displayed by the platform</li><li>Much of the displayed data is estimated or averaged</li><li>This resource is not responsible for missed buses, or other related inconveniences</li></ul><h2>3. Misuse</h2><p>While using said resource, students are expected not to:</p><ul><li>Attempt to break or overload the WebApp</li><li>Access or attempt to access elements blocked from the student body</li><li>Distribute the student viewing password to third parties in any way</li></ul><p>Other, non-university users may not:</p><ul><li>Attempt to break or overload the WebApp</li><li>Access or attempt to access elements reserved for student or administrator use</li></ul><h2>4. Data collection and inquiries</h2><p>All data collected or otherwise is subject to the storage and gathering as expressed in the <a href="privacy.html">Privacy Policy</a>. Contact <a href="mailto:dormshuttle@proton.me">dormshuttle@proton.me</a> for inquiries concerning this service.</p><h2>Disclaimer</h2><ul><li>The Bus Tracker WebApp (as of now) is not an official university service, and was created by a group of students</li><li>Times, and locations displayed may be inaccurate, delayed, estimated or averaged</li><li>In the case of student-initiated password-sharing to third parties, or cyberattacks, the team cannot be held liable for any caused damage</li></ul>  


## Admin page — general, login and connection

**#101** Admin  

**#102** Log out  

**#103** Admin login  

**#104** Enter admin password  

**#105** Log in  

**#106** Password incorrect  

**#107 ✍️** The passcode is right, but the admin account isn't confirmed yet. Confirm it in Supabase (Authentication → Users).  

**#108** Attempt limit reached. Resets in {min} min  

**#109 ✍️** You have been logged out. Your unsaved changes remain on the page  

**#110 ✍️** Page not updated. Check your connection and try again. All unsaved changes are still on the page  

**#111** Saved successfully  

**#112** Can’t reach server. Retrying…  

**#113 ✍️** You are offline. Changes cannot be saved until the connection is restored  

**#114** Can’t reach server. Check your connection  

**#115** Saving…  

**#116** View student page  

**#117** Alerts  

**#118** Hours  

**#119** Timetable  

**#120** Reset passwords  


## Admin page — tracker status

**#121** Tracker last reported {ago} ago  

**#122** Tracker has not reported for {ago}  

**#123** Tracker has not reported yet  

**#124** Tracker Battery {pct}%  

**#125 ✍️** Low tracker battery: {pct}%. The device will power off shortly  


## Admin page — live tracking ON/OFF switch

**#126** Live tracking  

**#127** ON  

**#128** OFF  

**#129 ✍️** On: Tracker available for student viewing during service hours  

**#130 ✍️** Off: Tracker not available for student viewing. Location not recorded  

**#131 ✍️** Off until {when}: Location not displayed or recorded until selected time  

**#132 ✍️** Turn tracker back on automatically (optional)  

**#133 ✍️** Emergency switch: overrides all other settings  


## Admin page — alerts

**#134** Active alerts  

**#135** No active alerts.  

**#136** Publish alert  

**#137** Type  

**#138** Delay (minutes)  

**#139** Publish message  

**#140** Send students a message about any changes  

**#141** Routes affected  

**#142** All remaining trips today  

**#143** No routes planned for today  

**#144** Remove automatically at  

**#145** Publish  

**#146** Clear  

**#147** Write a message for students.  

**#148** Enter the delay in minutes.  


## Admin page — service hours

**#149** Service hours  

**#150 ✍️** Times at which live bus location will typically be shown  

**#151** From  

**#152** To  

**#153** Save service hours  

**#154** Enter values for ‘from’ and ‘to’ for {day}  


## Admin page — timetable editor

**#155 ✍️** Field optional. Select a day to view the routes and tap to change them. Times are estimated from previous runs, but may also be altered  

**#156** No timetable added  

**#157** Days  

**#158** Note  

**#159** On live map  

**#160** Add route  

**#161** No routes added on {day}  

**#162** No stops selected  

**#163** Changes will be applied to all selected  

**#164** Tap stops in order of arrival  

**#165** Times  

**#166 ✍️** Estimated arrival times marked in grey and may be changed  

**#167** Done  

**#168** A route needs at least two stops  

**#169** Duplicate  

**#170** Delete  

**#171** Save timetable  

**#172 ✍️** Some edits have not been saved. Press “save timetable” to save changes  

**#173** Clear all scheduled  

**#174** Remove all scheduled routes?  

**#175 ✍️** Highlighted route must apply to at least one day  

**#176** Enter time at {stop} for selected  

**#177** Entered value invalid  

**#178 ✍️** Route times invalid in selected. Time at {stop} earlier than previous stop  


## Admin page — travel times

**#179** Travel times  

**#180 ✍️** Set approximate times to travel between stops. This value will be replaced by an average, after {n} trips  

**#181** Estimated travel time (min):  

**#182 ✍️** Average: {min} min | Trip number: {count} trips | Currently in use  

**#183 ✍️** Average: {min} min | Trip number: {count} trips | Not in use yet. Using estimate provided  

**#184 ✍️** No trips measured yet. Using estimate provided  

**#185** Save travel times  

**#186 ✍️** {from} → {to}: Enter time (1-180 min). Optional  


## Admin page — passcodes and blocks

**#187** Student password  

**#188 ✍️** Students must be notified of password changes. New password will become active immediately  

**#189** Admin password  

**#190** Password to admin page must not be shared  

**#191** New password  

**#192** Confirm new password  

**#193** Change password  

**#194** Min {n} characters  

**#195 ✍️** New passwords do not match. Please check for typos  

**#196** Password changed successfully  

**#197** No networks are blocked for wrong passcodes.  

**#198 ✍️** {n} networks blocked after repeated invalid password entries. Service will be restored for network in 10 minutes  

**#199** Unblock now  
