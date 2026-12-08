# AM4 Payday for Ray (Asuka, script 47, ASUKA4). Cutscene A4_PDR, then a 211 s timer and four payphones that ring one after the other
# (script phones $305-$308 at the map's booths): 229.2,-1537.6 (Shoreside), -53.5,-699, 204.8,-135, 60.3,-964.8. Each loop (WAIT 1047,
# 1302, 1557, 1812) ends when a player stands at the phone (1x1x3) AND IS_PLAYER_LIFTING_A_PHONE (the call: a camera shot, the
# messages 3 s each, the script waits for them to end); after the fourth the blip is 38.75,-725.4,22.75 (WAIT 2058), then the
# cutscene R0_PDR2 and M_PASS. The `tophone:x,y` step (cooptest.inc) stands the player 0.7 m in front of the nearest phone facing it,
# which is all a host player needs for the call to start (CPhoneInfo::Update: within 1 m, facing it, on foot); a guest in the same
# place takes the call itself (CCoop::GuestAtPhone: no animation, the host stays free, IS_PLAYER_LIFTING_A_PHONE counts bGuestCall).
# _guest: the guest takes all four calls and walks to the last blip; the host stays at the yard (a phone rings for the guest
# wherever the host is, GuestNear 30 m).
scn_mission_am4(){ mission_run AM4 240 "COOP_STEPS=+1000:launch:47;@1047:tophone:229.2,-1537.6;@1302:tophone:-53.5,-699;@1557:tophone:204.8,-135;@1812:tophone:60.3,-964.8;@2058:tp:38.75,-725.4,-100,0"; }
scn_mission_am4_guest(){
	mission_run AM4 240 "COOP_STEPS=+1000:launch:47;@1047:tp:1300,-868,-100,0;~500:cue:1;@1302:cue:2;@1557:cue:3;@1812:cue:4;@2058:cue:5" \
	    "COOP_STEPS=@cue:1:tophone:229.2,-1537.6;@cue:2:tophone:-53.5,-699;@cue:3:tophone:204.8,-135;@cue:4:tophone:60.3,-964.8;@cue:5:tp:38.75,-725.4,-100,0"
	EXPECT host "the guest took the payphone call" 4
}
