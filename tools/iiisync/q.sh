# GTA III sync gaps: guest variants of the first ten missions that had none (LM4, LM5, JM1, JM2, JM4)
# and a mission failed by the guest's death, then played through (open checks). Written blind (2026-11-18, no run yet): the offsets are
# the host variants' (scenarios.sh), the guest's part each mission's either-player check. All in tools/gameplay-scenarios.txt.

scn_mission_lm4_guest(){ IIIONLY || return 0	# Pump-Action Pimp (script 22): the guest kills the two Diablos. Its hit on their car sets $1660 (car health under 999), which turns them on the player; the second, harder hit wrecks the car if they stay seated
	mission_run LM4 200 "COOP_STEPS=+1000:launch:22;@1723:cue:1;~3000:carto:1058.5,-400,-100:m=diablos;~1000:cue:2" \
	    "COOP_STEPS=@cue:1:tp:1080.5,-396,15;@cue:2:hitcar:100:m=diablos;~3000:kill:2:far:m=14,9:wait;~9000:hitcar:1000:m=diablos;~3000:kill:2:far:m=14,9:wait"
	EXPECT host "guest hit applied to (ped|vehicle)"
}
scn_mission_lm5_guest(){ IIIONLY || return 0	# The Fuzz Ball (script 23): the guest drives the Kuruma girls to Luigi's; the script's IS_PLAYER_IN_ANY_CAR and locates pass for the guest
	mission_run LM5 420 "COOP_STEPS=+1000:launch:23;@2170:spawn:kuruma:1000,-870,0;~500:cue:1;~5000:tpguest:873,-482,-100,0;~10000:tpguest:1000,-879.5,-100,0;~10000:tpguest:1243,-336,-100,0;~10000:tpguest:1000,-879.5,-100,0;~10000:tpguest:1363,-798,-100,0;~10000:tpguest:1000,-879.5,-100,0;~10000:tpguest:978,-754,-100,0;~10000:tpguest:1000,-879.5,-100,0;~10000:tpguest:1096,-973,-100,0;~10000:tpguest:1000,-879.5,-100,0;~10000:tpguest:1234,-511,-100,0;~10000:tpguest:1000,-879.5,-100,0;~10000:tpguest:919,-90,-100,0;~10000:tpguest:1000,-879.5,-100,0;~10000:tpguest:1206,23,-100,0;~10000:tpguest:1000,-879.5,-100,0" \
	    "COOP_STEPS=@cue:1:tp:1003,-870,-100;~2500:enter"
	EXPECT host "script check satisfied by the guest"
}
scn_mission_jm1_guest(){ IIIONLY || return 0	# Mike Lips Last Lunch (script 24): the guest takes Lips' Idaho through the Pay 'n' Spray, wires it at 8-Ball's and parks it
	mission_run JM1 200 "COOP_STEPS=+1000:launch:24;@1623:money:5000;~200:cue:1;@1806:tpguest:1281.3,-105.8,14.2,0;@2542:tpguest:1336,-461,50,90;~2500:cue:2;~1500:cue:3;~3000:cue:4" \
	    "COOP_STEPS=@cue:1:tp:1336,-456,-100;~2500:enter;@cue:2:fire;@cue:3:exit;@cue:4:tp:1358,-440,50"
	EXPECT host "script check satisfied by the guest"
}
scn_mission_jm2_guest(){ IIIONLY || return 0	# Farewell 'Chunky' Lee Chong (script 25): the guest walks to the noodle stand and kills Chunky (model 27) and his guards (12); the script's NOT LOCATE_PLAYER_ANY_MEANS_CHAR_3D at 1380 passes for the guest
	mission_run JM2 150 "COOP_STEPS=+1000:launch:25;@1406:cue:1;~3000:cue:2;@2372:cue:3" \
	    "COOP_STEPS=@cue:1:tp:1080.5,-396,-100;@cue:2:tp:985,-712,-100;@cue:3:kill:4:far:m=27,12:wait"
	EXPECT host "guest hit applied to ped"
}
scn_mission_jm4_guest(){ IIIONLY || return 0	# Cipriani's Chauffeur (script 27, launched from the menu): the guest kills the Triads (12, 13) at each laundry van; Toni rides with the host, so the host keeps the locates (CompanionWithHostOnly)
	mission_run JM4 240 "COOP_STEPS=+1000:launchmenu:27;@2962:tp:840.5,-670.5,15,0;@5112:cue:1;@5367:cue:2;@5684:cue:3;@6060:tp:1217.6,-328.7,26,0" \
	    "COOP_STEPS=@cue:1:tp:846,-676,-100;~1500:kill:4:far:m=12,13:wait;@cue:2:kill:4:far:m=12,13:wait;@cue:3:kill:4:far:m=12,13:wait"
	EXPECT host "guest hit applied to ped"
}
scn_mission_guest_dies_replay(){ IIIONLY || return 0	# the guest dies during Drive Misty For Me (script 21; no COOP_GOD on the guest), the mission fails, is started again and the guest drives Misty through it
	RUN -t 260 -d "host:mission passed: LM3" -h "COOP_MISSIONLOG=1 COOP_MISSIONPEDS=1 COOP_GOD=1 COOP_AUDIT=1 COOP_HURTAVATAR=+40000 COOP_HURTDMG=2500 COOP_STEPS=+1000:launch:21;~49000:launch:21;@1493:spawn:kuruma:915,-425,0;~500:cue:1;~5000:tpguest:937.9,-259.8,5,0;@1883:cue:2;@3442:tpguest:1196,-874,14.5" \
	    -g "COOP_NOFOLLOW=1 COOP_AUDIT=1 COOP_VITALS=1 COOP_STEPS=@cue:1:tp:915,-430,15,0;~2500:enter;@cue:2:horn:4000"
	EXPECT host "mission luigi3 failed: the guest was wasted"
	EXPECT guest "guest respawned"
	EXPECT host "mission passed: LM3"
	EXPECT host "script check satisfied by the guest"
	REJECT host "CRASH"
	REJECT guest "CRASH|DESYNC"
}
