# LOVE2 (Donald Love 2, script 61, LOVE2; cutscene D2_KK at Love's tower, player at 85,-1548.2 z 28.25). Kenji's yakuza compound is the box 265.5..345.5 x
# -610.5..-479.5 z 32.5..50 (floor z 35.23 for x 270..300; x >= 310 is the street at 32.83). The script (WAIT 2127, state $3381 0) waits for the player to be in a
# Cartel Cruiser (model 138 "columb", none is made: spawn one) INSIDE that box (either player); that creates Kenji (special char KENJI, ped type 21 model 26, $145,
# 304.2,-543.1 z 36.25) with 8 yakuza (models 16/17, $3395..$3402) and four cars (136, 99) (the cinematic of 7.5 s plays instead when the car crosses 317..332 x
# -603..-593 or -506..-497 at z 33-35: not used here). Getting OUT of the car inside the box fails (LOVE2_4 "NOT IS_PLAYER_IN_ANY_CAR" + IS_PLAYER_IN_AREA_3D, in both
# loops). Kenji dead ($145) -> state 1 -> LOVE2_5, state 2 (second loop, WAIT 4026); killing all 8 yakuza fails (LOVE2_6); the mission passes when the player is
# out of zone COM_EAS and out of the Cruiser (3387: LOVE2_7/_8 are the hints), i.e. dump the car outside the zone.
# Steps: Cruiser on the tower terrace (78,-1548.7 floor z 26.3), enter, car warped to 285,-585 (z hint 36), Kenji shot 3 s later, car to the Portland harbour yard
# (1300,-870) and out.
scn_mission_love2(){ mission_run LOVE2 240 "COOP_STEPS=+1000:launch:61;@2127:spawn:columb:78,-1548.7,0,26.3;~1500:enter;~500:tp:285,-585,36;~3500:kill:1:far:m=26;@4026:tp:1300,-870,15;~2500:exit"; }
# Guest variant: the guest drives the Cruiser into the compound (the host warps its car: tpguest), shoots Kenji (hit events to the host) and gets out of the car outside the
# zone; the host stays on foot at the tower: every check of the script (in the Cruiser, in the box, not in a car) is the guest's.
scn_mission_love2_guest(){
	mission_run LOVE2 240 "COOP_STEPS=+1000:launch:61;@2127:spawn:columb:78,-1548.7,0,26.3;~1500:cue:1;~6500:tpguest:285,-585,36;~4000:cue:2;@4026:tpguest:1300,-870,15;~2500:cue:3" \
	    "COOP_STEPS=@cue:1:tp:76,-1548.7,26.5;~2000:enter;@cue:2:kill:1:far:m=26;@cue:3:exit"
	EXPECT host "script check satisfied by the guest"
}
# The guest rides along into the compound and gets out there while the host stays at the wheel: the "seen out of the car" test (NOT IS_PLAYER_IN_ANY_CAR +
# IS_PLAYER_IN_AREA_3D, then the 35 m area + NOT IS_PLAYER_IN_MODEL) is asked of one player, so the guest on foot fails the mission as a solo player's exit does
# (each check took either player: the host in the Cruiser answered the first, the mission never failed; hand test 2026-11-17).
scn_mission_love2_guest_out(){
	RUN -t 150 -d "host:mission failed|mission passed" -h "COOP_MISSIONLOG=1 COOP_MISSIONPEDS=1 COOP_GOD=1 COOP_AUDIT=1 COOP_STEPS=+1000:launch:61;@2127:spawn:columb:78,-1548.7,0,26.3;~1500:enter;~500:cue:1;~5000:tp:285,-585,36;~6000:cue:2" \
	    -g "COOP_GOD=1 COOP_NOFOLLOW=1 COOP_AUDIT=1 COOP_STEPS=@cue:1:tp:76,-1548.7,26.5;~1500:enter:1;@cue:2:exit"
	EXPECT host "finds the guest out of the car the host is in"
	EXPECT host "mission failed"
	REJECT host "mission passed"
	REJECT guest "DESYNC"
}
