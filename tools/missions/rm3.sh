# RM3 Ray's third mission (script 56, RAY3, "Bomb Da Base: Act III"?, the truck of crates). Cutscene R3_ED (42 s), then a Bobcat (112) with a Yakuza?
# driver (model 61, type 4, the doors locked, bullet/fire/explosion/melee proof, only damaged by the player, cannot be dragged out) cruises around
# Staunton from -53,-1380.5 (wander, cruise 20, up to 50 when the player is within 20 m, 100 after the first drop; it is teleported to the nearest road
# node when it stalls 5 s or gets stuck upside down, and recreated if it is lost or over 150 m away for 15 s) carrying six crates (model 1367 `files`,
# collision off) on its bed. Each time the Bobcat loses health (more than 1 in a frame, while upright: a ram, `hitcar:100` here; its health is then put
# back to 1000) one crate pops off (collision on, thrown up 16 m/s, a blip; the first one also gives two stars) and the script waits for a player within
# 1.5 m of it (3D from 0.5 s on, 2D after 10 s, 30 m after 2 min, WAIT in the main loop at 1646): the crate is picked up (counter COLLECT) and the Bobcat
# can be hit again. After 6 (WAIT 4479): get into any car (RM3_1), then out of it (WAIT 4514; the script stores the car and blips it, RM3_7) and blow that
# car up (any way, dead = passed: WAIT 4585). The Bobcat flees at speed, so each round `tocar:bobcat` (the player is set beside it), `hitcar`, then
# `toobj:m=files:c=1` (the nearest crate WITH collision: the ones still on the bed have none) 3.8 s later (it has been thrown up and comes down).
# No story globals needed.
# The guest variant: the guest does the hits (events), the crate pick-ups (its own position counts) and the car (the host's `spawn`, the guest sits in it,
# gets out and blows it up). The guest walks to the Bobcat's start first (a mirror car exists only within 160 m of the guest) and every round puts
# itself beside the mirror Bobcat (the truck runs 100-150 m between rounds). In the last stage the script's IS_PLAYER_IN_ANY_CAR wait-while-in-car is
# the host's check (false for a host on foot, the retry makes it true for the guest in a car): the loop is left at once, the guest's car is
# stored (the final wait is for that car to be dead), so the guest only has to blow it up once it is out (a car the guest sits in is no `hitcar` target).
rm3_round(){ echo "$1;~500:hitcar:100:far:m=bobcat;~3800:toobj:m=files:c=1;~2500:say:rm3_crate"; }
scn_mission_rm3(){ mission_run RM3 240 "COOP_STEPS=+1000:launch:56;@1646:$(rm3_round tocar:bobcat);$(rm3_round tocar:bobcat);$(rm3_round tocar:bobcat);$(rm3_round tocar:bobcat);$(rm3_round tocar:bobcat);$(rm3_round tocar:bobcat);@4479:spawn:stallion;~1000:enter;@4514:exit;@4585:hitcar:1500:far:m=stallion"; }
rm3_ground(){ echo "~2500:tocar:bobcat;~500:hitcar:100:far:m=bobcat;~3800:toobj:m=files:c=1;~1500:say:rm3_crate"; }
scn_mission_rm3_guest(){
	mission_run RM3 240 "COOP_STEPS=+1000:launch:56;@1646:cue:1;@4479:spawn:stallion:39,-715,0;~500:cue:2;@4514:cue:3" \
	    "COOP_STEPS=@cue:1:tp:-53,-1372,-100$(for i in 1 2 3 4 5 6; do echo -n ";$(rm3_ground)"; done);@cue:2:tp:39,-711,-100;~3000:enter;@cue:3:exit;~3000:hitcar:1500:far:m=stallion"
	EXPECT host "script check satisfied by the guest"
}
