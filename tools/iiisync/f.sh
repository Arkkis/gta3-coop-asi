# tools/iiisync/f.sh: GTA III scenarios for what so far only Vice City scenarios checked.
# Paste into tools/scenarios.sh. Each is IIIONLY: III models, III weapon numbers, the harbour yard (flat: host 1300,-875 facing north,
# guest 1304,-868). The steps hide, throwpower, armalarm, seatfire and synced are in shared/iii/cooptest_game.inc (III's copies of
# the Vice City steps); lid, helptext, nowtext, fkey, spawn, spawnped, leader and enter are the shared ones.

scn_player_hidden(){ IIIONLY || return 0	# SET_PLAYER_VISIBLE 0 then 1 on the host: the guest's player is hidden and shown with the host's (CutEvent 92)
	RUN -t 50 -d "guest:script: the player is hidden;guest:script: the player is visible#2" -h "COOP_STEPS=+4000:hide:1;~3000:hide:0"	# visible#2: the skipped intro's replay prints one visible line at start-up
	EXPECT host "test: step hide: 1"
	EXPECT guest "script: the player is hidden"
	EXPECT guest "script: the player is visible"
}
scn_throw_power(){ IIIONLY || return 0	# the host throws a grenade at power 0.80: its avatar on the guest's screen throws as hard (CoopPacket.hidden bits 1-7)
	RUN -t 50 -d "guest:the avatar throws with power 0.80" -h "COOP_GOD=1 COOP_STEPS=+4000:throwpower:arm;~2000:throwpower:80" -g "COOP_GOD=1 COOP_AUDIT=1"
	EXPECT host "test: step throwpower: power 0.80 .thrown."
	EXPECT guest "the avatar throws with power 0.80"
}
scn_alarm_guest(){ IIIONLY || return 0	# the guest gets into a parked car with an armed alarm: the alarm goes off on the host and rings on the guest
	RUN -t 60 -d "guest:the alarm of [0-9]+ rings" -h "COOP_STEPS=+3000:spawn:kuruma:1308,-868;~1500:armalarm" -g "COOP_STEPS=+7000:enter"
	EXPECT host "test: step armalarm: armed"
	EXPECT host "the guest set off the alarm of vehicle"
	EXPECT guest "the alarm of [0-9]+ rings"
}
scn_replay_linked(){ IIIONLY || return 0	# F1 while linked starts no replay (Replay.cpp)
	RUN -t 25 -d "host:replay key ignored" -h "COOP_STEPS=+3000:fkey:1"
	EXPECT host "replay key ignored: linked"
}
scn_seat_shot(){ IIIONLY || return 0	# a ped seated in a car fires (a drive-by gunner): the guest's copy in the mirror car fires too (EV_SEATSHOT)
	RUN -t 40 -d 'guest:seated mirror ped [0-9]+ fires' -h "COOP_AUDIT=1 COOP_GOD=1 COOP_STEPS=+3000:spawn:kuruma:1308,-868;~3000:seatfire;~1500:seatfire;~1000:seatfire;~1000:seatfire;~2000:seatfire"
	EXPECT host 'test: step seatfire: ped [0-9]+ in vehicle [0-9]+ fired 1'
	EXPECT host 'seated ped [0-9]+ fired weapon [0-9]+ from vehicle [0-9]+: sent'
	EXPECT guest 'seated mirror ped [0-9]+ fires weapon [0-9]+ from vehicle'
}
scn_car_lids(){ IIIONLY || return 0	# a host car's bonnet and boot stand open as far on the guest's copy (NpcVeh gunLR/gunUD of a car without a gun)
	RUN -t 40 -d 'guest:its boot stands' -h "COOP_STEPS=+3000:spawn:kuruma:1308,-868;~2500:lid:bonnet;~2500:lid:boot:0.8"
	EXPECT guest 'mirror [0-9]+: its bonnet stands (0\.9|1\.0)[0-9] open as on the host'
	EXPECT guest 'mirror [0-9]+: its boot stands 0\.[78][0-9] open as on the host'
}
scn_owned_lid(){ IIIONLY || return 0	# a car the guest owns: its boot opened on the guest stands open on the host's copy
	RUN -t 40 -d 'host:owned car [0-9]+: its boot stands' -h "COOP_SPAWNCAR=+0 COOP_SPAWNRANDOM=1" -g "COOP_OWNCAR=+4000 COOP_STEPS=+5500:lid:boot"
	EXPECT guest 'test: owning car'
	EXPECT host 'owned car [0-9]+: its boot stands (0\.9|1\.0)[0-9] open as on the guest'
}
scn_long_text(){ IIIONLY || return 0	# texts over COOP_TEXT_LEN go packed one byte a character (TextEntry.pad 1): a long help box (LOOK_A) and a long PRINT_NOW (BET_JB) arrive whole
	RUN -t 30 -d 'guest:long text from the host: [0-9]+ characters#2' -h "COOP_STEPS=+3000:helptext:LOOK_A;~6000:nowtext:BET_JB"
	EXPECT host 'step helptext: LOOK_A, 1[0-9]{2} characters'
	EXPECT host 'step nowtext: BET_JB, 1[0-9]{2} characters'
	EXPECT guest 'long text from the host: 1[0-9]{2} characters' 2
}
scn_follower_defends(){ IIIONLY || return 0	# a follower that went over to the guest (the nearer player) goes for the ped the guest fights (CCoop::LeaderTarget)
	RUN -t 45 -d 'host:followers go for it' -h "COOP_STEPS=+3000:spawnped:male01:1:1309,-865;~1500:leader:m=7;~4000:spawnped:criminal01:1:1299,-868" -g "COOP_PUNCH=+10000 COOP_PUNCHUNTIL=+25000 COOP_GOD=1"
	EXPECT host "now follows the guest's stand-in"
	EXPECT host 'group: the guest fights ped [0-9]+: its followers go for it'
}
scn_synced(){ IIIONLY || return 0	# the clock trains and the drug-run plane run off (CCoop::SyncedMs), printed by both games against the box's wall clock (compare the two differences by eye)
	RUN -t 30 -d "guest:step synced#2;host:step synced#2" -h "COOP_STEPS=+4000:synced;~6000:synced" -g "COOP_STEPS=+4000:synced;~6000:synced"
	EXPECT host "step synced: synced ms" 2
	EXPECT guest "step synced: synced ms" 2
}
scn_hit_react_bat(){ IIIONLY || return 0	# the host swings a baseball bat (III weapon 1) at the guest face to face: the guest's player defends, as for a fist (CoopWeaponIsMelee)
	RUN -t 30 -d "guest:hit [0-9]+ reaction: defend \\(weapon 1," -h "COOP_PUNCH=+3500 COOP_PUNCHUNTIL=+15000 COOP_PUNCHWEAPON=1" -g "COOP_AUDIT=1 COOP_TELEPORT=1300,-873.9,15,180 COOP_TELEPORT_AT=+1500 COOP_VITALS=1"
	EXPECT guest "hit [0-9]+ reaction: defend \\(weapon 1,"
}
scn_hit_react_uzi(){ IIIONLY || return 0	# the host locks on to the guest 5 m off and fires an uzi (3): the guest's player flinches (CoopWeaponIsGun)
	RUN -t 30 -d "guest:hit [0-9]+ reaction: flinch \\(weapon 3," -h "COOP_PUNCH=+3500 COOP_PUNCHUNTIL=+15000 COOP_PUNCHWEAPON=3 COOP_PUNCHAVATAR=1 COOP_PUNCHHOLD=1 COOP_PUNCHFIGHT=1" -g "COOP_AUDIT=1 COOP_TELEPORT=1300,-870,15,180 COOP_TELEPORT_AT=+1500 COOP_VITALS=1"
	EXPECT guest "hit [0-9]+ reaction: flinch \\(weapon 3,"
}
