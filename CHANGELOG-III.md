# Changelog: GTA III co-op, original-exe plugin

What changed for players of the GTA III co-op plugin (the ASI for the original exe), newest first.
Changes not yet in a release wait under Unreleased.

## Unreleased

## 0.26.6

- Links with 0.20.0 to 0.26.5.
- The crash window no longer opens after a normal quit because of an error that Windows or another mod had itself caught, and a real crash later in such a session is now in the report.

## 0.26.5

- Links with 0.20.0 to 0.26.4.
- One download for both the 1.0 and the 1.1 exe: the zip holds a plugin for each, and the right one runs by itself. To update by hand, unzip it over the old version.
- With any other version of the game nothing of co-op runs any more, not even its crash reports and update check. Only the window that says co-op is off still opens, and one line goes into the log.

## 0.26.4

- Links with 0.20.0 to 0.26.3.
- When one of the game's own model files is missing or in use, the game now says which file it is and closes, instead of crashing.
- A model file that a mod lists but that cannot be opened no longer crashes the game: it is skipped and named in the log.
- Fixed a possible crash of the joining player when a very long text from a mod or a translation was cut off in the middle of a colour or key code.
- A text with a broken colour or key code no longer makes the font read past the end of the text, which could crash the game, mainly beside the Chinese translation.
- The game no longer asks for a crash report because of a harmless error at the start.
- The log no longer holds the name you play with, and it now says that a crash dump file can hold names and addresses.

## 0.26.3

- Links with 0.20.0 to 0.26.2.
- Fixed a crash when the menu was opened after switching out of the game with Alt-Tab.
- The log now names the mod that raised an error before the main menu appeared.
- When co-op cannot start because of the game's version or another mod, a window now says why and what to do, and the crash window says it too.

## 0.26.2

- Links with 0.20.0 to 0.26.1.
- The CO-OP menu shows again beside the newest version of ThirteenAG's widescreen fix (Fusion Fix).
- The co-op text on the screen follows the HUD size set in Fusion Fix.

## 0.26.1

- Links with 0.20.0 to 0.26.0, but both players should update.
- A car door that a fleeing driver leaves open no longer starts to close on the other player's screen (both players need this version).
- People bumped by someone running past no longer stumble on the second player's screen only.
- People no longer play a short falling or landing move on the second player's screen only.

## 0.26.0

- Links with 0.20.0 to 0.25.1, but both players should update.
- People no longer play a fall or a bump into a wall on one player's screen that they do not play on the other's.
- People no longer stop to scratch their head or look up and down the road on one player's screen only.
- People and police no longer flinch on one player's screen from shots that did not hit them.
- Someone who changes weapon in the middle of an attack no longer keeps the old weapon's movement on the other player's screen.
- People no longer throw a punch on one player's screen only when a player bumps into them.
- People no longer stay in a fighting stance on one player's screen after the fight has stopped.

## 0.25.1

- Links with 0.20.0 to 0.25.0.
- Someone getting out of a damaged car that has no doors (a mod's car, for example) no longer crashes the guest's game.
- A mod's armour cheat that fills the armour all the time no longer floods the link and the log.

## 0.25.0

- Links with 0.20.0 to 0.24.0, but both players should update.
- REVIVE now also works outside missions: a player killed on foot goes down instead of dying, and the other player can get them up.
- REVIVE is on by default (CO-OP > GAME > REVIVE, the host's choice). If you ever switched it yourself, your choice stays.
- A downed player's health now drains while they bleed out, over 30 seconds, with the seconds left on the screen.
- A downed player who does not want to wait can hold the enter-car key for a second and a half to give up.
- With more than two players: any player still standing can revive any downed one, and a downed player dies at once only when nobody is left standing.
- Both players should update for these: with an older version on either side, reviving still works, but in a game for more than two only between the host and a guest.
- A vehicle a mod makes in the guest's game (a trainer) now appears in the host's game too, with the guest in its seat. Both players need this version.
- Objects and people a mod spawns in the guest's game (a trainer) now appear in the host's game too: objects follow when they are moved and go when they are removed, people keep their weapon and what they were told to do. Both players need this version.
- The chat key is now F5 instead of T: T got in the way of typing cheats. A key you set yourself stays, and CO-OP > KEYS changes it.
- Spawning an object that has no collision shape with a mod (a trainer) no longer crashes the game: it appears, and nothing collides with it.

## 0.24.0

- Links with 0.20.0 to 0.23.1, but both players should update.
- More than two players (experimental): the host sets how many on the new row CO-OP > GAME > PLAYERS. It starts at 2, and with 2 nothing changes. For more, everyone needs this version, and every guest links to the host. The host's upload grows by about 35 KB/s for each guest.
- With more than two players: name tags of players in the same car are smaller and side by side, and a player who wants a ride gets in as a passenger instead of taking the car from another guest.
- The CO-OP menu is sorted into sub-menus, in the main and pause menus: PLAYER (skin, name, tag), GAME (CO-OP: ON/OFF, FRAME RATE, REVIVE), KEYS, and NETWORK AND UPDATES (NET MTU, UPDATES, UPDATE CHANNEL, CRASH REPORTS).
- New rows there: the host, join, online, paste and chat keys, NET MTU, UPDATES, UPDATE CHANNEL and CRASH REPORTS. Until now they could only be set in `coop3.ini`. Pick a key row and press the new key; Backspace on CHAT KEY turns the chat key off.
- CO-OP > PLAYER > PLAYER now also offers the game's own characters: story characters, gangs, police and people of the street, 119 of them, beside DEFAULT and your own skins in `players`. The other player sees the one you pick, with no files to install. Both players need this version.
- Choosing on that row is new: left and right (or the mouse wheel, or the pad) change the character at once, without Enter; hold the key to go through the list, press a letter to jump to the next name that starts with it.
- The pause menu while linked is now see-through, as in Vice City: the game that runs on behind it is seen, and so is the character you pick.
- When a player changes their model with another mod, the other player now sees it. Both players need this version; a model a mod adds shows only when both have it.
- Fixed: a player walking diagonally seemed to slide on the other player's screen: the legs now turn to the walking direction there too. Both players need this version.
- A game saved in a skin no longer names the skin in the save, so the save also loads without the plugin.
- Taxi: each player now has their own job, with their own fares, clock and markers. Both players can drive a taxi at the same time, or one can drive while the other does something else.
- Paramedic: level 1 has two patients while linked, so each player has one to carry from the start.
- Streets around the guest are full again when the players are far apart: people, cars and gangs now come from the guest's own part of the city, not only from the host's.
- The host dying or being arrested no longer clears the people and cars around the guest, and the clock no longer jumps 12 hours when either player dies or is arrested.
- When the guest takes a car with passengers in it, the passengers now get out.
- You now hear the other player's punches, bat hits and pickups.
- Fixed: with very many pickups near the players, such as after a big gunfight, the farthest ones vanished and came back on the guest's screen.
- A tyre the guest bursts is now burst for both.
- The rain and the flashing parts of the screen that missions switch on now show for the guest too.
- HOST and HOST ONLINE on the main menu's CO-OP page now ask what to host: a new game or one of the save slots.
- New row MOUSE SMOOTHING on CO-OP > GAME: evens out a mouse whose reports fall unevenly between frames.
- As a passenger you now hear the engine of the other player's car as they drive it. It idled, or followed your own accelerate key.
- A fire truck's water now knocks down everyone it reaches, on both screens, and puts out people who burn.
- Fixed: a rampage could fail on the guest's screen while it went on for the host.
- Fixed: the guest's mission timer and the minutes of its clock flickered.
- Fixed: a black screen for the guest that never ended.
- Fixed: a player could be thrown out of their seat by the other player or a passenger getting in.
- Fixed: a player's position could turn invalid, and the player was lost to the other one.
- Fixed: FRAME RATE 60 ran at 30 beside a 2026 version of ThirteenAG's widescreen fix.
- Fixed: the other player disappeared from a car that was fading out.
- Fixed: a player or pedestrian standing exactly in line with an upright surface could get a height that is no number, which froze or crashed the game (a fault of the original game).
- Fixed: a freeze when a word on the screen was wider than its line, which mods that change the text size can cause.
- Fixed: a crash when the car radio was tuned to the MP3 station and you have no MP3 files.
- Fixed: the guest's button to skip a mission's text did nothing during the waits that belong to a text.
- Fixed: a mission or stunt script that asked for a player's car just as they got out could crash the host's game.
- A screen resolution the display refuses no longer ends the game: it goes to 640x480, or another one the display takes, and you can pick again in the display settings.
- The crash log now also holds the version and the other mods when the game crashes before the menu.
- The police helicopter's searchlight now shines on the same spot for both players.
- The glare of the police helicopter's searchlight now sits on its nose: the original game draws it in the air a few metres ahead.
- Player skins load with Open Limit Adjuster 2, which moves a table co-op looked for at its old place. With more than 4096 objects allowed, knocked over lamp posts were also sent again all the time.
- Sound effects no longer stay silent after switching to another window from the fullscreen game during co-op: only the music came back, until the game was restarted.

## 0.23.1

- Links with 0.20.0 to 0.23.0, but both players should update.
- Drive-by from the back seat: the bullets now start at the back seat. They came from the front seat.
- The driver can drive-by with the other player in the car: out of both sides, but only out of the left while the other player sits beside them. Until now the driver couldn't shoot at all with the other player aboard.

## 0.23.0

- Links with 0.20.0 to 0.22.1, but both players should update: the chat needs 0.23.0 on both sides.
- The tag over the other player now also shows their wanted level, as a row of stars above the name.
- Text chat: press T, type and press Enter, and both players see the line with your name in your colour. Esc closes it without sending, Up brings back what you sent before, Page Up and the mouse wheel scroll. It fades away after 10 seconds without a new line.
- `chat=` in `coop3.ini` sets the chat's key (left empty: no chat).

## 0.22.1

- Links with 0.20.0 to 0.22.0.
- Riding as a passenger in the other player's car is smoother: when the connection was uneven, the car turned in small jerks on the passenger's screen.

## 0.22.0

- Links with 0.21.1, 0.21.0 and 0.20.0, but both players should update: the name, health and armour over the other player show only when both run 0.22.0.
- New: over the other player's head a small tag shows their name, armour, health and weapon (over the car while they sit in one). Set your name in the game: menu, CO-OP, PLAYER NAME, type it and press Enter; without one it says PLAYER 1 (host) or PLAYER 2. Each player turns it on or off for themselves: pause menu, CO-OP, PLAYER TAG. It is on by default. It gets smaller and fades out as you get farther apart: gone at 35 metres.
- The other player's weapon is seen in their hand again: it could vanish the moment they took it out.
- What a mission does reaches the other player sooner: camera cuts, sounds, texts, fades and map markers went out up to a tenth of a second late.
- The other player and the traffic are shown closer to where they really are.
- The ping shown no longer includes a frame of waiting: it read about 30 ms too high at 30 fps.
- A lost packet no longer holds up what happened in it: hits, pickups taken, explosions and broken windows go twice at once.
- Lamp posts, bins and other street objects break, cars show their damage, and pickups and effects appear on the other screen sooner.
- A pedestrian's line is no longer lost when a packet is.
- A mission's counters and clocks change on the friend's screen at once.
- The bars at the top and bottom of the screen during the host's own stunt jump stay off the friend's screen.
- The sounds and screen effects of a private taxi job stay with the player who drives it, for both taxis.
- A mission that sets a car's health or damage protection no longer changes another car the friend has just got into.
- The host saving the game at a safehouse no longer stops the friend: their controls stay free, their screen no longer fades and their camera stays.
- The pager message of the host's or the friend's own taxi job shows only on that player's screen.
- The friend's shots at a mission's targets and objects count in the host's game again: they did nothing since 0.18.0.
- Fixed a crash on the friend's screen: a modded four-door car only the host has is shown as a two-door one there, and a rear door left swinging had nothing to draw.
- Fixed a rare freeze while loading: a fault of the original game that could stop it for good on the loading screen.

## 0.21.1

- Links with 0.21.0 and 0.20.0: the host and the friend do not need to update at the same time.
- With CLEO scripts installed, the game could crash while hosting or joining from the main menu, before the other player was in: a script asked about the player's character before the story had made it known.

## 0.21.0

- Links with 0.20.0, but both players should update: some fixes work in the host's game, others in the friend's.
- Experimental: co-op for the 1.1 exe, as its own download (`GTA3-exe1.1-Coop`, plugin `coop3-1.1.asi`), for total conversions built on it.
- The game no longer freezes, and the link no longer drops, when Alt or F10 makes Windows look for a menu bar the game does not have.
- The second player can run over an enemy who is walking up to drag them out of the car; the enemy walked through the car unharmed.
- Hosting and joining work from the start of the game: passing the first mission first is no longer needed.
- The game no longer crashes right after joining when the two games' mods differ by a long list: the warning about it was longer than the game can show.
- The game could freeze when a pedestrian or a lamp post ended up in the exact middle of a computer-driven car.
- The game could crash when a save was loaded or a new game started after a long session (no room left for street objects).
- A passenger can fire a fire truck's water cannon and a Rhino's gun, and turn them; the buttons did nothing before.
- Rampages: when the friend picks up the skull while the host sits in a car, the host gets unlimited ammo too, instead of a single clip. The friend's kills of people their own game was controlling now count for the weapon that made them; many were lost before.
- When two cars of the same model drive side by side, the friend's own car is no longer removed as a duplicate.
- Stunt jumps: when one of two players in the same car is out of it before the jump's scene ends, the camera no longer stays stuck at the jump.
- Cutscenes: a character of a scene can no longer be thrown out on the friend's screen while the scene still plays there.
- A side job target's car that the friend rammed and blew up far from the host no longer leaves the people in it alive.
- With a mod that brings its own story script (`main.scm`), co-op no longer applies the original story's mission numbers and script variables to it, which could overwrite that mod's own. Free roam and its missions still run linked; shared side jobs, the two-player races, the guest's Ammu-Nation visits, the "both players must be together" rule and the 100% checklist are off there, and side jobs are the host's to start. The log says which script was found.

## 0.20.0

- Links with 0.19.0, 0.19.1 and 0.19.2, but both players should update: a cutscene shows the second player, and the same player in the lead, only when both run 0.20.0.
- Story cutscenes show both players: the mission starter plays the scene's part; the other is placed shot by shot from the scene's own camera and actor paths, worked out when the scene starts: standing on the real floor where the camera sees them for most of the shot, clear of walls, props and the actors and never between the camera and the people talking, walking beside or behind the lead only when the lead walks off, standing near the lead when it sits, and left out only of close-ups, rides and shots with no floor, so they no longer drift, stand outside the set or turn like a robot.
- When the driver gets out and leaves their door swinging, a player riding as passenger no longer reaches across to pull the driver's door shut over and over: only the driver closes it.
- A friend knocked off a bike just as a mission's scene begins (the outfit change before it) no longer stays stuck getting up with no control afterwards.

## 0.19.2

- Links with 0.19.1 and 0.19.0: the host and the friend do not need to update at the same time.
- The CO-OP menu's PLAYER row reads PLAYER: <skin> again instead of garbled letters (the game drew a multiplayer game-type name over it).

## 0.19.1

- Links with 0.19.0: the host and the friend do not need to update at the same time.
- With an animation mod that leaves some of the game's animations without their data (III_Anim.asi, part of the Classic Modpack), shooting from a car's passenger seat no longer crashes the game.

## 0.19.0

- **Both players must update: 0.19.0 cannot link with 0.18.0 or older.** The host and the joining friend need the same version.
- A revived player now gets up once, instead of getting up, falling again and getting up a second time.
- When the other player gets into a car, you no longer see them sitting beside it for a moment before they appear in the seat.
- When the guest gets into or carjacks a car, its door no longer snaps shut on the guest's screen as soon as it opens: it stays open until they close it from the seat.
- A car the other player carjacks now stops while they open its door, instead of driving on with them hanging at the door while the door swung shut.
- A cop arresting a player who sits in a stopped car now walks to the car's door and pulls them out there, instead of walking through the car.
- A car door no longer flaps open and shut while someone gets in or out of a car the other player drives or a cop pulls them out of it.
- The other player no longer stays drawn on a vehicle the host pulled them off of (seen after they died and respawned): they follow their real position again within a moment.
- On a connection that loses packets (more than about 3 %), the other player is drawn a little further back in time (one packet more) so they move smoothly instead of jumping; once the connection has been clean for 5 seconds the delay goes back to normal.
- Hosting online now also opens the port on routers that have UPnP off but PCP or NAT-PMP on (many Apple, OpenWrt and pfSense routers): the co-op status then reads "ONLINE (PCP)" or "ONLINE (NAT-PMP)" with the address your friend joins. The mapping is renewed while you host and removed when you stop.
- When the other player disconnects, quits the game or loads a save, the link ends at once ("CO-OP PLAYER LEFT."), not after 5 seconds of silence.
- On a laggy connection, hits, pickups and other events are no longer sent again before their receipt could have come back: less upload wasted.
- The host's upload for the other cars and people is about a quarter smaller: what rarely changes (model, colours, who sits where, health) now goes only when it changes and twice a second, their movement as before; the host sends about 15 % less in all, and a slow connection has to cut less. Both players need this build.
- On a slow or congested connection the host now sends the other cars and people less often, the ones near you and in cutscenes first, instead of letting its upload queue up and the whole game fall behind; it goes back to the full rate once the connection clears. The log's round-trip line now also shows lost and out-of-order packets and jitter both ways.
- New: REVIVE (CO-OP > REVIVE, the host's choice, off by default; `[coop] revive=on` in the ini). During a mission or side job, a player killed on foot goes down instead: they lie knocked out with 30 seconds to bleed out, and cops and peds leave them alone. The other player kneels beside them and holds Sprint for 3 seconds of CPR (both screens show it); the downed player gets up with a quarter of their health. The mission still fails as before when the timer runs out, both players are down, the downed player drowns or is blown up, the link drops, or a player dies in a vehicle. Both players need this build.
- A mission failed while the guest was dead or arrested during its opening cutscene no longer fails the next attempt at the same mission the moment it starts.
- REPORT BUG: your friend's game is asked for its log only once you press Send (Don't send no longer tells your friend you reported a bug), also when the upload fails and the report is saved to a file, and never a different friend who linked while the report window was open.
- The "Both players must be together" check for a mission's marker now looks at every marker the trigger checks for the player, not only the first one (and no other coordinates in the script), so a marker that checks something else first is no longer skipped or refused wrongly.
- With `[net] mtu 576` in the ini, garage doors and the host's game state (story progress, saves) no longer go missing for the guest: those packets were too big for it and are now sent in smaller pieces.
- A story mission can now only be started with both players together (within 30 m, in the same place): otherwise both screens say "Both players must be together to start a story mission." Everything else starts with the players apart: side jobs, odd jobs, RC toys, the 4x4 runs, Marty Chonks' missions, save points and phone calls.
- Quitting the game while hosting (after the guest had joined) no longer risks a crash on the way out.
- REPORT BUG (CO-OP page) no longer asks you to type in the game: it opens the crash reporter's window on your desktop, showing exactly what will be sent and a box for what went wrong, with Send and Don't send. The game keeps running behind it and comes back to the front when you close the window. It now works the same from the main menu (which used to send without a note).
- While co-op runs with the game window in the background, the game no longer pulls the mouse cursor into its window (the menu's centring waits).
- A friend's bug report is joined by your REPORT BUG only within 5 minutes and while still linked; later, a REPORT BUG is a report of its own.
- A guest far from the host is no longer reloaded at the host's mission scene just because the guest's own shop or garage camera is on.
- The joined player's other stuck-state fixes keep running while a host cutscene waits for its data.
- If the guest drops while the host is in its own Pay 'n' Spray, the host keeps its garage controls until the respray ends.
- UPnP: a lease renewal that overlaps stopping the hosting no longer leaves the router port open.
- With a small net MTU (`[net] mtu` in `coop3.ini`) the game events (hits, pickups, texts) are no longer starved: a packet too small for everything now alternates and still carries them.
- When the guest is wasted or busted while the host's mission cutscene plays, the mission now fails once the cutscene ends, even if the guest has respawned by then (it used to carry on as if nothing happened).
- The guest's own grenade, molotov or rocket that goes off right where a host explosion just happened now shows on the host too.
- A guest whose network address changes mid-game is only taken back from the new address if the packet really comes from that guest's game, not just any game with the same version.
- A passenger (host or guest) no longer keeps a car door banging open and shut: a seated player's door is only shared while getting in or out, so the two games stop fighting over a door that is not that player's own.
- Stars a place's script gives its player now go only to the player who was there; a story mission's stars still reach both players.
- When the guest takes over a car that was driving somewhere for the host (to a set point, along a route), it now just cruises on through traffic instead of driving off towards a stale destination; cars that were cruising, ramming or blocking a player keep doing so.
- Hardening: car damage, car variations, driving styles, ped tasks and investigate events coming from the other player are now kept inside the game's own limits, so a corrupt value can no longer reach the engine.

## 0.18.0

- **Both players must update: 0.18.0 cannot link with 0.17.0 or older.** The host and the joining friend need the same version.
- Fixed a guest crash after losing connection or disconnecting from a menu-joined game when mirrored host garages remained over the garage limit.
- Crash reporting now catches user-callback (`0xC000041D`), heap corruption, stack buffer overrun, wild-jump, and `abort()` crashes reliably, flushes the crash lines immediately, waits cleanly even when the game exits quickly, and no longer mislabels the next session with an earlier session's crash line.
- Repairing a car at Pay 'n' Spray now restores its missing doors, panels, and bumpers on the other player's screen too.
- Flying past the edge of the map now nudges the vehicle back inside instead of pinning it flat in place.
- Dropping the link as the guest now cleanly clears any active host rampage, looping mission audio, garage control lock, and timer freeze; restarting a game while linked no longer carries over the previous session's player state.
- Pressing F9–F11 while in the pause or main menu no longer triggers co-op hosting or joining while rebinding keys.
- Installing the game in a folder with non-ASCII characters now reads the original exe cleanly when chaining hooks with other mods, and the built-in updater only downloads over HTTPS.
- A passenger in a car's right seat (front or back) now leans out to shoot the way the driver does on the left, mirrored, with the gun in hand by the window: the old lean reached across the seat and hid the gun. For the other player's passenger too.
- A passenger's drive-by fires again, for the host and the joined player alike: a passenger could lean out and aim with the Uzi but the fire button did nothing.
- Linked play now runs at 30 fps by default, the frame rate the game was made for. FRAME RATE on the CO-OP page of the menu switches between 30 and 60; the host's choice is the one both players run at, so the joined player's row shows the host's rate while linked. The choice is kept in the plugin's .ini ([coop] fps=30 or 60).
- Alt-tabbing out of the game while linked no longer drops the link: the game keeps running in the background, and keys typed into another program meanwhile do not reach it.
- A friend who joins after another left in the middle of an Ammu-Nation or save-house visit is no longer stuck frozen until the host loads a save.
- After a long stutter or a run of lost packets during a busy cutscene or scripted scene, the joined player now picks the scene up again from what is left instead of silently missing its steps (the camera, controls or a weapon given).
- A boat the joined player drives (Predator, Reefer, Speeder, Ghost) now blows up on the host's screen too when it blows up for them, as does a boat they control without riding it.
- When both players spend the same money at the same moment, both purchases are paid: what the wallet could not cover is taken from the next money either of you gets, instead of one purchase being free.
- When the host's mission loads its scene or island somewhere else, a joined player on another island no longer gets a loading screen, their island swapped out and everything round them streamed back in; it loads for them only when they are with the host or watch the host's cutscene.
- A car the joined player rides in as a passenger now burns out and blows up when it catches fire, instead of burning on and then exploding beside both players the moment they get out.
- The joined player's sprint or accelerate key no longer counts as the host's skip or buy key while the friend runs or drives freely; it still skips a scene both players watch.
- If the guest dies or gets busted while the host's screen is faded out (a mission's start), the screens now fade back in instead of staying black.
- The guest's flamethrower now hurts what it sets alight on the host's side and counts as the guest's kills and crimes.
- The guest can't start a mission while the host is in the pause or save menu, so a save can no longer catch a mission half-started.
- If the guest is killed or busted during a mission cutscene, the mission now fails after the cutscene instead of locking both players in it.
- After playing as the guest, your own game refuses to save until you load a save or start a new game, so the host's progress can't end up in your save.
- Fixed a host crash from a bad object number sent by the guest's game.
- Riding as a passenger, you're no longer thrown out of the host's car when a mission teleports it or it lags at high speed.
- Fixed getting stuck in an instant replay when a co-op link came up while it was playing.
- Closing the REPORT BUG note box no longer frees a player the mission (or the co-op hold) had frozen.
- When the guest kills a ped, only the host's world drops its cash and weapon, so the guest no longer gets duplicate free pickups.
- If the link drops while the host's screen is faded out, the guest's screen now fades back in.
- Turning the radio off or to the police band in your car now carries over to the other player riding with you.
- The hang watch no longer risks freezing the game for good when a load takes over 20 seconds.
- An unreadable guest profile is now kept aside as a .bad file instead of being overwritten.
- A full entity pool no longer crashes object, car and bike creation where the code already checked for it.
- Co-op race prompts (both players at the marker, 5th place) now show text instead of blanks.
- The guest's typed wanted cheats now raise or clear the guest's own stars instead of the host's.
- A guest who joins late now gets the host's lasting odd-job rewards (infinite sprint and free jail).
- The log is capped: past 256 MB its first part is set aside as coop-asi.cut.log and a fresh log goes on, so a long session no longer fills the disk.
- Hosting online for more than 2 hours: the router's port mapping is now renewed every hour, so a dropped guest can still get back in.
- When your friend uses REPORT BUG, your log is no longer sent without asking: you're told, and your own REPORT BUG joins their report. Friend's typed hostname is now scrubbed from reports.
- Quitting from the taskbar after the game sat in the background no longer shows the "game froze" report.
- The host's save no longer keeps the co-op friend blip, so a loaded save shows no stray blip or second arrow.
- A guest who joined from the main menu's co-op new game now gets its own story back after the link drops (missions and saving work alone).
- Positions from the other game are now kept inside the map, so a bad or far-off position can no longer crash the world's sector placement.
- The guest's detonator no longer sets off the host's own bomb-shop car bomb outside missions.
- The guest's own grenade, molotov or rocket now damages the car the guest is driving.
- A player whose fire went out (water, time) is no longer set alight again by the flames still burning on their figure on the other screen.
- A link lost while the host's cutscene had the guest's player changed into its cutscene outfit no longer leaves the guest invisible and out of the world.
- A barrel or petrol pump the host blows up no longer explodes a second time, credited to the guest.
- With a mod that fills the game's ped model list, the other player's figure now wears the player model instead of corrupting memory.
- When the host's game blows up the car the guest is driving (a bomb, a blast, a mission script), the guest's own car now blows up too instead of the guest dying in a whole car.
- After a lag spike, the other player's car no longer creeps ahead and snaps back or rams things: its speed fades out while no new position arrives.
- When the guest's network address changes mid-session (a router rebinding its port), the host now keeps the link and talks to the new address instead of dropping the guest.

## 0.17.0

- **Both players must update: 0.17.0 cannot link with 0.16.0 or older.** The host and the joining friend need the same version.
- Player skins are part of co-op: put a skin in the game folder as players/<name>/ (its .dff and .txd) and pick it with the PLAYER row in the CO-OP menu (kept for the next start). Your player wears it, solo too, and the other player sees it when they have the same folder; without it they see the game's own player model. Skins are never sent between players. A skin can have its own outfits: players/<name>/<outfit>.dff and .txd (such as player2) are worn when the story changes the player's clothes.
- A new co-op panel in the bottom right replaces the long line of text in the bottom left, which sat over the radar: a coloured tag says what co-op is doing (CO-OP, HOSTING, JOIN, JOINING, LINKED), the code or address is shown large, and only the keys that work right now are listed. The ready panel shows for 15 seconds once the game is on screen, and LINKED shows for 5 seconds.
- Co-op can be switched off: CO-OP: ON/OFF on the CO-OP page of the menu. Off, no co-op panel is shown and the co-op keys do nothing, so they are free for other mods; the choice is kept in the plugin's .ini ([ui] coop=off). Picking HOST or JOIN in the menu switches co-op on again.
- A hidden invite code or address now shows as XXXX-XXXX until F7, in place of stars.
- REPORT BUG on the CO-OP page no longer has the map name of a map choice page drawn over its row.

## 0.16.0

- **Both players must update: 0.16.0 cannot link with 0.15.0 or older.** The host and the joining friend need the same version.
- A game that starts and ends normally no longer sends a crash report: a fault Windows' own movie player raises and handles itself while the intro plays was logged as a crash.
- Join by invite code: a host that hosts online gets a short code like K7QM-4XPA on its HUD (the crash server keeps it while the host hosts; when that server cannot be reached, the HUD shows the long code like 3JR0E-43PK9-NBSQQ-G28T5 instead, which works without it), shown as stars until F7; Ctrl+C copies it, and the friend pastes it into the F10 box with Ctrl+V (a whole chat line holding it pastes as the code alone) or types it (an address still works there too). The code finds the host through the router when it can, and on the same network it finds the host directly (the HUD also shows the LAN address). The code is never written to a log. A router that changes ports for each destination is named on screen, since a friend may not get in by code then.
- On Windows, a "RunDLL: A dynamic link library (DLL) initialization routine failed" box no longer pops up for coop3.asi at each start: the crash reporter, which runs the plugin a second time beside the game, could not load it, so crashes were not reported either.
- REPORT BUG on the CO-OP page: either player can send a bug report with a short note, and both games send their logs (names, paths and addresses taken out) to the crash server under one id. SEND LOGS is gone, and this version links only with the same version.
- Smaller network packets: no packet is larger than 1200 bytes, so co-op works over VPNs, mobile links and routers that drop large packets.

## 0.15.0

- A boat the joined player wrecks far from the host burns and blows up as it should, and an empty boat near the joined player keeps moving: an empty boat over 150 m from the host was held still and a damaged one only burned near the host's camera.
- Cars and pedestrians near either player no longer vanish when that player turns away: a sharp turn by the joined player made the traffic and people around them disappear. Only those far from both players are cleared, and the streets stay as busy as in the single-player game.
- The joined player's game no longer risks a crash in a mission cutscene when a cutscene character's animation is missing on its side.
- The joined player cannot save or load a game while linked, whatever asks for it (also another mod, such as an autosave): the game says so instead. Its own co-op progress is still kept when the host saves.
- After leaving a car, the other player's figure holds its weapon again (it was empty-handed until the next weapon change).
- Hosting while a story runs (the host key or the pause menu's CO-OP page) now waits for the friend: the world pauses on a waiting screen until they have joined, and ENTER starts without them. Hosting a co-op new game from the main menu already waited this way.
- Riding as a passenger while the other player drives is smoother: the car no longer twitches with every late or uneven packet (the shake per frame fell to about a quarter, less on a slow connection). The other player's car seen from the street moves more evenly too.
- The host uploads less in traffic: the list of traffic cars is about 30 % smaller (the host's whole upload about a fifth), and on a narrow uplink the other player's view lags less.
- A stutter of either game no longer makes the car you ride in, or the other player's car you watch, jump forward: it catches up over a few frames.
- A follower of the joined player keeps fighting the joined player's attacker when one of the joined player's punches lands on the follower by mistake (it stood by for the rest of the fight).
- In co-op the streets have as many pedestrians as in the single-player game: co-op no longer raises the number on its own while two players are linked.
- With mods that use up every character model slot, the other player's character wears your own character's look instead of overwriting one of the game's models.
- The game no longer saves by itself after each mission in co-op (an extra the original game does not have; it may come back as a separate plugin). Save at a safehouse as usual.
- Fixed rare crashes and wrong removals on the joined side: riding as a passenger in a car the host drives could overrun a log line, a garbled network packet could point at a car or person that does not exist, and when the host's fires, smoke or mission objects went away the game could delete another one that had taken their place in memory.
- Pulling someone out of a back seat past the fourth (a bus or a coach) pulls out the person in that seat, not someone else.
- The co-op log is one file for the whole session, coop-asi.log in the game folder (it moved to logs\last.log once the game had started), and it no longer writes every line to disk the moment it is printed, which could stall the game. The logs of the two sessions before are kept beside it as coop-asi.prev.log and coop-asi.prev2.log, and SEND LOGS TO HOST sends all three.
- The joined player sees the pictures a mission script loads on the host (the picture file's name was lost on the way).
- After a new game or a loaded save without restarting the game, the joined player gets the weapons and armour of their co-op profile again when joining.
- Moving objects (gates, doors, lifts) move on the joined player's screen right after joining another host; they could stand still for a long time.
- Hosting when another program already uses the co-op port says so on screen (press the host key to try again); an automatic re-host after the other player left was lost without a word.
- A stray short network packet no longer shows a false CO-OP VERSION MISMATCH message.
- SEND LOGS TO HOST finishes with a log over 64 MB: its last 64 MB are sent (the host refused it and the sending never ended).
- The other player no longer stands beside the player in the host's cutscenes (an extra the original game has no counterpart for); both players still see the same cutscene. Both players need this version: the network packet lost its skin field.
- The joined player sees the boxes and pictures a mission script draws on the host's screen, and its own on-screen script text is no longer cleared every frame.
- A warning on both screens when the two players run different mods or mod settings, naming them (a mod on one side only can stop the joined player from entering cars).
- The host's flamethrower burns the joined player: it caught fire but lost no health.

- The joined player can no longer skip the host's cutscenes; the host's skip still ends them for both.
- Both players stay visible to each other after a mission hides the player for a cutscene.
- Each player's model is the one it really wears, also when another mod picks it: the other player sees that model.
- A CO-OP page in the main menu and the pause menu: HOST, HOST ONLINE, JOIN and DISCONNECT (F9 and F10 still work).
- The other player shows on the radar as an arrow pointing the way they face, not a dot.
- The joined player's pause menu refuses New Game and Load Game while linked: disconnect from the host first.
- A mission character sent to drive the car the joined player drives pulls them out and drives off (it sat in the back).
- The pause menu no longer stops the game while linked: the world goes on behind it, and the keys working the menu do not move the player.
- New Game from the pause menu while linked no longer crashes the joined player's game; it joins again by itself.
- Locking on to the other player with a gun hits them (the shots passed beside them).
- Lightning strikes on both screens at once, its thunder as late on both.
- The other player's grenades and molotovs fly as far as that player threw them.
- A mission clearing an area of cars leaves the car the joined player is getting into.
- With the players apart, a wanted joined player gets its own police on foot.
- The replay key does nothing while linked (it played back over the other player's world).
- Street traffic around the players is as dense as it should be: the original game's car spawning searched its road route the wrong way round and, on a wide screen, spawned far cars beyond its own route limit, so few cars ever appeared.
- A player taking a passenger seat walks round the car to a free door instead of standing at a blocked one.
- Texts meant for one player (its taxi fare, its help boxes) stay on that player's screen.
- Unique jumps the joined player finds count.
- The game no longer stutters while the co-op log is busy.
- The autosave after a mission works with the player seated in a car, and loading it no longer crashes.
- The joined player leans at the wheel as it steers, and dies with its car when the car blows up.
- Hits from the police boat's guns and kills by the joined player's grenades and blasts count as the joined player's.
- Crimes the joined player commits (running peds over, shooting) count on its own wanted level.
- An exit key still held when a mission warps the player into a car no longer throws the player straight out.
- A game that stops responding for 20 seconds says so in its log, with where it stands.
- In The Getaway, the third robber no longer stands outside the car when the joined player rides along: the joined player is asked out for him.
- In S.A.M., a rocket bursting within 25 m of the drug plane brings it down, so the joined player's rockets hit it too.
- Cars chasing a player up on a hill drive up to it instead of to the road below (Bait's Yakuza cars reach the base).
- Fixed the host's crash at the start of Big'n'Veiny: a full object pool no longer spills into the next one.
- Windows the joined player breaks break for the host too, and breakable objects and windows exist around both players.
- The joined player's punches land on street peds, a driver it carjacks gets out and runs instead of sitting on, and pedestrians react to its horn.
- Police helicopters chase and can be shot down by the joined player, it gets its own police when the players are apart, and ramming a police car gives it a star.
- The joined player's RC car, timed car bomb, kill count (kept across a rejoin and in saves) and flamethrower fires now work, cheats are shared, and arrows mark a mission's targets on its screen.
- A mission the joined player starts fades both screens, a safehouse save by the joined player holds its controls, and the host's death fails the mission for both.
- Help texts reach the partner, and each player's own taxi fare and destination show only on its own radar.
- A rare crash on the joined player's side when a pedestrian lined up with a car door is fixed.
- Long co-op sessions no longer crash: the game stops recording replays while linked (its last replay buffer overflowed into the model table).
- The joined player standing on a safehouse's save spot saves on their side; the host's save menu no longer opens instead.
- Cops react to the joined player's gun, driving and cop car as to the host's, giving the joined player stars; peds fear the joined player as they do the host.
- The joined player's horn on the host's car sounds as long as it is held; a car set on fire blows up and pays on the side that owns it.
- Street traffic is no longer made in the joined player's view, and people around a fast-driving joined player are made further out.
- The joined player's shots move mission objects, and an RC car's blast goes off once.
- The joined player's progress is saved when the host saves; a mission's ammo, wanted-level and script car checks ask the right player.
- With the mouse camera, the joined player's avatar raises its gun when they aim with the crosshair (the target key alone showed nothing).
