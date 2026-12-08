# LOVE7 (script 70, Donald Love's last mission, cutscene D7_MLD; passed in 13 s). The script is only a cutscene: it puts the player at
# 82.4,-1548.4,28 (Love Media roof), plays D7_MLD, fades, restores the camera and passes (REGISTER_MISSION_PASSED at 372).
# Nothing in it the guest can do (no locate, no car, no kill): no _guest variant. No story globals are read.
scn_mission_love7(){ mission_run LOVE7 90 "COOP_STEPS=+1000:launch:70"; }
