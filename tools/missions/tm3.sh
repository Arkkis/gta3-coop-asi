# TM3 Toni's third mission: script 32 TONI3, key TM3 (T3_MAS cutscene ~22 s, player ends at 1219.5,-321). Stages (WAIT offsets):
# 1097: on foot to the locate 1191.69,-870,15 (r 1.5, Joey's garage; either player): fade, the host is placed at 1189.5,-867.6 and the
#   script makes IT enter the limo (model 99, strong, proof, at 1187,-860.4; SET_CHAR_OBJ_ENTER_CAR_AS_DRIVER) and Joey boards; the script
#   drives the car to 1198.4,-871 itself (garage doors slide), control back at ~2075 (the car must not die: M_FAIL TM3_A1).
# 2239: drive to Luigi's box 903.75..908.25 x -420..-431 z 14-18 in the car, stopped, horn pressed, not wanted; Luigi boards (WAIT 3061..3450);
# 3690: Salvatore's box 1197.75..1202 x -321..-327.5 z 24.25-28 (same checks, horn); Toni boards; at 4975 four triad cars (model 132) and two
#   gunmen with SET_CHAR_OBJ_DESTROY_CAR come for the limo (COOP_GOD keeps its health over 300);
# 5747: drive it into mission garage $67 (type 21, box 1428.75..1442.5 x -187..-179.9 z 49.7-54.7, blip 1428.56,-183): the door opens with the
#   car within 8 m; the car at 1418,-183.4 heading 270 (east) and `drive:3000:200` goes in (do not warp into a garage). The script then
#   takes the player out at 1454.56,-189.5,55 (WARP_PLAYER_FROM_CAR_TO_COORD / SET_PLAYER_COORDINATES) and plays the S0_MAS cutscene (~25 s).
# The stops need `handbrake:6000` (the roads slope) before the horn. All the stops are timing-free: the horn is held 3 s.
# _guest: the host exits the limo at the 2239 stop and the guest takes the driver's seat (warped in beside it) and drives every stop and
#   the garage (the host stays on foot at Joey's, its own checks failing: IS_PLAYER_IN_CAR/STOPPED/HORN are either-player); the script's
#   player warp at the end then finds the guest shut in the closing garage and takes it along (TODO 46: `script moves the host ... the guest,
#   shut in garage`).
scn_mission_tm3(){ mission_run TM3 300 "COOP_STEPS=+1000:launch:32;@1097:tp:1191.7,-870,15,0;@2239:tp:906,-426,-100,0;~200:handbrake:6000;~100:horn:3000;@3690:tp:1199.9,-324.2,-100,0;~200:handbrake:6000;~100:horn:3000;@5747:tp:1418,-183.4,-100,270;~2500:drive:3000:200"; }
scn_mission_tm3_guest(){
	mission_run TM3 300 "COOP_STEPS=+1000:launch:32;@1097:tp:1191.7,-870,15,0;@2239:exit;~1000:cue:1;~5000:tpguest:906,-426,-100,0;~500:cue:2;@3690:tpguest:1199.9,-324.2,-100,0;~500:cue:3;@5747:tpguest:1418,-183.4,-100,270;~2500:cue:4" \
	    "COOP_STEPS=@cue:1:tp:1195,-873,-100;~3000:enter;@cue:2:handbrake:6000;~100:horn:3000;@cue:3:handbrake:6000;~100:horn:3000;@cue:4:drive:3000:200"
	EXPECT host "script check satisfied by the guest"
	EXPECT host "script moves the host to .*; the guest, shut in garage"
}
