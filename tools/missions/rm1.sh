# RM1 Ray's first mission (script 54, RAY1, "Bomb Da Base: Act I"). Cutscene R1_SW (21 s, the player gets 12 grenades at its end), then: stop anywhere in the
# area 330.3..375.9 x -471.4..-431.1 (2D, IS_PLAYER_STOPPED_IN_AREA_2D, WAIT 965; Staunton), a 3 s camera shot of the Colombian building, then wait until a
# grenade, molotov or rocket is inside 376.5..380.06 x -445.19..-441.19 x 28.06..31.69 (IS_PROJECTILE_IN_AREA, WAIT 1122; the text RM1_4 sends a player
# without ammo to Ammu-Nation): the test's `grenade:x,y,z` verb makes one there. The script then destroys it, blows the spot up (explosion, fires, a Colombian
# ped, a Sentinel (95) with a driver (model 1) and a passenger (model 50, the target, in the front seat) and two thugs on foot), gives two stars after 3 s
# and the Sentinel cruises away (doors locked, strong). The mission passes when the passenger (model 50) dies (loop at 1846, any way: the test shoots him
# with `kill:1:far:m=50`); it fails if the player is over 160 m away and the target off screen for 4 s.
# The guest variant: the guest stops in the area, throws the grenade and shoots the target (its hits arrive as events; a seated passenger is no
# mirror ped, so the guest first wrecks the car's health, which makes the passenger get out and run (health under 200), and then kills him on foot).
scn_mission_rm1(){ mission_run RM1 200 "COOP_STEPS=+1000:launch:54;@965:tp:350,-450,-100;@1122:grenade:378.3,-443.2,30;@1846:kill:1:far:m=50"; }
scn_mission_rm1_guest(){
	mission_run RM1 200 "COOP_STEPS=+1000:launch:54;@965:cue:1;@1122:cue:2;@1846:cue:3" \
	    "COOP_STEPS=@cue:1:tp:350,-450,-100;@cue:2:grenade:378.3,-443.2,30;@cue:3:say:rm1_target_made;~6000:hitcar:700:far;~2000:kill:1:far:m=50;~2000:kill:1:far:m=50;~2000:kill:1:far:m=50;~2000:kill:1:far:m=50"
	EXPECT host "script check satisfied by the guest"
}
