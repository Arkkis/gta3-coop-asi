# HM_5 (Hoods, script 78, HOOD5, cutscene HD_PH5). A hood (model 22) stands at -640.9,-28.75 with a bat pickup (172) at -637,-28.5: any player within 8 m of him
# makes him the leader's follower (SET_PLAYER_AS_LEADER, loop WAIT ~1160), he talks for three mission-audio lines (H5_A..C, WAIT 1583/1876/2169; the .wav files play on
# Xvfb), then nine hoods (pedtype 13 model 23, 250 health, SET_CHAR_ONLY_DAMAGED_BY_PLAYER) are made at -237..-222 x 270..315 and go for the player once he is in
# -247..-209 x 250..334 (WAIT 3077). Each must die by the bat: HAS_CHAR_BEEN_DAMAGED_BY_WEAPON ped 1 (WEAPONTYPE_BASEBALLBAT), else HM5_3 fails; a gun shot in the area
# (IS_PLAYER_SHOOTING_IN_AREA) gives them Uzis and fails too; the companion dying fails (HM5_4). `kill:9:far:m=23:w=1` is the bat (the kill step takes a weapon type now).
# The test stands at -640,-18 first (the main script, not running, would have put the player at the contact). The guest meets the companion, walks to the fight and kills
# with hit events of weapon 1.
scn_mission_hm5(){ mission_run HM_5 300 "COOP_STEPS=+500:tp:-640,-18,-100;~2000:launch:78;@1133:tp:-637,-24,-100;@3055:tp:-232,262,-100;~3000:kill:9:far:m=23:w=1"; }
scn_mission_hm5_guest(){	# the guest meets the companion, walks to the fight and kills the nine hoods with the bat (hit events of weapon 1)
	mission_run HM_5 300 "COOP_STEPS=+500:tp:-640,-18,-100;~2000:launch:78;@1133:cue:1;@3055:cue:2;~4000:cue:3" \
	    "COOP_STEPS=@cue:1:tp:-637,-24,-100;@cue:2:tp:-232,262,-100;@cue:3:kill:9:far:m=23:w=1"
	EXPECT host "script check satisfied by the guest"
}
