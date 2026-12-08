# AM5 Two-Faced Tanner (Asuka, script 48, ASUKA5). Cutscene, then Tanner's car (model 109, $2634, at 420.9,-1396.5, locked 3, only damaged
# by the player, health 1000) and a blip at 414,-1378: the player must be stopped inside 411.75..417 x -1381.9..-1375.25 z 25.6-28.6
# (WAIT 829; either player; the car dead or under 1000 health at that point fails). Then a camera shot while Tanner (special char,
# model 26, $2637) runs to the car and drives off to 319.9,-1388.6 (WAIT 1517 / 1740: loop while the car's health > 999). Damage
# under 1000 makes him speed up (cruise 30) and the player gets 4 stars (host wanted level; the host has COOP_GOD); the loop
# at 2026-2250 runs until the car's health is 300 or less (or it stops/flips); then Tanner leaves the car and flees on foot
# (WAIT 2500: loop while he lives); his death passes. A wrecked car kills him inside it and passes too (hitcar:900 did).
# The test: hitcar:100 (health 900), then hitcar:620 (280), then kill the fleeing Tanner (model 26).
# _guest: the host goes back to the yard; the guest stands in the blip box, rams the car with hit events and shoots Tanner.
scn_mission_am5(){ mission_run AM5 150 "COOP_STEPS=+1000:launch:48;@829:tp:414,-1378,26.5,0;@1740:hitcar:100:far;~3000:hitcar:620:far;@2500:kill:1:far:m=26"; }
scn_mission_am5_guest(){
	mission_run AM5 150 "COOP_STEPS=+1000:launch:48;@829:tp:1300,-868,-100,0;~500:cue:1;@1740:cue:2;@2500:cue:3" \
	    "COOP_STEPS=@cue:1:tp:414,-1378,26.5,0;@cue:2:hitcar:100:far;~3000:hitcar:620:far;@cue:3:kill:1:far:m=26"
	EXPECT host "script check satisfied by the guest"
}
