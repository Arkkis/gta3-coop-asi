# AM3 Paparazzi Purge (Asuka, script 46, ASUKA3). Cutscene A2_PP, then three boats appear at the Portland harbour: the paparazzo's
# Speeder (142, $2614, at 612,-597, health 1500, strong, only damaged by the player until the first hit), a Reefer (143) and a
# Predator (120) the player may take. The script waits (WAIT 979..1259) until a player is within 55 m of the Speeder or it is
# damaged, then it flees along a boat route (BOAT_GOTO_COORDS 744,-350 / 728,-133 / 635,24 / ...; "AWAY" fails when no player
# is within 160 m of it); the Speeder dead (IS_CAR_DEAD, at any point) is M_PASS. The test destroys it with `hitcar:3000:far:m=speeder`
# (hitcar's new m= filter: the Reefer is nearer the player than the Speeder). Both players count for the proximity checks.
# The host is moved off Asuka's marker (523.7,-639) first, or AM4 starts the moment this passes (the cutscene leaves the player there).
# _guest: the guest stands on the quay near the Speeder (within the 60 m the mirrors need for a boat) and sinks it with hit events.
scn_mission_am3(){ mission_run AM3 150 "COOP_STEPS=+1000:launch:46;@979:tp:1300,-868,-100,0;~1500:hitcar:3000:far:m=speeder"; }
scn_mission_am3_guest(){
	mission_run AM3 150 "COOP_STEPS=+1000:launch:46;@979:tp:1300,-868,-100,0;~500:cue:1" \
	    "COOP_STEPS=@cue:1:tp:560,-640,-100;~5000:hitcar:3000:far:m=speeder"
	EXPECT guest "step hitcar: mirror vehicle [0-9]+ hit for 3000"	# the host far away at the yard: only the guest can have done it
}
