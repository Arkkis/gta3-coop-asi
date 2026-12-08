# DIAB3, Diablo 3 (script 42, DIABLO3; cutscene EL_PH4): a flamethrower kill frenzy, 25 Triads (models 12/13) in 151 s.
# Flow: after the cutscene a weapon pickup (type 3, ammo 0, model 181) at 879.188,-810 (loop WAIT 891; the pickup is the flamethrower's), then
# START_KILL_FRENZY "DIAB3_1" 9 151000 25 12 13: only kills with weapon 9 (the flamethrower; or an explosion) count, of models 12/13, within
# 151 s (CDarkel::RegisterKillByPlayer). When the player is inside 838..1038 x -915..-781 the script makes six Triads (type 8, models 12/13,
# mission peds) at 932-937,-846 and sets them on the player; street Triads are not there in the test world, so `spawnped:12:19` adds 19 standing
# mission peds (cooptest verb) and the scenario kills 25 with `kill:24:far:m=12,13:w=9` (twice; the step caps at 24 and takes the nearest first).
# The rampage then ends (READ_KILL_FRENZY_STATUS 2 = passed) and the mission passes: no later stage.
# _guest: the guest picks the flamethrower up (the host's script counts the pickup collected by the guest) and kills the 25: its kills go to the
# host as hit events of weapon 9 (flamethrower) credited to the stand-in, which is how a real guest's flamethrower counts (GuestFlame, ApplyHits).
scn_mission_diab3(){ mission_run DIAB3 240 "COOP_STEPS=+1000:launch:42;@891:tp:879.2,-810,-100;@948:spawnped:12:19;~3000:kill:24:far:m=12,13:w=9;~500:kill:24:far:m=12,13:w=9"; }
scn_mission_diab3_guest(){
	mission_run DIAB3 240 "COOP_STEPS=+1000:launch:42;@891:cue:1;@948:spawnped:12:19:879,-810;~3000:cue:2;~1500:cue:3" \
	    "COOP_STEPS=@cue:1:tp:879.2,-810,-100;@cue:2:kill:24:far:m=12,13:w=9;@cue:3:kill:24:far:m=12,13:w=9"
	EXPECT host "script check satisfied by the guest"
}
