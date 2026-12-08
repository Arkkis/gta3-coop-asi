# GTA III sync gaps: the guest's bullet on a mission object, the blow-up-cars cheat, lightning and a corpse that stands up: scenarios to merge into tools/scenarios.sh
scn_iii_guest_shoots_object(){ IIIONLY || return 0	# the guest's bullet on a mirrored mission object reaches the host (III's Weapon.cpp had no CCoop::GuestShotObject): the host's bullet would push it, so the host's copy is pushed (or named as rooted)
	RUN -t 40 -d "host:the guest shot mission object [0-9]+" -h "COOP_TESTSWING=+2000 COOP_SWINGSTEPS=0 COOP_SWINGOBJS=8" -g "COOP_STEPS=+9000:shootobj"
	EXPECT host "test: 8 swing objects made"
	EXPECT guest "I shot mirror object [0-9]+ \\(model [0-9]+\\)"
	EXPECT host "the guest's bullet (pushed mission object|on mission object model [0-9]+: (rooted|infinite mass))"
	EXPECT host "the guest shot mission object [0-9]+ \\(model [0-9]+\\)"
	REJECT host "the guest shot object [0-9]+: gone or not a mission object"
}
scn_iii_blowup_cheat_guest_car(){ IIIONLY || return 0	# BANGBANGBANG typed by the host while the guest drives: the host leaves the guest's car to the guest's game (its replay of the cheat blows it up there, the wreck comes back once); blown up on the host too it went off twice
	RUN -t 50 -d "host:guest's car is dead on the guest: blowing up the copy" -h "COOP_SPAWNCAR=+0 COOP_SPAWNAT=1300,-868,15,0 COOP_STEPS=+8000:cheat:BANGBANGBANG" -g "COOP_ENTERCAR=+2500"
	EXPECT host "blow-up-cars cheat: car [0-9]+ \\(model [0-9]+\\) is the guest's car: left to the guest's game"
	EXPECT guest "the other player's cheat runs here"
	EXPECT host "guest's car is dead on the guest: blowing up the copy"
}
scn_iii_lightning_guest(){ IIIONLY || return 0	# a storm: lightning strikes on the guest when it strikes on the host (cut events 180/181), the guest's own weather starts none
	RUN -t 45 -d "guest:lightning: the host's strike, here too#2;guest:lightning: the host's burst ended#2" -h "COOP_SETWEATHER=2" -g "COOP_AUDIT=1"
	EXPECT guest "cutscene replay [0-9]+: type 180"
	EXPECT guest "lightning: the host's strike, here too \\(weather 2->2\\)"
	EXPECT guest "lightning: the host's burst ended, [0-9]+ frames"
}
scn_iii_corpse_stays_down(){ IIIONLY || return 0	# a civilian the host kills stays down on the guest for 10 s more ("dead cartel stands up", not reproduced): the always-on line names a corpse the host lists alive again
	RUN -t 50 -d "guest:dead mirror ped [0-9]+: host anim#6" -h "COOP_SPAWNPED=+500 COOP_HITPED=+3000"
	EXPECT guest "dead mirror ped [0-9]+: host anim"
	REJECT guest "was dead here, the host lists it alive: stands up"
}
