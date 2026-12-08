# GTA III sync gaps: restarts (OVERRIDE_NEXT_RESTART, CANCEL_OVERRIDE_RESTART, RESTART_CRITICAL_MISSION), the player's turn and look (TURN_PLAYER_TO_FACE_CHAR, PLAYER_LOOK_AT_CHAR_ALWAYS, STOP_PLAYER_LOOKING), ENABLE_PLAYER_CONTROL_CAMERA
scn_iii_restart_override_guest(){ IIIONLY || return 0	# OVERRIDE_NEXT_RESTART (LM1): the guest's next death after the host's override wakes it at the script's point, not at the hospital (event 95)
	RUN -t 60 -d "guest:guest respawned at" -h "COOP_DROPMISSION=eight COOP_GOTO=flat COOP_MISSIONSPASSED=1 COOP_STEPS=+1500:overriderestart:1005,-428,-100,270 COOP_HURTAVATAR=+4000 COOP_HURTDMG=2500" -g "COOP_GOTO=flat,4,0"	# no story mission on: the guest's death failed the test world's "eight" and its RESTART_CRITICAL_MISSION (810 -940) won over the override
	EXPECT host "test: step overriderestart at 1005 -428"
	EXPECT guest "script overrides my next restart: 1005.0 -428.0"
	EXPECT guest "guest respawned at 100[0-9] -4(2[0-9]|3[0-5]) "	# the script's point (the engine's ground z), not a hospital
}
scn_iii_restart_cancel_guest(){ IIIONLY || return 0	# CANCEL_OVERRIDE_RESTART (LM1, FM3): a cancelled override is cancelled on the guest too: its death goes to a hospital (event 96)
	RUN -t 60 -d "guest:guest respawned at" -h "COOP_DROPMISSION=eight COOP_GOTO=flat COOP_MISSIONSPASSED=1 COOP_STEPS=+1500:overriderestart:1005,-428,-100,270;~1000:cancelrestart COOP_HURTAVATAR=+5000 COOP_HURTDMG=2500" -g "COOP_GOTO=flat,4,0"	# (with "eight" on, its critical restart at 810 -940 passed as a "hospital")
	EXPECT guest "script overrides my next restart: 1005.0 -428.0"
	EXPECT guest "script cancels my restart override"
	EXPECT guest "guest respawned at -?[0-9]+ -?[0-9]+ -?[0-9]+ \\(hospital"
	REJECT guest "guest respawned at 100[0-9] -4(2[0-9]|3[0-5]) "
}
scn_iii_restart_critical_guest(){ IIIONLY || return 0	# RESTART_CRITICAL_MISSION (LM1's failure): the guest's screen fades and it starts again with the host, 2 m to the right of the script's point (event 151)
	RUN -t 60 -d "guest:the host's story mission failed;guest:guest respawned" -h "COOP_GOTO=flat COOP_STEPS=+2000:critrestart" -g "COOP_GOTO=flat,4,0"
	EXPECT host "test: step critrestart at"
	EXPECT guest "the host's story mission failed: I start again at .* \\(fading out\\)"
	EXPECT guest "guest respawned"
}
scn_iii_player_faces_char_guest(){ IIIONLY || return 0	# TURN_PLAYER_TO_FACE_CHAR / TURN_CHAR_TO_FACE_CHAR on the player (FRANK1, RAY6): the guest's player within 30 m turns to the same char (event 152)
	RUN -t 40 -d "guest:script turns the player to face" -h "COOP_GOTO=flat COOP_STEPS=+2000:spawnped:male01;~2000:faceped" -g "COOP_GOTO=flat,4,0"
	EXPECT host "test: step faceped: the host faces ped"
	EXPECT guest "script turns the player to face -?[0-9]+ -?[0-9]+ for the guest: heading"
}
scn_iii_player_looks_guest(){ IIIONLY || return 0	# PLAYER_LOOK_AT_CHAR_ALWAYS / STOP_PLAYER_LOOKING: the guest's player looks at its copy of that char and stops with the host (events 153, 154)
	RUN -t 40 -d "guest:the player stops looking for the guest" -h "COOP_GOTO=flat COOP_STEPS=+2000:spawnped:male01;~2500:lookped;~3000:stoplook" -g "COOP_GOTO=flat,4,0"
	EXPECT host "test: step lookped: the host looks at ped"
	EXPECT guest "script: the player looks at char [0-9]+ for the guest"
	EXPECT guest "script: the player stops looking for the guest"
}
scn_iii_control_camera_guest(){ IIIONLY || return 0	# ENABLE_PLAYER_CONTROL_CAMERA (the gun shops' fixed camera): a guest in first person when the script's camera came is not left without controls (event 155)
	RUN -t 40 -d "guest:script enables the camera controls for the guest;guest:test: firstperson: done" -h "COOP_DROPMISSION=eight COOP_GOTO=flat COOP_STEPS=+4000:ctrlcamera;~4000:restorecam" -g "COOP_GOTO=flat,4,0 COOP_STEPS=+2500:firstperson:20000"	# no story mission on: "eight"'s own fixed camera took the guest's at once
	EXPECT host "test: step ctrlcamera"
	EXPECT guest "test: firstperson: the script's camera took over, the pad's camera bit [01]"	# the host's camera, not one from before (the bit is already 0 here: event 155 comes before POINT_CAMERA_AT_POINT's, in the same packet)
	EXPECT guest "script enables the camera controls for the guest \\(held by the camera: 1\\)"
	EXPECT guest "test: firstperson: done, the pad's camera bit 0 1 s into the script's camera"
}
