# JM6 The Getaway (script 29, JOEY6). Joey's cutscene, then: a car with 3+ passenger seats (not model 127 or 121) stopped in the
# The pickup box slopes west: a parked car rolls out of it and never counts as stopped, so the stop holds `handbrake:8000` before the horn.
# pickup box 1084.5..1089.88 x -228.5..-223.875 (outside the robbers' door, $24 at 1087.5,-233.75) with the horn pressed, not wanted
# (WAIT 966); the three robbers (special char 2 ROBBER, peds $1832-$1834) follow the player into the car (WAIT 2036, 15 s cap);
# stopped in car at the bank 1040.5..1043.75 x -691.5..-698.5 z 14-17 with all three aboard (WAIT 2476); they rob the bank and
# board again (WAIT 6763, no time cap: they must reach the car by themselves); wanted 3 (quiet mode zeroes it on the host);
# back to the pickup box, stopped and not wanted (WAIT 7232: the _guest variants clear the guest's stars there, `guestwanted`, the check asks the driver's); they run in, passed. Fails at 17:00 game time. A Kuruma seats 3.
scn_mission_jm6(){ mission_run JM6 240 "COOP_STEPS=+1000:launch:29;@966:tp:1080,-226,-100,0;~500:spawn:kuruma:1080,-220,270;~1500:enter;~500:tp:1087.2,-226.2,-100,270;~200:handbrake:8000;~100:horn:3000;@2476:tp:1042.1,-695,15,0;@7232:tp:1087.2,-226.2,-100,270"; }
# The _guest variant: the guest drives the getaway Kuruma (spawned by the host at the pickup, so the robbers board the car the guest
# drives and the guest's seat list matters, the TODO-46 fix); the host stays on foot where the cutscene left it. The pickup box slopes
# (z 9.4 to 8.2 over 6 m, west): a parked car rolls out of it, so every stop holds the handbrake (`handbrake:ms` step).
# The guest rides as the host's passenger to the pickup: the three robbers need all three passenger seats of the Kuruma, so the guest is asked out
# for the third (counting only who already sat, two got in and the third stood outside for good: a stream, 0.6.0).
scn_mission_jm6_guest_passenger(){
	mission_run JM6 240 "COOP_STEPS=+1000:launch:29;@966:tp:1080,-226,-100,0;~500:spawn:kuruma:1080,-220,270;~1500:enter;~300:cue:1;~3500:tp:1087.2,-226.2,-100,270;~200:handbrake:8000;~100:horn:3000;@2476:tp:1042.1,-695,15,0;@7232:tp:1087.2,-226.2,-100,270" \
	    "COOP_NOFOLLOW=1 COOP_STEPS=@cue:1:tp:1080,-224,-100;~800:enter:1"
	EXPECT host "guest took seat [1-3] of vehicle"
	EXPECT host "script ped [0-9]+ needs a seat in car [0-9]+ .*: the guest is asked out of seat"
}
# The guest drives the four-door to the robbers while the host sits in a two-seater somewhere else: the script's seat count
# (STORE_CAR_PLAYER_IS_IN, GET_MAXIMUM_NUMBER_OF_PASSENGERS) is of the car at the pickup, the guest's ("NODOORS" came up for the host's Stinger).
scn_mission_jm6_guest_host_two_seater(){
	mission_run JM6 240 "COOP_STEPS=+1000:launch:29;@966:spawn:stinger:1060,-220,270;~800:tp:1060,-224,-100;~800:enter;~500:spawn:kuruma:1080,-220,270;~500:cue:1;~5000:tpguest:1087.2,-226.2,-100,270;~300:cue:2;@2476:tpguest:1042.1,-695,15,0;@7232:guestwanted;~0:tpguest:1087.2,-226.2,-100,270;~300:cue:3" \
	    "COOP_STEPS=@cue:1:tp:1078,-222,-100;~2500:enter;@cue:2:handbrake:8000;~100:horn:3000;@cue:3:handbrake:8000"
	EXPECT host "script check satisfied by the guest"
	REJECT host "text .*NODOORS|NODOORS"
}
scn_mission_jm6_guest(){
	mission_run JM6 240 "COOP_STEPS=+1000:launch:29;@966:spawn:kuruma:1080,-220,270;~500:cue:1;~5000:tpguest:1087.2,-226.2,-100,270;~300:cue:2;@2476:tpguest:1042.1,-695,15,0;@7232:guestwanted;~0:tpguest:1087.2,-226.2,-100,270;~300:cue:3" \
	    "COOP_STEPS=@cue:1:tp:1078,-222,-100;~2500:enter;@cue:2:handbrake:8000;~100:horn:3000;@cue:3:handbrake:8000"
	EXPECT host "script check satisfied by the guest"
	EXPECT guest "controls released by the host after [0-9]{4,5} ms" 3	# the scenes at the robbers and the bank hold the guest for seconds (a test hook cancelled the hold after a packet: the guest drove on through them)
}
