# YD3 (script 65, YARD3, Yardie mission 3: steal three gang cars). Cutscene YD_PH3 (20 s); blip at 260,-798. Sit in a diablos (137),
# a mafia (134) and a yakuza (136) car (IS_PLAYER_IN_MODEL, WAIT 744), each with health > 900 and not visibly damaged (else it is told to
# get it sprayed first), and put each into the mission garage $73 (x 257..263 y -803..-795.5, door3_garage on the north side at y -794,
# Staunton, SET_GARAGE type 1: IS_CAR_IN_MISSION_GARAGE at 1212 once the garage has closed on it: the player's own car in the box, the
# player out and 2 m clear of it, no other car touching; the garage then destroys the car (so the next one can use the same spot)).
# Three different models stored: passed (1598).
# The garage floor (garage_kb, z 26.9) is a map object: `FindGroundZForCoord` does not see it (top-most building surface is the street at
# 21) and the object only has collision while a player is near (the host must stand within ~30 m, else a car spawned there falls to
# z -2). So: tp the host to the alley 262,-786 (z hint 27: `tp` finds that ground), then `spawn:model:260,-799,0,27` (z given: 4th
# number), `tocar` + `enter` + `exit`, tp out to the alley. 53 s plain.
scn_mission_yd3(){ mission_run YD3 240 "COOP_STEPS=+1000:launch:65;@744:tp:262,-786,27;~1500:spawn:diablos:260,-799,0,27;~1500:tocar:diablos;~500:enter;~2500:exit;~3000:tp:262,-786,27;~5000:spawn:mafia:260,-799,0,27;~1500:tocar:mafia;~500:enter;~2500:exit;~3000:tp:262,-786,27;~5000:spawn:yakuza:260,-799,0,27;~1500:tocar:yakuza;~500:enter;~2500:exit;~3000:tp:262,-786,27"; }
# _guest: the guest sits in each car in the garage box and gets out (the host stands 36 m off); the script's IS_PLAYER_IN_MODEL,
# STORE_CAR_PLAYER_IS_IN and IS_CAR_IN_MISSION_GARAGE are satisfied by the guest (its car is the target; the garage destroys the host's copy).
scn_mission_yd3_guest(){
	mission_run YD3 240 "COOP_STEPS=+1000:launch:65;@744:tp:262,-760,-100;~500:cue:1;~3000:spawn:diablos:260,-799,0,27;~2500:cue:2;~3000:cue:3;~8000:spawn:mafia:260,-799,0,27;~2500:cue:4;~3000:cue:5;~8000:spawn:yakuza:260,-799,0,27;~2500:cue:6;~3000:cue:7" \
	    "COOP_STEPS=@cue:1:tp:262,-786,27;@cue:2:enter;@cue:3:exit;~2500:tp:262,-786,27;@cue:4:enter;@cue:5:exit;~2500:tp:262,-786,27;@cue:6:enter;@cue:7:exit;~2500:tp:262,-786,27"
	EXPECT host "script check satisfied by the guest"
}
