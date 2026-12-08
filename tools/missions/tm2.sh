# TM2 Toni's second mission: script 31 TONI2, key TM2 (T2_ cutscene "NOTE", ~23 s, the player ends at 1219.5,-321). Stages:
# pickup (model -139, the note) at 865.69,-663.56 (WAIT 941; HAS_PICKUP_BEEN_COLLECTED, the guest's take counts); a ~9 s widescreen
# sequence creates six triads (model 12/13, mission peds): four on foot at 869,-639 / 868.5,-637 / 869,-688 / 868.5,-690 and a driver
# plus a passenger of car 132 at 892.5,-666 (the passenger gets out); control returns and the script waits (WAIT 1779) for all six
# dead ($1906 = 6, IS_CHAR_DEAD each); then back on foot to the locate 1219.56,-320.69,27.4 (1x1x2, LOCATE_PLAYER_ON_FOOT_3D, WAIT 2216),
# a short run-away cutscene, passed. Steps: tp onto the pickup, `kill:6:far:m=12,13` (the shot step kills a seated driver in his seat),
# tp to the locate. Triads that see the host attack it: COOP_GOD is on.
# _guest: the guest takes the pickup, shoots the five on foot (hit events on mirror peds) and wrecks the triad car for the sixth, the seated
# driver (a seated ped has no collision and takes no hit event damage, as in vanilla: he dies with his car; kill:6 left him at 100 health, mission stuck at 1779),
# then walks into the final locate.
scn_mission_tm2(){ mission_run TM2 200 "COOP_STEPS=+1000:launch:31;@941:tp:865.7,-663.6,-100;@1779:kill:6:far:m=12,13;@2216:tp:1219.56,-320.7,26.4,0"; }
scn_mission_tm2_guest(){
	mission_run TM2 200 "COOP_STEPS=+1000:launch:31;@941:cue:1;@1779:cue:2;@2216:cue:3" \
	    "COOP_STEPS=@cue:1:tp:865.7,-663.6,-100;@cue:2:kill:5:far:m=12,13;~1000:hitcar:1100:far;@cue:3:tp:1219.56,-320.7,26.4,0"
	EXPECT host "script check satisfied by the guest"
}
