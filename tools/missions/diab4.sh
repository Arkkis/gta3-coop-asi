# DIAB4, Diablo 4 (script 43, DIABLO4; cutscene EL_PH3): the pac-man chase.
# Flow: a car (model 130 at 918.19,-269.69, $2436) blipped; the script waits (loop 894-960) for the player in it, then START_PACMAN_RACE (pills
# along the streets, a 4 s camera shot, control off), a Triad (type 12 model 30, $2428) appears at 1574,-681 with a car (130) and a 26 s timer
# starts (+1.3 s per power pill; 106 pills is only a $10,000 bonus); the player within 30 m of the Triad clears the timer (loop 1196: timer 0 =
# fail); the loop ends when the Triad is dead. Then the car must stop in 970.75..976.5 x -433.4..-422.75 x 14.5..16.9 with the player in it
# (loop ~1763), then the closing scene (control off, camera, a gang cutscene with Donkey, WARP_PLAYER_FROM_CAR_TO_COORD 978.25,-442.69
# for a player in the car) and REGISTER_MISSION_PASSED "DIAB4".
# The scenarios skip the pills: tp the car next to the Triad within the 26 s, kill him, tp the car into the box.
# _guest: the guest takes the car (the host stays on foot at the El phone), is warped (tpguest) to the Triad, kills him (hit events) and is warped
# into the box; the closing script warp takes "the player in the car" out: here the guest, through the either-player swap.
scn_mission_diab4(){ mission_run DIAB4 300 "COOP_STEPS=+1000:launch:43;@849:tp:915,-266,-100;~700:enter;@1196:tp:1572,-676,-100;~1500:kill:1:far:m=30;~2500:tp:973.6,-428.1,15.5"; }
scn_mission_diab4_guest(){
	mission_run DIAB4 300 "COOP_STEPS=+1000:launch:43;@849:cue:1;@1196:tpguest:1572,-676,-100;~2000:cue:2;~3500:tpguest:973.6,-428.1,15.5" \
	    "COOP_STEPS=@cue:1:tp:915,-266,-100;~2000:enter;@cue:2:kill:1:far:m=30"
	EXPECT host "script check satisfied by the guest"
}
