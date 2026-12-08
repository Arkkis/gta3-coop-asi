# RM5 (Ray Machowski 5, script 58, RAY5). Cutscene R5_PB, then an ambulance (model 106, driver ped $3247, ONLY_DAMAGED_BY_PLAYER while off
# screen) is created at 387.25,4.5 and drives off toward one of three waypoints (state $3245 0, WAIT 1477): the player within 25 m of
# it starts the chase (cruise 28, wanted +2; state 1, WAIT 2077); once its health is under 900 (NOT IS_CAR_HEALTH_GREATER 900) a body-cast
# object (-170, hit-able, blip) is thrown out of it and the player must damage it (HAS_OBJECT_BEEN_DAMAGED $3246, WAIT 2942) to pass at 3403.
# Four armed ped guards (model 2) wait near 414,-1060 / 365,-1146 / 331,-1184 / 336,-1122 (not needed). Steps: tp beside the ambulance
# (387,12), a ram (hitcar:200) for the health, then hitobj (the verb wrecks the nearest script object, as a bullet or a blow would).
scn_mission_rm5(){ mission_run RM5 240 "COOP_STEPS=+1000:launch:58;@1477:tp:387,12,-100;@2077:hitcar:200:far;@2942:hitobj:far"; }
# Guest variant: the guest stands by the ambulance (the 25 m locate and the chase are either-player checks), wrecks its health with a
# hit event (hitcar), then damages the body cast with grenade-type explosions of its own (boom: the guest's explosion goes to the host as an
# EV_EXPL event and the host's TriggerExplosion damages the object; each takes 150 off the cast's 1000 health, it is damaged under 200 =
# 6 of them). Bullets and blows never reach the cast in this engine (the only damage paths are explosions and collisions).
rm5_booms=""; for _i in 1 2 3 4 5 6 7 8; do rm5_booms="$rm5_booms;~700:boom:far"; done
scn_mission_rm5_guest(){
	mission_run RM5 240 "COOP_STEPS=+1000:launch:58;@1477:cue:1;@2942:cue:2" \
	    "COOP_STEPS=@cue:1:tp:387,12,-100;~2000:hitcar:200:far;@cue:2:say:cast_up$rm5_booms"
	EXPECT host "script text PRINT_NOW RM5_2"	# the chase starts on the guest's locate alone: the host stays at Ray's flat (the locate loops use PlayerCandidate, which prints no "satisfied by the guest" line)
	EXPECT host "script text PRINT_NOW RM5_6"	# the ambulance took the guest's hit event (health under 900): the cast was thrown out
	EXPECT host "guest's explosion type 0 shown" 6
}
