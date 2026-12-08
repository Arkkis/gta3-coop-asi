# RM2 Ray's second mission (script 55, RAY2, "Bomb Da Base: Act II"?, the dealer's defence at Staunton's hospital compound). Cutscene R2_AP (38 s), then
# a blip at 137.125,192.375 (4x4 locate, WAIT 1515; the HOSPI_2 zone check creates a Rhino 122 and Barracks 123 in the compound and slides the gate);
# the dealer (special model 26, pedtype 21) is made at 136.5,176.7 with a shotgun and 100 armour and the player is walked up to him by the script
# (control locked, dialogue by mission audio, ~20 s; Cross skips). Then the player must stay in the area 119..147 x 167..246 for 25 s (WAIT 2974;
# leaving it ends the wait early), then three Cartel Cruisers (138) with 4+2+4 gunmen (pedtype 12, models 20 and 21) arrive over 12 s (waves at 2, 4, 6 s,
# cars go to 174,170 then 153,220) and two more on foot at 121.25,235.7 and 241.6 (once off screen): all 12 dead = loop 3142 over ($3059 counts the
# dead; `kill:8` kills at most 8 a step, so the steps repeat every 3 s while the waves spawn); the dealer dying fails the mission (RM2_H). Then walk
# up to the dealer (within 2 m of him, WAIT 5050: 136.5,176.7), a dialogue, the pickups are left for the player and he walks to 144,174.4: passed.
# Each wave's car only gets going once the one before has reached its first waypoint or died (the script's $3076/$3075 gates), killing the
# gunmen in their seats stops the car and stalled the waves after the first, and a car blown up at once never sets $3060, which the two on foot
# need: so each car is first hit for 100 (health under 950 = $3070/$3069, its gunmen get out and run for the compound), the gunmen are shot, then the
# car is blown up (hitcar 1500, model name columb: the Rhino and Barracks in the compound are mission cars too).
# The two on foot are only made while the point 121.25,217.7,11.5 is off every screen (IS_POINT_ON_SCREEN: the host's camera, and the guest's): the
# player is turned to face south (tp heading 180) at the start of the waves.
# Gunmen shoot the dealer too: the kills have to come early. No story globals needed.
rm2_kills(){	# a car: hit for 100 (its health under 950: the gunmen get out), shoot them, blow the car up; then sweeps for the two on foot
	local i s=""; for ((i=0;i<3;i++)); do s="$s;~2500:hitcar:100:far:m=columb;~2000:kill:8:far:m=20,21;~1500:hitcar:1500:far:m=columb;~500:kill:8:far:m=20,21"; done
	for ((i=0;i<$1;i++)); do s="$s;~3000:kill:8:far:m=20,21"; done; echo "$s"; }
scn_mission_rm2(){ mission_run RM2 300 "COOP_STEPS=+1000:launch:55;@1515:tp:137.1,192.4,11.6;@3160:tp:136.5,178.2,11.6,180$(rm2_kills 6);@5050:tp:136.5,178.2,11.6"; }
scn_mission_rm2_guest(){	# the guest does it all: the locates are either-player (the host stays at the cutscene spot, 1 km away and locked while the dealer talks)
	mission_run RM2 300 "COOP_STEPS=+1000:launch:55;@1515:cue:1;@2259:cue:2;@3160:cue:3;@5050:cue:4" \
	    "COOP_STEPS=@cue:1:tp:137.1,192.4,11.6;@cue:2:tp:136.5,179.5,11.6;@cue:3:tp:136.5,178.2,11.6,180$(rm2_kills 6);@cue:4:tp:136.5,178.2,11.6"
	EXPECT host "script check satisfied by the guest"
}
