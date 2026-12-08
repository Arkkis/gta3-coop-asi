# DIAB2, Diablo 2: the ice-cream van bomb (script 41, DIABLO2; cutscene EL_PH2 from the El phone).
# Flow: after the cutscene a pickup (model -139, the detonator-marker, 934.875,-69.75,8.06; loop WAIT 848) then a Mr. Whoopee van (model 113 at
# 1381,-382, a driver of model 49 inside, loop WAIT 938 until "the player is in model 113"). The script arms the van with a remote bomb
# (ARM_CAR_WITH_BOMB 3), gives the detonator and sets it the current weapon (SET_CURRENT_PLAYER_WEAPON 12), then (loop WAIT 1060) needs the
# van stopped inside 1210.38..1215.88 x -1128.69..-1123.25 x 11.19..14.19 with the player in it AND its jingle on (IS_ICECREAM_JINGLE_ON =
# m_bSirenOrAlarm, which a horn press toggles on Mr. Whoopee: the history of the horn pad is what Automobile.cpp reads, so the `horn` step
# fills it too). Then four thugs (model 10, $2393-$2396) appear at 1190-1197,-1141 and walk to the van (about 26 s after the van stops they
# stand round it); the player gets out and detonates (the `detonate` step: aim held, fire, with the detonator in hand): the thugs near the
# van die, the mission waits (loop 1826) for all four, and passes when each has died (one usually runs off hurt: `kill` finishes it).
# Test car: the van itself; the driver is killed (kill:1:far:m=49), the van entered by `enter` (WarpSeat into the dead driver's seat works).
# _guest: the guest picks up the marker, gets in the van (the host's kill step shoots its driver: the guest's could not, a seated ped takes
# no hit and the guest's `kill` skips seated mirrors, so the step waited on the cruising van and the van drove out of enter range: the guest
# never sat in model 113 and no check of the guest ever counted, 2026-11-16, both builds), drives (the host warps its van, tpguest), honks (jingle: the host's copy takes
# the guest's siren flag), gets out and presses the detonator (GIVE_PLAYER_DETONATOR is replayed to the guest) and kills the survivor.
scn_mission_diab2(){ mission_run DIAB2 240 "COOP_STEPS=+1000:launch:41;@848:tp:934.9,-69.75,8;@938:tp:1376,-382,-100;~1000:kill:1:far:m=49;~500:enter;~800:horn:300;~1500:tp:1213.1,-1126,12.5;@1826:exit;~26000:detonate;~4000:kill:4:far:m=10"; }
scn_mission_diab2_guest(){
	mission_run DIAB2 240 "COOP_STEPS=+1000:launch:41;@848:cue:1;@938:kill:1:far:m=49;~500:cue:2;@1060:cue:3;~3000:tpguest:1213.1,-1126,12.5;@1826:cue:4;~26000:cue:5;~4000:cue:6" \
	    "COOP_STEPS=@cue:1:tp:934.9,-69.75,8;@cue:2:tp:1376,-382,-100;~1000:enter:0:wait;@cue:3:horn:300;@cue:4:exit;@cue:5:detonate;@cue:6:kill:4:far:m=10"
	EXPECT host "script check satisfied by the guest"
}
# (The van cruises (status 3) until its driver is dead and moves 6 m/s: the host's kill stops it where it was made, 5 m from the guest's spot;
# under --lag 120,40 the guest's mirror arrives late, so its enter step carries `:wait` = tried again each frame for 8 s.)
