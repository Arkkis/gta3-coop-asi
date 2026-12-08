# FM2, Cutting the Grass (script 36, FRANK2; Frankie's second). Listing: scmdec.py mission 36.
# The mission waits 60 s after its cutscene (loop WAIT 1638), then Curly Bob (special char 2, model 27) walks out of Luigi's
# to 904,-427.25 (902.69,-430.38 if the player stands in the club, 878..901 x -427..-404). There it checks ONCE (2477):
# a player stopped in a taxi (models 110 taxi, 128 cabbie, 148 borgnine) inside 905..910 x -432..-419 and within 4 m of
# 906,-425 = the taxi path (Curly boards the player's taxi, within 5x5 m of him while he walks to it); otherwise the cab
# path (Curly boards the mission cab $2089 at 906.9,-433.7, which drives to 1529,-827 with a "spotted" counter to 100).
# The scenarios use the taxi path: a taxi spawned at 907,-426.5 heading 180 (behind the cab), stopped, before he arrives.
# Taxi path: drive to 1529,-827 (3x4, stopped; the taxi stopped elsewhere over 10 s fails "FM2_7"), Curly gets out, the
# scene, cutscene S2_CTG2, then Curly is created at 1493.7,-886.6 armed and flees: kill him (loop WAIT 7971; out of view and
# 160 m = "FM2_10"). Passed by hand 2026-10-26.
# Guest variant: Curly flees from 1493,-886 at once (1128,-991 after 25 s, far outside the guest's 90 m mirror range) and the guest's
# own `kill` only reaches mirrors, so the guest gets out and walks (tp) to 1475,-885 first. The mirror of the first Curly (the taxi
# passenger, host ped deleted after the cutscene) can still be on the guest for a moment: stay clear of it (the kill picks the nearest model-27 mirror).
scn_mission_fm2(){ mission_run FM2 300 "COOP_STEPS=+1000:launch:36;@1638:spawn:taxi:907,-426.5,180;~1500:tp:910,-425,-100;~1500:enter;@3160:tp:1529,-827,-100;@7971:kill:1:far:m=27"; }
scn_mission_fm2_guest(){	# the guest drives the taxi Curly Bob boards, and kills him after the meeting
	mission_run FM2 300 "COOP_STEPS=+1000:launch:36;@1638:spawn:taxi:907,-426.5,180;~1000:cue:1;@3160:tpguest:1529,-827,-100;@7971:cue:2" \
	    "COOP_STEPS=@cue:1:tp:910,-425,-100;~2500:enter;@cue:2:exit;~3000:tp:1475,-885,-100;~1500:kill:1:far:m=27"
	EXPECT host "script check satisfied by the guest"
}
