# tools/iiisync/m.sh: GTA III scenarios for sync gaps found after the first ports: passengers past the third (NpcCrew), seated speech, speech and the look of
# what the guest owns, the ownership items left (ram star, street cops per player, a wounded ped's health), law models kept loading for a
# guest without stars and the ambient planes on the synced clock. Each is IIIONLY (III models and spots: flat is the harbour yard, host
# 1300,-875 facing north, guest 1304,-868). New steps: fillcar, seatsay, lawcar (host), ownsay, owndent (guest) in cooptest.inc,
# hurtped:..:street there too, jets in cooptest_game.inc.

scn_iii_coach_back_row(){ IIIONLY || return 0	# a coach with all eight passenger seats filled by the host: the guest's copy seats all eight (NpcVeh carries four seats, the crew entry the rest)
	RUN -t 45 -d "guest:seated in car [0-9]+ seat 8" -h "COOP_STEPS=+3000:spawn:coach:1300,-860;~2000:fillcar:v=coach:m=male01"
	EXPECT host "test: step fillcar: 8 ped\\(s\\) seated in car [0-9]+ \\(model [0-9]+, 8 passenger seats\\)"
	EXPECT guest "mirror ped [0-9]+ model [0-9]+ seated in car [0-9]+ seat [1-3] "
	EXPECT guest "mirror ped [0-9]+ model [0-9]+ seated in car [0-9]+ seat [4-8] "
	EXPECT guest "mirror ped [0-9]+ model [0-9]+ seated in car [0-9]+ seat 8 "
}
scn_iii_seated_speech(){ IIIONLY || return 0	# peds seated in a host car say a line: the guest's copies say it too (the crew entry's sounds; the ped list never carries a seated ped)
	RUN -t 45 -d "guest:mirror ped [0-9]+ says [0-9]+ in car [0-9]+ seat [4-8]" -h "COOP_STEPS=+3000:spawn:coach:1300,-860;~2000:fillcar:v=coach:m=male01;~3000:seatsay:v=coach;~3000:seatsay:v=coach"
	EXPECT host "test: step seatsay: 8 seated ped\\(s\\) of car [0-9]+ say a line"
	EXPECT guest "mirror ped [0-9]+ says [0-9]+ in car [0-9]+ seat [1-3]"
	EXPECT guest "mirror ped [0-9]+ says [0-9]+ in car [0-9]+ seat [4-8]"
}
scn_iii_owned_ped_speech(){ IIIONLY || return 0	# a ped the guest owns says a line on the guest's engine: the host's copy says it (SendOwned's NpcPed.sound)
	RUN -t 40 -d "host:owned ped [0-9]+ says [0-9]+ \\(from the guest\\)" -h "COOP_SPAWNPED=+1000" -g "COOP_OWNPED=+4000 COOP_OWNHOLD=1 COOP_STEPS=+5500:ownsay;~1500:ownsay"
	EXPECT guest "test: step ownsay: [1-9] owned ped\\(s\\) say a line"
	EXPECT host "owned ped [0-9]+ says [0-9]+ \\(from the guest\\)"
}
scn_iii_owned_car_dents(){ IIIONLY || return 0	# a parked car the guest owns gets dented and its lights broken on the guest: the host's copy shows the same damage record (SendOwnedDamage)
	RUN -t 40 -d "host:owned car [0-9]+: damage from the guest" -h "COOP_SPAWNCAR=+0 COOP_SPAWNRANDOM=1" -g "COOP_OWNCAR=+4000 COOP_STEPS=+5500:owndent"
	EXPECT guest "test: owning car"
	EXPECT guest "test: step owndent: owned car [0-9]+ dented, lights 0+5 panels 0+100011"
	EXPECT host "owned car [0-9]+: damage from the guest, panels 0+100011 lights 0+5 "
}
scn_iii_ram_cop_car_guest(){ IIIONLY || return 0	# the guest rams a police car (a traffic one the host marked bIsLawEnforcer): the guest gets a star, as the host does for ramming one
	RUN -t 50 -d "host:police car [0-9]+ rammed by the guest's car" -h "COOP_GOTO=runway,0,30 COOP_SPAWNCAR=+500 COOP_SPAWNAT=-1373,-985,11 COOP_SPAWNHEADING=270 COOP_SPAWNAT2=-1328,-985,11,270 COOP_SPAWNMODEL=stallion COOP_SPAWNMODEL2=police COOP_SPAWNRANDOM=1 COOP_STEPS=+2000:lawcar:v=police" -g "COOP_GOTO=runway,0,7 COOP_ENTERCAR=+3500 COOP_DRIVE=1 COOP_DRIVESTEER=0 COOP_DRIVEFROM=+8000"
	EXPECT host "test: step lawcar: car [0-9]+ is a police car"
	EXPECT host "the guest's car hit it, impulse [0-9]+"
	EXPECT host "police car [0-9]+ rammed by the guest's car \\(impulse [0-9]+"
}
scn_iii_street_cops_apart(){ IIIONLY || return 0	# the guest at four stars on a Staunton street, the clean host 850 m off: street cops are counted per player (CCoop::CopCount), and they bring the guest down
	RUN -t 90 -d "host:street cops for the guest: [0-9]+ of the world's [0-9]+;host:guest (busted|died)" -h "COOP_DROPMISSION=eight COOP_QUIET=0 COOP_GOTO=shop COOP_GUESTWANTED=+2000 COOP_GUESTWANTEDLEVEL=4 COOP_KEEPWANTED=1" -g "COOP_QUIET=0 COOP_TELEPORT=250,-290,20,180 COOP_TELEPORT_AT=entered COOP_KEEPWANTED=1"
	EXPECT host "street cops for the guest: [0-9]+ of the world's [0-9]+ \\(the players apart\\)"
	EXPECT host "guest (busted|died)"
}
scn_iii_owned_ped_wounded(){ IIIONLY || return 0	# the host shoots a street ped to 60 health, then the guest takes it over: the guest's engine runs it wounded, not at 100
	RUN -t 40 -d "guest:owner: I take ped" -h "COOP_SPAWNPED=+1000 COOP_STEPS=+2500:hurtped:40:street" -g "COOP_OWNPED=+5000 COOP_OWNHOLD=1"
	EXPECT host "test: step hurtped: ped [0-9]+ model [0-9]+ health now [1-9][0-9]$"
	EXPECT guest "owner: I take ped [0-9]+ \\(model [a-z0-9]+\\), health [1-9][0-9]$"
}
scn_iii_law_model_guest(){ IIIONLY || return 0	# an FBI agent beside the guest, no stars on either side: the guest's streaming keeps the FBI model loading for the copy (CCoop::MirrorWantsModel)
	RUN -t 40 -d "guest:a copy waits for ped model 3: kept loading" -h "COOP_STEPS=+4000:spawnped:fbi"
	EXPECT host "test: step spawnped: model 3 spawned"
	EXPECT guest "a copy waits for ped model 3: kept loading"
}
scn_iii_jets_synced(){ IIIONLY || return 0	# the airport's jumbos and the high cruisers fly off CCoop::SyncedMs on both games: each lists its planes with the synced clock (compare the positions at the same clock by eye)
	RUN -t 30 -d "guest:jets: guest plane 0 #2;host:jets: host plane 0 #2" -h "COOP_STEPS=+4000:jets;~6000:jets" -g "COOP_STEPS=+4000:jets;~6000:jets"
	EXPECT host "jets: host plane [0-9]+ model [0-9]+ at .*synced ms [0-9]+" 2
	EXPECT guest "jets: guest plane [0-9]+ model [0-9]+ at .*synced ms [0-9]+" 2
}
