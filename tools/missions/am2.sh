# AM2 Under Surveillance (Asuka, script 45, ASUKA2). Cutscene A3_SS, then a 391 s timer and ten gang peds (models 10/11, in the
# script's variables $2583..$2592, STAY_IN_SAME_PLACE): six on the Staunton building site at 381,-1447 (z 51-81), two at
# 48,-642 / 42,-641 (z 28), two in a locked car (130) at 61,-1389 (all mission peds, shot dead by the kill step; the car is
# SET_CAR_ONLY_DAMAGED_BY_PLAYER). One loop (WAIT 1895..3519) until the kill counter $2596 reaches 10, then M_PASS. The host
# is moved off Asuka's marker (523.7,-639,16: the cutscene put it there) first, or the next Asuka mission (AM3) starts the
# moment this one passes.
# A seated ped takes no damage in the engine (bUsesCollision off; the host's kill step forces it on), so the guest hurts the car
# first (the script then unlocks it, the two get out and come at the player: AM2's own rule at WAIT 3407) and shoots them on foot.
# _guest: the guest walks to each site in turn (mirrors only exist within range of it) and shoots them; the host stays at the yard.
scn_mission_am2(){ mission_run AM2 150 "COOP_STEPS=+1000:launch:45;@1895:tp:1300,-868,-100,0;~1500:kill:8:far:m=10,11;~800:kill:4:far:m=10,11"; }
scn_mission_am2_guest(){
	mission_run AM2 200 "COOP_STEPS=+1000:launch:45;@1895:tp:1300,-868,-100,0;~500:cue:1" \
	    "COOP_STEPS=@cue:1:tp:381,-1447,-100;~5000:kill:6:far:m=10,11;~3000:tp:47,-640,-100;~5000:kill:2:far:m=10,11;~3000:tp:61,-1385,-100;~4000:hitcar:60:far;~6000:kill:2:far:m=10,11"
	EXPECT host "guest hit applied"
}
