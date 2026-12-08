# GTA III: a rampage (CDarkel frenzy) fails when the joined player dies or is busted, as it does for the host's own death or arrest
# (CPlayerInfo::KillPlayer/ArrestPlayer -> CDarkel::ResetOnPlayerDeath). The host fails it in GuestOutOfPlayFrom (coop_standin.cpp); the guest's
# copy, failed by its own death, is not started again from a misc part 5 sent before the host knew (GuestGameState, coop_script.cpp).

scn_iii_rampage_guest_dies(){ IIIONLY || return 0	# the host's 20 s pistol rampage (COOP_TESTFRENZY), the guest shot dead 4 s in: failed on both, not restarted on the guest after its respawn
	RUN -t 60 -d "guest:guest respawned" -h "COOP_TESTFRENZY=+1000 COOP_FRENZYLOG=1 COOP_HURTAVATAR=+5000 COOP_HURTDMG=2500" -g "COOP_FRENZYLOG=1"
	EXPECT guest "rampage from the host: weapon 2, 3 kills"
	EXPECT host "guest died: its wanted level cleared"
	EXPECT host "rampage: the guest died: it fails for both|the guest died during a rampage: the rampage fails"
	EXPECT host "frenzy status 3 "
	EXPECT guest "frenzy status 3 "
	REJECTAFTER host "the rampage fails" 1 "frenzy status 1 "
	REJECTAFTER guest "guest respawned" 1 "frenzy status 1 |rampage from the host"
}
scn_iii_rampage_guest_busted(){ IIIONLY || return 0	# the same with an arrest (the host's own arrest fails a rampage too)
	RUN -t 70 -d "guest:guest respawned" -h "COOP_TESTFRENZY=+1000 COOP_FRENZYLOG=1 COOP_ARRESTGUEST=+4000" -g "COOP_FRENZYLOG=1"
	EXPECT guest "rampage from the host: weapon 2, 3 kills"
	EXPECT host "guest busted"
	EXPECT host "rampage: the guest busted: it fails for both|the guest was busted during a rampage: the rampage fails"
	EXPECT guest "frenzy status 3 "
	REJECTAFTER host "the rampage fails" 1 "frenzy status 1 "
	REJECTAFTER guest "guest respawned" 1 "frenzy status 1 |rampage from the host"
}
