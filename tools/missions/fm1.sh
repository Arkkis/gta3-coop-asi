# FM1 Frankie's first mission "Chaperone": script 35 FRANK1, key FM1 (long intro cutscene, then the script itself drives Maria's stretch limo,
# model 99, from Salvatore's garage door at 1416,-189 and gives the player control at ~2730; WAIT offsets):
# 2812: drive Maria (special char 27, passenger) to 775.5,-557.25 z 14 (LOCATE_STOPPED_CHAR_IN_CAR_3D r 3 3 2: Maria must be stopped in the car
#   there; the player only has to be in the car or the script prints FM1_1/FM1_P), where her boyfriend (ped 24 at 770,-566) waits; ~40 s of
#   audio-driven dialogue (HAS_MISSION_AUDIO_FINISHED works on Xvfb), Maria gets out and back in by herself;
# 6057: second stop 1259,-1107.75 (LOCATE_STOPPED_CHAR_IN_CAR_2D r 3) among the Cartel (model 10); Maria leaves the car, talks (WAITs 6633..7448);
# 7448..: when the player leaves the 22 m area two enforcer cars with SWAT (model 2) drive in, the Cartel fights them; the script runs on its own
#   (the host with COOP_GOD in the stopped limo), Maria is recreated, runs to "the player" and follows (SET_PLAYER_AS_LEADER) and boards the car
#   (13956: waits for her in any car);
# 15023: drive the limo into mission garage $67 (type 21 after CHANGE_GARAGE_TYPE, box 1428.75..1442.5 x -187..-179.9 z 49.7-54.7): the same
#   door as TM3's: the car at 1418,-183.4 heading 270 and `drive:3000:200`; then the fade, the player warped out at 1435.75,-176.4, Maria's goodbye
#   (a button-press state machine on cross, $2067, that runs by itself) and the end (WAIT 15765..16500).
# The stops need `handbrake:8000` (the roads slope). COOP_ENTERMODEL=stretch: the SWAT enforcers are nearer than the limo at times.
# _guest: the host leaves the limo at the garage door and the guest takes the driver's seat and drives every stop and the garage (the host
#   stands there): Maria's stop checks, the garage's customer rule (CCoop::GarageBegin: the car's driver is the customer, TODO 46: Salvatore's
#   garage opened only for the host standing beside it) and the player checks are either-player; Maria follows the guest (CCoop::GroupLeader).
scn_mission_fm1(){ mission_run FM1 500 "COOP_ENTERMODEL=stretch COOP_STEPS=+1000:launch:35;@2812:tp:775.5,-557.25,-100,0;~200:handbrake:8000;@6057:tp:1259,-1107.75,-100,270;~200:handbrake:8000;@15023:enter;~500:tp:1418,-183.4,-100,270;~2500:drive:3000:200"; }
scn_mission_fm1_guest(){
	mission_run FM1 500 "COOP_STEPS=+1000:launch:35;@2812:exit;~1000:cue:1;~6000:tpguest:775.5,-557.25,-100,0;~300:cue:2;@6057:tpguest:1259,-1107.75,-100,270;~300:cue:3;@15023:tpguest:1418,-183.4,-100,270;~2500:cue:4" \
	    "COOP_ENTERMODEL=stretch COOP_STEPS=@cue:1:tp:1412,-190,-100;~2500:enter;@cue:2:handbrake:8000;@cue:3:handbrake:8000;@cue:4:drive:3000:200"
	EXPECT host "script check satisfied by the guest"
	EXPECT host "garage [0-9]+: the guest is its customer"
}
scn_mission_fm1_maria_guest_car(){	# Maria rides in the guest's own car to Salvatore's closed door, then the host drives the limo into the garage (hand test 2026-11-14: the host crashed about there; this passes, the sanitizer build too: not reproduced)
	mission_run FM1 500 "COOP_ENTERMODEL=stretch COOP_STEPS=+1000:launch:35;@2812:tp:775.5,-557.25,-100,0;~200:handbrake:8000;@6057:tp:1259,-1107.75,-100,270;~200:handbrake:8000;~3000:spawn:kuruma:1259,-1095,270;~500:cue:1;@12900:tpguest:1267,-1104,-100,270;~300:tp:1259,-1060,-100,270;@15023:tpguest:1418,-183.4,-100,270;~1500:cue:2;~20000:tpguest:1418,-176,-100,270;~500:tp:1418,-183.4,-100,270;~2500:drive:3000:200" \
	    "COOP_ENTERMODEL=kuruma COOP_STEPS=@cue:1:tp:1259,-1100,-100;~1500:enter;@cue:2:drive:3000:200"
}
