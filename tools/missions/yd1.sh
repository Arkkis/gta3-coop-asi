# YD1 (Yardie 1, script 63, YARD1): a street race against three AI cars (96, 105, 112; Yardie drivers, model 30). Cutscene YD_PH1 at 121,-272.25, then the player brings a car
# to the start box 45..55 x 65..75 (blip 50,70; IS_PLAYER_STOPPED_IN_AREA_IN_CAR_2D, WAIT 871), a cutscene lines up the cars (doors locked), the countdown 3-2-1 runs and the race
# loop (WAIT 5027, one WAIT for the whole race) starts. The checkpoint is the float globals $3472/$3473 (the first 107,-288; later ones from a table for the route $3467 0/1/2
# drawn at random: data of three 15-point routes in the script), one for everybody: whoever reaches it first (6 m, in a car) scores it ($3503 the player, $3505..$3507 the AI cars),
# the checkpoint then moves on ($3508 = checkpoints passed by all). At 15 in total the player passes if he has more than each AI car ($3510 == 3), fails if fewer than 3 beaten.
# The AI cars drive to the current checkpoint at 35-45 (speed units of the script) from the grid, ~360 m to the first.
# Steps: a Kuruma 5 m ahead of the player, in, to the start (50,70, z hint 16), then `togv:3472,3473` (new verb: the car onto the top-most surface at the checkpoint, the locate is 2D)
# every 1.5 s, 16 times: the player takes every checkpoint before the AI cars arrive.
# Linked, the start waits for both players stopped in the box in cars of their own, and each player has its own count (RunBlingCommand): the guest sits in the first
# Kuruma and is warped to 53,70, the host takes a second one to 47,70.
yd1_start='+1000:launch:63;@871:spawn:kuruma;~1500:cue:1;~4000:tpguest:53,70,16,0;~500:spawn:kuruma;~1000:enter;~500:tp:47,70,16,0'
yd1_cps(){ local i s=""; for i in $(seq 1 $1); do s="$s;~1500:togv:3472,3473"; done; echo "$s"; }
yd1_gcps(){ local i s=""; for i in $(seq 1 $1); do s="$s;~1500:tpguest:gv:3472,3473"; done; echo "$s"; }
scn_mission_yd1(){	# the host takes every checkpoint
	mission_run YD1 240 "COOP_STEPS=$yd1_start;@5027:togv:3472,3473$(yd1_cps 16)" "COOP_STEPS=@cue:1:enter"
	EXPECT host "race: the start waits for both players in the marker \(host 0, guest 1\)"
	EXPECT host "race: the host took 15 checkpoints, the guest 0"
}
scn_mission_yd1_guest(){	# the guest takes every checkpoint (the host warps its car), the host waits at the start
	mission_run YD1 240 "COOP_STEPS=$yd1_start;@5027:tpguest:gv:3472,3473$(yd1_gcps 16)" "COOP_STEPS=@cue:1:enter"
	EXPECT host "race: the host took 0 checkpoints, the guest 15"
}
scn_mission_yd1_both(){	# the host takes three and stops, the guest the other twelve: passed on the guest's count
	mission_run YD1 240 "COOP_STEPS=$yd1_start;@5027:togv:3472,3473$(yd1_cps 2)$(yd1_gcps 14)" "COOP_STEPS=@cue:1:enter"
	EXPECT host "race: the host took 3 checkpoints, the guest 12"
}
