# TM1 Toni's first mission: script 30 TONI1, key TM1.
# T1_TOL cutscene (~32 s, the player stands at 1219.5,-321), then three Yardie cars (model 133, driver model 45) are created at
# 854,-778 / 1020,-677 / 904,-579 with blips, cruising at 17-19. The script waits (WAIT 1292) until $1871 = 3: each car dead
# (IS_CAR_DEAD) counts once. SET_CAR_ONLY_DAMAGED_BY_PLAYER keeps them whole until hit by a player (the guest's ram counts through
# CCoop::IsPlayersCar; its hit events arrive as the stand-in's). No other condition; passes at once on the third wreck. A grenade
# pickup at 1278.75,-81.5 is only a help text.
# The steps tp beside each car (their start spots, nearest first from the cutscene end: 904,-579 then 1020,-677 then 854,-778), `tocar`
# puts the player beside the nearest mission car and `hitcar:1100` wrecks it (a 1100-point ram: the mission cars are bulletproof).
# _guest (no "script check satisfied by the guest": IS_CAR_DEAD is no player check): the guest does the same with hit events on its mirrors (a car cruising past the guest, TODO 46) while the host stands at the cutscene's end.
scn_mission_tm1(){ mission_run TM1 200 "COOP_STEPS=+1000:launch:30;@1292:tp:904,-579,-100;~1000:tocar;~500:hitcar:1100;~1500:tp:1020,-677,-100;~1000:tocar;~500:hitcar:1100;~1500:tp:854,-778,-100;~1000:tocar;~500:hitcar:1100"; }
scn_mission_tm1_guest(){
	mission_run TM1 200 "COOP_STEPS=+1000:launch:30;@1292:cue:1;~4500:cue:2;~4500:cue:3" \
	    "COOP_STEPS=@cue:1:tp:904,-579,-100;~1500:tocar;~500:hitcar:1100;@cue:2:tp:1020,-677,-100;~1500:tocar;~500:hitcar:1100;@cue:3:tp:854,-778,-100;~1500:tocar;~500:hitcar:1100"
	EXPECT guest "step hitcar: mirror vehicle [0-9]+ hit for 1100" 3	# IS_CAR_DEAD is no player check: the host runs no hit step, so the three wrecks are the guest's hit events
	REJECT host "step hitcar"
}
