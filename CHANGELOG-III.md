# Changelog: GTA III co-op, original-exe plugin

What changed for players of the GTA III co-op plugin (the ASI for the original exe), newest first.
Changes not yet in a release wait under Unreleased.

## Unreleased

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
