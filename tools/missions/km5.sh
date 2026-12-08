# KM5 Kenji's fifth mission (script 53, KENJI5, the Yakuza hunt): after the cutscene K5_SD (34 s) the script shows two red spots (39.25,-880.56,34 and
# -55.4,-974.3,25.4, then random ones at least 110 m from the player, GET_CLOSEST_CHAR_NODE in x -173..460, y -1627..100, and a new one after 80 s of
# no kill) and a KILLS counter: within 90 m (2D) of a spot a Yakuza (pedtype 11, model 18, only damaged by the player, wanders) is created there
# and its radar blip becomes a ped blip; each death counts one and brings a new spot; 8 kills pass (WAIT 4624, the one loop). The spots are random,
# so the steps use `toblip` (cooptest.inc: this player to the nearest plain coordinate blip of the radar, sprite none) then `kill:1:far:m=18`.
# THE LOOP ENDS WHEN THE SPOTS RUN OUT, not at 8 kills: every kill takes a spot and adds two (net +1) and shortens the spots' time by 10 s (80 s down
# to 10 s); the oldest unvisited spot expires each time the timeout passes (KM5_2), and only when no spot is left does the script check kills >= 8
# (pass) or fail (KM5_3). So after the 8th kill the test waits for ~10 spots x 10 s, and must stand away from any live Yakuza (one alive within 90 m
# is a spot that never expires: a trailing toblip ended the first runs there): the player goes to the Portland yard, 800 m from the spot range.
# The whole mission takes about 3 minutes. No story globals needed; no car needed.
# The guest variant: the guest does the same on its own radar (the host's blips arrive in the misc packet) and its hits go to the host as events.
km5_hunt(){	# n rounds of toblip + kill (the ped is made when the player is within 90 m of the spot), then the player leaves for Portland
	local i s="${2:-@4624}:toblip"; for ((i=0;i<$1;i++)); do s="$s;~2500:kill:1:far:m=18"; [ $((i+1)) -lt $1 ] && s="$s;~1500:toblip"; done; echo "$s;~2000:tp:1300,-868,-100"
}
scn_mission_km5(){ mission_run KM5 300 "COOP_STEPS=+1000:launch:53;$(km5_hunt 8)"; }
scn_mission_km5_guest(){	# the guest hunts the Yakuza (its own radar shows the host's spots), the host only runs the script
	mission_run KM5 300 "COOP_STEPS=+1000:launch:53;@4624:say:km5_spots;~2500:cue:1" "COOP_STEPS=$(km5_hunt 8 @cue:1)"
	EXPECT guest "test: step kill: mirror ped [0-9]+ at" 8	# (the spawn check is a Script5 locate loop: it prints no "script check satisfied by the guest" audit line)
	EXPECT host "script text PRINT_NOW KM5_1" 8
}
