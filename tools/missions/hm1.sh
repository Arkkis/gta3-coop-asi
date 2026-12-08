# HM_1 (Hoods, script 74, HOOD1, cutscene HD_PH1; the mission start is the Project's contact at -444.7,-6.3, so the test stands there first: the
# main script is not running). Get into any car (loop WAIT 1053; either player counts), then START_KILL_FRENZY "HM1_1": weapon 19 (WEAPONTYPE_UZI_DRIVEBY),
# 150 s, 20 kills of ped model 23 (the Project's hoods) with that weapon (CDarkel::RegisterKillByPlayer wants the frenzy's weapon, or an explosion);
# the status loop waits at 1284 ($4163: 1 ongoing, 2 passed, 3 failed). Out of a car in the Project zone is not checked. The street has no hoods in
# the quiet test world: `spawnped:23:20` stands 20 model-23 mission peds round the player and `kill:20:far:m=23:w=19` kills them with weapon 19 (the kill
# step takes up to 24 now). The guest variant: the host spawns a Kuruma, the guest warps in beside it (`enter` takes the mirror car), then the guest's hit
# events (weapon 19) kill the 20 peds: the host applies them as the stand-in, which RegisterKillByPlayer counts for the frenzy.
scn_mission_hm1(){ mission_run HM_1 300 "COOP_STEPS=+500:tp:-444,-6,-100;~2000:launch:74;@1037:spawn:kuruma;~800:enter;@1262:spawnped:23:20;~1500:kill:20:far:m=23:w=19"; }
scn_mission_hm1_guest(){	# the guest sits in the car (the script's IS_PLAYER_IN_ANY_CAR) and its hit events kill the hoods for the frenzy
	mission_run HM_1 300 "COOP_STEPS=+500:tp:-444,-6,-100;~2000:launch:74;@1037:spawn:kuruma:-444,4,0;~1500:cue:1;@1262:spawnped:23:20;~2000:cue:2" \
	    "COOP_STEPS=@cue:1:tp:-444,-2,-100;~2500:enter;@cue:2:kill:20:far:m=23:w=19"
	EXPECT host "script check satisfied by the guest"
}
