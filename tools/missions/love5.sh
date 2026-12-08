# LOVE5 (script 68, LOVE5, Donald Love's mission 5: escort the Securicar). The script puts the player on Love Media's roof (82,-1548) for
# cutscene D5_ES (17 s), then creates a Securicar (118, 3721) at 83.6,-1592.3 z 25 with two guards (ped type 21, specials OJG/S_GUARD) and
# waits (WAIT 952) until the player is in a car within 15 m of it with the point on screen (or on foot within 1 m, stopped). The Securicar
# then drives itself (CAR_GOTO_COORDINATES, stage var $3725 0..11) 173,76 -> 559,88 -> -320,87 -> -573,-426 -> -634,-491 -> -864,-282 ->
# -975,-74 -> the garage $91 at -1044,-73 (Shoreside; the garage opens, the car stops in it, the garage closes, DELETE_CAR, stage 11 = passed),
# about 3.5 km and 3-4 minutes. Mafia (model 12) gunmen are made at fixed points when the player or the car is within 220 m of them
# (SET_CHAR_ONLY_DAMAGED_BY_PLAYER, they go for the car) and 3 Columbian cars with 4 gunmen ram and block it. The car dies = fail.
love5_fight(){	# n rounds of: the gunmen (model 12) shot, the Columbian cars (138) rammed to wrecks, every 4 s
	local s="" i
	for ((i=0; i<$1; i++)); do s+=";~2000:kill:8:far:m=12;~2000:hitcar:1000:far:m=columb"; done
	echo -n "$s"
}
scn_mission_love5(){ mission_run LOVE5 480 "COOP_STEPS=+1000:launch:68;@952:tp:84,-1576,25,180;~500:spawn:kuruma:84,-1584,180,25;~1000:enter;~12000:tp:-812,-479,47,0$(love5_fight 50)"; }
# _guest: the guest sits in the car by the Securicar (z hint 25: the top-most surface at 84,-1580 is a tower roof at z 244, a car spawned
# there fell to a lower roof at z 72) and the host warps it to Shoreside (tpguest) so IS_COLLISION_IN_MEMORY 3 is true at stage 3; the host
# (on Love Media's street, 45 m off) does the fighting. The locate at 952 and the island check are the guest's.
scn_mission_love5_guest(){
	mission_run LOVE5 480 "COOP_STEPS=+1000:launch:68;@952:spawn:kuruma:84,-1584,180,25;~500:cue:1;~16000:tpguest:-812,-479,47,0$(love5_fight 50)" \
	    "COOP_STEPS=@cue:1:tp:84,-1576,25,180;~7000:enter"
	EXPECT host "script check satisfied by the guest"
}
