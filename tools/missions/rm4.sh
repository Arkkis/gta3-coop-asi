# RM4 (Ray Machowski 4, script 57, RAY4). Cutscene R4_GF (Ray's flat 39,-723.5), then a boat chase. The Predator (model 120) waits
# at 837,-1115.56 on the water (heading 140; WAIT 1294 until IS_PLAYER_IN_MODEL 120, either player); the target Ghost boat (150, "strong")
# is created at 1695,-381.5 and the script waits (WAIT 1510) until the player is within 90 m of 1700,-383 (LOCATE_PLAYER_ANY_MEANS_2D
# 180x180) or the boat's health is under 980; then its driver (ped $3145, model 7) stands on the boat in a widescreen scene (control
# locked ~13 s), after which the chase loop (WAIT 5642) runs: the boat cruises waypoints, drops mines, the ped gets out on land and
# the mission passes the moment the ped OR the boat is dead (GOTO 9684 from IS_CHAR_DEAD $3145 / IS_CAR_DEAD $3147).
# Steps: launch:57, the player stands on the water by the Predator (tp z hint 1 = held above the sea floor for the 3 s settle, enter after
# it), the boat is warped to 1690,-400 with the player aboard, then kill the driver (kill:1:far, a boat driver is a mission char).
# Boats: tp/tpguest set the boat down at the hint z (water has no ground the settle could use: the 3 s hold keeps it at hint+1).
rm4_enter(){ echo "tp:837,-1112,1;~3500:enter"; }
scn_mission_rm4(){ mission_run RM4 240 "COOP_STEPS=+1000:launch:57;@1294:$(rm4_enter);@1510:tp:1688,-402,0;@5642:kill:1:far"; }
# Guest variant: the guest boards the Predator (its mirror; the `enter` step takes boats on the guest too), the host warps the boat
# (tpguest) to the chase and the guest wrecks the Ghost with a hit event. The host stays at Ray's flat (NOFOLLOW): IS_PLAYER_IN_MODEL 120
# and the 90 m locate are either-player checks. The guest wrecks the Ghost with a hit event (hitcar): bullets never reach a seated driver
# (a seated ped has no collision, in vanilla too: a kill of the driver is the boat blowing up), and the script passes on IS_CAR_DEAD $3147 too.
scn_mission_rm4_guest(){
	mission_run RM4 240 "COOP_STEPS=+1000:launch:57;@1294:cue:1;~7000:tpguest:1688,-402,0;@5642:cue:2" \
	    "COOP_STEPS=@cue:1:$(rm4_enter);@cue:2:hitcar:1500:far"
	EXPECT host "script check satisfied by the guest"
}
# The Ghost blows up on the guest's screen alone during the scene (COOP_BLOWMIRROR, as if something unnamed made the mirror damageable): the guest
# blocks it (a wreck there takes no hits and the host never saw it die, "boat exploded in the cutscene, not breakable any more"), says so, and still finishes the mission.
scn_mission_rm4_guest_blown(){
	mission_run RM4 240 "COOP_STEPS=+1000:launch:57;@1294:cue:1;~7000:tpguest:1688,-402,0;@5642:cue:2" \
	    "COOP_BLOWMIRROR=+22000 COOP_STEPS=@cue:1:$(rm4_enter);@cue:2:hitcar:1500:far"
	EXPECT host "script check satisfied by the guest"
	EXPECT guest "mirror car [0-9]+ \\(model 150\\) was about to blow up HERE, the host's is intact: blocked"
	REJECT guest "mirror car [0-9]+ blown up here \\(status now 5\\)"
}
