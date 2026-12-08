# GTA III sync gaps: player state and HUD, text: scenarios to merge into tools/scenarios.sh
scn_max_wanted_guest(){	# SET_MAX_WANTED_LEVEL: the host's cap reaches the guest's own wanted level (MiscGame.gameState[0])
	RUN -t 40 -d "guest:max wanted level 2 from the host" -h "COOP_TESTMAXWANTED=+2000"
	EXPECT host "test: max wanted level 2 set"
	EXPECT guest "max wanted level 2 from the host"
}
scn_flash_hud_guest(){	# FLASH_HUD_OBJECT: the item the host's script flashes flashes on the guest's HUD too (event 99)
	RUN -t 40 -d "guest:script flashes HUD item 3 for the guest" -h "COOP_TESTFLASH=+2000"
	EXPECT host "test: HUD item 3 flashes"
	EXPECT guest "script flashes HUD item 3 for the guest"
}
scn_record_stats_guest(){	# REGISTER_JUMP_* / taxi / paramedic / fire / vigilante records: the host's are on the guest's stats page (MiscGame.gameStats)
	RUN -t 40 -d "guest:record stats are on my stats page: jump 123 m, taxi fares 7" -h "COOP_TESTRECORDS=+2000"
	EXPECT host "test: records set: jump 123 m, taxi fares 7"
	EXPECT guest "the host's record stats are on my stats page: jump 123 m, taxi fares 7"
}
scn_message_wait_cross_guest(){	# MESSAGE_WAIT's skip: the guest's cross press is one edge on the host (CCoop::GuestCrossJustDown)
	RUN -t 40 -d "host:the guest's cross went down" -h "COOP_TESTCROSSEDGE=+1000" -g "COOP_STEPS=+3000:cross:300"
	EXPECT host "test: the guest's cross went down \\(1\\)"
	REJECT host "test: the guest's cross went down \\(2\\)"	# a 300 ms hold is one press
}
scn_guest_ammo_host(){	# GET_AMMO_IN_PLAYER_WEAPON: the host's script counts the guest's ammo too (CoopPacket.ammoSlot round robin; RM1's explosives)
	RUN -t 40 -d "host:test: guest ammo: uzi [1-9][0-9]*, rocket [1-9]" -h "COOP_TESTAMMO=+3000" -g "COOP_GIVEWEAPON=+1000 COOP_GIVEROCKET=1"
	EXPECT host "test: guest ammo: uzi [1-9][0-9]*, rocket [1-9][0-9]*"
}
scn_text_channels_guest(){ IIIONLY || return 0;	# eight text channels up at once (six big, a brief, a help): the text list goes in two packets and every one shows on the guest
	RUN -t 40 -d "guest:text list of 2 parts complete;guest:text from host: kind 2" -h "COOP_TESTTEXTS=+2000" -g "COOP_AUDIT=1"
	EXPECT host "test: eight texts shown"
	EXPECT host "8 texts up: sent in 2 parts"
	EXPECT guest "text list of 2 parts complete"
	EXPECT guest "text from host: kind 2 "	# the help text, the 8th: the 4-entry packet dropped it
	EXPECT guest "text from host: kind 0 "
	EXPECT guest "text from host: kind 1 style 5 "
	REJECT guest "help text cleared on the host"	# a part's missing channel never counts as cleared
}
scn_iii_adrenaline_guest(){ IIIONLY || return 0	# the adrenaline pill is shared: the guest's slows the host's world (EV_GAME 5, CCoop::AdrenalineTimeScale), whose time scale reaches the guest in the misc header; its ClearAdrenaline (a car, a train, death) ends it on the host too
	RUN -t 50 -d "host:time scale 1.00 here \\(was 0.33\\);guest:time scale 1.00 here \\(was 0.33\\)" -g "COOP_TESTADRENALINE=+3000 COOP_TESTADRENALINEOFF=+10000"
	EXPECT guest "test: guest took adrenaline"
	EXPECT guest "my adrenaline: the host slows the world for both"
	EXPECT host "the guest took adrenaline: the world slows for both"
	EXPECT host "time scale 0.33 here \\(was 1.00\\)"
	EXPECT guest "time scale 0.33 here \\(was 1.00\\)"	# the host's, from the misc header: the guest's own pill sets none while linked
	EXPECT guest "test: guest adrenaline cleared"
	EXPECT guest "my adrenaline ended: sent to the host"
	EXPECT host "the guest's adrenaline ended: the world back to full speed"
	EXPECT host "time scale 1.00 here \\(was 0.33\\)"
	EXPECT guest "time scale 1.00 here \\(was 0.33\\)"
	REJECT host "my adrenaline ran out"	# the host took none
}
