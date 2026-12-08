# HM_2 (Hoods, script 75, HOOD2, cutscene HD_PH2; RC Triad Bomb-buggy). The van (model 149) at -682,76.6 must be sat in (loop WAIT 784); the script then
# gives the player the RC buggy (GIVE_REMOTE_CONTROLLED_CAR_TO_PLAYER, 5 buggies, the player stays seated in the van) and the mission passes when three Securicar-
# model vans (118: -841,-130; -437,-67; -1172,467; SET_CAR_ONLY_DAMAGED_BY_PLAYER, wandering at 12) are dead ($4180 = 3; the loop waits at 1316). Leaving the
# van (not in any car) fails ("HM2_2"). The RC buggy itself is the host's only (the script gives it to one player) and is NOT driven here: `hitcar:1000:far:m=securica`
# wrecks the nearest live van instead of the buggy's blast (the step skips wrecks now). The guest variant: the guest walks up to each van (mirror cars exist
# within 160 m only), its hit events wreck them (the host applies them as the stand-in).
scn_mission_hm2(){ mission_run HM_2 300 "COOP_STEPS=+500:tp:-682,70,-100;~2000:launch:75;@765:tp:-682,70,-100;~800:enter;@1294:hitcar:1000:far:m=securica;~3000:hitcar:1000:far:m=securica;~3000:hitcar:1000:far:m=securica"; }
scn_mission_hm2_guest(){	# the RC buggy is the host's (it is given to one player); the guest takes the part its shots would: its hit events wreck the three target vans, the guest walking up to each (mirror cars exist within 160 m only; SET_CAR_ONLY_DAMAGED_BY_PLAYER lets the stand-in's hits through)
	mission_run HM_2 300 "COOP_STEPS=+500:tp:-682,70,-100;~2000:launch:75;@765:tp:-682,70,-100;~800:enter;@1294:cue:1" \
	    "COOP_STEPS=@cue:1:tp:-841,-125,-100;~2500:hitcar:1000:far:m=securica;~1000:tp:-437,-62,-100;~2500:hitcar:1000:far:m=securica;~1000:tp:-1172,462,-100;~2500:hitcar:1000:far:m=securica"
}
