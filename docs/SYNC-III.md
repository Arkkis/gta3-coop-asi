# GTA III co-op, original-exe plugin (coop3.asi): what is synced

What `SYNC-III.md` lists, checked on the plugin. Each item below "Verified" passed its scenarios on the 2026-12-03/04 builds
(`core/tools/asi-scn.sh`, Wine, no sound; one rerun alone for the ones that failed with two pairs). The extras singleplayer lacks
(skins, cutscene partner, noclip, rear mirror, package and stunt hints) are not in the plugin by design.

## Verified

### Connection
- REPORT BUG (the CO-OP page, either player): both games' logs reach the crash server under one id (`report_bug`)
- Host / join (the CO-OP page in the main and pause menus, or F9 / F10; from the main menu HOST and HOST ONLINE take a new game or a save slot), disconnect from that page, online hosting through the router, session key
- Version check; different data files allowed with a warning; a model the other game lacks shows as a stock one; different mods or mod settings (other plugins, their .ini/.cfg/.toml) warn on both screens, naming them (`mods_differ`)
- Shared frame rate 30
- A save loaded or a new game started by the host while linked: the link is made again; the guest's pause menu refuses both until it disconnects
- A linked guest writes no game save and loads no saved game, whoever asks (its menu, a save point, another mod calling the game's save or setting the menu's load flags): refused with a word on screen; its co-op profile still saves when the host saves; after the link both work again (`iii_guest_no_save`)
- The pause menu while linked: the world goes on behind it for both

### Players
- The tag over the other player: wanted stars, name, armour, health and the weapon's icon, drawn on foot and over a car, hidden behind a building; the PLAYER TAG switch of each player (on by default) hides it and holds after a restart. The numbers go in the vitals block, the name in the name block (core `docs/WIRE.md`) (pair runs looked at, 2026-12-27)
- The player's model picked from the game's own characters (CO-OP > PLAYER > PLAYER; the list is `shared/iii/coop_peds_game.cpp`): each game shows the other player's pick, also when both pick the same one (pair runs looked at, 2026-12-29)
- The text chat: a line typed by either player shows on both screens with the name of who wrote it
- CO-OP > PLAYER > PLAYER NAME in the main and pause menus: typed into the row, Enter saves it, Esc keeps the old one; the other game's tag shows it, also after a restart; an empty one is PLAYER 1 or PLAYER 2; a cheat typed as a name (GUNSGUNSGUNS) does nothing (pair runs looked at, 2026-12-27)
- The CO-OP page's sub-menus PLAYER, GAME, KEYS, NETWORK AND UPDATES in the main and pause menus: the settings of `coop3.ini`; a key row takes the next key pressed, Esc keeps the old one, Backspace on CHAT KEY is no chat key
- The other player on the radar: an arrow turned the way it faces
- A mission hiding the player for a cutscene: shown again for both when the scene shows it
- Cutscenes: only the host skips them
- The player model another mod loads (Rainbomizer): the other player sees it
- A vehicle another mod makes in the guest's game (a trainer): the host's game gets the real one, with the guest in its seat; at most 16 at a time for each guest, and not a train, a plane or the police helicopter (`local_car_driven`)
- An object or a ped another mod makes in the guest's game: the host's game gets the real one. An object's later moves and its removal follow; its scale does not. A ped keeps running on the guest, with the weapon and orders the mod gave it. At most 64 objects and 16 peds at a time for each guest; a ped made inside a vehicle is shared once it is on foot (`local_entities`)
- Every animation of the people in the street, on foot and in cars, and of both players: the same ones on both sides, compared by `anims_clips_1` to `anims_clips_6` (each clip of the game), `anims_street`, `anims_panic` and `anims_fight`. A copy's own flinches, falls, wall bumps and waits that its original does not play are taken off at once
- Position, speed, heading, gait, animations, the legs' turn when walking diagonally (the other player's avatar)
- Where the player looks and aims (lock-on: the exe has no free aim); throw strength
- Controls held for both while the host's scene runs (cutscene, phone call)
- The guest's ammo, for a mission's ammo checks
- Health, armour, hidden by a script
- Weapons, aim, shots, muzzle flash, thrown grenades and molotovs (where they land, thrown as hard)
- Hits on either player, applied in the player's own game
- Melee hit reactions (the guest's punch on the host's ped); the guest punching a mission ped dead; a player flinches at the other's gunshots
- Drive-by from any seat, the driver too (left side only while the other player sits beside it); leaning at the wheel
- Rockets in flight (seen on the other screen, not only their blast)
- What a mission gives the player: weapons, ammo, health, armour, infinite sprint, free jail and hospital
- Death and arrest: own fade, own hospital or police station, mission restart point; dying in a car that blows up
- Wanted level, and the guest's own crimes (counted per life); cops react to the guest's gun, driving and car as to the host's

### Cars, boats, aircraft
- The guest's own car: position, speed, steering, pedals, handbrake, damage, dents, lost parts, lights
- Doors, bonnet, boot, horn, siren, engine, alarm
- Seats: driver, passengers, steal by holding the key, carjacks, getting in and out; a passenger walks round the car to a free door
- Horn: peds react to the guest's horn, held as long as the guest holds it; the guest's horn and hydraulics keys stay off the host's car it rides in
- Running over and dives away from cars, for peds either game runs
- The guest's timed car bomb
- RC cars (an RC Bandit each)
- Colours, variation parts of mirrored cars
- Tank turret, fire truck cannon, police boat guns (their hits the guest's); a passenger works the turret and the cannon
- Radio station
- Bomb shop bomb and detonator
- A car a script moves, turns, freezes, blows up or makes bulletproof

### World
- Host's pedestrians and traffic within range of either player
- Street traffic as dense around both players as in single player on a normal screen (the exe's spawn route test fixed), none made in the guest's view
- AI steering of mirrored cars
- Peds flee from the guest; the guest's own police chase it
- Peds' weapons in hand, shots, fire, burns, their lines, walk styles of mission characters, walking to and into cars
- Mirrored cars' lights, taxi light, reverse lights, burning, scorched, wrecked
- Cars the guest's car rams, its own and the host's; street traffic it hits
- Script objects (doors, the broken bridge): position, collision, visibility, flashing
- Peds and cars the guest's game runs (handed over and back), with their state kept: wounded, fleeing, following, chatting; one that walks up to drag the guest out can be run over
- Dead peds stay dead
- The guest's kills counted, across a relink and in a save
- Passengers in cars (all seats), their talk
- Clock, weather, rain, lightning (strikes on both screens together)
- Traffic lights (one clock for both)
- Adrenaline slow motion (the player who took it)
- Prostitutes come to either player's car
- Mines and the remote bomb shop's detonator for the guest; Pac-Man pickups the guest's car carries
- Lift bridge, cranes (the emergency-vehicle crane for a guest there alone), ringing mission phones
- The other player riding a train (El-train), also with the host on another island
- Mission peds and cars on an island the host left keep running (every island's collision in memory while linked)
- The drop-off Cessna (LOVE3) for the guest
- Pickups (first player to take one), fires, explosions, breakables
- Broken windows
- Being on fire (the guest's flamethrower)
- Cheats (shared)
- Map changes, gates and doors that open for a vehicle

### Police
- One chase size for players together, own chases when apart (police on foot too)
- Police helicopters: seen, shots, shot down by the guest
- Ramming a police car gives a star
- Police radio reports the guest's own crimes on its side
- FBI and army vehicles for the guest's wanted level
- The police helicopter's searchlight on the guest's screen (the host's own light: where it points and how bright)

### Missions and scripts
- Story missions run on the host; checks about "the player" pass for either player, a chain of checks asks one player; a script storing the car of a player on foot gets the other player's
- Either player can start a mission at its contact; the fade shows on both screens
- Cutscenes (both watch), scripted cameras
- On-screen texts, help boxes (each player's own buttons), subtitles, big messages, each shown to the player it belongs to
- Radar blips, markers, arrows over cars and over a mission's targets, checkpoint cylinders
- Mission clocks and counters
- Mission companions with the guest; they follow the nearer player and go for whom the guest fights; a follower with no seat left in the car asks the passenger player out
- Mission phones: the guest takes a payphone call
- Rain a mission brings, a script hiding the players
- Restart points a mission sets (override, cancel, critical mission restart); the player turning to or looking at a character; the camera control a mission hands back
- A script's warp out of a car, a script ped taking a driver seat a player holds; a script's car clear spares the car the guest gets into
- Garages: Pay 'n' Spray, bomb shop, hideouts, Kenji's car garage; the guest's camera in a garage
- Ammu-Nation: the guest can buy
- The guest's own money, weapons, armour and stats, saved on its side when the host saves
- A save point reached by the guest opens no save menu (the guest cannot save or load a game while linked)
- The host's visit to a save point holds, fades and moves the camera of the host alone (`iii_save_host`)
- Mission sounds, music, the mission-passed jingle, script radio channel, credits
- Pager messages
- Script particle effects, camera shake, controller rumble, on-screen pictures a mission draws
- Hidden packages and unique stunt jumps found (the host's count; jumps the guest finds count)
- A car a script locks stays locked
- Stats page (shared records), 100% checklist
- A failure fails both players (the guest's or the host's death or arrest)
- A mission's cleanup frees the guest too: police ignore, held controls

### Side jobs
Only with the original `main.scm` (`GameScriptKnown`, `shared/iii/coop_game.cpp`); with another one the host alone starts them and they run as the host's.
- Taxi: a job each, with its own fares, clock and markers
- Paramedic: patients shared, one level and timer; two patients on level 1 while linked
- Fire truck: one target fire; passenger cannon or the partner's own truck
- Vigilante: one target, either player's kill counts
- Off-road checkpoints (Patriot Playground etc.): a checkpoint counts for either player
- Rampages: shared; either player's death fails it
- Either player's death or arrest fails the job for both

### Money
- One wallet for both players

## Four players (branch `four-player`)

`COOP_GUESTS=3` on the host takes up to three guests on its one port. The mod's one-guest code runs once per guest (core
`shared/coop_multi.h`). Of the game's own parts these ask every guest: mission script checks, payphones, the train doors and the el
train, Pac-Man, the police models by wanted level, frightened peds, and abandoned boats. Needs the core branch `four-player-iii`.

## Not verified: the scenario fails on the plugin
- Shared frame rate 60 (`framerate_lock_60`: 9-38 fps under Wine, the test machine's limit, not the plugin's)

## Not verified: no scenario on the plugin
- Boats near the guest and far from the host: an empty one keeps moving, a damaged one burns and blows up
- Cars and people near either player are not removed while out of view (a sharp turn made them vanish around the guest); the street counts stay at the game's own level (`pop_*` pass, none checks the removal itself)
- Smoke, effects, loose objects pushed by shots
- Gunmen shooting from cars
- Tint, blur, game speed
- Many radar blips at once (`blips_many` is VC only)
- An Ammu-Nation visit is the visiting player's own (`shop_guest` is VC only)
- Races (Turismo, Bling-Bling Scramble)
- The song position of the radio (test games run without sound)

## Not in the plugin
- Skins, outfits from another image, voice lines (the exe has no skinned player models); the cutscene partner (the other player shown beside the player in a cutscene)
- Free aim (the exe aims with a lock-on only)
- The other player's car radio heard on foot beside it (`radio_outside`, n/a): an extra singleplayer lacks
- The autosave after each mission: an extra singleplayer lacks (taken out 2026-12-07)
