# KM4 Kenji's fourth mission (script 52, KENJI4, "Shima"): all on foot, no car needed. Cutscene K4_SHI, then three package pickups (model -139, type 3,
# walk onto them): 236.75,-1580,25.7 (WAIT 922), 119.5,-1110.5,25.6 beside a Yakuza ped (model 14, pedtype 4, kills the player when within 10 m: the
# test's god mode ignores him; WAIT 1085), then stop at -91.5,-484.19,15.19 (4x4x3, WAIT 1270) for the Shima cutscene (K4_SHI2, 11 s, widescreen,
# the script waits up to 5 s for CAN_PLAYER_START_MISSION), then the third pickup at 938,-180,4.5 (Portland, after IS_COLLISION_IN_MEMORY 1) beside five
# Yakuza (pedtype 9, model 14) at 930..943,-190..-182: kill all five and take the pickup (WAIT in the loop at 2915), then stop at 452.25,-1465.75,17.56
# (4x4x4, WAIT 3631). The third pickup is only created once a player is on Portland's island (IS_COLLISION_IN_MEMORY 1 loop at WAIT 2604: the
# script's player is in Staunton after the cutscene, as in the game it drives there): the steps go there at 2604. tp with z -100 on 452,-1465 finds a roof at z 37 (box z 13.5-21.5): give the z. No story globals needed.
# The guest variant: the guest walks to the pickups, shoots the five Yakuza (hit events) and stops at the end marker.
scn_mission_km4(){ mission_run KM4 240 "COOP_STEPS=+1000:launch:52;@922:tp:236.75,-1580,25.7;@1085:tp:119.5,-1110.5,25.7;@1270:tp:-91.5,-484.2,15.2;@2604:tp:938,-180,4.5;@2915:kill:5:far:m=14;@3631:tp:452.25,-1465.75,17.6"; }
scn_mission_km4_guest(){	# the guest walks to the pickups, shoots the five Yakuza and stops at the end marker; the host only runs the script
	mission_run KM4 240 "COOP_STEPS=+1000:launch:52;@922:cue:1;@1085:cue:2;@1270:cue:3;@2604:cue:4;@2915:cue:5;@3631:cue:6" \
	    "COOP_STEPS=@cue:1:tp:236.75,-1580,25.7;@cue:2:tp:119.5,-1110.5,25.7;@cue:3:tp:-91.5,-484.2,15.2;@cue:4:tp:938,-180,4.5;@cue:5:kill:5:far:m=14;@cue:6:tp:452.25,-1465.75,17.6"
	EXPECT host "script check satisfied by the guest"
}
