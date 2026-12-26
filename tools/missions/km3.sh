# KM3 Kenji's third mission (script 51, KENJI3; Kanbu... the Yardie car job). Cutscene K3_DS, then: sit in a Yardie car (model 135 yardie: the
# mission never makes one, the test spawns it: WAIT 1123); the Yardie ped (special model 16, type 4, 99.56,-414.25) is fetched: the player in the
# car within 8 m of him, stopped (WAIT 1248), he then joins the player's group and boards (WAIT 1463: in the car with the player); drive to
# 231.06,-26.25 and stop there (two Colombian cars, model 138, at 230,-42 and 236,-41, four Colombians model 20, WAIT 2031), honk (WAIT 2793), a
# widescreen cutscene (the Colombians leave their cars, control locked), then the free-for-all (WAIT 5381): kill the four Colombians (model 20),
# destroy both cars (IS_CAR_DEAD) and take the briefcase pickup at 233.69,-36 (all three); then stop (any means, on foot is fine) at 452.25,-1465.75
# (WAIT 6141) for the end scene. No story globals needed. The pickup and the Colombians' cars are within 6 m of each other: the car kills tp the
# player beside each car (hitcar hits the nearest mission car, a wreck stays the nearest: the other is hit from the other side).
# The guest variant: the guest drives the Yardie car (the host warps it, tpguest; the ped boards the guest's car, ~5 s wait before the 2nd warp or the
# group loses him: HEY7) and honks; the guest does the kills, the car kills and the pickup, and stops at the end marker.
# CO-OP BUG, so scn_mission_km3_guest FAILS (stuck at WAIT 2793): the guest's honk in a Yardie car never reaches the host. The Yardie has no horn
# (CAutomobile::ProcessControl skips MODEL_YARDIE at 0x534180: m_nCarHornTimer stays 0), the state packet's COOP_ACT_HORN is built from that timer
# (coop_net.cpp:590) and CCoop::GuestHonking (coop_avatar.cpp:1931, IS_PLAYER_PRESSING_HORN) reads it: the horn button itself is never sent.
# (The host honking does not help: IS_PLAYER_PRESSING_HORN wants the host's ped PED_DRIVING.) With the horn done by the host driving the first half and
# the guest doing the kills/pickup/end (checked by hand with a temporary scenario) the rest passes, but the host must walk away from the Yardie ped
# first: a mission companion following only the host means the guest passes no locate (CCoop::CompanionWithHostOnly, log `locates: the guest does not count`).
scn_mission_km3(){ mission_run KM3 240 "COOP_STEPS=+1000:launch:51;@1123:spawn:yardie;~1000:enter;@1248:tp:99.5,-407,-100,0;@2031:tp:231,-26.25,-100,0;@2793:horn:4000;@5381:exit;~2500:tp:233.7,-36,-100;~2500:kill:4:far:m=20;~2000:tp:236.5,-40,-100;~500:hitcar:1500:far;~1500:tp:229.5,-43,-100;~500:hitcar:1500:far;@6141:tp:452.25,-1465.75,17.6"; }
scn_mission_km3_guest(){
	mission_run KM3 240 "COOP_STEPS=+1000:launch:51;@1123:spawn:yardie;~500:cue:1;@1248:tpguest:99.5,-407,-100,0;@2031:say:yardie_ped_boards;~5000:tpguest:231,-26.25,-100,0;@2793:say:yardie_at_marker;~4000:cue:2;@5381:cue:3;@6141:cue:4" \
	    "COOP_STEPS=@cue:1:tp:451,-1412,-100;~3000:enter;@cue:2:horn:4000;@cue:3:exit;~2500:tp:233.7,-36,-100;~2500:kill:4:far:m=20;~2000:tp:236.5,-40,-100;~500:hitcar:1500:far;~1500:tp:229.5,-43,-100;~500:hitcar:1500:far;@cue:4:tp:452.25,-1465.75,17.6"
	EXPECT host "script check satisfied by the guest"
}
