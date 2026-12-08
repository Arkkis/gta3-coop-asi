# FM21 (script 37, FRANK21; Frankie, the S3_RTC cutscene only).
# The script is a single cutscene (about 40 s, texts FM3_C..FM3_I) and then REGISTER_MISSION_PASSED "FM21": no objective, no
# locate, nothing the player does. launch:37 over the test world is all it needs.
# No _guest variant: the mission gives the guest nothing to do (the guest sees the cutscene replay, which `mission_run` already
# checks through "text from host").
scn_mission_fm21(){ mission_run FM21 120 "COOP_STEPS=+1000:launch:37"; }
