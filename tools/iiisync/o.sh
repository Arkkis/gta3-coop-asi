# GTA III sync gaps: the guest's Load Game, edge cases and checks never run, and the
# open checks: scenarios in the style of tools/scenarios.sh (sourced by asi-scn.sh beside it)

scn_guest_pause_loadgame(){	# a linked guest opens its pause menu's load confirm page for its own save (slot 1, saved before it joined): refused, back to the pause menu, the link untouched (the user, 2026-12-04: disconnect first)
	RUN -t 60 -d "guest:guest menu: load game refused" -g "COOP_PRESAVE=1 COOP_LOADSLOT=1@+5000"
	EXPECT guest "test: own game saved in slot 1 before joining: 1"
	EXPECT guest "test: the guest opens the load confirm page"
	EXPECT guest "guest menu: load game refused while linked, back to the pause menu"
	REJECT guest "game restarted while linked"
	REJECT guest "link lost|\\[COOP\\] timeout"
}

scn_host_pause_loadgame(){	# the host loads a save of its own from its pause menu while linked (saved in slot 1 before hosting): its game restarts on the save and hosts again by itself, the guest enters its world a second time (the plugin kept the old game's avatar: host crash, VC hand test 2026-12-04)
	RUN -t 120 -d "guest:guest entered host world#2;host:test: loaded game" -h "COOP_PRESAVE=1 COOP_LOADSLOT=1@+5000"
	EXPECT host "test: own game saved in slot 1 before (joining|hosting): 1"
	EXPECT host "test: loading save slot 1 \\(valid 1\\)"
	EXPECT host "game restarted while linked: hosting again by itself"
	EXPECT guest "guest entered host world" 2
	REJECT guest "game restarted while linked"
	REJECT guest "DESYNC"
}

scn_iii_own_release_no_jump(){	# a car the guest owned is given back: the host's car stays where the guest's physics left it (traffic given back onto its rail had jumped back onto its road 2 s later, EDGE-CASES 11; the release now puts it on real physics)
	RUN -t 40 -d "host:in the 2 s after its release" -h "COOP_SPAWNCAR=+0 COOP_SPAWNRANDOM=1 COOP_AUDIT=1" -g "COOP_OWNCAR=+4000 COOP_AUDIT=1"
	EXPECT host "owner: car [0-9]+ (\\(model [0-9]+, made by [0-9]+\\) )?-> guest \\(requested\\)"
	EXPECT host "owner: car [0-9]+ -> host \\(given back\\)"
	EXPECT host "owner: car [0-9]+ moved [0-4]\\.[0-9] m in the 2 s after its release \\(status [34],"	# physics or abandoned again, never on rails (2)
	REJECT host "event lost"
}

scn_iii_cross_script_guest(){ IIIONLY || return 0	# a real script's IS_BUTTON_PRESSED 0 16: the HEALTH tutorial (mission script 1) waits for cross to end early; the guest's cross ends it (cross_guest asks CCoop::GuestCross directly)
	RUN -t 40 -d "host:its cross check passed by the guest's cross" -h "COOP_STEPS=+1000:launch:1 COOP_AUDIT=1" -g "COOP_TESTCROSS=+4000"
	EXPECT host "script [A-Za-z]+: its cross check passed by the guest's cross"
}

scn_iii_ram_mission_car_no_stuck(){	# the guest's car shoves a mission car (refused to the guest: pushed on the host from the guest's physics): the host's copy of the guest's car overlaps the host's car for a moment and is never treated as the host's stuck player car (STUCK: Final Step damped it every frame, World.cpp)
	RUN -t 50 -d "guest:ram: .*speed [0-9.]+ health [0-8][0-9]{2};guest:ram#200" -h "COOP_GOTO=runway,0,30 COOP_SPAWNCAR=+500 COOP_SPAWNAT=-1373,-985,11 COOP_SPAWNHEADING=270 COOP_SPAWNAT2=-1328,-985,11,270 COOP_RAMLOG=1" -g "COOP_GOTO=runway,0,7 COOP_ENTERCAR=+3500 COOP_DRIVE=1 COOP_DRIVESTEER=0 COOP_DRIVEFROM=+8000 COOP_RAMLOG=1 COOP_AUDIT=1"
	EXPECT guest "ram: my car"
	EXPECT host "the guest's car hit it"
	REJECT host "STUCK: Final Step"
}

scn_iii_flipped_guest_car_burns(){	# the guest lands its car on its roof and gets out (the first mission's flipped Kuruma): the car burns out and blows up on the host, and the guest sees the wreck
	RUN -t 60 -d "host:host has car [a-z]+ at .* status 5;guest:status 5" -h "COOP_SPAWNCAR=+0 COOP_SPAWNAT=1300,-868,15,0 COOP_AUDIT=1" -g "COOP_ENTERCAR=+2500 COOP_FLIPMYCAR=+6000 COOP_REALEXIT=+9000 COOP_AUDIT=1"
	EXPECT guest "test: my car flipped"
	EXPECT guest "own car up -"
	EXPECT host "host has car [a-z]+ at .* status 5"
	REJECT host "STUCK: Final Step"
}
