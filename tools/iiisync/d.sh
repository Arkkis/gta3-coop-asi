# GTA III sync gaps, peds and world, pickups, property: scenarios for tools/asi-scn.sh
# (sourced after tools/scenarios.sh: IIIONLY and the RUN/EXPECT/REJECT helpers come from there and asi-scn.sh)

scn_follower_nearer_iii(){ IIIONLY || return 0	# III's follower_nearer: a ped in the host's group follows the nearer player (CCoop::FollowNearerPlayer before UpdateFromLeader, PedAI.cpp): the host goes 95 m off, the guest stands by her; then the host comes back and the guest goes
	RUN -t 60 -d "host:group: ped [0-9]+ \\(model 9\\) now follows the host" -h "COOP_GOTO=flat COOP_STEPS=+2000:spawnped:9;~1000:leader:m=9;~3000:tp:1394,-826,11.5;~8000:tp:1306,-881,-100" -g "COOP_NOFOLLOW=1 COOP_GOTO=flat,6,-3 COOP_STEPS=+18000:tp:1394,-826,11.5"
	EXPECT host "test: step leader: ped [0-9]+ follows the host"
	EXPECT host "group: ped [0-9]+ \\(model 9\\) now follows the guest's stand-in"
	EXPECT host "group: ped [0-9]+ \\(model 9\\) now follows the host"
}

scn_hooker_guest_iii(){ IIIONLY || return 0	# a street prostitute 3 m from the car the guest drives: the guest's game takes her over (GuestHookerFrame), she comes to its window and sits in (m_pHooker set on the guest); the host's own scan leaves the guest's car alone
	RUN -t 60 -d "guest:a prostitute \\(ped [0-9]+\\) sits in my car" -h "COOP_DROPMISSION=eight COOP_STEPS=+2000:money:5000;~1000:spawn:stallion:1308,-868;~9000:spawnped:prostitute:1:1305,-868:random" -g "COOP_STEPS=+6000:enter"
	EXPECT host "test: step spawnped: model [0-9]+ spawned"
	EXPECT guest "a prostitute \\(ped [0-9]+\\) near my car is the host's: taken over so she can come to me"
	EXPECT host "owner: ped [0-9]+ (\\(model [0-9]+, made by [0-9]+\\) )?-> guest \\(requested\\)"
	EXPECT guest "a prostitute \\(ped [0-9]+\\) sits in my car"
	REJECT host "a prostitute \\(ped [0-9]+\\) sits in my car"
}

scn_host_pause_newgame(){	# the host chooses New Game in its pause menu while linked: its game restarts and hosts again by itself, the guest enters its world a second time (the plugin kept the old game's avatar: host crash in UpdateProxy, VC hand test 2026-12-04)
	RUN -t 100 -d "guest:guest entered host world#2" -h "COOP_PAUSENEWGAME=+4000"
	EXPECT host "test: new game chosen in the pause menu"
	EXPECT host "game restarted while linked: hosting again by itself"
	EXPECT guest "guest entered host world" 2
}

scn_guest_pause_newgame(){	# a linked guest opens its pause menu's New Game confirm page: refused, back to the pause menu, the link and the guest's world untouched (the user, 2026-12-04: disconnect first)
	RUN -t 60 -d "guest:guest menu: new game refused" -g "COOP_PAUSENEWGAME=+4000"
	EXPECT guest "test: the guest opens the new game page"
	EXPECT guest "guest menu: new game refused while linked, back to the pause menu"
	REJECT guest "game restarted while linked"
	REJECT host "game restarted while linked"
	REJECT guest "link lost|\\[COOP\\] timeout"
}

scn_pickups_full_list(){	# 71 pickups within reach (the list holds 60): the uzi 6 m from the host goes on the host, the guest's copy goes too (the "gone on the host" pass was skipped for a full list, and a taken pickup stayed collectable)
	RUN -t 50 -d "guest:pickup gone on the host \\(the list was full" -h "COOP_PICKSPAWN=+1000 COOP_PICKFILL=70 COOP_PICKREMOVE=+8000"
	EXPECT host "test: [0-9]+ more pickups in a ring of 30 m"
	EXPECT host "test: uzi pickup collected on the host"
	EXPECT guest "pickup gone on the host \\(the list was full, this one [0-9]+ m inside its reach\\)"
	EXPECT guest "pickup gone on the host: model [0-9]+ \\(uzi\\)"
}

scn_cheat_switches(){ IIIONLY || return 0	# the on/off cheats: the guest's grip cheat was on before the link and goes off with the host's state; then the guest types CORNERSLIKEMAD and both games have it on (a replay alone flipped each game's own state)
	RUN -t 45 -d "host:cheat switches set to the other player's: 8 " -g "COOP_CHEATSWITCHES=8 COOP_STEPS=+3000:cheat:CORNERSLIKEMAD"
	EXPECT guest "test: cheat switches set to 8 before the link"
	EXPECT host "my cheat switches go to the other player \\(link\\): 0"
	EXPECT guest "cheat switches set to the other player's: 0 \\(were 8\\)"
	EXPECT guest "my cheat switches go to the other player \\(after my cheat\\): 8"
	EXPECT host "cheat switches set to the other player's: 8 \\(were 8\\)"
}

scn_industrial_announce(){ IIIONLY || return 0	# INDUSTRIAL_PASSED on the host: the guest's radio announces Staunton opening too (the flag already rode misc part 5)
	RUN -t 40 -d "guest:script radio announcement [0-9]+ for the guest" -h "COOP_TESTINDUSTRIAL=+2000"
	EXPECT host "test: industrial passed"
	EXPECT host "cutscene event [0-9]+: type 150 "
	EXPECT guest "script radio announcement [0-9]+ for the guest"
}
