# GTA III sync gaps: the guest's garage cameras and an adrenaline pill taken in a car:
# scenarios in the style of tools/scenarios.sh (sourced by asi-scn.sh beside it)

scn_iii_garage_camera_guest(){ IIIONLY || return 0	# the guest drives into the Pay 'n' Spray: its own camera gets the garage's special camera (CGarage::UpdateCamera on its copy, CCoop::GarageCameras), as a solo player's does; the host's NO_SPECIAL_CAMERA flags reach it (event 200)
	RUN -t 70 -d "guest:garage camera: my player is in garage [0-9]+;guest:garage [0-9]+ state 3 -> 4" -h "COOP_SPAWNCAR=+0 COOP_SPAWNAT=1300,-868,15,0 COOP_GARAGETEST=+6000" -g "COOP_ENTERCAR=+2500 COOP_GIVEMONEY=5000 COOP_GIVEMONEY_AT=+1000 COOP_AUDIT=1"
	EXPECT host "garages that leave the camera to the player: [0-9a-f]+, sent to the guest"	# at the guest's entry
	EXPECT guest "the host's garages that leave the camera to the player: |cutscene replay [0-9]+: type 200 "	# applied (the line only when the mask is not 0)
	EXPECT host "test: guest car parked in the Pay 'n' Spray"
	EXPECT guest "garage camera: my player is in garage [0-9]+ \\(type [0-9]+, state [0-9]+\\): the camera stays outside"
	REJECT host "garage camera: my player"	# the guest's check runs on the guest only
	REJECT guest "DESYNC"
}

scn_iii_adrenaline_seated_guest(){ IIIONLY || return 0	# the guest's adrenaline pill taken while in its car (as one picked up while getting in): the host no longer slows both worlds a flat 20 s of wall clock on the take; the pill's own clock decides (none seated, the remainder once the guest is out on foot, as vanilla)
	RUN -t 60 -d "guest:my adrenaline: the host slows the world;host:time scale 0.33 here" -h "COOP_SPAWNCAR=+0 COOP_SPAWNAT=1300,-868,15,0 COOP_PICKSPAWN=+2000 COOP_PICKMODEL=adrenaline COOP_PICKAT=1300,-862,15" -g "COOP_ENTERCAR=+2500 COOP_TESTADRENALINESEATED=+5000 COOP_REALEXIT=+12000"
	EXPECT guest "test: guest took the adrenaline pickup at .* seated in its car"
	EXPECT host "guest took pickup model [0-9]+ at"
	EXPECT host "the guest took an adrenaline pill: its own clock decides the slow motion"
	EXPECT guest "test: guest leaving vehicle"
	EXPECT guest "my adrenaline: the host slows the world for both \\([0-9]+ ms"	# on foot after the exit: what is left of the pill's 20,000 game ms (its end time ran on while seated: about 13 s)
	EXPECT host "the guest took adrenaline: the world slows for both"
	EXPECT host "time scale 0\\.33 here \\(was 1\\.00\\)"
	# the host's world slowed only once the guest's pill clock said so, never at the take (a flat 20 s of wall clock did)
	local early; early=$(awk '/the guest took adrenaline: the world slows/ {exit} /time scale 0\.33 here/ {c++} END {print c+0}' "$(LOG host)")
	if [ "$early" -eq 0 ]; then echo "  ok   host: no slow motion before the guest's pill clock"; else echo "  FAIL host: time scale 0.33 $early times before the guest's pill clock (the take slowed the world)"; fails=$((fails+1)); fi
}
