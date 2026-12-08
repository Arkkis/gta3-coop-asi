# KM1 Kanbu Bust-Out (Kenji, script 49, KENJI1). Cutscene, then: a police car (model 116, `spawn:police`) must be driven into the Staunton bomb
# shop (garage $71 type 2 = timed bomb, box 376.6..386 x -580..-573 z 25.2-30.2, sphere 373.9,-576.4; it wants $1000 unless bombs
# are free: the `money:5000` step, host wallet) -- WAIT 1241 (player in model 116, either player), WAIT 1326 (garage loop until
# IS_CAR_ARMED_WITH_BOMB 1; the car warped to the box centre 381.3,-576.5 and left standing is fitted, as in JM1). Then to the Kanbu
# building 327,-1086 (car in 323.7..331.7 x -1091..-1078.3 z 24-33, WAIT 1737), `fire` (car gun button: timed -> active, 7 s fuse),
# get out (the `exit` step; do NOT tp afterwards: it moves a car the player still sits in, and the bomb must go off inside the box
# or IS_EXPLOSION_IN_AREA 3 fails the mission with KM1_11). The car blows (explosion type 3 in 323.3..335.5 x -1094..-1072.6),
# Kanbu (model 16, the group follower) appears at 328,-1092; take him in any car to 105.56,-1292.6 (both stopped inside 3x4,
# WAIT 2982; the wanted level the script sets must be 0: quiet mode clears it): the `spawn:kuruma` + `enter` at 324.7,-1079.8 (the
# spot the host version gets by "5 m ahead": 2.7 m further west Kanbu stopped 5 m short of the guest's car and never got in, geometry
# there or the copy's door spot, not investigated), Kanbu boards after ~6 s, then the tp. Passed M_PASS follows the end cutscene.
# KM2's start marker is the same 459,-1413 the cutscene leaves the host on: the guest variant moves the host to the yard (host on foot
# anywhere else is fine; the host variant ends far from it).
# _guest: the guest sits in the police car (spawned at the yard, host warps it with tpguest as a script would), is fitted at the bomb shop
# (the garage serves the guest, host's money), arms the bomb with its own car gun press, steps out, then drives Kanbu in a kuruma.
scn_mission_km1(){ mission_run KM1 240 "COOP_STEPS=+1000:launch:49;@1241:money:5000;~200:spawn:police;~1000:enter;@1326:tp:381.3,-576.5,27,0;@1737:tp:327.7,-1084.6,-100,0;~3000:fire;~1500:exit;@2669:spawn:kuruma;~800:enter;~9000:tp:105.6,-1292.6,-100,0"; }
scn_mission_km1_guest(){
	mission_run KM1 240 "COOP_STEPS=+1000:launch:49;@1241:tp:1300,-860,-100,0;~500:money:5000;~200:spawn:police:1300,-870,0;~3500:cue:1;@1326:tpguest:381.3,-576.5,27,0;@1737:tpguest:327.7,-1084.6,-100,0;~3000:cue:2;~2500:cue:3;@2669:spawn:kuruma:324.7,-1079.8,0;~3500:cue:4;~9000:tpguest:105.6,-1292.6,-100,0" \
	    "COOP_STEPS=@cue:1:enter;@cue:2:fire;@cue:3:exit;@cue:4:enter"
	EXPECT host "script check satisfied by the guest"
}
