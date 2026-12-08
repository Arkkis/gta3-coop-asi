# LOVE3 (Donald Love 3, script 62, LOVE3; D3_ADO cutscene at Love's tower). A Speeder (model 142) waits at 837,-1115.56 on the water (heading 140), START_DRUG_DROP_OFF
# sends a Cessna across (misc part 7 for the guest) and the script (WAIT 966, 120 s timer $3419) drops a floating package from it every >= 7 s while the plane is inside
# x 615..750 y -1213..650 (six: $3431 counts them): the player's boat (120/142/143, either player) collects one by touching it within 2 m (CPickup::Update, PICKUP_FLOATINGPACKAGE_FLOATING;
# the guest's collection goes to the host as an EV_TAKEN event). After the sixth (HAS_PICKUP_BEEN_COLLECTED x6 -> $3439 = 6) the blip is the tower terrace 87.25,-1548.56:
# the player must stand ON FOOT stopped there (2x1x2), a fade and the mission passes. A rival Predator (120) is made at 560.5,-474 after the sixth drop and fails the
# mission (LOVE3_6) if it reaches its last waypoint before the sixth package is collected.
# The Cessna flies 521 s from the script's START_DRUG_DROP_OFF and is over the drop zone 120-240 s in (data/paths/flight4.dat): `plane:122000` (new verb) puts it there.
# After the sixth package the script waits (WAIT 3548) for IS_COLLISION_IN_MEMORY 2 (Staunton: with both players in Portland it never comes) and then (WAIT 3595) for the player on foot on the terrace.
# Steps: the player on the water by the Speeder (tp z hint 1, 3.5 s settle) and in; `topick` (new verb: the boat onto the nearest floating package, retrying every 300 ms
# up to 25 s for the next drop) six times; out of the boat and on foot to the terrace.
love3_picks(){ local i s=""; for i in 1 2 3 4 5 6; do s="$s;~7500:topick"; done; echo "$s"; }
scn_mission_love3(){ mission_run LOVE3 240 "COOP_STEPS=+1000:launch:62;@966:tp:837,-1112,1;~3500:enter;~500:plane:122000$(love3_picks);@3548:exit;~2500:tp:87.25,-1548.56,27.5"; }
# Guest variant: the guest boards the Speeder, the host warps the guest's boat onto each floating package (`tpguest:pick`, new: it waits for the next drop like `topick`) and
# the guest's boat collects it (the pickup goes to the host as EV_TAKEN: HAS_PICKUP_BEEN_COLLECTED); then the guest walks onto the terrace (both island and locate checks are
# either-player). The host stays on foot at the tower.
love3_gpicks(){ local i s=""; for i in 1 2 3 4 5 6; do s="$s;~7500:tpguest:pick"; done; echo "$s"; }
scn_mission_love3_guest(){
	mission_run LOVE3 240 "COOP_STEPS=+1000:launch:62;@966:cue:1;~6500:plane:122000$(love3_gpicks);@3548:cue:2" \
	    "COOP_STEPS=@cue:1:tp:837,-1112,1;~3500:enter;@cue:2:exit;~2500:tp:87.25,-1548.56,27.5"
	EXPECT host "script check satisfied by the guest"
}
