# GTA III: SET_CHAR_OBJ_ENTER_CAR_AS_DRIVER into the car the joined player drives (Give Me Liberty's Kuruma, TONI3; JOEY2, RAY4, LOVE2,
# ASUKA1 for script peds). The host's player takes a free passenger seat instead, counting the seats script peds already sent in as
# passengers are walking to; with none left (or a script ped needing the last one after it, 8-Ball's order right after the player's) it
# goes for the wheel and pulls the guest out (the steal path). A script ped sent to drive it jacks the guest's avatar, which the engine never
# did out of a mission car (CPed::SetCarJack), and the guest is pulled out on its own screen. CCoop::ScriptDriverSeatHeld,
# ScriptPedJacksAvatar, ScriptPedWantsSeat (coop_avatar.cpp); steps scriptdriver/scriptpassenger run the commands' own code (cooptest_game.inc).
# The Kuruma (111) is spawned as a mission car at 1300,-868 facing north; the guest is warped in as its driver; peds are models 7-9.

scn_iii_script_driver_host_rides(){ IIIONLY || return 0	# the script sends the host's player to drive the car the guest drives, seats free: the host rides along, the guest keeps the wheel
	RUN -t 45 -d "host:test: scriptorder: the host" -h "COOP_SPAWNCAR=+0 COOP_SPAWNMODEL=kuruma COOP_SPAWNAT=1300,-868,15,0 COOP_STEPS=+7000:scriptdriver" -g "COOP_ENTERCAR=+2500"
	EXPECT host "script orders the host into car [0-9]+ as driver: the guest drives it, the host takes a passenger seat \\(3 free"
	EXPECT host "test: scriptorder: the host [0-9]+ sits in car [0-9]+ as passenger \\(seat [1-3]\\), driver the guest"
	REJECT host "guest pulled out of vehicle"
	REJECT guest "player state 44 -> 51"
}

scn_iii_script_driver_host_full(){ IIIONLY || return 0	# the same with every passenger seat taken by script peds: the host pulls the guest out and drives
	RUN -t 50 -d "host:test: scriptorder: the host;guest:player state 44 -> 51" -h "COOP_SPAWNCAR=+0 COOP_SPAWNMODEL=kuruma COOP_SPAWNAT=1300,-868,15,0 COOP_STEPS=+1000:spawnped:7:1:1284,-880;~300:spawnped:8:1:1284,-884;~300:spawnped:9:1:1284,-888;+5000:pedtocar:m=7:v=111:seat=1;~300:pedtocar:m=8:v=111:seat=2;~300:pedtocar:m=9:v=111:seat=3;+8000:scriptdriver" -g "COOP_ENTERCAR=+2500"
	EXPECT host "test: step pedtocar: ped [0-9]+ warped into car [0-9]+ seat 3"
	EXPECT host "script orders the host into car [0-9]+ as driver: no free seat: the host pulls the guest out"
	EXPECT host "guest pulled out of vehicle [0-9]+ by the host"
	EXPECT guest "player state 44 -> 51"
	EXPECT host "test: scriptorder: the host [0-9]+ sits in car [0-9]+ as driver \\(seat 0\\)"
}

scn_iii_script_driver_host_then_ped(){ IIIONLY || return 0	# 8-Ball's order right after the player's: one seat left, the host is sent along as passenger, then a script ped needs that seat: the host goes for the wheel, pulls the guest out, the ped rides
	RUN -t 50 -d "host:test: scriptorder: the host;host:test: scriptorder: script ped" -h "COOP_SPAWNCAR=+0 COOP_SPAWNMODEL=kuruma COOP_SPAWNAT=1300,-868,15,0 COOP_STEPS=+1000:spawnped:7:1:1284,-880;~300:spawnped:8:1:1284,-884;~300:spawnped:9:1:1290,-872;+5000:pedtocar:m=7:v=111:seat=1;~300:pedtocar:m=8:v=111:seat=2;+8000:scriptdriver;~200:scriptpassenger:m=9" -g "COOP_ENTERCAR=+2500"
	EXPECT host "script orders the host into car [0-9]+ as driver: the guest drives it, the host takes a passenger seat \\(1 free"
	EXPECT host "script ped [0-9]+ needs the last passenger seat of car [0-9]+: the host goes for the wheel instead and pulls the guest out"
	EXPECT host "guest pulled out of vehicle [0-9]+ by the host"
	EXPECT guest "player state 44 -> 51"
	EXPECT host "test: scriptorder: the host [0-9]+ sits in car [0-9]+ as driver"
	EXPECT host "test: scriptorder: script ped [0-9]+ sits in car [0-9]+ as passenger \\(seat 3\\)"
}

scn_iii_script_driver_ped_jacks_guest(){ IIIONLY || return 0	# a script ped (JOEY2's) sent to drive the mission car the guest drives: it jacks the guest out on both games and drives
	RUN -t 45 -d "host:test: scriptorder: script ped;guest:player state 44 -> 51" -h "COOP_SPAWNCAR=+0 COOP_SPAWNMODEL=kuruma COOP_SPAWNAT=1300,-868,15,0 COOP_STEPS=+1000:spawnped:7:1:1290,-868;+7000:scriptdriver:m=7" -g "COOP_ENTERCAR=+2500"
	EXPECT host "script orders ped [0-9]+ into car [0-9]+ as driver: the guest drives it, the ped pulls it out"
	EXPECT host "script ped [0-9]+ jacks the guest out of car [0-9]+"
	EXPECT host "guest pulled out of vehicle [0-9]+ by the host"
	EXPECT guest "player state 44 -> 51"
	EXPECT host "test: scriptorder: script ped [0-9]+ sits in car [0-9]+ as driver \\(seat 0\\)"
	REJECT host "the guest jacked ped"	# the guest was not seated again over the ped
}
