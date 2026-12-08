# AS1 (Asuka, script 71, ASUSB1, cutscene A6_BAIT; counter KILLS to 12). Three Cartel car loads (model 95, 4 men each,
# models 20/21) start at -996.8,-247.5 (airport), -876.6,562.8 (BIG_DAM) and -459,251.5 and chase "the player" (SET_CAR_MISSION 2) once he
# comes within 30-40 m of their start; they must reach the Yakuza base on the hill (-1185,105, z 70, 17x30x3) where the crew gets out and fights
# the six Yakuza guards (models 16/17, created in BIG_DAM/SUB_IND). Main loop WAIT 1640. Failing (AS1_H): a car's crew leaves it anywhere but
# at the base ($3887 > $3886): the player on foot within 10 m of a car while he is outside the base box (-1254..-1178 x 85..160), a car under
# 250 health, a car stopped or upside down while on screen. Passing: 12 dead cartel men ($3885) and 3 cars arrived ($3886 > 2, no matter who
# killed them: the guards kill about half). Cars run 22 m/s: the test visits each start spot for 1.5 s (25 m away, not on top of the car: it
# would be within 10 m a second later) and then stands in the base; the step `$3886>=3` waits for the third arrival, then kill:12:far:m=20,21.
# The guest variant is the bait: it makes the whole tour and kills the crews with hit events; either-player locates and IS_PLAYER_IN_ZONE take it.
scn_mission_as1(){ mission_run AS1 400 "COOP_STEPS=+1000:launch:71;@1640:tp:-997,-225,-100,0;~1500:tp:-877,535,-100,180;~1500:tp:-459,226,-100,180;~1500:tp:-1190,100,70,0;\$3886>=3:say:arrived;~3000:kill:12:far:m=20,21"; }
scn_mission_as1_guest(){	# the guest is the bait: it visits the three cars' spots and the Yakuza base, and kills the cartel
	mission_run AS1 400 "COOP_STEPS=+1000:launch:71;@1640:cue:1;\$3886>=3:cue:2" \
	    "COOP_STEPS=@cue:1:tp:-997,-225,-100,0;~1500:tp:-877,535,-100,180;~1500:tp:-459,226,-100,180;~1500:tp:-1190,100,70,0;@cue:2:kill:12:far:m=20,21:wait;~4000:kill:12:far:m=20,21:wait"
	EXPECT host "script check satisfied by the guest"
}
