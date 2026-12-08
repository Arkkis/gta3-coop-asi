# CAT2 (Catalina, script 79 "CAT1": the finale; cutscenes C1_TEX and END, then the credits). After C1_TEX the player is at -381.75,284 (loop WAIT 1970 while he is inside -448..-292 x 241..365 z 50..90: either
# player counts, so a host left in it holds the loop: the test moves it out), a 421 s timer ($4302) runs; START_CATALINA_HELI (Catalina's heli, model 147 "escape", flies a path to -1161,341,30);
# then he must enter zone BIG_DAM (loop 2283), zone WEE_DAM (2624), the box -927..-1124 x 391..485 z 0-50 (2751), the box -1111..-1221 x 366..446 z 20-30 (3501): each step creates the next gang (pedtype 12
# models 20/21, cars 138/145, armed, some with a flamethrower/M16) and the last also Maria (char 138) and Catalina's man ($139, a cut scene with a camera and widescreen, 6 s); the heli takes off (CATALINA_HELI_TAKE_OFF)
# and the script waits at 4330 for HAS_CATALINA_HELI_BEEN_SHOT_DOWN (CHeli::TestRocketCollision: within 8 m of the heli, then the crash sequence sets CatalinaHasBeenShotDown). `shoot:heli` = the rocket blast
# on the nearest helicopter + the host's own rocket test. Then Maria (-1201.6,338.6,31) must be within 10 m on foot (LOCATE_PLAYER_ON_FOOT_CHAR_3D: loop 4844; she joins the group), the player not in the air
# or wanted for 5 s (CAN_PLAYER_START_MISSION), the END cutscene (66 s) and the credits (GOSUB 7115, WAIT loops from 7193): START_CREDITS, scenes by $4306; after 40 s of them (@16, the script's timer)
# the cross button skips (`cross:3000` after 45 s) and the script ends: REGISTER_MISSION_PASSED. The steps tp through the zones in one go (each loop only needs the player there once; the heli is far behind
# at the shot, 640 m from the player).
# The guest variant CRASHES THE GUEST (co-op bug, see the report): the host's Catalina heli (model 147 "escape") is mirrored by MakeVehicle (coop_mirror.cpp:41-45: boats CBoat, MI_CHOPPER CHeli, everything
# else `new CAutomobile`), whose constructor's SetupSuspensionLines writes four suspension lines into the model's collision model: MI_ESCAPE's and MI_CHOPPER's is the shared CTempColModels::ms_colModelPed1 (Heli.cpp:789),
# which is every ped's collision model: afterwards numLines is 4 and the next ped collision calls CCollision::ProcessLineBox with the nil line distances CPed::ProcessEntityCollision passes (Ped.cpp:3277):
# signal 11, log line `mirror escape variation -1 -1 (host -1 -1)` just before it. The host-played run has no mirror (the guest stays 640 m away).
scn_mission_cat2(){ mission_run CAT2 450 "COOP_STEPS=+1000:launch:79;@1934:tp:-470,300,-100;@2259:tp:-1000,300,-100;@2600:tp:-1000,430,-100;@3457:tp:-1165,405,25;@4313:shoot:heli;@4825:tp:-1196,341,31;@7180:say:credits;~45000:cross:3000"; }
scn_mission_cat2_guest(){	# the guest does the whole run: out of the first area, into the dam zones, Catalina's heli shot down by its rocket blast, Maria, the credits skipped with its cross button
	mission_run CAT2 450 "COOP_STEPS=+1000:launch:79;@1934:tp:-470,300,-100;~300:cue:1;@2259:cue:2;@2600:cue:3;@3457:cue:4;~30000:cue:5;@4825:cue:6;@7180:cue:7;~45000:cue:8" \
	    "COOP_STEPS=@cue:2:tp:-1000,300,-100;@cue:3:tp:-1000,430,-100;@cue:4:tp:-1165,405,25;@cue:5:shoot:heli:wait;@cue:6:tp:-1196,341,31;@cue:8:cross:3000"
	EXPECT host "script check satisfied by the guest"
}
