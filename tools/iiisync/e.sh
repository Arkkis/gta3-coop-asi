# GTA III sync gaps, script commands and what is documented as not done: scenarios in the style of tools/scenarios.sh (sourced by asi-scn.sh beside it)

scn_iii_warp_from_car_guest_drives(){	# WARP_PLAYER_FROM_CAR_TO_COORD's own code (test step warpfromcar) with the host on foot and the guest driving: the stand-in is the one in a car, the guest gets out and goes there (FM1, FM4, TM3, DIAB4)
	RUN -t 50 -d "guest:warped by the script to" -h "COOP_SPAWNCAR=+0 COOP_SPAWNAT=1300,-868,15,0 COOP_STEPS=+8000:warpfromcar:1290,-868,-100 COOP_AUDIT=1" -g "COOP_ENTERCAR=+2500 COOP_AUDIT=1"
	EXPECT host "test: step warpfromcar: the host warped to 1290 -868, it was in car -1"
	EXPECT host "script warps the player out of its car to 1290 -868"
	EXPECT guest "script warp to 129[0-9] -86[0-9]: out of the car first"
	EXPECT guest "warped by the script to 129[0-9] -86[0-9]"
	REJECT guest "DESYNC"
}

scn_iii_warp_from_car_host_rides(){	# the same warp with the host riding in the car the guest drives: the guest is put out of its car, the host warped out to the point
	RUN -t 60 -d "guest:pulled out of the vehicle by the host#1" -h "COOP_SPAWNCAR=+0 COOP_SPAWNAT=1300,-868,15,0 COOP_HOSTENTER=+4000 COOP_STEPS=+10000:warpfromcar:1290,-880,-100 COOP_AUDIT=1" -g "COOP_ENTERCAR=+2500 COOP_AUDIT=1"
	EXPECT host "host vehicle [0-9]+ seat 1"
	EXPECT host "script warps the host into the guest's driver seat of [0-9]+: the guest gets out"
	EXPECT host "test: step warpfromcar: the host warped to 1290 -880, it was in car [0-9]+"
	EXPECT guest "pulled out of the vehicle by the host"
	REJECT guest "DESYNC"
}

scn_iii_bodycast_guest(){	# RM5 Plaster Blaster: the guest drives over the body cast (step bodycast: CREATE_OBJECT as RM5 does): GET_BODY_CAST_HEALTH drops on the host, where the script reads it (the host's copy of the guest's car is STATUS_PLAYER)
	RUN -t 50 -d "host:test: body cast health [0-9]+ \\(was" -h "COOP_GOTO=runway,0,30 COOP_SPAWNCAR=+500 COOP_SPAWNAT=-1373,-985,11 COOP_SPAWNHEADING=270 COOP_STEPS=+2000:bodycast:-1260,-985" -g "COOP_GOTO=runway,0,7 COOP_ENTERCAR=+3500 COOP_DRIVE=1 COOP_DRIVESTEER=0 COOP_DRIVEFROM=+8000"
	EXPECT host "test: step bodycast: the body cast is at -1260\\.0 -985\\.0 .*, health 1000"
	EXPECT host "test: body cast health [0-9]+ \\(was 1000\\)"
}

scn_iii_mine_drop_guest(){	# DROP_NAUTICAL_MINE's pickup starts inactive (type 10) and arms itself: the guest drives into it, one explosion, the host's (mine_guest starts armed)
	RUN -t 50 -d "host:explosion|test: mine;guest:explosion type#1" -h "COOP_SPAWNCAR=+0 COOP_SPAWNAT=1300,-868,15,0 COOP_PICKSPAWN=+2000 COOP_PICKMODEL=barrel2 COOP_PICKTYPE=10 COOP_PICKAT=1300,-850,15" -g "COOP_ENTERCAR=+2500 COOP_DRIVE=1 COOP_DRIVESTEER=0 COOP_DRIVEFROM=+9000 COOP_AUDIT=1"
	REJECT guest "explosion here: type [0-9]+ at 1300 -85[0-9] [0-9]+, culprit [^n]"	# (the host's copy of the car sets it off first: the touch line here is not always reached)
	EXPECT guest "explosion type [0-9]+ shown at 1300 -85[0-9]"
}

scn_iii_own_mission_ped(){	# a ped the guest owns becomes a mission ped (GET_RANDOM_CHAR_IN_AREA: a taxi fare, a patient; step missionped): the host takes it back at once, its orders need the host's AI (EDGE-CASES 8)
	RUN -t 40 -d "host:owner: ped [0-9]+ -> host \\(a mission ped now\\)" -h "COOP_SPAWNPED=+1000 COOP_STEPS=+7000:missionped COOP_AUDIT=1" -g "COOP_OWNPED=+4000 COOP_OWNHOLD=1 COOP_AUDIT=1"
	EXPECT host "owner: ped [0-9]+ (\\(model [0-9]+, made by [0-9]+\\) )?-> guest \\(requested\\)"
	EXPECT host "test: step missionped: owned ped [0-9]+ is a mission ped now"
	EXPECT host "owner: ped [0-9]+ -> host \\(a mission ped now\\)"
	EXPECT guest "owner: the host (took back|did not grant) ped [0-9]+"
	REJECT host "event lost"
}

scn_iii_own_car_host_enters(){	# the host walks to a car the guest owns (the cop car after a chase): the host takes it back at once and can drive it (EDGE-CASES 9)
	RUN -t 40 -d "host:owner: car [0-9]+ -> host \\(the host takes it\\)" -h "COOP_SPAWNCAR=+0 COOP_SPAWNRANDOM=1 COOP_HOSTWALK=+5500 COOP_FREECONTROLS=1 COOP_AUDIT=1" -g "COOP_OWNCAR=+4000 COOP_AUDIT=1"
	EXPECT host "owner: car [0-9]+ (\\(model [0-9]+, made by [0-9]+\\) )?-> guest \\(requested\\)"
	EXPECT host "test: host walks to vehicle"
	EXPECT host "owner: car [0-9]+ -> host \\(the host takes it\\)"
	REJECT host "event lost"	# (the guest asking again within 2 s of the take is refused by design)
}

scn_iii_rocket_guest(){	# the guest fires a rocket through the engine's AddProjectile (the grenade's path): the host shows it in flight, then one explosion of the rocket's type
	RUN -t 40 -d "host:guest's explosion type 2#1" -g "COOP_STEPS=+1500:throw:rocket"
	EXPECT guest "test: step throw: guest rocket launched"
	EXPECT host "guest's projectile type [0-9]+ in flight shown"
	EXPECT host "guest's explosion type 2"
	REJECT guest "explosion type [0-9]+ shown at"
}

scn_iii_molotov_guest(){	# the guest throws a molotov: the host's copy of its explosion starts the ground fire there (Explosion.cpp's EXPLOSION_MOLOTOV), seen by the host 3 s later
	RUN -t 40 -d "host:test: step fires" -h "COOP_STEPS=+5000:fires" -g "COOP_STEPS=+1500:throw:molotov"
	EXPECT guest "test: step throw: guest molotov launched"
	EXPECT host "guest's explosion type 1"
	EXPECT host "test: step fires: host [1-9][0-9]* ground fires within 30 m"
}
