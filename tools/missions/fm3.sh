# FM3, Frankie's dock job with 8-Ball (script 38, FRANK3; 8-Ball = special char 1, ped model 26, type 21, $2130).
# The first launch only plays the S4_BDBA cutscene and ends (it does not pass): the job proper needs $275 = 1 (that cutscene seen) and
# either $6 = 1 (the $100,000 already paid) or $100k in the pocket, so COOP_SETGLOBAL=275:1,6:1 (host) goes with every run.
# Flow: cutscene S4_BDBB (to 2294), 8-Ball (ped $2130) stands beside the player at 1272.75,-96.5 and joins its group (within 8 m);
# the script waits ~21 s (hint texts, loop 2915-4041), then creates 12 guards (type 12, models 20/21, $2133-$2144) and loops at WAIT 5096.
# 8-Ball boards the leader's car (a Kuruma spawned 5 m ahead of the host, entered by the host, or by the guest); the car and 8-Ball
# must stand still inside 1529,-824 (3x4): tp the car to 1529,-827 at @5096 (script then takes control, widescreen, camera shots, 8-Ball
# leaves the car; the player is free again at ~7110). 8-Ball then runs a fixed route (stages $2149 1..13, a 25 s timeout teleports him on).
# Stage 1 (8-Ball at 1545.88,-867.69) waits for "an alert": $2184 > 0 (a guard dead: sub at WAIT-less 12932) or the player shooting in
# 1340..1610 x -1074..-614. An alert before the scene (control back at 7110) fails with FM3_8. Guards shoot 8-Ball as he passes
# (30 s after the car arrives the first test killed one guard: 8-Ball died at the second); the scenario kills all 12 (two kill:6, the kill
# step takes 8 at most) once the scene is over, ~30 s after the tp: the route then runs unopposed and the final cutscene (S4_BDBD) passes it.
# _guest: the guest boards the car (the host stands off at the flat spot, so 8-Ball is "with the guest"), 8-Ball boards its car, the host warps
# it (tpguest) onto the marker; after the scene the guest gets out and walks to 1520,-875 (guards are within 90 m of there: only mirrors can be
# shot by the guest's kill step) and kills the 12 (hit events as the stand-in: each dead guard counts for $2184).
scn_mission_fm3(){ mission_run FM3 420 "COOP_SETGLOBAL=275:1,6:1 COOP_STEPS=+1000:launch:38;@2688:spawn:kuruma;~1500:enter;@5096:tp:1529,-827,-100;~30000:kill:6:far:m=20,21;~500:kill:6:far:m=20,21"; }
scn_mission_fm3_guest(){
	mission_run FM3 420 "COOP_SETGLOBAL=275:1,6:1 COOP_STEPS=+1000:launch:38;@2688:spawn:kuruma;~300:tp:1300,-870,-100;~500:cue:1;@5096:tpguest:1529,-827,-100;~30000:cue:2" \
	    "COOP_STEPS=@cue:1:tp:1281,-97,-100;~2500:enter;@cue:2:exit;~2500:tp:1520,-875,-100;~3000:kill:6:far:m=20,21;~800:kill:6:far:m=20,21"
	EXPECT host "script check satisfied by the guest"
}
