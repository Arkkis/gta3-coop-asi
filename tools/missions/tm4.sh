# TM4 Toni's fourth mission: script 33 TONI4, key TM4 (T4_TAT cutscene ~25 s; the player ends at 1219.5,-321 with a pair of followers,
# Toni's two guards, who are in the group and are deleted past 120 m). Three triad leaders (model 13, armour 100, only damaged by the
# player, stay in place) at 906.4,-541.4 / 968.6,-682.2 / 968.25,-1136.75 with blips; within 80 m of the player (either player,
# LOCATE_PLAYER_ANY_MEANS_CHAR_2D) each gets two guards (model 13) at its feet who attack. The script waits (WAIT 1687) until $1945 = 3,
# each leader dead; pass is immediate. Zone checks (PORT_W / FISHFAC / CHINA) only change threat flags and play audio.
# Steps: tp to a leader's spot (the guards appear), `kill:3:m=13` (leader + guards: all three nearest model-13 peds), the next spot.
# _guest: the guest tp's to each spot and kills with hit events on mirror peds, so the guards' creation (an either-player locate), the armour
#   and the "only damaged by player" check run for the guest's stand-in. The host first goes to 1300,-900 (400 m from everything): Toni's two
#   followers follow the HOST, and while a companion follows only the host the guest's locates do not count (CCoop::CompanionWithHostOnly,
#   by design: the guest then passes no locate and the leaders' guards never appeared); 120+ m from every player they are deleted (the
#   script's DELETE_CHAR), none is left, and the guest counts again.
scn_mission_tm4(){ mission_run TM4 200 "COOP_STEPS=+1000:launch:33;@1687:tp:906.4,-540,-100;~2000:kill:3:m=13;~1000:tp:968.5,-680.5,-100;~2000:kill:3:m=13;~1000:tp:968.3,-1135,-100;~2000:kill:3:m=13"; }
scn_mission_tm4_guest(){
	mission_run TM4 200 "COOP_STEPS=+1000:launch:33;@1687:tp:1300,-900,-100;~500:cue:1;~7000:cue:2;~7000:cue:3" \
	    "COOP_STEPS=@cue:1:tp:906.4,-540,-100;~2500:kill:3:m=13;@cue:2:tp:968.5,-680.5,-100;~2500:kill:3:m=13;@cue:3:tp:968.3,-1135,-100;~2500:kill:3:m=13"
	EXPECT host "script check satisfied by the guest"
}
