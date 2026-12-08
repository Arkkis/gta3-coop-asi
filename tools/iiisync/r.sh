# GTA III sync gaps: IS_POINT_OBSCURED_BY_A_MISSION_ENTITY at the guest (section 7, P3) and IS_CAR_IN_AIR_PROPER on the
# host's copy of the guest's car (section 8, noted and not traced). Both traced 2026-11-18 as no gap; these hold that. Written blind (no run yet).

scn_iii_point_obscured_guest(){ IIIONLY || return 0	# IS_POINT_OBSCURED_BY_A_MISSION_ENTITY (14 uses, DIAB1, RM3, RM4: a stuck mission car off both screens is put on the nearest car node unless the node is taken): the guest's avatar is a mission char on the host, on foot and seated, so a node at the guest is taken (the host's own player, a random char, never takes one)
	RUN -t 50 -d "host:test: step obscured: the guest's spot \\(in its car\\)" -h "COOP_GOTO=runway COOP_SPAWNCAR=+500 COOP_SPAWNHEADING=270 COOP_STEPS=+2500:obscured;~4000:obscured:car" -g "COOP_GOTO=runway,0,7 COOP_ENTERCAR=+3500"
	EXPECT host "test: step obscured: the guest's spot \\(on foot\\) at .*: [1-9] mission entities: .*the guest's avatar"
	EXPECT host "test: step obscured: the guest's spot \\(in its car\\) at .*: [1-9] mission entities: .*the guest's (avatar|car)"
	EXPECT host "script point .* is obscured by the guest's (avatar|car)"
}

scn_iii_car_in_air_guest(){ IIIONLY || return 0	# IS_CAR_IN_AIR_PROPER (m_nCollisionRecords == 0; HJ and USJ on the car STORE_CAR_PLAYER_IS_IN_NO_SAVE stored) on the host's copy of the guest's car: the copy runs the host's physics step from where it is placed, so it leaves and meets the ground with the guest's car (carup lifts the guest's car 6 m, it falls back)
	RUN -t 50 -d "host:test: inair: the guest's car [0-9]+ in the air 0 at wall#2;guest:test: inair: my car [0-9]+ in the air 0 at wall#2" -h "COOP_GOTO=runway COOP_SPAWNCAR=+500 COOP_SPAWNHEADING=270 COOP_STEPS=+6000:inair:15000" -g "COOP_GOTO=runway,0,7 COOP_ENTERCAR=+3500 COOP_STEPS=+6000:inair:15000;~3000:carup:6"
	EXPECT guest "test: step carup: my car 6\\.0 m up"
	EXPECT guest "test: inair: my car [0-9]+ in the air 1 at wall"
	EXPECT host "test: inair: the guest's car [0-9]+ in the air 1 at wall"
	EXPECT host "script asks whether the guest's car [0-9]+ is in the air: 1"
	EXPECT host "script asks whether the guest's car [0-9]+ is in the air: 0"
	WALLDIFF guest "test: inair: my car [0-9]+ in the air 1" host "test: inair: the guest's car [0-9]+ in the air 1" 500	# the copy is shown 60-300 ms in the past
}
