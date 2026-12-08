# KM2 Grand Theft Auto (Kenji, script 50, KENJI2). Three cars to bring undamaged to the mission garage $79 in Staunton
# (box 377.25..383.69 x -511.4..-502 z 25-30, its door (door2_garage) on the WEST side at x 376.08, y -506.7; type 1: opens for the target car within 8 m of the box,
# closes on it once the player is out and 2 m clear, the garage then deletes the car), all three at once in one loop
# (WAIT at 1372, 6-minute timer $2700): 105 at 348.25,-0.5 heading 270, 92 at -71.06,-1467.38 heading 270, 101 at
# -61.69,-358.38 heading 90. The target car is set only while the player sits in it undamaged (IS_PLAYER_IN_CAR, either
# player); IS_CAR_STOPPED_IN_AREA_3D inside the box marks it ($2722/$2724/$2725). No story globals needed.
# Lined up on the west, 7 m from the box facing east (heading 270), driven in (drive), out of the car and walked 5 m west of the door.
# (door4_garage at 376,-494.6 north of it is another building's door: a car parked there at y -494 sits in it.)
# The cars differ a lot in power (a fixed drive:ms hit the Cheetah into the back wall: visibly damaged = the target is dropped, KM2_1; a Stinger stopped
# in the doorway): `drive:4000:90:381.4,-506.7` (cooptest.inc, the 3rd argument is a target point: the throttle is released when the distance left
# along the heading is the braking distance) stops all three at x 379.9-380.4, entirely inside the box (IsEntityEntirelyInside3D, 3D).
km2_car(){	# x,y of the spot beside car n: the host's steps for one delivery
	echo "tp:$1,-100;~2000:enter;~1000:tp:372.5,-506.7,26,270;~3000:drive:4000:90:381.4,-506.7;~6000:exit;~3000:tp:371,-506.7,26;~8000:say:delivered"
}
scn_mission_km2(){ mission_run KM2 300 "COOP_STEPS=+1000:launch:50;@1372:$(km2_car 348,-4);~1000:$(km2_car -71,-1471);~1000:$(km2_car -61.7,-354)"; }
km2_gcar(){	# cue base b, spot: the host's steps (the guest's car warped to the door) and the guest's
	echo "cue:$1;~6000:tpguest:372.5,-506.7,26,270;~3000:cue:$(($1+1));~4000:cue:$(($1+2));~3000:cue:$(($1+3));~8000:say:delivered"
}
km2_gsteps(){ echo "@cue:$1:tp:$2,-100;~2500:enter;@cue:$(($1+1)):drive:4000:90:381.4,-506.7;@cue:$(($1+2)):exit;@cue:$(($1+3)):tp:371,-506.7,26"; }
scn_mission_km2_guest(){	# the guest brings all three cars into the garage
	mission_run KM2 300 "COOP_STEPS=+1000:launch:50;@1372:$(km2_gcar 1);~1000:$(km2_gcar 5);~1000:$(km2_gcar 9)" \
	    "COOP_STEPS=$(km2_gsteps 1 348,-4);$(km2_gsteps 5 -71,-1471);$(km2_gsteps 9 -61.7,-354)"
	EXPECT host "script check satisfied by the guest"
}
