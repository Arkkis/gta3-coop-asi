# HM_3 (Hoods, script 76, HOOD3, cutscene HD_PH3; the bomb car). The Hoods' car (model 101) at -682,76 (loop WAIT 908; the script puts the player at the contact by
# the cutscene offset only, so the test stands at -682,70 first): get in (either player), drive to the mission garage $89 (type 14, KEEPCAR, box 1346.9..1352.5 x
# -315.5..-310.7 z 49-53 at Portland's Kenji hill; the target car is the one the player sits in; it opens within a few metres, closes on a still car entirely
# inside, the loop at 1102 waits for IS_CAR_IN_MISSION_GARAGE, 361 s timer, the "DETON" meter = 1000 - health over 100 blows the car up: be gentle), then
# back to -682,76,17.4 (3x4x4 stopped) undamaged with the player out of it (loop WAIT 1555). The test warps the car into the garage box centre heading 90
# (the type-14 garage opened and closed on it fine here, unlike a mission garage warp in LM2) and back, then `exit`. The guest variant: the guest enters the car,
# the host warps the guest's car (tpguest) to the garage and back, the guest gets out.
scn_mission_hm3(){ mission_run HM_3 300 "COOP_STEPS=+500:tp:-682,70,-100;~2000:launch:76;@885:tp:-682,70,-100;~800:enter;@1098:tp:1349.7,-313.1,49.5,90;@1551:tp:-682,76.5,-100,0;~1500:exit"; }
scn_mission_hm3_guest(){	# the guest drives the bomb car into the garage and back, and gets out
	mission_run HM_3 300 "COOP_STEPS=+500:tp:-682,70,-100;~2000:launch:76;@885:cue:1;@1098:tpguest:1349.7,-313.1,49.5,90;@1551:tpguest:-682,76.5,-100,0;~1500:cue:2" \
	    "COOP_STEPS=@cue:1:tp:-682,70,-100;~2500:enter;@cue:2:exit"
	EXPECT host "script check satisfied by the guest"
}
