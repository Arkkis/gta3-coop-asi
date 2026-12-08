# GTA III sync gaps, weapons and combat and police: scenarios for tools/asi-scn.sh
# (same style as tools/scenarios.sh; IIIONLY where the hook or the fix is III's own).

scn_iii_bombshop_remote_guest(){ IIIONLY || return 0	# (both start at the remote-bomb shop in Shoreside: parked there from Portland, the guest's car fell through ground its game had not loaded) 8-Ball's remote bomb shop fits the guest's car: the bomb is the guest's (its stand-in rigged it), the detonator goes to the guest's game, its press blows its own car
	RUN -t 90 -d "host:the guest used its detonator: its own [0-9]+ remote bomb" -h "COOP_TELEPORT=-1068,54,58 COOP_SPAWNCAR=+0 COOP_SPAWNAT=-1068,64,59,0 COOP_GARAGETEST=+6000 COOP_GARAGEBOMB=3" -g "COOP_TELEPORT=-1068,56,58 COOP_ENTERCAR=+2500 COOP_GIVEMONEY=5000 COOP_GIVEMONEY_AT=+1000 COOP_REALEXIT=+30000 COOP_TESTDETONATE=+36000 COOP_GOD=1 COOP_AUDIT=1"
	EXPECT host "test: garage floor at 57\\.[0-9]+"
	EXPECT host "test: guest car parked in the Pay 'n' Spray"
	EXPECT host "bomb shop: remote bomb fitted in the guest's car [0-9]+, detonator sent to the guest"
	EXPECT host "bomb shop: help text for the guest \\(audience 2\\)"
	EXPECT guest "script weapon [0-9]+ for the guest: given"
	EXPECT host "the guest used its detonator: its own 1 remote bomb"
	REJECT guest "test: no detonator in hand"
	REJECT host "the guest used its detonator: the host's remote bombs go off"
}

scn_iii_timedbomb_kill_guest(){	# the guest arms a timed bomb in the car it drives: the blast is its stand-in's (its kills and crimes), not the host's
	RUN -t 50 -d "host:test: the guest activated the timed bomb" -h "COOP_SPAWNCAR=+0 COOP_SPAWNAT=1300,-868,15,0 COOP_BOMBTEST=+6000" -g "COOP_ENTERCAR=+2500 COOP_CARGUN=+9000 COOP_AUDIT=1"
	EXPECT host "guest pressed the car gun in its car: arming the bomb here"
	EXPECT host "timed bomb armed by the guest: the blast is its stand-in's"
	EXPECT host "test: the guest activated the timed bomb"
}

scn_iii_headshot_mirror(){ IIIONLY || return 0	# the host's sniper takes a civilian's head off: the guest's copy loses it too (it kept a whole body)
	RUN -t 40 -d "guest:mirror ped \\(model [0-9]+\\) lost body part" -h "COOP_SPAWNPED=+1000 COOP_TESTHEADSHOT=+5000" -g "COOP_AUDIT=1"
	EXPECT host "test: headshot on the test ped: body part [0-9]+ off, nasty 1"
	EXPECT guest "mirror ped \\(model [0-9]+\\) lost body part [0-9]+"
}

scn_iii_destroy_projectiles_guest(){	# DESTROY_PROJECTILES_IN_AREA round the guest's grenade in flight (RM1, RM4): the guest's own goes too, no blast comes back
	RUN -t 40 -d "guest:script destroys the projectiles in" -h "COOP_TESTDESTROYPROJ=+1500" -g "COOP_TESTGRENADE=+1500"
	EXPECT guest "test: guest grenade thrown"
	EXPECT host "test: the script's projectile box destroyed the copy of the guest's grenade"
	EXPECT guest "script destroys the projectiles in .*: mine destroyed"
	REJECT host "guest's explosion type"
}

scn_iii_wanted_check_guest(){	# IS_WANTED_LEVEL_GREATER for a script whose check the guest passed asks the guest's stars (the host's alone: a wanted guest delivered a "lose the cops" car)
	RUN -t 35 -d "host:test: wanted check:" -h "COOP_GUESTWANTED=+2000 COOP_GUESTWANTEDLEVEL=3 COOP_KEEPWANTED=1 COOP_TESTWANTEDCHECK=+4000" -g "COOP_KEEPWANTED=1"
	EXPECT host "test: the guest is now wanted at level 3, the host at 0"
	EXPECT host "test: wanted check: none named 3, host named 0, guest named 3 \\(host 0, guest 3\\)"
	EXPECT host "testwl: the wanted level check asks the guest: 3 stars \\(the host has 0\\)"
}

scn_iii_heli_guest_light_gun(){ IIIONLY || return 0	# the guest's police heli: its copy lights its searchlight, and its rounds are seen and heard on the guest (only the damage arrived)
	RUN -t 90 -d "guest:the host's vehicle [0-9]+ \\(model [0-9]+\\) fired its gun \\(kind 2;guest:mirror police heli lights its searchlight" -h "COOP_DROPMISSION=eight COOP_QUIET=0 COOP_GUESTWANTED=+2000 COOP_GUESTWANTEDLEVEL=4 COOP_KEEPWANTED=1 COOP_GOD=1" -g "COOP_QUIET=0 COOP_KEEPWANTED=1 COOP_GOD=1"
	EXPECT host "heli [0-9]+ shoots at the guest"
	EXPECT guest "mirror police heli lights its searchlight"
	EXPECT guest "the host's vehicle [0-9]+ \\(model [0-9]+\\) fired its gun \\(kind 2, [1-3] rounds\\): shown on its copy"
}

scn_iii_scanner_guest(){ IIIONLY || return 0	# a crime of the wanted guest: its police scanner reports it, the host's does not
	RUN -t 35 -d "guest:police scanner: my crime" -h "COOP_GUESTWANTED=+2000 COOP_GUESTWANTEDLEVEL=2 COOP_KEEPWANTED=1 COOP_TESTGUESTCRIME=+4000" -g "COOP_KEEPWANTED=1"
	EXPECT host "test: the guest's crime registered on its stand-in"
	EXPECT host "the guest's crime 3 goes to its police scanner, not the host's"
	EXPECT guest "police scanner: my crime 3 reported \\(wanted [1-9]\\)"
}
