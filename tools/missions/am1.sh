# AM1 Sayonara Salvatore (Asuka, script 44, ASUKA1). Cutscene A1_SS0, then the script waits (WAIT 2008-2110) until the game
# clock reaches the deadline it printed (start hour + 3, :30; the test world starts about 04:08, so the `clock:7:29` step jumps there;
# the hour is not fixed by the script, check the log line `step clock: game time was`). It then makes three mafia cars and eight
# goons, and waits (WAIT 3185) for a player in 873..927 x -443..-378 (the blip is 894,-417,15.25): control locked, widescreen
# camera cutscene while the goons walk up (WAIT 3381-3438), then Salvatore (special ped, model 26, only damaged by the player) is
# created and heads for a car and Salvatore's garage $67 at 1438,-183 (WAIT 8371 while he is on foot). Killing him passes;
# the garage closing on his car (AM1_7) or the clock running out fails. Goons that spot the player alert the mafia ($2499), not a fail.
# _guest: the guest walks into the area (either player counts) and shoots Salvatore (hit events: the stand-in's kill).
scn_mission_am1(){ mission_run AM1 200 "COOP_STEPS=+1000:launch:44;@2008:clock:7:29;@3185:tp:894,-417,-100,0;@8371:kill:1:far:m=26"; }
scn_mission_am1_guest(){
	mission_run AM1 200 "COOP_STEPS=+1000:launch:44;@2008:clock:7:29;~500:cue:1;@8371:cue:2" \
	    "COOP_STEPS=@cue:1:tp:894,-417,-100,0;@cue:2:kill:1:far:m=26"
	EXPECT host "script check satisfied by the guest"
}
