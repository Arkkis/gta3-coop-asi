# LOVE6 (script 69, LOVE6, Donald Love's mission 6: escape in a Securicar). The script puts the player on Love Media's roof (82,-1548) for
# cutscene D6_STS (20 s); then a blip at -1026.5,-73.5 (Shoreside) and WAIT 856 (IS_COLLISION_IN_MEMORY 3: a player must stand on Shoreside) then 872 until a player is within 200 m of it (all islands are loaded
# while linked: `tp` there). The Securicar (118, 3779) is created there at z 39 with 8 Enforcers (117), 3 police cars (116) and gunmen round it;
# get into the Securicar (WAIT 1829), the gang cars are told to ram it, wanted 6, a 180 s timer ($3802, WAIT 2503) runs: the player must stay
# in the car (out for 15 s = fail), the car must live, and at 0 the player must be outside 160 m of the start (LOCATE_PLAYER_ANY_MEANS_2D
# 160x160, either player counts, at 2893) or it fails (LOVE6_2). The test players are COOP_GOD. So: tp to the car, `tocar` + `enter`, then a
# `road` warp of the car out to -770,-80 well within the 180 s (the nearest road node there), and wait out the timer: the run takes ~4 min.
scn_mission_love6(){ mission_run LOVE6 330 "COOP_STEPS=+1000:launch:69;@841:tp:-1020,-80,-100;~3000:tocar:securica;~500:enter;~15000:road:-770,-80,-100"; }
# _guest: the guest goes to the car (the island check at 856 and the 200 m locate count it), sits in the Securicar and is the driver for the
# whole 180 s; the host (on Love Media's roof, 1000 m away) warps the guest's car out of the 160 m box (tpguest) after 12 s. The script's
# COOP_NOBUST=1 on the guest (cooptest.inc, with COOP_GOD: cops never arrest it): parked at six stars it was busted by the cops it owns
# (mission failed: the guest was busted). The script's IS_PLAYER_IN_CAR, the 15 s out-of-car check and the final LOCATE (false for both players) are the guest's.
scn_mission_love6_guest(){
	mission_run LOVE6 330 "COOP_STEPS=+1000:launch:69;@841:cue:1;@2503:cue:2;~12000:tpguest:-711.6,-81,-100" \
	    "COOP_NOBUST=1 COOP_STEPS=@cue:1:tp:-1020,-80,-100;~7000:tocar:securica;~500:enter"
	EXPECT host "script check satisfied by the guest"
}
