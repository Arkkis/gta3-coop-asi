# FM4 (script 39, FRANK4; Frankie's fourth: Maria and Asuka's boat, a script that warps the HOST into the boat).
# Flow: cutscene S5_LRQ, then the script makes a bomb-armed car (model 105) at 951,-421 and waits (loop WAIT 1104) while the player is NOT in
# zone REDLIGH (tp to 951,-430), then waits (loop 1205) for the player stopped in a car, or on foot, in 827.25,-1084.25,6.75 (5x5x4); then
# cutscene S5_LRQB and the script warps the HOST into the boat (model 143 at 835,-1117, anchored; IS_PLAYER_IN_ANY_CAR first sends a car
# to 835.375,-1108.69) -- so it is always the host who sits in the driver seat when the boat is handed over. Maria and Asuka (peds 27/28,
# $138/$144) are created standing on the boat's deck (837,-1116.5,1.75) and ride it as bodies: they are not seated, so a teleport of the boat
# leaves them behind (the step `tpcrew` / `tpguest ...,crew` moves the mission peds within 8 m with the boat). The check (loop WAIT 2700) is
# the player in 565.25..575.25 x -688.4..-678.4 z -2..4 AND both peds in it; then cutscene S5_LRQC, mission passed.
# _guest: the guest cannot take the wheel: with the host out of the boat (a first try: host `exit`, guest `enter:0`, `tpguest ...,crew`) the peds
# fall through the abandoned boat's deck into the water within a second and drown (health 69 -> 14 -> M_FAIL "FM4_?" at 4245), driver or not.
# So the guest walks to the dock (835.4,-1108.7) while the cutscene runs and boards the boat as its passenger (seat 1) once the host has it.
scn_mission_fm4(){ mission_run FM4 300 "COOP_STEPS=+1000:launch:39;@1104:tp:951,-430,-100;@1205:tp:827.25,-1084.25,7;@2700:tpcrew:570,-683,0.5"; }
scn_mission_fm4_guest(){	# the guest rides the boat as its passenger (the boat's one passenger seat) while the host drives it with the peds on deck
	mission_run FM4 300 "COOP_STEPS=+1000:launch:39;@1104:tp:951,-430,-100;@1205:tp:827.25,-1084.25,7;~500:cue:1;@2700:cue:2;~3000:tpcrew:570,-683,0.5" \
	    "COOP_STEPS=@cue:1:tp:835.4,-1108.7,-100;@cue:2:enter:1"
	EXPECT guest "test: step enter: mirror vehicle [0-9]+ model 143 seat 1"
}
