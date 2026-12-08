# TM5 Toni's fifth mission: script 34 TONI5, key TM5 (T5_BF cutscene ~30 s, player ends at 1219.5,-321). A car (model 98, bullet/fire
# proof, ARM_CAR_WITH_BOMB 1 = a timed bomb) waits at 1314,-106 with a blip; the script waits for IS_PLAYER_IN_CAR (WAIT 1071), shows a
# 151 s timer and a damage counter (the car must stay over 860 health outside the target), then waits (WAIT 1333) for the car stopped in the
# fish factory box 961..969.5 x -1112.5..-1122.75 z 12.5-15; PRINT JM1_3, then (WAIT 1852) the player presses the car gun button (the timed
# bomb goes active, IS_CAR_ARMED_WITH_BOMB 4 else help JM1_5 "get out and..."), leaves the car, and the bomb's blast in the box ends it:
# a widescreen explosion sequence (~7 s, the script's WAITs up to 3148), passed.
# Steps: tp beside the car, `enter`, tp the car into the box (z -100 = ground; 965.4,-1117.6, handbrake: the roads slope), `fire` (arms the
# bomb), `exit`, tp away from the blast.
# _guest: the guest drives it (warped into the mirror car), the host warps its car to the box (tpguest), the guest's car gun press arms
#   the host's copy's bomb (CCoop::CarGunPressed -> GuestCarGun, TODO "carbomb_guest"), the guest gets out and leaves.
scn_mission_tm5(){ mission_run TM5 300 "COOP_STEPS=+1000:launch:34;@1071:tp:1311,-104,-100;~500:enter;@1333:tp:965.4,-1117.6,-100,0;~200:handbrake:6000;@1852:fire;~1500:exit;~2000:tp:940,-1090,-100"; }
scn_mission_tm5_guest(){
	mission_run TM5 300 "COOP_STEPS=+1000:launch:34;@1071:cue:1;@1333:tpguest:965.4,-1117.6,-100,0;~500:cue:2;@1852:say:stopped;~800:cue:3" \
	    "COOP_STEPS=@cue:1:tp:1311,-104,-100;~2500:enter;@cue:2:handbrake:6000;@cue:3:fire;~1500:exit;~2000:tp:940,-1090,-100"
	EXPECT host "script check satisfied by the guest"
}
