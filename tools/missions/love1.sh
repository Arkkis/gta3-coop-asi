# LOVE1 (Donald Love 1, script 60, LOVE1; D1_STOG cutscene at Love's tower 83,-1548.7 z 27.25). The script waits (WAIT 1353) for the player to sit in a
# Cartel Cruiser (model 138 "columb", none is made for it: spawn one), then makes the girl (special char 2 "OJG", ped type 21 model 27, $3319) at one of four
# random spots (25.2,-340.3 / 26.25,-339.7 / 25.5,-350.4 / 47,-386; heading by $3355 from GENERATE_RANDOM_INT_IN_RANGE 2 6), two Cartel cars (138) and 12 armed
# guards (type 20 model 12) round the yard 25..73 x -386..-309 (five garages open when the player is on foot in front of them). Main loop WAIT 2460: the
# player within 3 m of the girl (either player, any means) makes her follow (SET_PLAYER_AS_LEADER, she boards the car) and sets the blip 49.06,-1550.5; she must be
# stopped within 3x4 of 49,-1550 (LOCATE_STOPPED_CHAR_ANY_MEANS_2D), then widescreen: she gets out, runs to the door and the mission passes. Killing a guard
# or entering the yard 31..91 x -394..-317 sends them after the player. Ped dead = fail.
# Steps: spawn the Cruiser on the terrace by the host (78,-1548.7, floor z 26.3: the top-most surface there is the tower roof at 73), enter, `toped:m=27` puts the car 1 m from the girl wherever she was made (new verb), 14 s for her to board,
# then the car to the drop-off (z hint 26: -100 would find a roof).
scn_mission_love1(){ mission_run LOVE1 240 "COOP_STEPS=+1000:launch:60;@1353:spawn:columb:78,-1548.7,0,26.3;~1500:enter;~1000:toped:m=27;~14000:tp:49,-1550,26"; }
# Guest variant: the guest sits in the Cruiser (the first gate and the 3 m pick-up locate are either-player checks), the host warps the guest's car
# 1 m from the girl (tpguest:ped, new) and, 14 s later, to the drop-off; the girl follows the guest's stand-in (CCoop::GroupLeader: the host stays at the tower).
scn_mission_love1_guest(){
	mission_run LOVE1 240 "COOP_STEPS=+1000:launch:60;@1353:spawn:columb:78,-1548.7,0,26.3;~1500:cue:1;~5500:tpguest:ped:m=27;~15000:tpguest:49,-1550,26" \
	    "COOP_STEPS=@cue:1:tp:76,-1548.7,26.5;~2000:enter"
	EXPECT host "group: ped [0-9]+ \\(model 27\\) follows the guest's stand-in"
}
