# YD4 (script 66, YARD4, Yardie mission 4: suicide bombers). Cutscene YD_PH4, then a timer of 90 s: get into the Esperanto (109, 3564)
# created at -71.5,-1471 (`launchmenu` moves the host there first; WAIT 744 loops while the player is not in it; fails at 1 s left).
# Control off, a cinematic: a Pony (103) with a bomber (special char BOMBER, ped type 21) drives up, the bomber runs to the player and blows
# up (the test players are COOP_GOD). Control back (1811), then three more Ponies (3569 at -90.5,-1480,27 locked; 3570/3571 at
# -38.4,-1447 / -53.2,-1501, z 26.2) each release one bomber that runs at the player; WAIT 2337 loops while any exist. Passes when all
# four Ponies are dead AND all four bombers dead (2 x IF 3 = AND of four). The quiet test world has all of it: kill the bombers first
# (`kill:4:far`; the script makes each one when the car it belongs to is not dead, one after another, each waits until its bomber is out
# of the car), then wreck the cars (`hitcar:1000:far`, a ram: mission cars are bulletproof, the player's own car is skipped).
scn_mission_yd4(){ mission_run YD4 240 "COOP_STEPS=+1000:launchmenu:66;@728:tp:-67,-1471,-100;~1500:enter;@2337:kill:4:far;~4000:kill:4:far;~4000:kill:4:far;~4000:kill:4:far;~3000:hitcar:1000:far;~1000:hitcar:1000:far;~1000:hitcar:1000:far;~1000:hitcar:1000:far"; }
# _guest: the guest (tp to the Esperanto on its own: COOP_NOFOLLOW; the host stands 5 m off: the bombers run at the host, 95 m away they never arrived) sits in the car, then kills the bombers
# (hit events) and wrecks the Ponies (hit events on mirror cars); the script's IS_PLAYER_IN_CAR is satisfied by the guest alone.
scn_mission_yd4_guest(){
	mission_run YD4 240 "COOP_STEPS=+1000:launchmenu:66;@728:tp:-62,-1468,-100;~300:cue:1;@2337:cue:2" \
	    "COOP_STEPS=@cue:1:tp:-67,-1471,-100;~1500:enter;@cue:2:kill:4:far;~3000:kill:4:far;~3000:kill:4:far;~3000:hitcar:1000:far;~1500:hitcar:1000:far;~1500:hitcar:1000:far;~1500:hitcar:1000:far;~2000:kill:4:far;~3000:kill:4:far;~3000:kill:4:far"
	EXPECT host "script check satisfied by the guest"
}
