# GTA III scenarios for core/tools/asi-scn.sh, loaded after core/tools/scenarios.sh (the scenarios both games run, their helpers and the
# timing rules at its top): the scenarios only GTA III runs (IIIONLY, iii_ names), then the story missions (tools/missions/<key>.sh) and
# the sync-gap scenarios (tools/iiisync/).
scn_script_kill_guest(){ IIIONLY || return 0;	# a script orders a ped to kill the player, the guest is nearer: the ped goes for the guest and the guest is hurt
	RUN -t 60 -d "guest:vitals guest: health [0-9]?[0-9]\\b" -h "COOP_SPAWNPED=+1000 COOP_SCRIPTKILL=+4000 COOP_GOD=1 COOP_AUDIT=1" -g "COOP_GOTO=flat,30,0 COOP_VITALS=1"
	EXPECT host "takes the guest for the player"
	EXPECT host "test: script kill objective on the guest"
	EXPECT guest "vitals guest: health [0-9]?[0-9]\\b"
}
scn_script_kill_far_guest(){ IIIONLY || return 0;	# S.A.M.: an armoured mission gang ped with an AK 13 m from the guest at the airport, the host in Portland: it shoots the guest (off the host's screen the avatar's bones were never updated and every line of sight to it missed: ResortAvatar)
	RUN -t 80 -d "guest:vitals guest: health [0-9]?[0-9]\\b" -h "COOP_SPAWNPED=+1000 COOP_SCRIPTKILL=+8000 COOP_SCRIPTKILLDIST=13 COOP_SCRIPTKILLWEAPON=5 COOP_SCRIPTKILLMISSION=1 COOP_GOD=1 COOP_AUDIT=1" -g "COOP_GOTO=runway COOP_VITALS=1"
	EXPECT host "test: script kill objective on the guest"
	EXPECT guest "vitals guest: health [0-9]?[0-9]\\b"
	REJECT host "line of sight blocked by nothing"
}
scn_paramedic_final_guest(){ IIIONLY || return 0	# paramedic level 12 (the job's $1295 set to it after the start; its one patient this level) finished by the guest: the patient carried and dropped at the Shoreside hospital, level 13 reached on the host (A_COMP1, never tired, a progress point)
	RUN -t 120 -d 'host:stage: \$1295 = 13 at wall' -h "COOP_GOTO=runway COOP_SPAWNCAR=+500 COOP_SPAWNMODEL=ambulan COOP_SPAWNHEADING=270 COOP_SPAWNAT2=-1228,-985,11,270 COOP_SPAWNMODEL2=ambulan COOP_STAGELOG=1295,1290 COOP_STEPS=+500:launch:-1;+3000:enter;+9000:setglobal:1295:12 COOP_MISSIONKEY=+6000" -g "COOP_GOTO=runway,150,5 COOP_ENTERCAR=+2500 COOP_PARAFETCH=+12000 COOP_STEPS=+16500:tp:-1255.5,-144.4,57.8"
	EXPECT host "ambulance: patient [0-9]+ carried by the guest"
	EXPECT host 'stage: \$1295 = 13 at wall'
	REJECT guest "DESYNC|CRASH"
}
scn_vigilante_final_guest(){ IIIONLY || return 0	# Portland's vigilante kills one short of 10 ($1075 = 9): the guest's kill of the target makes it 10, the host's job gives the progress point ($1080 = 1)
	RUN -t 90 -d 'host:stage: \$1080 = 1 at wall' -h "COOP_QUIET=0 COOP_SETGLOBAL=1075:9 COOP_STAGELOG=1075,1080 COOP_SPAWNCAR=+500 COOP_SPAWNMODEL=police COOP_SPAWNAT=1300,-868,15,0 COOP_ENTERMODEL=police COOP_STEPS=+500:launch:-1;+3000:enter;~18000:blips;~1000:guesthit:3000:wait;~15000:blips COOP_MISSIONKEY=+6000"
	EXPECT host "side job: the guest wrecked car [0-9]+ .*: it counts for the job"
	EXPECT host 'stage: \$1075 = 10 at wall'
	EXPECT host 'stage: \$1080 = 1 at wall'
}
scn_firetruck_final_guest(){ IIIONLY || return 0	# fires one short of the fire truck's reward (Portland and Staunton 20, Shoreside 19): the guest's cannon puts out the target fire on Shoreside, the host's job gives the point ($1055 = 1)
	RUN -t 90 -d 'host:stage: \$1055 = 1 at wall' -h "COOP_QUIET=0 COOP_SETGLOBAL=1083:20,1084:20,1085:19 COOP_STAGELOG=1085,1055 COOP_GOTO=runway COOP_SPAWNCAR=+500 COOP_SPAWNMODEL=firetruk COOP_SPAWNHEADING=270 COOP_SPAWNAT2=-1228,-985,11,270 COOP_SPAWNMODEL2=firetruk COOP_STEPS=+500:launch:-1;+3000:enter;~12000:blips;~500:tpguest:mcar:d=9;~1500:cue:1;~15000:blips COOP_MISSIONKEY=+6000" -g "COOP_GOTO=runway,150,5 COOP_ENTERCAR=+2500 COOP_STEPS=@cue:1:cannon:12000"
	EXPECT host 'stage: \$1085 = 20 at wall'
	EXPECT host 'stage: \$1055 = 1 at wall'
}
scn_rampage_pickup_guest(){ IIIONLY || return 0	# a real rampage pickup (the first, Portland 958,-431) taken by the guest: the host's rampage script starts it and the guest gets the rampage
	RUN -t 50 -d "guest:rampage from the host: weapon [0-9]+, [0-9]+ kills" -h "COOP_AUDIT=1 COOP_MISSIONLOG=1 COOP_DROPMISSION=eight" -g "COOP_AUDIT=1 COOP_NOFOLLOW=1 COOP_GOD=1 COOP_STEPS=+4000:tp:958,-437,-100,0;~4000:tp:958,-431,-100,0;~1500:tp:958,-431.5,14.5,0"
	EXPECT host "guest took pickup model [0-9]+ at 958 -431"
	EXPECT guest "rampage from the host: weapon [0-9]+, [0-9]+ kills, [0-9]+ ms left, text PAGE_00"
	REJECT guest "DESYNC|CRASH"
}
scn_import_garage_guest(){ IIIONLY || return 0	# the guest delivers a Mule to Portland's Import/Export garage (type 8, 1497..1523,-686..-667) with the host far away: collected on the host
	RUN -t 90 -d "host:import garage type [0-9]+ took model" -h "COOP_GOD=1 COOP_AUDIT=1 COOP_DROPMISSION=eight COOP_STEPS=+1000:tp:1480,-676,-100;~800:spawn:mule:1486,-676,90,12:street;~500:cue:1;~4000:tp:1300,-875,-100" -g "COOP_GOD=1 COOP_NOFOLLOW=1 COOP_AUDIT=1 COOP_STEPS=@cue:1:tp:1483,-681,-100;~2500:enter;~3500:tp:1498,-676,12.5,90;~4000:tp:1510,-676,12.5,90;~3000:exit;~4000:tp:1480,-676,-100"
	EXPECT host "import garage type 8 took model [0-9]+"
	REJECT guest "DESYNC|CRASH"
}
scn_import2_garage_guest(){ IIIONLY || return 0	# the guest delivers a Kuruma to Shoreside's Import/Export garage (type 9, -1118..-1098,121..151) with the host far away: collected on the host
	RUN -t 90 -d "host:import garage type [0-9]+ took model" -h "COOP_GOD=1 COOP_AUDIT=1 COOP_DROPMISSION=eight COOP_STEPS=+1000:tp:-1107,168,-100;~800:spawn:kuruma:-1107,162,180,57:street;~500:cue:1;~4000:tp:-1107,40,-100" -g "COOP_GOD=1 COOP_NOFOLLOW=1 COOP_AUDIT=1 COOP_STEPS=@cue:1:tp:-1111,164,-100;~2500:enter;~3500:tp:-1107,153,57,180;~4000:tp:-1107,136,57,180;~3000:exit;~4000:tp:-1107,168,-100"
	EXPECT host "import garage type 9 took model [0-9]+"
	REJECT guest "DESYNC|CRASH"
}
scn_import_list1_guest(){ IIIONLY || return 0	# the guest delivers Portland's whole Import/Export list (16 cars, gaCarsToCollectInCraigsGarages[0]) one after another: each collected on the host
	RUN -t 420 -d "host:import garage type 8 took model#16" -h "COOP_GOD=1 COOP_AUDIT=1 COOP_DROPMISSION=eight COOP_STEPS=+1000:tp:1480,-676,-100;~800:spawn:securica:1486,-676,90,12:street;~500:cue:1;~4000:tp:1300,-875,-100;~14000:tp:1480,-676,-100;~800:spawn:moonbeam:1486,-676,90,12:street;~500:cue:2;~4000:tp:1300,-875,-100;~14000:tp:1480,-676,-100;~800:spawn:coach:1486,-676,90,12:street;~500:cue:3;~4000:tp:1300,-875,-100;~14000:tp:1480,-676,-100;~800:spawn:flatbed:1486,-676,90,12:street;~500:cue:4;~4000:tp:1300,-875,-100;~14000:tp:1480,-676,-100;~800:spawn:linerun:1486,-676,90,12:street;~500:cue:5;~4000:tp:1300,-875,-100;~14000:tp:1480,-676,-100;~800:spawn:trash:1486,-676,90,12:street;~500:cue:6;~4000:tp:1300,-875,-100;~14000:tp:1480,-676,-100;~800:spawn:patriot:1486,-676,90,12:street;~500:cue:7;~4000:tp:1300,-875,-100;~14000:tp:1480,-676,-100;~800:spawn:mrwhoop:1486,-676,90,12:street;~500:cue:8;~4000:tp:1300,-875,-100;~14000:tp:1480,-676,-100;~800:spawn:blista:1486,-676,90,12:street;~500:cue:9;~4000:tp:1300,-875,-100;~14000:tp:1480,-676,-100;~800:spawn:mule:1486,-676,90,12:street;~500:cue:10;~4000:tp:1300,-875,-100;~14000:tp:1480,-676,-100;~800:spawn:yankee:1486,-676,90,12:street;~500:cue:11;~4000:tp:1300,-875,-100;~14000:tp:1480,-676,-100;~800:spawn:bobcat:1486,-676,90,12:street;~500:cue:12;~4000:tp:1300,-875,-100;~14000:tp:1480,-676,-100;~800:spawn:dodo:1486,-676,90,12:street;~500:cue:13;~4000:tp:1300,-875,-100;~14000:tp:1480,-676,-100;~800:spawn:bus:1486,-676,90,12:street;~500:cue:14;~4000:tp:1300,-875,-100;~14000:tp:1480,-676,-100;~800:spawn:rumpo:1486,-676,90,12:street;~500:cue:15;~4000:tp:1300,-875,-100;~14000:tp:1480,-676,-100;~800:spawn:pony:1486,-676,90,12:street;~500:cue:16;~4000:tp:1300,-875,-100" -g "COOP_GOD=1 COOP_NOFOLLOW=1 COOP_AUDIT=1 COOP_STEPS=@cue:1:tp:1483,-681,-100;~2500:enter;~3500:tp:1498,-676,12.5,90;~4000:tp:1510,-676,12.5,90;~3000:exit;~4000:tp:1480,-676,-100;@cue:2:tp:1483,-681,-100;~2500:enter;~3500:tp:1498,-676,12.5,90;~4000:tp:1510,-676,12.5,90;~3000:exit;~4000:tp:1480,-676,-100;@cue:3:tp:1483,-681,-100;~2500:enter;~3500:tp:1498,-676,12.5,90;~4000:tp:1510,-676,12.5,90;~3000:exit;~4000:tp:1480,-676,-100;@cue:4:tp:1483,-681,-100;~2500:enter;~3500:tp:1498,-676,12.5,90;~4000:tp:1510,-676,12.5,90;~3000:exit;~4000:tp:1480,-676,-100;@cue:5:tp:1483,-681,-100;~2500:enter;~3500:tp:1498,-676,12.5,90;~4000:tp:1510,-676,12.5,90;~3000:exit;~4000:tp:1480,-676,-100;@cue:6:tp:1483,-681,-100;~2500:enter;~3500:tp:1498,-676,12.5,90;~4000:tp:1510,-676,12.5,90;~3000:exit;~4000:tp:1480,-676,-100;@cue:7:tp:1483,-681,-100;~2500:enter;~3500:tp:1498,-676,12.5,90;~4000:tp:1510,-676,12.5,90;~3000:exit;~4000:tp:1480,-676,-100;@cue:8:tp:1483,-681,-100;~2500:enter;~3500:tp:1498,-676,12.5,90;~4000:tp:1510,-676,12.5,90;~3000:exit;~4000:tp:1480,-676,-100;@cue:9:tp:1483,-681,-100;~2500:enter;~3500:tp:1498,-676,12.5,90;~4000:tp:1510,-676,12.5,90;~3000:exit;~4000:tp:1480,-676,-100;@cue:10:tp:1483,-681,-100;~2500:enter;~3500:tp:1498,-676,12.5,90;~4000:tp:1510,-676,12.5,90;~3000:exit;~4000:tp:1480,-676,-100;@cue:11:tp:1483,-681,-100;~2500:enter;~3500:tp:1498,-676,12.5,90;~4000:tp:1510,-676,12.5,90;~3000:exit;~4000:tp:1480,-676,-100;@cue:12:tp:1483,-681,-100;~2500:enter;~3500:tp:1498,-676,12.5,90;~4000:tp:1510,-676,12.5,90;~3000:exit;~4000:tp:1480,-676,-100;@cue:13:tp:1483,-681,-100;~2500:enter;~3500:tp:1498,-676,12.5,90;~4000:tp:1510,-676,12.5,90;~3000:exit;~4000:tp:1480,-676,-100;@cue:14:tp:1483,-681,-100;~2500:enter;~3500:tp:1498,-676,12.5,90;~4000:tp:1510,-676,12.5,90;~3000:exit;~4000:tp:1480,-676,-100;@cue:15:tp:1483,-681,-100;~2500:enter;~3500:tp:1498,-676,12.5,90;~4000:tp:1510,-676,12.5,90;~3000:exit;~4000:tp:1480,-676,-100;@cue:16:tp:1483,-681,-100;~2500:enter;~3500:tp:1498,-676,12.5,90;~4000:tp:1510,-676,12.5,90;~3000:exit;~4000:tp:1480,-676,-100"
	EXPECT host "import garage type 8 took model [0-9]+" 16
	REJECT guest "DESYNC|CRASH"
}
scn_import_list2_guest(){ IIIONLY || return 0	# the guest delivers Shoreside's whole Import/Export list (16 cars, gaCarsToCollectInCraigsGarages[1]): each collected on the host
	RUN -t 420 -d "host:import garage type 9 took model#16" -h "COOP_GOD=1 COOP_AUDIT=1 COOP_DROPMISSION=eight COOP_STEPS=+1000:tp:-1107,168,-100;~800:spawn:sentinel:-1107,162,180,57:street;~500:cue:1;~4000:tp:-1107,40,-100;~14000:tp:-1107,168,-100;~800:spawn:cheetah:-1107,162,180,57:street;~500:cue:2;~4000:tp:-1107,40,-100;~14000:tp:-1107,168,-100;~800:spawn:banshee:-1107,162,180,57:street;~500:cue:3;~4000:tp:-1107,40,-100;~14000:tp:-1107,168,-100;~800:spawn:idaho:-1107,162,180,57:street;~500:cue:4;~4000:tp:-1107,40,-100;~14000:tp:-1107,168,-100;~800:spawn:infernus:-1107,162,180,57:street;~500:cue:5;~4000:tp:-1107,40,-100;~14000:tp:-1107,168,-100;~800:spawn:taxi:-1107,162,180,57:street;~500:cue:6;~4000:tp:-1107,40,-100;~14000:tp:-1107,168,-100;~800:spawn:kuruma:-1107,162,180,57:street;~500:cue:7;~4000:tp:-1107,40,-100;~14000:tp:-1107,168,-100;~800:spawn:stretch:-1107,162,180,57:street;~500:cue:8;~4000:tp:-1107,40,-100;~14000:tp:-1107,168,-100;~800:spawn:peren:-1107,162,180,57:street;~500:cue:9;~4000:tp:-1107,40,-100;~14000:tp:-1107,168,-100;~800:spawn:stinger:-1107,162,180,57:street;~500:cue:10;~4000:tp:-1107,40,-100;~14000:tp:-1107,168,-100;~800:spawn:manana:-1107,162,180,57:street;~500:cue:11;~4000:tp:-1107,40,-100;~14000:tp:-1107,168,-100;~800:spawn:landstal:-1107,162,180,57:street;~500:cue:12;~4000:tp:-1107,40,-100;~14000:tp:-1107,168,-100;~800:spawn:stallion:-1107,162,180,57:street;~500:cue:13;~4000:tp:-1107,40,-100;~14000:tp:-1107,168,-100;~800:spawn:bfinject:-1107,162,180,57:street;~500:cue:14;~4000:tp:-1107,40,-100;~14000:tp:-1107,168,-100;~800:spawn:cabbie:-1107,162,180,57:street;~500:cue:15;~4000:tp:-1107,40,-100;~14000:tp:-1107,168,-100;~800:spawn:esperant:-1107,162,180,57:street;~500:cue:16;~4000:tp:-1107,40,-100" -g "COOP_GOD=1 COOP_NOFOLLOW=1 COOP_AUDIT=1 COOP_STEPS=@cue:1:tp:-1111,164,-100;~2500:enter;~3500:tp:-1107,153,57,180;~4000:tp:-1107,136,57,180;~3000:exit;~4000:tp:-1107,168,-100;@cue:2:tp:-1111,164,-100;~2500:enter;~3500:tp:-1107,153,57,180;~4000:tp:-1107,136,57,180;~3000:exit;~4000:tp:-1107,168,-100;@cue:3:tp:-1111,164,-100;~2500:enter;~3500:tp:-1107,153,57,180;~4000:tp:-1107,136,57,180;~3000:exit;~4000:tp:-1107,168,-100;@cue:4:tp:-1111,164,-100;~2500:enter;~3500:tp:-1107,153,57,180;~4000:tp:-1107,136,57,180;~3000:exit;~4000:tp:-1107,168,-100;@cue:5:tp:-1111,164,-100;~2500:enter;~3500:tp:-1107,153,57,180;~4000:tp:-1107,136,57,180;~3000:exit;~4000:tp:-1107,168,-100;@cue:6:tp:-1111,164,-100;~2500:enter;~3500:tp:-1107,153,57,180;~4000:tp:-1107,136,57,180;~3000:exit;~4000:tp:-1107,168,-100;@cue:7:tp:-1111,164,-100;~2500:enter;~3500:tp:-1107,153,57,180;~4000:tp:-1107,136,57,180;~3000:exit;~4000:tp:-1107,168,-100;@cue:8:tp:-1111,164,-100;~2500:enter;~3500:tp:-1107,153,57,180;~4000:tp:-1107,136,57,180;~3000:exit;~4000:tp:-1107,168,-100;@cue:9:tp:-1111,164,-100;~2500:enter;~3500:tp:-1107,153,57,180;~4000:tp:-1107,136,57,180;~3000:exit;~4000:tp:-1107,168,-100;@cue:10:tp:-1111,164,-100;~2500:enter;~3500:tp:-1107,153,57,180;~4000:tp:-1107,136,57,180;~3000:exit;~4000:tp:-1107,168,-100;@cue:11:tp:-1111,164,-100;~2500:enter;~3500:tp:-1107,153,57,180;~4000:tp:-1107,136,57,180;~3000:exit;~4000:tp:-1107,168,-100;@cue:12:tp:-1111,164,-100;~2500:enter;~3500:tp:-1107,153,57,180;~4000:tp:-1107,136,57,180;~3000:exit;~4000:tp:-1107,168,-100;@cue:13:tp:-1111,164,-100;~2500:enter;~3500:tp:-1107,153,57,180;~4000:tp:-1107,136,57,180;~3000:exit;~4000:tp:-1107,168,-100;@cue:14:tp:-1111,164,-100;~2500:enter;~3500:tp:-1107,153,57,180;~4000:tp:-1107,136,57,180;~3000:exit;~4000:tp:-1107,168,-100;@cue:15:tp:-1111,164,-100;~2500:enter;~3500:tp:-1107,153,57,180;~4000:tp:-1107,136,57,180;~3000:exit;~4000:tp:-1107,168,-100;@cue:16:tp:-1111,164,-100;~2500:enter;~3500:tp:-1107,153,57,180;~4000:tp:-1107,136,57,180;~3000:exit;~4000:tp:-1107,168,-100"
	EXPECT host "import garage type 9 took model [0-9]+" 16
	REJECT guest "DESYNC|CRASH"
}
scn_crane_guest(){ IIIONLY || return 0	# the guest leaves an ambulance under Portland's emergency-vehicle crane (pick-up area 1566..1577,-707..-687) with the host far away: the host's crane collects it
	RUN -t 120 -d "host:military crane collected model" -h "COOP_GOD=1 COOP_AUDIT=1 COOP_DROPMISSION=eight COOP_STEPS=+1000:tp:1560,-696,-100;~800:spawn:ambulan:1556,-696,90,12:street;~500:cue:1;~4000:tp:1300,-875,-100" -g "COOP_GOD=1 COOP_NOFOLLOW=1 COOP_AUDIT=1 COOP_STEPS=@cue:1:tp:1553,-700,-100;~2500:enter;~3500:tp:1571,-696,12.5,90;~4000:exit;~4000:tp:1540,-696,-100"
	EXPECT host "military crane collected model [0-9]+"
	REJECT guest "DESYNC|CRASH"
}
scn_iii_save_host(){ IIIONLY || return 0	# the host alone on the Portland safehouse's save spot: the visit's hold, fade, camera and door sound are the host's, the guest beside the house plays on
	local log="$root/$cgame/run/host$ASI_SLOT/coop-asi.log" screen=:$((97 + 2*${ASI_SLOT:-0}))
	rm -f "$log"	# the last run's: the wait below would see its line
	# the save menu is the engine's own, only a real key shuts it
	( for i in $(seq 90); do grep -aqs "the host is at a save point" "$log" && break; sleep 1; done; sleep 3
	for i in 1 2 3; do DISPLAY=$screen xdotool keydown Escape sleep 0.3 keyup Escape; sleep 1; done ) > /dev/null 2>&1 &
	RUN -t 45 -d "host:fade on the host's screen only" -h "COOP_AUDIT=1 COOP_DROPMISSION=eight COOP_SETGLOBAL=245:1 COOP_STEPS=+1000:tp:880,-306,9.5,270;~3000:tp:893,-306,9.5,270" -g "COOP_NOFOLLOW=1 COOP_TELEPORT=870,-306,9.5,270"
	EXPECT host "the host is at a save point, its hold, fade and camera are the host's alone"
	EXPECT host "fade on the host's screen only"
	REJECT guest "controls held by the host"
	REJECT guest "DESYNC|CRASH"
}
scn_usj_guest(){ IIIONLY || return 0	# the guest starts unique stunt jump 1 (Portland, the ramp at 940,-934) and passes both gates (946.5,-934,26.75: $779; 993.5,-933.75,21.75: $780) on the host's usj script and the jump counts (1 of 20); the fling's arc clears what a lower one touches at x 990, z 18.8 (the loop ends on any contact)
	RUN -t 60 -d 'host:unique jump found' -h "COOP_GOD=1 COOP_AUDIT=1 COOP_DROPMISSION=eight COOP_STAGELOG=779,780,781,782 COOP_STEPS=+1000:tp:925,-940,-100;~800:spawn:infernus:925,-934,270,15:street;~500:cue:1;~3000:tp:900,-960,-100" -g "COOP_GOD=1 COOP_NOFOLLOW=1 COOP_AUDIT=1 COOP_STEPS=@cue:1:tp:922,-938,-100;~2500:enter;~2500:inair:6000;~500:fling:940.4,-933.7,22:36,0,15"
	EXPECT host "usj: the player check at -?[0-9]+ passed for the guest"
	EXPECT host 'stage: \$779 = 1 at wall'
	EXPECT host 'stage: \$780 = 1 at wall'
	EXPECT host "stunt jump by the guest"
	EXPECT host 'unique jump found: 1 of 20'
	REJECT guest "DESYNC|CRASH"
}
scn_packages_all_guest(){ IIIONLY || return 0	# the guest takes all 100 hidden packages (positions from main.scm's CREATE_COLLECTABLE1), the host beside it: the host's PACKAGE script counts every one and gives the 100 reward
	RUN -t 460 -d "host:guest found hidden package 100 of 100" -h "COOP_GOD=1 COOP_AUDIT=1 COOP_DROPMISSION=eight COOP_STEPS=+4000:tp:1117.2,-1020.0,-100;~2500:tp:889.6,-788.0,-100;~2500:tp:1266.0,-611.2,-100;~2500:tp:1057.8,-967.1,-100;~2500:tp:954.1,-793.4,-100;~2500:tp:946.0,-718.9,-100;~2500:tp:910.1,-414.7,-100;~2500:tp:858.9,-442.5,-100;~2500:tp:939.1,-404.4,-100;~2500:tp:876.2,-171.5,-100;~2500:tp:1550.2,-174.4,-100;~2500:tp:1225.1,-127.1,-100;~2500:tp:765.6,137.0,-100;~2500:tp:1174.0,-101.8,-100;~2500:tp:1167.6,-191.5,-100;~2500:tp:1297.5,-247.5,-100;~2500:tp:1019.2,-219.6,-100;~2500:tp:1150.2,-250.0,-100;~2500:tp:1035.6,-423.7,-100;~2500:tp:1249.5,-854.1,-100;~2500:tp:1490.2,-1150.7,-100;~2500:tp:1030.9,-56.8,-100;~2500:tp:1477.7,-166.5,-100;~2500:tp:1132.2,-926.2,-100;~2500:tp:1218.5,-821.5,-100;~2500:tp:952.2,-199.9,-100;~2500:tp:991.2,-1143.1,-100;~2500:tp:1207.5,-908.8,-100;~2500:tp:1482.4,-811.4,-100;~2500:tp:1332.5,-365.5,-100;~2500:tp:944.6,-477.2,-100;~2500:tp:1317.9,-380.9,-100;~2500:tp:950.2,-1258.2,-100;~2500:tp:48.8,-530.2,-100;~2500:tp:426.4,-279.2,-100;~2500:tp:215.5,-1252.6,-100;~2500:tp:89.7,-352.2,-100;~2500:tp:132.9,243.7,-100;~2500:tp:61.4,36.2,-100;~2500:tp:80.1,-773.2,-100;~2500:tp:8.0,-1129.1,-100;~2500:tp:-122.7,-1386.9,-100;~2500:tp:-11.5,-1472.4,-100;~2500:tp:124.1,-1227.6,-100;~2500:tp:230.2,-1237.8,-100;~2500:tp:320.0,-1533.4,-100;~2500:tp:480.6,-1457.2,-100;~2500:tp:367.1,-1085.7,-100;~2500:tp:324.4,-483.8,-100;~2500:tp:334.2,-447.1,-100;~2500:tp:598.7,-795.0,-100;~2500:tp:516.2,-1027.8,-100;~2500:tp:186.1,-1259.5,-100;~2500:tp:260.8,-958.2,-100;~2500:tp:66.8,-566.5,-100;~2500:tp:-65.0,-1490.1,-100;~2500:tp:568.0,-231.4,-100;~2500:tp:-26.2,-1434.2,-100;~2500:tp:206.8,-0.5,-100;~2500:tp:235.1,-272.2,-100;~2500:tp:-6.1,-222.2,-100;~2500:tp:-57.2,-469.2,-100;~2500:tp:-258.7,-631.6,-100;~2500:tp:-47.2,-579.8,-100;~2500:tp:404.8,-1135.6,-100;~2500:tp:157.0,-1584.0,-100;~2500:tp:440.1,-340.4,-100;~2500:tp:363.1,-980.5,-100;~2500:tp:-209.8,-1487.6,-100;~2500:tp:-1181.1,-75.8,-100;~2500:tp:-1078.5,131.7,-100;~2500:tp:-1003.5,-13.0,-100;~2500:tp:-809.8,-184.9,-100;~2500:tp:-837.1,-209.4,-100;~2500:tp:-724.4,304.7,-100;~2500:tp:-666.1,308.6,-100;~2500:tp:-597.2,286.7,-100;~2500:tp:-317.6,320.1,-100;~2500:tp:-1209.1,562.8,-100;~2500:tp:-1119.9,605.4,-100;~2500:tp:-1086.4,471.2,-100;~2500:tp:-1196.1,325.2,-100;~2500:tp:-1204.2,347.9,-100;~2500:tp:-1199.9,-166.9,-100;~2500:tp:-1183.2,-7.7,-100;~2500:tp:-194.9,328.8,-100;~2500:tp:-741.2,142.0,-100;~2500:tp:-685.9,-182.1,-100;~2500:tp:-736.4,-807.0,-100;~2500:tp:-477.9,-44.9,-100;~2500:tp:-620.9,67.6,-100;~2500:tp:-534.8,10.7,-100;~2500:tp:-1020.6,-573.4,-100;~2500:tp:-530.0,-1046.6,-100;~2500:tp:-1544.4,-905.8,-100;~2500:tp:-1315.0,-624.7,-100;~2500:tp:-725.4,-745.4,-100;~2500:tp:-1266.7,-776.0,-100;~2500:tp:-1482.7,-1097.2,-100;~2500:tp:-825.8,-469.2,-100" -g "COOP_GOD=1 COOP_NOFOLLOW=1 COOP_STEPS=+5000:tp:1105.2,-1020.0,24.6;~2500:tp:877.6,-788.0,27.1;~2500:tp:1254.0,-611.2,22.2;~2500:tp:1045.8,-967.1,15.5;~2500:tp:942.1,-793.4,14.4;~2500:tp:934.0,-718.9,14.2;~2500:tp:898.1,-414.7,26.0;~2500:tp:846.9,-442.5,22.7;~2500:tp:927.1,-404.4,28.6;~2500:tp:864.2,-171.5,3.0;~2500:tp:1538.2,-174.4,18.7;~2500:tp:1213.1,-127.1,14.6;~2500:tp:753.6,137.0,3.0;~2500:tp:1162.0,-101.8,11.5;~2500:tp:1155.6,-191.5,13.9;~2500:tp:1285.5,-247.5,41.9;~2500:tp:1007.2,-219.6,6.2;~2500:tp:1138.2,-250.0,23.8;~2500:tp:1023.6,-423.7,14.4;~2500:tp:1237.5,-854.1,20.1;~2500:tp:1478.2,-1150.7,11.5;~2500:tp:1018.9,-56.8,20.5;~2500:tp:1465.7,-166.5,55.0;~2500:tp:1120.2,-926.2,15.5;~2500:tp:1206.5,-821.5,14.5;~2500:tp:940.2,-199.9,4.5;~2500:tp:979.2,-1143.1,12.6;~2500:tp:1195.5,-908.8,14.4;~2500:tp:1470.4,-811.4,21.9;~2500:tp:1320.5,-365.5,14.7;~2500:tp:932.6,-477.2,-11.2;~2500:tp:1305.9,-380.9,39.0;~2500:tp:938.2,-1258.2,3.0;~2500:tp:36.8,-530.2,25.5;~2500:tp:414.4,-279.2,23.1;~2500:tp:203.5,-1252.6,58.8;~2500:tp:77.7,-352.2,15.6;~2500:tp:120.9,243.7,10.9;~2500:tp:49.4,36.2,16.2;~2500:tp:68.1,-773.2,22.2;~2500:tp:-4.0,-1129.1,25.5;~2500:tp:-134.7,-1386.9,25.7;~2500:tp:-23.5,-1472.4,19.2;~2500:tp:112.1,-1227.6,25.5;~2500:tp:218.2,-1237.8,19.9;~2500:tp:308.0,-1533.4,23.1;~2500:tp:468.6,-1457.2,43.8;~2500:tp:355.1,-1085.7,25.4;~2500:tp:312.4,-483.8,28.5;~2500:tp:322.2,-447.1,22.9;~2500:tp:586.7,-795.0,1.1;~2500:tp:504.2,-1027.8,1.2;~2500:tp:174.1,-1259.5,31.6;~2500:tp:248.8,-958.2,25.5;~2500:tp:54.8,-566.5,25.6;~2500:tp:-77.0,-1490.1,25.5;~2500:tp:556.0,-231.4,22.2;~2500:tp:-38.2,-1434.2,31.2;~2500:tp:194.8,-0.5,19.2;~2500:tp:223.1,-272.2,15.6;~2500:tp:-18.1,-222.2,29.2;~2500:tp:-69.2,-469.2,15.6;~2500:tp:-270.7,-631.6,71.8;~2500:tp:-59.2,-579.8,15.4;~2500:tp:392.8,-1135.6,15.4;~2500:tp:145.0,-1584.0,30.2;~2500:tp:428.1,-340.4,15.7;~2500:tp:351.1,-980.5,32.6;~2500:tp:-221.8,-1487.6,5.2;~2500:tp:-1193.1,-75.8,46.9;~2500:tp:-1090.5,131.7,58.2;~2500:tp:-1015.5,-13.0,48.6;~2500:tp:-821.8,-184.9,33.2;~2500:tp:-849.1,-209.4,41.2;~2500:tp:-736.4,304.7,53.6;~2500:tp:-678.1,308.6,59.2;~2500:tp:-609.2,286.7,64.6;~2500:tp:-329.6,320.1,60.2;~2500:tp:-1221.1,562.8,68.1;~2500:tp:-1131.9,605.4,68.1;~2500:tp:-1098.4,471.2,35.0;~2500:tp:-1208.1,325.2,2.9;~2500:tp:-1216.2,347.9,29.9;~2500:tp:-1211.9,-166.9,58.2;~2500:tp:-1195.2,-7.7,59.2;~2500:tp:-206.9,328.8,2.9;~2500:tp:-753.2,142.0,9.6;~2500:tp:-697.9,-182.1,8.7;~2500:tp:-748.4,-807.0,-14.1;~2500:tp:-489.9,-44.9,3.2;~2500:tp:-632.9,67.6,18.2;~2500:tp:-546.8,10.7,3.4;~2500:tp:-1032.6,-573.4,10.4;~2500:tp:-542.0,-1046.6,2.9;~2500:tp:-1556.4,-905.8,14.0;~2500:tp:-1327.0,-624.7,8.5;~2500:tp:-737.4,-745.4,9.2;~2500:tp:-1278.7,-776.0,10.6;~2500:tp:-1494.7,-1097.2,2.9;~2500:tp:-837.8,-469.2,10.2"
	EXPECT host "guest found hidden package 100 of 100"
	REJECT guest "DESYNC|CRASH"
}
scn_package_airport_guest(){ IIIONLY || return 0	# the hidden package at -1327,-624.7,11 (Shoreside, under a 12.5 m deck: a teleport above it lands on the deck) taken by the guest
	RUN -t 40 -d "host:guest found hidden package" -h "COOP_GOD=1 COOP_AUDIT=1 COOP_DROPMISSION=eight COOP_STEPS=+3000:tp:-1315,-624.7,-100" -g "COOP_GOD=1 COOP_NOFOLLOW=1 COOP_STEPS=+5000:tp:-1327.0,-624.7,8.5;~3000:say:waited"
	EXPECT host "guest found hidden package 1 of 100"
}
scn_fish_gate_guest_companions(){ IIIONLY || return 0	# Triads and Tribulations: Toni's two men follow the host, the guest alone drives a Triad fish van up to the fish factory gate: the gate script (main.scm FSH_GTE) counts the guest and slides it open. The "guest counts for no locate while the mission's peds are with the host" rule is the mission script's own (a stream, 0.6.0: the gate stayed shut)
	RUN -t 90 -d "host:test: global .1093 = [01]" -h "COOP_GOD=1 COOP_STEPS=+500:launch:33;~45000:spawn:bellyup:1021.5,-1104.3,0,12.3;~500:cue:1;~16000:logglobal:1093,1094 COOP_AUDIT=1" -g "COOP_GOD=1 COOP_NOFOLLOW=1 COOP_AUDIT=1 COOP_STEPS=@cue:1:tp:1022,-1112,13;~2500:enter"
	EXPECT host "locates: the guest does not count while .* rides with the host"	# the rule is on for the mission
	EXPECT host "fsh_gte: the player check at -?[0-9]+ passed for the guest"
	EXPECT host "test: global .1093 = 1"	# the gate opened
}
scn_flame_guest_street(){ IIIONLY || return 0	# the guest really fires its flamethrower at street peds (walking, then fleeing): they burn and die on the host (hand test 2026-12-05: the guest's flamer hurt nobody)
	RUN -t 50 -d "host:test: step burns" -h "COOP_STEPS=+1500:spawnped:male01:6:1304,-868:random;+16000:burns" -g "COOP_STEPS=+8000:arm:flame;~1500:fire:150:ped;~2500:fire:150:ped;~2500:fire:150:ped;~2500:fire:150:ped;~2500:fire:150:ped;~2500:fire:150:ped"
	EXPECT host "guest hit applied to ped .*weapon 9"
	REJECT host "the guest's flames on ped .* did not take"
	EXPECT host "test: step burns: .* [1-9][0-9]* dead"
}
scn_passenger_with_host_npc2(){ IIIONLY || return 0;	# 8-Ball in the left rear seat, the guest comes from the left: it must take another seat, not 8-Ball's
	RUN -t 75 -h "COOP_SPAWNCAR=+0 COOP_SPAWNAT=1300,-868,15,0 COOP_SPAWNMODEL=kuruma COOP_SPAWNNPC=2 COOP_HOSTWALK=+2500" -g "COOP_TELEPORT=1296,-866,15,270 COOP_REALENTER=+8000 COOP_KEY=1 COOP_KEYSIDE=here COOP_PEDCARLOG=1"
	EXPECT host "guest took seat [13] of vehicle"
	EXPECT guest "player seated at wall"
	REJECT host "guest took seat 2 of vehicle|guest left vehicle|pulled out"
	REJECT guest "player out at wall|DESYNC|pulled out"
}
scn_pop_islands_apart(){ IIIONLY || return 0	# GTA III: the host on a Portland street, the guest on a Staunton street
	RUN -t 90 -h "COOP_QUIET=0 COOP_GOTO=shop COOP_POPLOG=1" -g "COOP_QUIET=0 COOP_NOFOLLOW=1 COOP_STEPS=+3000:tp:296,-271,17"
	EXPECT host "$POP_BOTH [0-9]{3,4} m apart, linked 1" 3
	REJECT host "CRASH|DESYNC"; REJECT guest "CRASH|DESYNC"
}
scn_cheats_shared(){ IIIONLY || return 0	# GTA III: a cheat either player types runs in both games; the tank is the host's, beside whoever typed it
	RUN -t 60 -d "host:cheat car beside the guest;guest:the other player's cheat runs here" -h "COOP_STEPS=+9000:cheat:GUNSGUNSGUNS" -g "COOP_STEPS=+4000:cheat:GESUNDHEIT;~2000:cheat:GIVEUSATANK"
	EXPECT guest "my cheat goes to the other player" 2
	EXPECT host "the other player's cheat runs here" 2
	EXPECT host "cheat car beside the guest"
	EXPECT guest "the other player's cheat runs here"
	EXPECT host "my cheat goes to the other player"
}
scn_rc_bandit_both(){ IIIONLY || return 0	# the script gives the host an RC Bandit (RC Toyz, Toyminator): the guest gets its own and drives it on its game; both drive off, each sees the other's move (the host's copy of the guest's is placed from its state)
	RUN -f -t 60 -d "host:test: RC car [0-9]+ at .* moved (1[0-9]|[2-9][0-9])\\.[0-9] m#2;guest:test: RC car [0-9]+ at .* moved (1[0-9]|[2-9][0-9])\\.[0-9] m#2" -h "COOP_GOTO=runway COOP_RCGIVE=+4000 COOP_RCFLY=+4500 COOP_AUDIT=1" -g "COOP_GOTO=runway,6,-3 COOP_RCFLY=+4500 COOP_AUDIT=1"
	EXPECT host "RC car [0-9]+ made for the guest at"
	EXPECT guest "script gave me an RC car"
	EXPECT host "owner: car [0-9]+ \\(model [0-9]+, made by 2\\) -> guest \\(requested\\)"
	EXPECT guest "my RC car: [0-9]+"
	EXPECT host "test: RC car [0-9]+ \\(mine\\) at .* moved (1[0-9]|[2-9][0-9])\\.[0-9] m"
	EXPECT guest "test: RC car [0-9]+ \\(mine\\) at .* moved (1[0-9]|[2-9][0-9])\\.[0-9] m"
	EXPECT host "test: RC car [0-9]+ at .* moved (1[0-9]|[2-9][0-9])\\.[0-9] m"	# the guest's, placed from its state
	EXPECT guest "test: RC car [0-9]+ at .* moved (1[0-9]|[2-9][0-9])\\.[0-9] m"	# the host's mirror
	REJECT host "refused to the guest|went silent|made for the guest: removed"
	REJECT guest "did not grant|is gone|never came"
}
scn_rc_bandit_host_again(){ IIIONLY || return 0	# the guest drives off, the host blows its RC Bandit up (4 m away its blast wrecks the guest's too) and the script gives it another: the guest keeps the one it drives; the script's BLOW_UP_RC_BUGGY then ends both (the guest's blows up on its game, the host removes its copy)
	RUN -f -t 70 -d "host:RC car [0-9]+ made for the guest: removed;guest:the script's RC cars are over: mine blows up" -h "COOP_GOTO=runway COOP_RCGIVE=+4000 COOP_RCGIVE_N=2 COOP_RCFLY=+4500 COOP_RCFLYMS=0 COOP_RCFIRE=3000 COOP_RCENDS=12000 COOP_AUDIT=1" -g "COOP_GOTO=runway,6,-3 COOP_RCFLY=+4500 COOP_AUDIT=1"
	EXPECT host "test: the host's RC car given \\(2\\)"
	EXPECT host "the host has a new RC car: the guest still drives its own"
	EXPECT guest "my RC car: [0-9]+"
	EXPECT host "the script's RC cars are over: the guest's goes too"
	EXPECT guest "the script's RC cars are over: mine blows up"
	EXPECT host "owned car [0-9]+ blew up on the guest: blowing up the copy"
	EXPECT host "RC car [0-9]+ made for the guest: removed"
	REJECT host "a new one is made"
	REJECT guest "never came|did not grant"
}
scn_rc_bandit_guest_again(){ IIIONLY || return 0	# the guest blows its RC Bandit up with its fire button: the blast and the wreck reach the host, and in an RC Toyz mission (COOP_RCREGEN stands for RC1..RC4) the host makes it a new one 2 s later, which it drives again; the host keeps its own all along
	RUN -f -t 70 -d "guest:my RC car: [0-9]+#2;host:test: RC car [0-9]+ at .* moved (1[0-9]|[2-9][0-9])\\.[0-9] m" -h "COOP_GOTO=runway COOP_RCGIVE=+4000 COOP_RCREGEN=1 COOP_AUDIT=1 COOP_RCFLY=+4500 COOP_RCFLYMS=0" -g "COOP_GOTO=runway,6,-3 COOP_RCFLY=+4500 COOP_RCFIRE=3500 COOP_AUDIT=1"
	EXPECT guest "my RC car [0-9]+ is gone \\(blown up\\)"
	EXPECT host "owned car [0-9]+ blew up on the guest: blowing up the copy"
	EXPECT host "RC car [0-9]+ made for the guest: removed \\(blown up\\)"
	EXPECT host "RC car [0-9]+ made for the guest at" 2
	EXPECT guest "my RC car: [0-9]+" 2
	REJECT host "test: the host's RC car given \\(2\\)|the script's RC cars are over"
	REJECT guest "never came|did not grant"
}
scn_rc_bandit_owed(){ IIIONLY || return 0	# Toyminator's count: the host is given a second RC Bandit while the guest still drives its first; when the guest blows that up it gets the one it is owed
	RUN -f -t 70 -d "guest:my RC car: [0-9]+#2" -h "COOP_GOTO=runway COOP_RCGIVE=+4000 COOP_RCGIVE_N=2 COOP_RCFLY=+4500 COOP_RCFLYMS=0 COOP_RCFIRE=3000 COOP_AUDIT=1" -g "COOP_GOTO=runway,6,-3 COOP_RCFLY=+4500 COOP_RCFIRE=7000 COOP_AUDIT=1"
	EXPECT host "the guest still drives its own \\([0-9]+\\), 1 more to come"
	EXPECT host "RC car [0-9]+ made for the guest at" 2
	EXPECT guest "my RC car: [0-9]+" 2
	EXPECT guest "my RC car [0-9]+ is gone \\(blown up\\)"
	REJECT guest "never came|did not grant"
}
scn_rc_toyz_guest(){ IIIONLY || return 0	# the real RC Toyz script (RC1, Diablo Destruction) with the host in a car at Hepburn Heights: the script's own give makes the guest's RC Bandit, the guest drives and blows it up, and gets the next one 2 s later as the host does from the script
	RUN -f -t 90 -d "guest:my RC car: [0-9]+#2" -h "COOP_GOD=1 COOP_AUDIT=1 COOP_STEPS=+1000:tp:1019,-120,10;~1500:spawn:kuruma;~1000:enter;~1500:launch:3 COOP_RCFLY=+1000 COOP_RCFLYMS=0" -g "COOP_GOD=1 COOP_AUDIT=1 COOP_NOFOLLOW=1 COOP_RCFLY=+1000 COOP_RCFIRE=4000"
	EXPECT host "RC car [0-9]+ made for the guest at 10[0-9][0-9]\\.[0-9] -1[0-9][0-9]\\.[0-9]" 2
	EXPECT guest "my RC car: [0-9]+" 2
	EXPECT guest "my RC car [0-9]+ is gone \\(blown up\\)"
	EXPECT host "owned car [0-9]+ blew up on the guest: blowing up the copy"
	EXPECT host "test: RC car [0-9]+ \\(mine\\) at"
	EXPECT host "guest's explosion type [0-9]+ shown"
	REJECT guest "explosion here: type [0-9]+ at .*, culprit none"	# the blast of the host's copy of my RC car: one blast, mine
	REJECT host "the script's RC cars are over|mission failed"
	REJECT guest "never came|did not grant"
}
scn_mission_start_guest_fade(){ IIIONLY || return 0	# the guest alone on JM1's contact: the trigger's fade runs (both screens fade out) before the mission loads
	RUN -t 60 -d "host:mission launch, screen fade status" -h "COOP_STEPS=+500:launch:-1;~300:setglobal:208:0;~0:setglobal:254:0;~0:clock:12:0;~0:startscript:42920;~2000:cue:1" -g "COOP_NOFOLLOW=1 COOP_STEPS=+1500:tp:1196,-870,15;@cue:1:tp:1191.69,-870,15"
	EXPECT host "mission 24 started by the guest"
	EXPECT host "jm1 *: mission launch, screen fade status 2|: mission launch, screen fade status 2"
}
scn_paramedic_partner_car_gone(){ IIIONLY || return 0	# the guest's ambulance carries a patient and is deleted: the patient's block runs with the owner's ambulance (a dead handle crashed the host)
	RUN -t 120 -d "host:the guest's ambulance is gone" -h "COOP_GOTO=runway COOP_SPAWNCAR=+500 COOP_SPAWNMODEL=ambulan COOP_SPAWNHEADING=270 COOP_SPAWNAT2=-1228,-985,11,270 COOP_SPAWNMODEL2=ambulan COOP_STEPS=+500:launch:-1;+3000:enter COOP_MISSIONKEY=+6000 COOP_DELETEGUESTCAR=+14500" -g "COOP_GOTO=runway,150,5 COOP_ENTERCAR=+2500 COOP_PARAFETCH=+12000"
	EXPECT host "ambulance: patient [0-9]+ carried by the guest"
	EXPECT host "ambulance: the guest's ambulance is gone: patient [0-9]+ is the owner's again"
	REJECT host "CRASH"
}
scn_carpark_guest(){	# the guest alone on Staunton's multistorey car park: its script asks the guest alone (no fill-and-clear every pass, no 0 car density)
	IIIONLY || return 0
	RUN -t 60 -d "host:C_CARP: car density 0.0 not set" -h "COOP_GOTO=shop COOP_STEPS=+500:launch:-1;~300:startscript:85111" -g "COOP_NOFOLLOW=1 COOP_STEPS=+3000:tp:286,-545,26"
	EXPECT host "C_CARP: car density 0.0 not set, the guest is the car park's player"
}
scn_mayhem_guest(){	# Multistorey Mayhem started by the guest in a Stallion at the car park's entrance: it runs with the guest as the player
	IIIONLY || return 0
	RUN -t 60 -d "host:side mission 10 started" -h "COOP_GOTO=shop COOP_STEPS=+500:launch:-1;~300:setglobal:207:0;~0:startscript:37981;~0:startscript:85111 COOP_SPAWNCAR=+4000 COOP_SPAWNMODEL=129 COOP_SPAWNAT=252,-540,27,0" -g "COOP_NOFOLLOW=1 COOP_STEPS=+3000:tp:255,-540,27 COOP_ENTERCAR=+7000 COOP_ENTERMODEL=stallion"
	EXPECT host "side mission 10 started by the guest"
	REJECT host "M_FAIL from mayhem"
}

# --- story missions 11-61 (JM6 ... CAT2): one file per mission in tools/missions/<key>.sh, mission_run and COOP_STEPS as in core/tools/scenarios.sh
for _f in "$(dirname "${BASH_SOURCE[0]}")"/missions/*.sh; do [ -e "$_f" ] && source "$_f"; done; unset _f
# --- the GTA III sync-gap scenarios
for _f in "$(dirname "${BASH_SOURCE[0]}")"/iiisync/[a-z].sh; do [ -e "$_f" ] && source "$_f"; done; unset _f
# a linked guest writes no game save and loads no saved game, whoever asks: here as another mod would, through the exe's save function
# and by setting the menu's load flags; the link stays up, and no save file appears in the guest's User Files
scn_iii_guest_no_save(){ IIIONLY || return 0
	RUN -t 50 -d "guest:test: still_linked" -h "COOP_GOTO=flat" \
		-g "COOP_GOTO=flat,-2,7 COOP_GUESTSAVE=+2000,7 COOP_GUESTLOADFLAGS=+6000,1 COOP_STEPS=+10000:say:still_linked"
	EXPECT guest "test: guest's save in slot 7 asked of the exe: not saved"
	EXPECT guest "guest: a game save in slot 7 refused while linked \(asked by "
	EXPECT guest "test: guest's load flags set for slot 1"
	EXPECT guest "guest: loading the saved game in slot 1 refused while linked \(asked by the menu's load flags"
	EXPECT guest "test: still_linked"
	REJECT host "link lost"
	REJECT guest "link lost"
	local f="$root/$SANDBOX/wine-join$ASI_SLOT/drive_c/users/$USER/Documents/$USERFILES/GTA3sf7.b"
	[ ! -e "$f" ] || FAIL "guest: a save file was written: $f"
}
