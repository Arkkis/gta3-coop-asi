# YD2 (script 64, YARD2, Yardie mission 2; Yardie phone at 121,-272 in Staunton, TOWERS zone is Portland's x 745..1065 y -282..-78).
# Cutscene YD_PH2, then a car (model 94) with two Yardie passengers (18, 19) is created at 4.2,-310 (Staunton) and drives to the phone
# (113,-272, stopped within 5 m: WAIT 819). `launchmenu` moves the host to that car first (the car is >50 m from the test world's spot);
# the host is then put at the phone, as the player would stand. The script makes the PLAYER enter the car as driver by itself (2.0k),
# the passengers follow, control returns (2378), blip at 940,-220. Drive it into zone TOWERS (WAIT 2601: road:940,-220), then kill 10 of
# ped models 14 and 15 (counter $3527 from GET_NUM_OF_MODELS_KILLED_BY_PLAYER; WAIT 3076; the quiet test world has no gang peds, so
# `spawnped:14:5` / `spawnped:15:5` stand them round the player; `kill` takes at most 8 a step), then drive to 231,-531,26 and stop
# (LOCATE_STOPPED_CAR_3D 5x5x5, WAIT 3511); passengers get out, passes. STORE_WANTED_LEVEL $3529 at 598 / ALTER_WANTED_LEVEL at 2553
# restore the wanted level (quiet mode: 0). Fails: car upside down and stopped, health <= 250 outside the two Pay 'n' Spray spots,
# player out of the car for 7.5 s.
scn_mission_yd2(){ mission_run YD2 240 "COOP_STEPS=+1000:launchmenu:64;@819:tp:106,-272,-100,270;@2605:road:940,-220,-100;@3058:spawnped:14:5;~1000:spawnped:15:5;~1500:kill:5:far:m=14,15;~500:kill:5:far:m=14,15;@3475:tp:231,-531,26,0"; }
# _guest: once the script has put the host in the driver seat and given control back, the host gets out and the guest (stood by the
# phone on its own tp: COOP_NOFOLLOW) takes the wheel; the host warps the guest's car into TOWERS (tpguest) and the guest kills the 10
# gang peds (hit events) and, after the host's warp to 231,-531, is the driver at the end. The script's own player checks
# (IS_PLAYER_IN_CAR, IS_PLAYER_IN_ZONE, counter, LOCATE_STOPPED_CAR_3D) are satisfied by the guest alone.
scn_mission_yd2_guest(){
	mission_run YD2 240 "COOP_STEPS=+1000:launchmenu:64;@819:tp:106,-272,-100,270;~100:cue:1;@2605:exit;~2500:cue:2;~3000:tpguest:940,-220,-100;@3058:spawnped:14:5:940,-220;~1000:spawnped:15:5:940,-220;~3000:cue:3;@3475:tpguest:231,-531,26,0" \
	    "COOP_STEPS=@cue:1:tp:106,-268,-100;@cue:2:enter;@cue:3:kill:5:far:m=14,15;~1000:kill:5:far:m=14,15"
	EXPECT host "script check satisfied by the guest"
}
