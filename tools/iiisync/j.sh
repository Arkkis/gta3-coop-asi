# Vice City: SET_CHAR_OBJ_ENTER_CAR_AS_DRIVER into the car the joined player drives, i.sh's four scenarios on VC's engine (the exe's enter-car-as-driver/passenger commands, CPed::SetCarJack and the objective handler's same-type passenger switch).
# The Admiral (175) is spawned as a mission car at 95,-833 facing north (i.sh's 1300,-868 as asi-scn.sh maps it); the guest is warped in as
# its driver; peds are models 9, 10 and 12 (HFYST, HFOST, HMOST) as riders, 11 (HMYST, a civilian male: the avatar's own ped type) as the jacker.
# "player state 44 -> 51" is VC's PED_DRIVING -> PED_DRAG_FROM_CAR as the log prints it (CoopLogState: III's numbers).

scn_vc_script_driver_host_rides(){ VCONLY || return 0	# the script sends the host's player to drive the car the guest drives, seats free: the host rides along, the guest keeps the wheel
	RUN -t 45 -d "host:test: scriptorder: the host" -h "COOP_SPAWNCAR=+0 COOP_SPAWNMODEL=admiral COOP_SPAWNAT=95,-833,11,0 COOP_STEPS=+7000:scriptdriver" -g "COOP_ENTERCAR=+2500"
	EXPECT host "script orders the host into car [0-9]+ as driver: the guest drives it, the host takes a passenger seat \\(3 free"
	EXPECT host "test: scriptorder: the host [0-9]+ sits in car [0-9]+ as passenger \\(seat [1-3]\\), driver the guest"
	REJECT host "guest pulled out of vehicle"
	REJECT guest "player state 44 -> 51"
}

scn_vc_script_driver_host_full(){ VCONLY || return 0	# the same with every passenger seat taken by script peds: the host pulls the guest out and drives
	RUN -t 50 -d "host:test: scriptorder: the host;guest:player state 44 -> 51" -h "COOP_SPAWNCAR=+0 COOP_SPAWNMODEL=admiral COOP_SPAWNAT=95,-833,11,0 COOP_STEPS=+1000:spawnped:9:1:79,-845;~300:spawnped:10:1:79,-849;~300:spawnped:12:1:79,-853;+5000:pedtocar:m=9:v=175:seat=1;~300:pedtocar:m=10:v=175:seat=2;~300:pedtocar:m=12:v=175:seat=3;+8000:scriptdriver" -g "COOP_ENTERCAR=+2500"
	EXPECT host "test: step pedtocar: ped [0-9]+ warped into car [0-9]+ seat 3"
	EXPECT host "script orders the host into car [0-9]+ as driver: no free seat: the host pulls the guest out"
	EXPECT host "guest pulled out of vehicle [0-9]+ by the host"
	EXPECT guest "player state 44 -> 51"
	EXPECT host "test: scriptorder: the host [0-9]+ sits in car [0-9]+ as driver \\(seat 0\\)"
}

scn_vc_script_driver_host_then_ped(){ VCONLY || return 0	# the order of a ped right after the player's: one seat left, the host is sent along as passenger, then a script ped needs that seat: the host goes for the wheel, pulls the guest out, the ped rides
	RUN -t 50 -d "host:test: scriptorder: the host;host:test: scriptorder: script ped" -h "COOP_SPAWNCAR=+0 COOP_SPAWNMODEL=admiral COOP_SPAWNAT=95,-833,11,0 COOP_STEPS=+1000:spawnped:9:1:79,-845;~300:spawnped:10:1:79,-849;~300:spawnped:12:1:85,-837;+5000:pedtocar:m=9:v=175:seat=1;~300:pedtocar:m=10:v=175:seat=2;+8000:scriptdriver;~200:scriptpassenger:m=12" -g "COOP_ENTERCAR=+2500"
	EXPECT host "script orders the host into car [0-9]+ as driver: the guest drives it, the host takes a passenger seat \\(1 free"
	EXPECT host "script ped [0-9]+ needs the last passenger seat of car [0-9]+: the host goes for the wheel instead and pulls the guest out"
	EXPECT host "guest pulled out of vehicle [0-9]+ by the host"
	EXPECT guest "player state 44 -> 51"
	EXPECT host "test: scriptorder: the host [0-9]+ sits in car [0-9]+ as driver"
	EXPECT host "test: scriptorder: script ped [0-9]+ sits in car [0-9]+ as passenger \\(seat 3\\)"
}

scn_vc_script_driver_ped_jacks_guest(){ VCONLY || return 0	# a script ped sent to drive the mission car the guest drives: it jacks the guest out on both games and drives
	RUN -t 45 -d "host:test: scriptorder: script ped;guest:player state 44 -> 51" -h "COOP_SPAWNCAR=+0 COOP_SPAWNMODEL=admiral COOP_SPAWNAT=95,-833,11,0 COOP_STEPS=+1000:spawnped:11:1:85,-833;+7000:scriptdriver:m=11" -g "COOP_ENTERCAR=+2500"
	EXPECT host "script orders ped [0-9]+ into car [0-9]+ as driver: the guest drives it, the ped pulls it out"
	EXPECT host "script ped [0-9]+ jacks the guest out of car [0-9]+"
	EXPECT host "guest pulled out of vehicle [0-9]+ by the host"
	EXPECT guest "player state 44 -> 51"
	EXPECT host "test: scriptorder: script ped [0-9]+ sits in car [0-9]+ as driver \\(seat 0\\)"
	REJECT host "the guest jacked ped"	# the guest was not seated again over the ped
}
