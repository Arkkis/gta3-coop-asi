# GTA III sync gaps, vehicles: scenarios in the style of tools/scenarios.sh (sourced by asi-scn.sh beside it)

scn_iii_traffic_lights_synced(){	# the traffic lights' phase runs off the shared clock (CCoop::SyncedMs): each change of the host's car lights comes on the guest within 400 ms, same colour
	RUN -t 60 -h "COOP_LIGHTLOG=1" -g "COOP_LIGHTLOG=1"
	EXPECT host "test: car lights 1 now [0-9]+ at wall" 3
	EXPECT guest "test: car lights 1 now [0-9]+ at wall" 3
	local r; r=$(awk -v H="$(LOG host)" -v G="$(LOG guest)" 'BEGIN{
		while((getline l < G) > 0) if(l ~ /test: car lights 1 now [0-9]+ at wall/){ split(l, a, /now | at wall /); gn++; gv[gn] = a[2] + 0; gw[gn] = a[3] + 0 }
		while((getline l < H) > 0) if(l ~ /test: car lights 1 now [0-9]+ at wall/){ split(l, a, /now | at wall /); v = a[2] + 0; w = a[3] + 0
			if(!gn || w < gw[1] + 500 || w > gw[gn] - 500) continue; n++; hit = 0
			for(i = 1; i <= gn; i++){ d = gw[i] - w; if(d < 0) d = -d; if(gv[i] == v && d <= 400) hit = 1 }
			if(!hit){ bad++; miss = miss " " v "@" w } }
		printf "%d %d%s\n", n, bad, miss }')
	local n=${r%% *} rest=${r#* }; local bad=${rest%% *}
	if [ "${n:-0}" -ge 2 ] && [ "${bad:-1}" = 0 ]; then echo "  ok   the guest's lights change with the host's ($n changes)"; else echo "  FAIL lights out of step: $n host changes compared, unmatched: ${rest#* }"; fails=$((fails+1)); fi
}

scn_iii_proofcar_guest(){	# a mission proofs its car before anybody is in (Van Heist's Securicar): the guest taking the wheel gets the proofs, strong and only-by-player on its own copy; SET_CAR_HEAVY and SWITCH_CAR_SIREN reach it after
	RUN -t 50 -d "guest:script car flag 14 value 1" -h "COOP_GOTO=runway COOP_SPAWNCAR=+500 COOP_SPAWNHEADING=270 COOP_PROOFCAR=+1500" -g "COOP_GOTO=runway,0,7 COOP_ENTERCAR=+3500"
	EXPECT host "test: the spawned car is proofed before the guest is in"
	EXPECT host "script car state [0-9]+ of vehicle [0-9]+ sent to the guest: the guest took its wheel"
	EXPECT guest "script car state [0-9]+ for the car the guest drives \\(proofs 11001 strong 1 only by player 1\\)"
	EXPECT guest "script car flag 8 value 1 for the car the guest drives"
	EXPECT guest "script car flag 14 value 1 for the car the guest drives"
	REJECT guest "script car state [0-9]+ for vehicle [0-9]+: I drive no car now"
}

scn_iii_keys_passenger_guest(){	# the guest rides in the host's Yardie Lobo and presses its horn key: its copy of the host's car takes neither the horn and siren nor the hydraulics from it
	RUN -t 50 -d "guest:my horn key is not vehicle [0-9]+'s hydraulics" -h "COOP_SPAWNCAR=+0 COOP_SPAWNMODEL=yardie COOP_SPAWNAT=1300,-868,15,0 COOP_HOSTWALK=+2500 COOP_FREECONTROLS=1" -g "COOP_ENTERCAR=+6000 COOP_SEAT=1 COOP_HORN=+10000 COOP_HORNHOLD=1"
	EXPECT guest "my horn key is not vehicle [0-9]+'s horn: the other player drives it"
	EXPECT guest "my horn key is not vehicle [0-9]+'s hydraulics: the other player drives it"
	REJECT host "my horn key is not vehicle"
}

scn_iii_own_car_lids_guest(){	# the host pops the boot of its copy of the car the guest drives: the guest's own car keeps its lids (its game swings them)
	RUN -t 50 -d "guest:my car [0-9]+ keeps its own lids" -h "COOP_GOTO=runway COOP_SPAWNCAR=+500 COOP_SPAWNHEADING=270 COOP_STEPS=+9000:lid:boot:0.8" -g "COOP_GOTO=runway,0,7 COOP_ENTERCAR=+3500"
	EXPECT host "test: step lid: boot of the nearest car"
	EXPECT guest "my car [0-9]+ keeps its own lids: bonnet -?[0-9.]+ boot -?0\\.[0-4][0-9] here, the host's copy [0-9.]+ 0\\.[5-9]"
}

scn_iii_train_host_away(){	# the guest rides the El-train while the host is at the airport (its camera off Portland): the host's carriage runs, and its avatar rides it
	RUN -t 150 -d "host:train log: .*avatar's at#10" -h "COOP_GOTO=runway COOP_TRAINLOG=1" -g "COOP_TRAINRIDE=+500 COOP_TRAINLOG=1"
	EXPECT guest "test: riding train"
	EXPECT host "el-train runs for the other player \\(this camera is off Portland\\)"
	EXPECT host "train log: .*avatar's at" 5
	MEDIAN host "avatar [a-z ]+ train [0-9]+, ([0-9.]+) m from the other player's" le 5
}
