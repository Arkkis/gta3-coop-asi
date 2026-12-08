# AS3 (Asuka, script 73, ASUSB3, cutscene A8_PS 46 s, end cutscene A9_ASD; the drug-run boat job). A boat (model 143 Predator; 120 and 142 also count) lies at -330.5,-1462.4
# (z 0: the sea; `tocar` + `enter`, a walk to it lands on the bridge above), 210 s timer ($4071). Drive it to the buoys' bay, -805,-1310 within 15 m (the loop at 2289 -> 3498),
# then at timer < 91 s START_DRUG_RUN starts the Cesna (CPlane::CreateIncomingCesna, drug-run plane, starts over the sea at -2111,517; model MI_DEADDODO like the sky's ambient planes, so the
# test finds it through CPlane::FindDrugPlaneCoordinates, not the pool) and the script waits at 3892 for it to be shot down (HAS_DRUG_PLANE_BEEN_SHOT_DOWN: CPlane::TestRocketCollision, 25 m;
# its crash is frame-counted 62 frames later in CPlane::ProcessControl, status 2) or to land/leave (fail 8146). `setglobal:4071:90000` skips the 2 minutes. `shoot:plane` is a rocket blast
# 15 m over the plane plus the host's rocket test (a blast on the plane itself wrecked it at once, before the crash sequence set the status); `:wait` fires on a frame the plane's position has just changed:
# it sits at its creation spot 1100 m from its path until the first path update (a guest shot there under lag missed the host's plane); the guest's blast goes 15 m ahead and 12 m up (the host gets it a one-way delay later, the plane flies 45-65 m/s, the test reaches 25 m). Then eight packages (model 1366
# packagelarge, flung at the crash, falling from z 150 around -1215,1157; the 11 buoys 1373 are the sea markers) are picked by being within 4 m of each in the boat (`toobj:m=packagelarge`
# every 1.2 s; 7 steps were enough), the stash at 367.25,-328 (on foot, within 1 m: a car warped to 360,-322, `exit`, then `tp` onto it) and the end cutscene passes. Cars in the air
# cannot leave: put the boat on the ground first. The guest variant: it takes the boat (`enter:0:wait`), the host warps the guest's boat (tpguest), the guest's rocket blast (explosion event ->
# GuestRocketAt) shoots the plane down (`shoot:plane:wait`: the guest learns of the plane from the misc packet), the host warps its boat onto the packages (`tpguest:obj:m=packagelarge`), the guest walks to the stash.
as3_pk(){ local i s=""; for ((i=0;i<$1;i++)); do s+=";~1200:toobj:m=packagelarge"; done; echo "${s#;}"; }
scn_mission_as3(){ mission_run AS3 500 "COOP_STEPS=+1000:launch:73;@2285:tocar;~800:enter;~1500:tp:-805,-1310,-100;~3000:setglobal:4071:90000;@3888:shoot:plane:wait;@4780:say:packages;$(as3_pk 8);~1500:tp:360,-322,-100;~2500:exit;~3500:tp:367,-328,18.4"; }
as3_gpk(){ local i s=""; for ((i=0;i<$1;i++)); do s+=";~1200:tpguest:obj:m=packagelarge"; done; echo "${s#;}"; }
scn_mission_as3_guest(){	# the guest drives the car to the bay, shoots the drug plane down (its rocket's explosion event), collects the packages in the car and brings the last one to the stash on foot
	mission_run AS3 500 "COOP_STEPS=+1000:launch:73;@2285:cue:1;~5000:tpguest:-805,-1310,-100;~3000:setglobal:4071:90000;@3888:cue:2;@4780:say:packages;~14000:say:landed;$(as3_gpk 8);~1500:tpguest:360,-322,-100;~2500:cue:3;~4000:cue:4" \
	    "COOP_STEPS=@cue:1:tp:-330,-1455,-100;~800:tocar;~800:enter:0:wait;@cue:2:shoot:plane:wait;@cue:3:exit;@cue:4:tp:367,-328,18.4"
	EXPECT host "script check satisfied by the guest"
}
