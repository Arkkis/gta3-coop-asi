# RM6 (Ray Machowski 6, script 59, RAY6). Cutscene R6_MM at Ray's flat (39,-723.5), then Ray (ped $146, model 26 "RAY", armour 100,
# SET_PLAYER_AS_LEADER: he follows the player and boards the player's car) must be taken to -738.25,-582.875 (Shoreside; LOCATE_STOPPED_CHAR_ANY_MEANS_2D
# 8x8, WAIT 1122, 180 s timer $3268) past armed snipers (model 61) that appear within 50 m of their roof spots (-25,-612 ... -692,-563,
# destroy-car / kill-on-foot orders when the player is within 40 m). Then a widescreen scene (Ray runs to the door at -772,-604, ~5 s), Ray is
# deleted, the blip is 241.125,-997.75 (Staunton: WAIT 8733 until within 25 m), then the player must stand within 2 m of 230.19,-996.44 (WAIT 8956; the
# garage $80 opens, 13 s wait) and the mission passes. Ray must be in the car when it stops (or he is the one stopped in the area).
# Ray's door (38.69,-727.69, z 22.7) opens on a sunken court (x 36..42, y -726.5..-722.5, floor z 21.72, ramps up both ends to the park lawn at
# z 25, rim wall y -727.5/-721.5): a car spawned on the lawn is out of Ray's reach (he stuck 5 m off with 'door 16'), one spawned 5 m ahead of the host
# on the ramp rolled in and flipped (flaky under lag); the Kuruma is spawned in the court itself (39,-723.7 heading 90, z 21.72, the verb's 4th number; at y -724.5 its door on Ray's side opened into the rim wall and he stood there). Steps: spawn a Kuruma, enter, 12 s for Ray to walk over and board (follower AI), warp the car to the drop-off, then to the garage.
scn_mission_rm6(){ mission_run RM6 240 "COOP_STEPS=+1000:launch:59;@1122:spawn:kuruma:39,-723.7,90,21.72;~1000:enter;~12000:tp:-738,-583,-100;@8733:tp:241,-990,-100;@8956:exit;~3500:tp:230.2,-996.4,-100"; }
# Guest variant: Ray follows the player he is nearer to when the script sets him as leader (CCoop::GroupLeader, evaluated at the creation, after the
# cutscene), so the guest stands on his spot (38.69,-727.69; z hint 22.5: -100 finds the roof 5 m above) before the mission starts (the cutscene's end leaves the host only ~1.3 m from Ray: a guest 2 m off lost); it boards the spawned Kuruma
# and Ray boards the guest's car; the host warps that car (tpguest) to the drop-off, then to the garage street, and the guest gets out and walks onto
# the garage mark (the 2 m locate is an either-player check).
scn_mission_rm6_guest(){
	mission_run RM6 240 "COOP_STEPS=+1000:launch:59;@1122:spawn:kuruma:39,-723.7,90,21.72;~1500:cue:1;~14000:tpguest:-738,-583,-100;@8733:tpguest:241,-990,-100;@8956:cue:2" \
	    "COOP_STEPS=+0:tp:38.69,-727.69,22.5;@cue:1:enter;@cue:2:exit;~3500:tp:230.2,-996.4,-100"
	EXPECT host "group: ped [0-9]+ \\(model 26\\) follows the guest's stand-in"
}
