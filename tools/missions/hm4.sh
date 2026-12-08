# HM_4 (Hoods, script 77, HOOD4, cutscene HD_PH4; the pills, "Big'n'Veiny"). Sit in any car (loop WAIT 675; either player; the test stands at the contact -444,-6 first), then
# START_PACMAN_SCRAMBLE at -1080,-163 (radius 100, ~90 pills = script objects of model 1368 on treadable ground, each picked by a car touching it within 1.5 m,
# every pill adds mass and a "carried" count to the car), a 361 s timer ("OUTTIME"). Drive the carried pills into the garage area -824.7..-843.5 x -165.5..-171.7 z 32.7-37 and stop: the loop (WAIT 789)
# reads GET_NUMBER_OF_POWER_PILLS_CARRIED, adds it to the counter ($4205) and passes at 30. `toobj:m=1368` sets the car down on the nearest pill (without m= it picked a
# model 1383 object after the pills ran out), 32 pills, then the area. The mission passes with ~35 carried in one delivery.
hm4_pills(){ local i s=""; for ((i=0;i<$1;i++)); do s+=";~700:$2"; done; echo "${s#;}"; }
scn_mission_hm4(){ mission_run HM_4 400 "COOP_STEPS=+500:tp:-444,-6,-100;~2000:launch:77;@659:spawn:kuruma;~800:enter;@767:tp:-1080,-163,-100;~2000:say:pills;$(hm4_pills 32 toobj:m=1368);~1000:tp:-834,-168.5,33.5"; }
scn_mission_hm4_guest(){	# the guest drives the car over the pills (the host warps it onto each pill at least 6 m on: a nearer warp is undone by the placing of the guest's car) and delivers them
	# GET_NUMBER_OF_POWER_PILLS_CARRIED counts the guest's car's pills too (CPacManPickups::QueryPowerPillsCarriedByPlayer; it read the host's car only and the delivery never counted)
	mission_run HM_4 400 "COOP_STEPS=+500:tp:-444,-6,-100;~2000:launch:77;@659:spawn:kuruma:-444,4,0;~1500:cue:1;@767:tpguest:-1080,-163,-100;~2000:say:pills;$(hm4_pills 32 tpguest:obj:m=1368:min=6);~1000:tpguest:-834,-168.5,33.5" \
	    "COOP_STEPS=@cue:1:tp:-444,-2,-100;~2500:enter"
	EXPECT host "script check satisfied by the guest"
	EXPECT host "script text PRINT_NOW HM4_2"
}
