# GTA III sync gaps: script commands on the car the guest drives, script clears, weather, boat foam, object damage; sourced by asi-scn.sh

scn_iii_car_status_guest(){ IIIONLY || return 0	# SET_CAR_STATUS on the car the guest drives: its copy on the host stays the player's (the guest's pedals and the blank pad), the guest drives on
	RUN -t 50 -d "host:test: step carstatus: asked 3 of car [0-9]+, its status" -h "COOP_GOTO=runway COOP_SPAWNCAR=+500 COOP_SPAWNHEADING=270 COOP_STEPS=+7000:carstatus:3:wait" -g "COOP_GOTO=runway,0,7 COOP_ENTERCAR=+3500"
	EXPECT host "script status 3 for car [0-9]+, which the guest drives: kept as the player's"
	EXPECT host "test: step carstatus: asked 3 of car [0-9]+, its status 0"
}

scn_iii_car_pose_guest(){ IIIONLY || return 0	# SET_CAR_HEADING and a short SET_CAR_COORDINATES on the car the guest drives: the guest's own car turns and moves (the host's copy is placed from it)
	RUN -t 50 -d "guest:script moved my car [0-9.]+ m to" -h "COOP_GOTO=runway COOP_SPAWNCAR=+500 COOP_SPAWNHEADING=270 COOP_STEPS=+7000:carheading:0:wait;~2000:carmove:3" -g "COOP_GOTO=runway,0,7 COOP_ENTERCAR=+3500"
	EXPECT host "script turned car [0-9]+, which the guest drives \\(heading 0.0"
	EXPECT host "script moved car [0-9]+, which the guest drives"
	EXPECT guest "script turned my car to heading 0.0"
	EXPECT guest "script moved my car [0-9.]+ m to"
	REJECT guest "script pose for car [0-9]+: I drive no such car now"
}

scn_iii_explode_car_guest(){ IIIONLY || return 0	# EXPLODE_CAR on the car the guest drives: the guest's own copy blows up too (it died in a whole car before)
	RUN -t 50 -d "guest:the host's script blew up my car [0-9]+ \\(wrecked" -h "COOP_GOTO=runway COOP_SPAWNCAR=+500 COOP_SPAWNHEADING=270 COOP_STEPS=+7000:explodecar:wait" -g "COOP_GOTO=runway,0,7 COOP_ENTERCAR=+3500"
	EXPECT host "car [0-9]+, which the guest drives, blows up here: the guest's own copy too"
	EXPECT guest "the host's script blew up my car [0-9]+ \\(wrecked 1\\)"
}

scn_iii_clear_cars_guest_entering(){ IIIONLY || return 0	# CLEAR_AREA_OF_CARS round a car the guest walks to: the car stays (its avatar does no engine entry, the car looked empty to CanBeDeleted)
	RUN -t 50 -d "host:test: step clearcars: car [0-9]+ (still there|deleted)" -h "COOP_SPAWNCAR=+0 COOP_SPAWNAT=1300,-868,15,0 COOP_SPAWNRANDOM=1 COOP_STEPS=+3200:clearcars:wait" -g "COOP_REALENTER=+3000 COOP_KEY=1 COOP_KEYSIDE=far"
	EXPECT host "script clear leaves car [0-9]+ alone: the guest (is getting in|works its door)"
	EXPECT host "test: step clearcars: car [0-9]+ still there"
}

scn_iii_force_rain_guest(){ IIIONLY || return 0	# FORCE_RAIN reaches the guest's weather, and its end
	RUN -t 40 -d "host:step forcerain: 0#2" -h "COOP_STEPS=+3000:forcerain:1;~3000:forcerain:0;~1500:forcerain:0"
	EXPECT guest "script forces rain 1 for the guest" 2	# the first is the intro's own rain
	EXPECT guest "script forces rain 0 for the guest" 2
}

scn_iii_boat_foam_guest(){ IIIONLY || return 0	# UPDATE_BOAT_FOAM_ANIMATION run each frame on a script object: the guest draws the foam round its copy, and stops when the host does
	RUN -t 40 -d "guest:script boat foam on host object [0-9]+ ended" -h "COOP_STEPS=+3000:boatfoam:4000"
	EXPECT host "script boat foam on object [0-9]+ \\(model [0-9]+\\): sent to the guest"
	EXPECT guest "script boat foam on host object [0-9]+: drawn here too"
	EXPECT guest "boat foam drawn round my copy of host object [0-9]+"
}

scn_iii_object_damaged_by_guest_car(){ IIIONLY || return 0	# HAS_OBJECT_BEEN_DAMAGED of a script object the guest's car runs into: the host's copy of that car breaks it there (the script's check sees it)
	RUN -t 50 -d "host:test: dmgobj: object [0-9]+ (has been damaged|gone)" -h "COOP_GOTO=runway COOP_SPAWNCAR=+500 COOP_SPAWNHEADING=270 COOP_STEPS=+6000:dmgobj:woodenbox:20:wait" -g "COOP_GOTO=runway,0,7 COOP_ENTERCAR=+3500 COOP_STEPS=+8000:drive:4000:100"	# woodenbox: smashed completely by a car (object.dat effect 60); phonebooth1 has no object.dat row, no damage effect, HAS_OBJECT_BEEN_DAMAGED never turns true
	EXPECT host "test: dmgobj: object [0-9]+ not damaged"
	EXPECT host "test: dmgobj: object [0-9]+ has been damaged"
}
