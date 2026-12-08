# AS2 (Asuka, script 72, ASUSB2, cutscene A7_ETG; counter KILLS to 9, timer 470 s from the first camera). Nine surveillance cameras (script objects, model
# 1403 = -179, a guard each: pedtype 12 models 20/21) at 1342,-821 (made within 150 m), 1351,-259.5 (zone LITTLEI), 286,-668 (made at once),
# 28,-850 (PARK), 14,-1140 and 73,-1360 (SHOPING), 283,-1492 (YAKUSA), -644,-721.5 (AIRPORT), -1255,-113 (SUB_IND); each is made by the loop (WAIT
# 1721, window @1699) when the player stands in its zone; a camera counts when HAS_OBJECT_BEEN_DAMAGED (= bRenderDamaged or hidden), and after
# the 1st, 2nd, 5th and 7th the script says a text with WAIT 3000 (up to 12 s away from the loop), so the steps wait for the loop (@1699), then 700 ms
# for the camera to exist, then smash it. A car with its driver is made at -706,-285 once the airport and SUB_IND cameras exist (not needed).
# Host: `hitobj:far:m=1403` (the engine's ObjectDamage on the nearest camera). Guest: a bullet never damages a script object in vanilla (only
# collisions and explosions do) and the guest's ObjectDamage is off, so the guest blows each camera up with `boom:m=1403` (its grenade-type
# explosion goes to the host as an event, the host's blast breaks the camera); the host's `$4034>=k` (cameras down) then `@1699` cue the next spot.
as2_cam(){	# the player at x,y; 1.5 s for the camera and its guard to be made; once the script is back in its main loop (the text pauses after a camera are WAIT 3000) the nearest camera (model 1403) is smashed
	echo "tp:$1,$2,-100;~1500:say:cam;@1699:say:loop;~700:hitobj:far:m=1403"
}
scn_mission_as2(){ mission_run AS2 300 "COOP_STEPS=+1000:launch:72;@1717:$(as2_cam 1342 -815);~1000:$(as2_cam 1351 -254);~1000:$(as2_cam 286 -662);~1000:$(as2_cam 28 -845);~1000:$(as2_cam 14 -1135);~1000:$(as2_cam 73 -1354);~1000:$(as2_cam 283 -1487);~1000:$(as2_cam -644 -716);~1000:$(as2_cam -1255 -108)"; }
as2_gcam(){	# k x y: the guest at the camera k's spot when the host's script is back in its loop with k-1 cameras down; 2.5 s for the camera, then its grenade blast
	echo "@cue:$1:tp:$2,$3,-100;~2500:boom:m=1403"
}
as2_hcue(){ echo "\$4034>=$1:say:down$1;@1699:cue:$(($1+1))"; }
scn_mission_as2_guest(){	# the guest blows the cameras up (its explosion events: a guest bullet never damages an object, a blast does)
	mission_run AS2 300 "COOP_STEPS=+1000:launch:72;@1717:cue:1;$(as2_hcue 1);$(as2_hcue 2);$(as2_hcue 3);$(as2_hcue 4);$(as2_hcue 5);$(as2_hcue 6);$(as2_hcue 7);$(as2_hcue 8)" \
	    "COOP_STEPS=$(as2_gcam 1 1342 -815);$(as2_gcam 2 1351 -254);$(as2_gcam 3 286 -662);$(as2_gcam 4 28 -845);$(as2_gcam 5 14 -1135);$(as2_gcam 6 73 -1354);$(as2_gcam 7 283 -1487);$(as2_gcam 8 -644 -716);$(as2_gcam 9 -1255 -108)"
	EXPECT host "script check satisfied by the guest"
}
