# LOVE4 (script 67, LOVE4 "Grand Theft Aero", Donald Love's mission 4; cutscene D4_GTA 28 s at Love Media, SET_PLAYER_COORDINATES 82,-1548).
# Part 1, Shoreside (-1268,-528; `IS_COLLISION_IN_MEMORY 3` at 1251 and then a player within 200 m: WAIT 1331): four Cartel gunmen (ped type 12,
# model 20, $3616-$3619; the driver $3615 of a Panlant too) stand round a Dodo (126, $3624 at -1268,-519), two Panlants (144, $3621 drives off
# to 439,-198 once they are dead, $3623 at -1281,-562 must live) and the player must kill the four (WAIT 2021: the loop runs while one lives),
# get into the Dodo (3219, LOVE4_5), then out again and walk to within 6 m of the Panlant $3623 (3396, LOCATE_PLAYER_ON_FOOT_CAR_2D), a
# cinematic with control off follows (~8 s), then LOVE4_7 and the blip at 366.9,-328,20.25 (Staunton, the Cartel's building; the script waits
# at 4151 for `IS_COLLISION_IN_MEMORY 2` before it makes ten gunmen there). Part 2: the player on foot at 366.938,-328,20.25 (LOCATE_PLAYER_ON_FOOT_3D
# 1x1x2, WAIT 4989 loop; the gunmen's rooms are the 3649 stage areas, not needed), cutscene D4_GTA2 (87 s; the mission clears its own
# gunmen with EXPLODE_CHAR_HEAD), more Cartel gunmen and cars at Staunton, LOVE4_4, then on foot to 87.25,-1548.56,28.25 at Love Media and
# stopped (LOCATE_STOPPED_PLAYER_ON_FOOT_3D 2x1x2, WAIT 9557), passed (REGISTER_MISSION_PASSED 10108). `COOP_ENTERMODEL=dodo` makes the `enter`
# step pick the Dodo (a Panlant is nearer). z hints: Love Media's top-most surface is a tower (z 244), the street is z 28.
scn_mission_love4(){ mission_run LOVE4 420 "COOP_ENTERMODEL=dodo COOP_STEPS=+1000:launch:67;@1251:tp:-1268,-545,-100;@2014:kill:5:far:m=20;@3219:tp:-1262,-522,-100;~800:enter;@3396:exit;~3000:tp:-1279,-559,-100;@4151:tp:366.94,-328,19;@9521:tp:87.25,-1548.56,28.25"; }
# _guest: the guest does every step of the player's part (tp to the gunmen, kill them with hit events, sit in the Dodo, walk to the Panlant,
# stand on the scaffold lift at the Cartel building, walk to Love Media): the script's either-player checks (island, 200 m locate, IS_PLAYER_IN_CAR,
# LOCATE_PLAYER_ON_FOOT_CAR_2D, LOCATE_PLAYER_ON_FOOT_3D, LOCATE_STOPPED_PLAYER_ON_FOOT_3D) are the guest's. The host only cues (it stays at Love Media,
# 5 m off the last spot: outside the 2x1 box). The scaffold lift (model 2002) has two surfaces: tp with z hint 19 stands on the lower one (z 18.5),
# which is inside the box's z range 18.25..22.25 once the player's centre is a metre up; hint 20.25 stood on the upper one (21.75, centre 22.8).
scn_mission_love4_guest(){
	mission_run LOVE4 420 "COOP_STEPS=+1000:launch:67;@1251:cue:1;@2014:cue:2;@3219:cue:3;@3396:cue:4;@4151:cue:5;@9521:cue:6" \
	    "COOP_STEPS=@cue:1:tp:-1268,-545,-100;@cue:2:kill:5:far:m=20;~2500:kill:5:far:m=20;@cue:3:tp:-1262,-522,-100;~800:enter;@cue:4:exit;~3000:tp:-1279,-559,-100;@cue:5:tp:366.94,-328,19;@cue:6:tp:87.25,-1548.56,28.25"
	EXPECT host "script check satisfied by the guest"
}
# The Cartel building's intact wall (fixed_inside/fixed_outside, made by the main script on both sides) is deleted by the host's LOVE4 after D4_GTA2 for the broken one;
# the guest's own copy (a twin, never deleted) stayed whole (hand test 2026-10-30): it is hidden when the host's list drops it. Same steps as mission_love4_guest.
scn_love4_wall_guest(){
	mission_run LOVE4 420 "COOP_STEPS=+1000:launch:67;@1251:cue:1;@2014:cue:2;@3219:cue:3;@3396:cue:4;@4151:cue:5;@9521:cue:6" \
	    "COOP_WORLDLOG=1 COOP_STEPS=@cue:1:tp:-1268,-545,-100;@cue:2:kill:5:far:m=20;~2500:kill:5:far:m=20;@cue:3:tp:-1262,-522,-100;~800:enter;@cue:4:exit;~3000:tp:-1279,-559,-100;@cue:5:tp:366.94,-328,19;@cue:6:tp:87.25,-1548.56,28.25"
	EXPECT guest "world object broken_inside mirrored"
	EXPECT guest "world object fixed_inside: gone from the host's list, this game's own copy hidden"
	EXPECT guest "world object fixed_outside: gone from the host's list, this game's own copy hidden"
}
