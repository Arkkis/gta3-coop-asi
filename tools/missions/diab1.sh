# DIAB1, Diablo 1: the Red Light race (script 40, DIABLO1; cutscene EL_PH1 from the El phone).
# After the cutscene the script makes three bulletproof "model 105" cars (AI racers, drivers 14/15, $2345-$2347) in a row at 1048-1058,-859 and
# waits (loop 1531-1650) for the player, in a car or on foot, stopped inside 1042.94,-858.688,13.75 (2x2x2); then a 3-2-1-GO countdown (control
# off 4 s) and a 17-checkpoint race (6x6x6 sphere, player in a car, LOCATE_PLAYER_IN_CAR_3D; the racers drive CAR_GOTO_COORDINATES towards each
# checkpoint in turn, rubber-banded: they warp when off screen and behind) and back to the first one (checkpoint 18 = the start/finish at
# 1050.81,-929.5,14.375 again). The AI reaching its 18th ($2357) fails the mission. Checkpoints (x,y,z): 1050.81,-929.5,14.375; 1314,-945,14.75;
# 1092,-1061,14.25; 842,-1009,4.375; 855,-768.75,14.56; 1004,-822,14.5; 1126,-602,14.375; 1196,-254,24.375; 1116,-14,6; 934,-38.69,7; 876,-131,4.5;
# 870,-453,14.375; 1049,-473,14.375; 1337,-490,46; 1337,-215,45.375; 1048,-249,5; 980,-565,14.5; and 1050.81,-929.5 again.
# The scenarios teleport the car (tp / tpguest, which Teleport and settle on the ground: z = the checkpoint's z) from checkpoint to checkpoint every
# 2.5 s: the racers are far behind. The test car is a spawned Stallion put on the start spot (COOP_ENTERMODEL=stallion: the host `enter` takes the
# nearest car of that model, the racers' cars stand 5 m away). Step texts must not contain spaces (the environment is split on them).
scn_mission_diab1(){ mission_run DIAB1 300 "COOP_ENTERMODEL=stallion COOP_STEPS=+1000:launch:40;@1531:tp:1040,-850,-100;~500:spawn:stallion:1042.94,-858.69,180;~1500:enter;~500:spawn:stallion:1037.94,-858.69,180;~500:cue:1;@2399:say:racego;~2500:tp:1050.81,-929.5,14.375;~2500:tp:1314,-945,14.75;~2500:tp:1092,-1061,14.25;~2500:tp:842,-1009,4.375;~2500:tp:855,-768.75,14.5625;~2500:tp:1004,-822,14.5;~2500:tp:1126,-602,14.375;~2500:tp:1196,-254,24.375;~2500:tp:1116,-14,6;~2500:tp:934,-38.6875,7;~2500:tp:876,-131,4.5;~2500:tp:870,-453,14.375;~2500:tp:1049,-473,14.375;~2500:tp:1337,-490,46;~2500:tp:1337,-215,45.375;~2500:tp:1048,-249,5;~2500:tp:980,-565,14.5;~2500:tp:1050.81,-929.5,14.375" \
	    "COOP_ENTERMODEL=stallion COOP_STEPS=@cue:1:tp:1037.94,-864,-100;~2000:enter"
	EXPECT host "race: the start waits for a player in each marker \(host in 1, guest in 0\)"
	EXPECT host "race: the host passed its checkpoint 18"
}
scn_mission_diab1_guest(){	# the guest drives the race (the host warps the guest's car from checkpoint to checkpoint and stays out of the way)
	mission_run DIAB1 300 "COOP_ENTERMODEL=stallion COOP_STEPS=+1000:launch:40;@1531:spawn:stallion:1042.94,-858.69,180;~500:cue:1;~500:tp:1034,-852,-100;~500:spawn:stallion:1037.94,-858.69,180;~1500:enter;@2399:say:racego;~2500:tpguest:1050.81,-929.5,14.375;~2500:tpguest:1314,-945,14.75;~2500:tpguest:1092,-1061,14.25;~2500:tpguest:842,-1009,4.375;~2500:tpguest:855,-768.75,14.5625;~2500:tpguest:1004,-822,14.5;~2500:tpguest:1126,-602,14.375;~2500:tpguest:1196,-254,24.375;~2500:tpguest:1116,-14,6;~2500:tpguest:934,-38.6875,7;~2500:tpguest:876,-131,4.5;~2500:tpguest:870,-453,14.375;~2500:tpguest:1049,-473,14.375;~2500:tpguest:1337,-490,46;~2500:tpguest:1337,-215,45.375;~2500:tpguest:1048,-249,5;~2500:tpguest:980,-565,14.5;~2500:tpguest:1050.81,-929.5,14.375" \
	    "COOP_STEPS=@cue:1:tp:1042.9,-864,-100;~2000:enter"
	EXPECT host "race: the guest passed its checkpoint 18"
}
# both race: the host passes three checkpoints and stops, the guest (4 m beside it at those) passes all eighteen and wins the mission for both
scn_mission_diab1_both(){
	mission_run DIAB1 300 "COOP_ENTERMODEL=stallion COOP_STEPS=+1000:launch:40;@1531:tp:1040,-850,-100;~500:spawn:stallion:1042.94,-858.69,180;~1500:enter;~500:spawn:stallion:1037.94,-858.69,180;~500:cue:1;@2399:say:racego;~2500:tp:1050.81,-929.5,14.375;~500:tpguest:1050.81,-925.5,14.375;~2500:tp:1314,-945,14.75;~500:tpguest:1314,-941.0,14.75;~2500:tp:1092,-1061,14.25;~500:tpguest:1092,-1057.0,14.25;~2500:tpguest:842,-1009,4.375;~2500:tpguest:855,-768.75,14.5625;~2500:tpguest:1004,-822,14.5;~2500:tpguest:1126,-602,14.375;~2500:tpguest:1196,-254,24.375;~2500:tpguest:1116,-14,6;~2500:tpguest:934,-38.6875,7;~2500:tpguest:876,-131,4.5;~2500:tpguest:870,-453,14.375;~2500:tpguest:1049,-473,14.375;~2500:tpguest:1337,-490,46;~2500:tpguest:1337,-215,45.375;~2500:tpguest:1048,-249,5;~2500:tpguest:980,-565,14.5;~2500:tpguest:1050.81,-929.5,14.375" \
	    "COOP_ENTERMODEL=stallion COOP_STEPS=@cue:1:tp:1037.94,-864,-100;~2000:enter"
	EXPECT host "race: the host passed its checkpoint 3"
	EXPECT host "race: the guest passed its checkpoint 18"
	REJECT host "race: the host passed its checkpoint 4"
}
