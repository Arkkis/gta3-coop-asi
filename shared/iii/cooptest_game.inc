// GTA III only parts of the test hooks (cooptest_game.h includes this, so cooptest_hooks.cpp compiles it before its tables)
}	// (out of namespace CoopTest for the headers)
#include "Plane.h"
#include "Train.h"
#include "Bridge.h"
#include "TrafficLights.h"
namespace CoopTest {

static uint32 shootWatchUntil, shootWatchLast;
// shoot:plane:wait has fired at the plane, and when last
static bool shootFired;
static uint32 shootLastMs;
// the bodycast step: its health is logged on each change
static bool bodyCastWatch;
static int bodyCastLast;
// the firstperson step (guest): its camera held in first person while it looks at the player; fpOffSince: since when the script's camera
// took over
static uint32 fpUntil, fpOffSince;
static bool fpMouse, fpFree, fpOn;
// the boatfoam step: its object (a handle) gets the foam each frame till then
static int32 foamObjRef;
static uint32 foamUntil;
// the inair step: watched until then; the state last logged, the one seen now, for how many frames and since when
static uint32 airUntil, airCandAt;
static int8 airLast = -1, airCand = -1;
static int airCandN;
// the dmgobj step: its object (a handle) and HAS_OBJECT_BEEN_DAMAGED as last logged (+1)
static int32 dmgObjRef;
static int dmgObjLast;

// plane:ms (host): the drop-off Cessna jumps ahead along its 521 s flight (it is over the drop zone 120-240 s in)
static void
Step_plane(CPed *me, const char *verb, char *args)
{
	if(isHost){
		// the drop-off Cessna flies for 521 s from this moment
		DropOffCesnaMissionStartTime -= atoi(args);
		printf("[COOP] test: step plane: the drop-off plane is %d ms further along its flight\n", atoi(args));
	}
}

// planepos (either side): the drug-run plane's status and position here (a rocket blast aimed at it must be within 25 m of the host's)
static void
Step_planepos(CPed *me, const char *verb, char *args)
{
	int32 st[4];
	CPlane::CoopState(st);
	if(st[0] == 1){
		CVector pp = CPlane::FindDrugPlaneCoordinates();
		printf("[COOP] test: planepos: %s drug plane status 1 at %.1f %.1f %.1f at wall %u\n",
			isHost ? "host" : "guest", pp.x, pp.y, pp.z, NowMs());
	}
	else printf("[COOP] test: planepos: %s drug plane status %d\n", isHost ? "host" : "guest", (int)st[0]);
}

// jets (either side): every ambient plane (the airport's jumbos and the high cruisers, CPlane::UpdatePlanes off CCoop::SyncedMs) with
// its position and the synced clock: the two games' lines at the same synced ms name the same spots (a plane flies 0.5 m in a ms at
// most: compare by the clock)
static void
Step_jets(CPed *me, const char *verb, char *args)
{
	CPool<CVehicle,CAutomobile> *vp = CPools::GetVehiclePool();
	int n = 0;
	for(int i = 0; i < vp->GetSize(); i++){
		CVehicle *v = vp->GetSlot(i);
		if(!v || v->m_vehType != VEHICLE_TYPE_PLANE) continue;
		printf("[COOP] test: jets: %s plane %d model %d at %.1f %.1f %.1f, synced ms %u, clump %d visible %d in world %d drop-off %d, %.0f m from the player\n",
			isHost ? "host" : "guest", n++, v->GetModelIndex(), v->GetPosition().x, v->GetPosition().y, v->GetPosition().z,
			CCoop::SyncedMs(), v->m_rwObject != nil, (int)v->bIsVisible, v->m_entryInfoList.first != nil,
			(int)((CPlane*)v)->m_bIsDropOffCesna, (v->GetPosition() - FindPlayerCoors()).Magnitude());
	}
	if(!n) printf("[COOP] test: jets: %s has no plane\n", isHost ? "host" : "guest");
}

// warpfromcar:x,y,z (host): WARP_PLAYER_FROM_CAR_TO_COORD's own code on player 0 (z -100: the ground)
static void
Step_warpfromcar(CPed *me, const char *verb, char *args)
{
	float x = 0.0f, y = 0.0f, z = -100.0f;
	sscanf(args, "%f,%f,%f", &x, &y, &z);
	if(isHost){
		CVehicle *was = me->InVehicle() ? me->m_pMyVehicle : nil;
		ScriptWarpPlayerFromCarToCoord(0, CVector(x, y, z));
		printf("[COOP] test: step warpfromcar: the host warped to %.0f %.0f, it was in car %d\n",
			x, y, was ? CPools::GetVehiclePool()->GetIndex(was) : -1);
	}
}

// bodycast:x,y (host): a body cast as a mission script makes it (CREATE_OBJECT), then its health (CObject::nBodyCastHealth, GET_BODY_CAST_HEALTH) is
// logged on each change
static void
Step_bodycast(CPed *me, const char *verb, char *args)
{
	float x = 0.0f, y = 0.0f;
	sscanf(args, "%f,%f", &x, &y);
	if(isHost){
		CStreaming::RequestModel(MI_BODYCAST, STREAMFLAGS_DONT_REMOVE);
		CStreaming::LoadAllRequestedModels(false);
		CObject *o = new CObject(MI_BODYCAST, false);
		o->ObjectCreatedBy = MISSION_OBJECT;
		CVector pos(x, y, CWorld::FindGroundZForCoord(x, y));
		pos.z += o->GetDistanceFromCentreOfMassToBaseOfModel();
		o->SetPosition(pos);
		o->SetOrientation(0.0f, 0.0f, 0.0f);
		o->GetMatrix().UpdateRW();
		o->UpdateRwFrame();
		CTheScripts::ClearSpaceForMissionEntity(pos, o);
		CWorld::Add(o);
		bodyCastWatch = true;
		bodyCastLast = CObject::nBodyCastHealth;
		printf("[COOP] test: step bodycast: the body cast is at %.1f %.1f %.1f, health %d\n",
			pos.x, pos.y, pos.z, (int)CObject::nBodyCastHealth);
	}
}

// throw:rocket|molotov|grenade (either side): this player's projectile through the engine's AddProjectile, as a shot or a throw makes
// it
static void
Step_throw(CPed *me, const char *verb, char *args)
{
	int w = !strcmp(args, "rocket") ? COOP_WEAPON_ROCKETLAUNCHER : !strcmp(args, "molotov") ? COOP_WEAPON_MOLOTOV : COOP_WEAPON_GRENADE;
	CVector at = me->GetPosition() + me->GetForward()*1.0f + CVector(0.0f, 0.0f, 1.0f);
	bool ok = CProjectileInfo::AddProjectile(me, (eWeaponType)w, at, 1.0f);
	printf("[COOP] test: step throw: %s %s %s at %.0f %.0f %.0f\n",
		isHost ? "host" : "guest", args, ok ? "launched" : "refused", at.x, at.y, at.z);
}

// fires (either side): the ground fires burning within 30 m of this player (a molotov's)
static void
Step_fires(CPed *me, const char *verb, char *args)
{
	int n = 0;
	for(int i = 0; i < NUM_FIRES; i++){
		CFire &f = gFireManager.m_aFires[i];
		if(f.m_bIsOngoing && !f.m_pEntity && (f.m_vecPos - me->GetPosition()).Magnitude2D() < 30.0f) n++;
	}
	printf("[COOP] test: step fires: %s %d ground fires within 30 m\n", isHost ? "host" : "guest", n);
}

// missionped (host): the first ped the guest owns becomes a mission ped, as GET_RANDOM_CHAR_IN_AREA makes one
static void
Step_missionped(CPed *me, const char *verb, char *args)
{
	if(isHost){
		CPed *p = nil;
		for(int i = 0; i < host.numOwned && !p; i++) if(!host.owned[i].isVeh) p = host.owned[i].pm.ped;
		if(p){
			p->CharCreatedBy = MISSION_CHAR;
			p->bRespondsToThreats = false;
			++CPopulation::ms_nTotalMissionPeds;
			printf("[COOP] test: step missionped: owned ped %d is a mission ped now\n", CPools::GetPedPool()->GetIndex(p));
		}else printf("[COOP] test: step missionped: the guest owns no ped\n");
	}
}

// throwpower:p (either side): this player throws a grenade with power p hundredths, through CWeapon::Fire as a held and released key
// does; throwpower:arm first puts the grenades in hand
static void
Step_throwpower(CPed *me, const char *verb, char *args)
{
	int mi = CWeaponInfo::GetWeaponInfo(WEAPONTYPE_GRENADE)->m_nModelId;
	if(mi > 0 && !CStreaming::HasModelLoaded(mi)){
		CStreaming::RequestModel(mi, STREAMFLAGS_DONT_REMOVE);
		CStreaming::LoadAllRequestedModels(false);
	}
	TestGiveWeapon(me, WEAPONTYPE_GRENADE, 5);
	me->SetCurrentWeapon(WEAPONTYPE_GRENADE);
	// III's ProcessWeaponSwitch put the fist back next frame: the packet never carried the grenade and the avatar threw nothing
	if(me->IsPlayer()) ((CPlayerPed*)me)->m_nSelectedWepSlot = WEAPONTYPE_GRENADE;
	if(!strcmp(args, "arm")){
		printf("[COOP] test: step throwpower: grenades in hand\n");
		return;
	}
	((CPlayerPed*)me)->m_fAttackButtonCounter = atoi(args)/100.0f/0.0375f;
	CVector src = me->GetPosition() + CVector(0.0f, 0.0f, 1.0f);
	bool ok = me->GetWeapon()->Fire(me, &src);
	((CPlayerPed*)me)->m_fAttackButtonCounter = 0.0f;
	printf("[COOP] test: step throwpower: power %.2f (%s)\n", atoi(args)/100.0f, ok ? "thrown" : "not fired");
}

// faceped[:m=model] / lookped[:m=model] (host): TURN_PLAYER_TO_FACE_CHAR's / PLAYER_LOOK_AT_CHAR_ALWAYS's own code
// (ScriptPlayerFacesChar / ScriptPlayerLooksAtChar) on player 0 and the nearest script ped
static void
Step_faceped(CPed *me, const char *verb, char *args)
{
	if(!isHost) return;
	const char *pm = strstr(args, "m=");
	CPed *pl = CWorld::Players[0].m_pPed, *pp = pl ? NearestMissionPedTo(pl->GetPosition(), pm ? atoi(pm + 2) : -1) : nil;
	if(!pp){
		if(!stepRetrying) printf("[COOP] test: step %s: no script ped (tried again for 8 s)\n", verb);
		stepRetry = true;
		return;
	}
	if(verb[0] == 'f') ScriptPlayerFacesChar(pl, pp); else ScriptPlayerLooksAtChar(pl, pp);
	printf("[COOP] test: step %s: the host %s ped %d at %.0f %.0f, its heading %.0f\n",
		verb, verb[0] == 'f' ? "faces" : "looks at", CPools::GetPedRef(pp), pp->GetPosition().x, pp->GetPosition().y,
		RADTODEG(pl->m_fRotationCur));
}

// stoplook (host): STOP_PLAYER_LOOKING's own code
static void
Step_stoplook(CPed *me, const char *verb, char *args)
{
	if(isHost && CWorld::Players[0].m_pPed){
		ScriptPlayerStopsLooking(CWorld::Players[0].m_pPed);
		printf("[COOP] test: step stoplook: the host stops looking\n");
	}
}

// overriderestart:x,y,z,h / critrestart[:x,y,z,h] (host): OVERRIDE_NEXT_RESTART's / RESTART_CRITICAL_MISSION's own code (critrestart
// without a point: where the host stands, so a guest beside it stays out of the warp follow)
static void
Step_overriderestart(CPed *me, const char *verb, char *args)
{
	if(!isHost) return;
	CVector at = FindPlayerCoors();
	float h = 0.0f;
	if(sscanf(args, "%f,%f,%f,%f", &at.x, &at.y, &at.z, &h) < 2) at.z = -100.0f;
	if(verb[0] == 'o') ScriptOverrideNextRestart(at, h); else ScriptRestartCriticalMission(at, h);
	printf("[COOP] test: step %s at %.0f %.0f, heading %.0f\n", verb, at.x, at.y, h);
}

// cancelrestart (host): CANCEL_OVERRIDE_RESTART's own code
static void
Step_cancelrestart(CPed *me, const char *verb, char *args)
{
	if(isHost){
		ScriptCancelOverrideRestart();
		printf("[COOP] test: step cancelrestart\n");
	}
}

// ctrlcamera (host): what main's five gun-shop scenes run: SET_FIXED_CAMERA_POSITION 6 m off, ENABLE_PLAYER_CONTROL_CAMERA
// (ScriptEnablePlayerControlCamera), POINT_CAMERA_AT_POINT at the player
static void
Step_ctrlcamera(CPed *me, const char *verb, char *args)
{
	if(!isHost) return;
	CVector at = FindPlayerCoors() + CVector(6.0f, -6.0f, 4.0f), up(0.0f, 0.0f, 0.0f), look = FindPlayerCoors();
	TheCamera.SetCamPositionForFixedMode(at, up);
	CCoop::CutEvent(CUT_CAMERA_FIXED, 0, 0, 0, &at, nil, &up);
	ScriptEnablePlayerControlCamera();
	TheCamera.TakeControlNoEntity(look, 2, CAMCONTROL_SCRIPT);
	CCoop::CutEvent(CUT_CAMERA_AT_POINT, 2, 0, 0, &look);
	printf("[COOP] test: step ctrlcamera: fixed camera with the player's controls\n");
}

// restorecam (host): RESTORE_CAMERA_JUMPCUT's code
static void
Step_restorecam(CPed *me, const char *verb, char *args)
{
	if(isHost){
		TheCamera.RestoreWithJumpCut();
		CCoop::CutEvent(CUT_RESTORE_CAMERA_JUMPCUT);
		printf("[COOP] test: step restorecam\n");
	}
}

// firstperson:ms (guest or host): this game's camera is held in first person (as the look-around keys hold it, the mouse camera off)
// while it looks at the player, for ms
static void
Step_firstperson(CPed *me, const char *verb, char *args)
{
	fpUntil = NowMs() + (atoi(args) > 0 ? atoi(args) : 10000);
	fpMouse = CCamera::m_bUseMouse3rdPerson;
	fpFree = CCamera::bFreeCam;
	fpOn = true;
	fpOffSince = 0;
	printf("[COOP] test: step firstperson: held for %d ms\n", (int)(fpUntil - NowMs()));
}

// (host) a script command on the car the guest drives, through the command's own code:
static void
Step_carstatus(CPed *me, const char *verb, char *args)
{
	// carstatus:N SET_CAR_STATUS, carheading:deg SET_CAR_HEADING, carmove:m SET_CAR_COORDINATES m ahead, explodecar EXPLODE_CAR; each
	// waits up to 8 s for the guest to drive
	if(!isHost) return;
	CVehicle *gv = host.guestCurVeh >= 0 && host.guestCurSeat == 0 ? CPools::GetVehicle(host.guestCurVeh) : nil;
	if(!gv){
		stepRetry = true;
		if(!stepRetrying) printf("[COOP] test: step %s: the guest drives no car yet, waiting\n", verb);
		return;
	}
	if(!strcmp(verb, "carstatus")){
		int st = atoi(args);
		if(!CCoop::ScriptCarStatus(gv, st)) gv->SetStatus(st);
		printf("[COOP] test: step carstatus: asked %d of car %d, its status %d\n", st, HandleOfVehicle(gv), (int)gv->GetStatus());
	}else if(!strcmp(verb, "carheading")){
		gv->SetHeading(DEGTORAD((float)atof(args)));
		CCoop::ScriptPosedCar(gv, false, gv->GetPosition());
		printf("[COOP] test: step carheading: car %d to %.1f\n", HandleOfVehicle(gv), (float)atof(args));
	}else if(!strcmp(verb, "carmove")){
		CVector from = gv->GetPosition();
		CVector to = from + gv->GetForward()*(float)atof(args);
		gv->SetIsStatic(false);
		gv->Teleport(to);
		CCoop::ScriptPosedCar(gv, true, from);
		printf("[COOP] test: step carmove: car %d %.1f m ahead\n", HandleOfVehicle(gv), (float)atof(args));
	}else{
		CCoop::ScriptBlowsUpCar(gv);
		gv->BlowUpCar(nil);
		printf("[COOP] test: step explodecar: car %d wrecked %d\n", HandleOfVehicle(gv), (int)(gv->GetStatus() == STATUS_WRECKED));
	}
}

// clearcars (host): CLEAR_AREA_OF_CARS 3 m round the car the guest walks to or opens (waits up to 8 s for one), then whether that car
// is still there
static void
Step_clearcars(CPed *me, const char *verb, char *args)
{
	if(!isHost) return;
	CVehicle *cv = haveRemote && remote.claimVeh >= 0 && host.guestCurVeh < 0 ? CPools::GetVehicle(remote.claimVeh) : nil;
	if(!cv){
		stepRetry = true;
		if(!stepRetrying) printf("[COOP] test: step clearcars: the guest walks to no car yet, waiting\n");
		return;
	}
	int32 h = remote.claimVeh;
	CVector p = cv->GetPosition();
	// a street car (COOP_SPAWNRANDOM=1): the test spawn locks every car it parks, and the clear passed over a locked car (or a mission
	// car) before asking the guest
	cv->bIsLocked = false;
	printf("[COOP] test: step clearcars: car %d created by %d, deletable %d\n", h, (int)cv->VehicleCreatedBy, (int)cv->CanBeDeleted());
	CWorld::ClearCarsFromArea(p.x - 3.0f, p.y - 3.0f, p.z - 3.0f, p.x + 3.0f, p.y + 3.0f, p.z + 3.0f);
	CVehicle *after = CPools::GetVehicle(h);
	printf("[COOP] test: step clearcars: car %d %s\n", h, after == cv ? "still there" : "deleted");
}

// wideword (host): a help box whose one word is wider than any line, with a short one behind it
static void
Step_wideword(CPed *me, const char *verb, char *args)
{
	if(!isHost) return;
	static wchar text[96];
	int n = 0;
	while(n < 80) text[n++] = 'W';
	text[n++] = ' ';
	text[n++] = 'A';
	text[n] = 0;
	CCoop::textFor = 0;
	CHud::SetHelpMessage(text, false);
	CCoop::textFor = 1;
	printf("[COOP] test: step wideword: a word of 80 letters shown\n");
}

// waitskip (host): the first script waits a minute, as in a message wait the cross button ends
static void
Step_waitskip(CPed *me, const char *verb, char *args)
{
	uint8 *s = (uint8 *)CTheScripts::pActiveScripts;
	if(!isHost || !s) return;
	*(bool *)(s + 0x7A) = true;	// the byte CRunningScript::Process tests in front of the button
	((CRunningScript *)s)->m_nWakeTime = CTimer::GetTimeInMilliseconds() + 60000;	// the time the script goes on
	printf("[COOP] test: step waitskip: a script waits for a minute\n");
}

// mp3start (host): the radio starts the MP3 station part way in, as after the other player's choice of it
static void
Step_mp3start(CPed *me, const char *verb, char *args)
{
	if(!isHost) return;
	printf("[COOP] test: step mp3start: asked for\n");
	((void (__thiscall*)(void*, int, uint32, int))FN_unnamed_567D80)((void*)ADDR_unnamed_7341E0, 9, 5000, 0);
	printf("[COOP] test: step mp3start: back in the game\n");
}

// fadepeds (guest): the people in the other game's cars, here copies, marked as fading out on foot; :check counts those that still are
static void
Step_fadepeds(CPed *me, const char *verb, char *args)
{
	if(isHost) return;
	bool check = !strcmp(args, "check");
	int seated = 0, fading = 0;
	for(int i = 0; i < COOP_MIRROR_VEHS; i++)
		for(int k = 0; guest.mirrorVehs[i].veh && k < COOP_VEH_SEATS; k++){
			CPed *p = guest.mirrorVehs[i].occ[k];
			if(!p || guest.mirrorVehs[i].veh->bFadeOut) continue;
			seated++;
			if(!check) p->bFadeOut = true;
			fading += p->bFadeOut;
		}
	printf("[COOP] test: step fadepeds%s: %d seated, %d fading out\n", check ? " check" : "", seated, fading);
}

// forcerain:0|1 (host): FORCE_RAIN's own code
static void
Step_forcerain(CPed *me, const char *verb, char *args)
{
	if(!isHost) return;
	bool on = atoi(args) != 0;
	if(CWeather::bScriptsForceRain != on) CCoop::CutEvent(CUT_FORCE_RAIN, on);
	CWeather::bScriptsForceRain = on;
	printf("[COOP] test: step forcerain: %d\n", (int)on);
}

// boatfoam:ms (host): a script object 6 m ahead of the host, and UPDATE_BOAT_FOAM_ANIMATION's own code on it each frame for ms
static void
Step_boatfoam(CPed *me, const char *verb, char *args)
{
	if(!isHost) return;
	CStreaming::RequestModel(COOP_TEST_OBJECT, STREAMFLAGS_DONT_REMOVE);
	CStreaming::LoadAllRequestedModels(false);
	CObject *o = new CObject(COOP_TEST_OBJECT, false);
	o->ObjectCreatedBy = MISSION_OBJECT;
	CVector pos = me->GetPosition() + me->GetForward()*6.0f;
	pos.z = CWorld::FindGroundZForCoord(pos.x, pos.y) + o->GetDistanceFromCentreOfMassToBaseOfModel();
	o->SetPosition(pos);
	o->SetOrientation(0.0f, 0.0f, 0.0f);
	o->GetMatrix().UpdateRW();
	o->UpdateRwFrame();
	CWorld::Add(o);
	foamObjRef = CPools::GetObjectPool()->GetIndex(o);
	foamUntil = NowMs() + (args[0] ? atoi(args) : 4000);
	printf("[COOP] test: step boatfoam: object %d at %.1f %.1f %.1f\n", foamObjRef, pos.x, pos.y, pos.z);
}

// dmgobj:model:m (host): a script object of that model m ahead of the car the guest drives (waits for one); HAS_OBJECT_BEEN_DAMAGED's
// test on it logged on each change
static void
Step_dmgobj(CPed *me, const char *verb, char *args)
{
	if(!isHost) return;
	CVehicle *gv = host.guestCurVeh >= 0 && host.guestCurSeat == 0 ? CPools::GetVehicle(host.guestCurVeh) : nil;
	if(!gv){
		stepRetry = true;
		if(!stepRetrying) printf("[COOP] test: step dmgobj: the guest drives no car yet, waiting\n");
		return;
	}
	char mn[32] = "";
	float dist = 12.0f;
	sscanf(args, "%31[^:]:%f", mn, &dist);
	int mi = ModelArg(mn);
	if(mi < 0){
		printf("[COOP] test: step dmgobj: no model %s\n", mn);
		return;
	}
	CStreaming::RequestModel(mi, STREAMFLAGS_DONT_REMOVE);
	CStreaming::LoadAllRequestedModels(false);
	CObject *o = new CObject(mi, false);
	o->ObjectCreatedBy = MISSION_OBJECT;
	CVector pos = gv->GetPosition() + gv->GetForward()*dist;
	pos.z = CWorld::FindGroundZForCoord(pos.x, pos.y) + o->GetDistanceFromCentreOfMassToBaseOfModel();
	o->SetPosition(pos);
	o->SetOrientation(0.0f, 0.0f, 0.0f);
	o->GetMatrix().UpdateRW();
	o->UpdateRwFrame();
	CWorld::Add(o);
	dmgObjRef = CPools::GetObjectPool()->GetIndex(o);
	dmgObjLast = 0;
	printf("[COOP] test: step dmgobj: object %d (model %d) at %.1f %.1f %.1f\n", dmgObjRef, mi, pos.x, pos.y, pos.z);
}

// obscured[:car] (host): IS_POINT_OBSCURED_BY_A_MISSION_ENTITY's own search (4 m each way) at the guest's spot and at the host's, each
// mission entity found named; :car waits (8 s) for the guest to drive. The guest's half goes through CCoop::PointObscured as the
// command does
static void
Step_obscured(CPed *me, const char *verb, char *args)
{
	if(!isHost) return;
	bool inCar = strstr(args, "car") != nil;
	CVehicle *gv = host.guestCurVeh >= 0 && host.guestCurSeat == 0 ? CPools::GetVehicle(host.guestCurVeh) : nil;
	if(!haveRemote || !proxy || (inCar && !gv)){
		stepRetry = true;
		if(!stepRetrying) printf("[COOP] test: step obscured: %s yet, waiting\n", inCar ? "the guest drives no car" : "no guest");
		return;
	}
	for(int side = 0; side < 2; side++){
		CVector at = side == 0 ? CVector(remote.x, remote.y, remote.z) : CCoop::RealHostPed()->GetPosition();
		CEntity *found[8];
		int16 n = 0;
		CWorld::FindMissionEntitiesIntersectingCube(at - CVector(4.0f, 4.0f, 4.0f), at + CVector(4.0f, 4.0f, 4.0f), &n,
			ARRAY_SIZE(found), found, true, true, true);
		char list[256] = "";
		int len = 0;
		for(int i = 0; i < n && len < (int)sizeof(list) - 40; i++){
			CEntity *e = found[i];
			const char *what = e == proxy ? "the guest's avatar" : e->IsVehicle() && CCoop::IsGuestCar((CVehicle*)e) ? "the guest's car"
				: e == host.sensor ? "the guest's stand-in" : e == CCoop::RealHostPed() ? "the host" : e->IsVehicle() ? "a car"
				: e->IsPed() ? "a ped" : "an object";
			len += snprintf(list + len, sizeof(list) - len, "%s%s", i ? ", " : "", what);
		}
		printf("[COOP] test: step obscured: the %s spot (%s) at %.1f %.1f %.1f: %d mission entities%s%s\n",
			side == 0 ? "guest's" : "host's",
			side == 0 ? (inCar ? "in its car" : "on foot") : (CCoop::RealHostPed()->bInVehicle ? "in a car" : "on foot"), at.x, at.y,
			at.z, (int)n, n ? ": " : "", list);
		if(side == 0) CCoop::PointObscured(at, Min((int)n, 2), found);	// as the command (it keeps two)
	}
}

// inair[:ms] (either side): IS_CAR_IN_AIR_PROPER (m_nCollisionRecords == 0) of the car the guest drives, watched ms (20000): the host's
// copy (through CCoop::ScriptCarInAir, as the command), the guest's own; each change held 3 frames is a test line with the wall time of
// its first frame
static void
Step_inair(CPed *me, const char *verb, char *args)
{
	airUntil = NowMs() + (args[0] ? atoi(args) : 20000);
	airLast = airCand = -1;
	airCandN = 0;
	printf("[COOP] test: step inair: watching the guest's car\n");
}

// carup:m (either side): the car this player drives m metres (6) straight up, stopped: it falls back
static void
Step_carup(CPed *me, const char *verb, char *args)
{
	CVehicle *v = FindPlayerVehicle();
	if(!v || v->pDriver != me){
		stepRetry = true;
		if(!stepRetrying) printf("[COOP] test: step carup: I drive no car yet, waiting\n");
		return;
	}
	float dz = args[0] ? (float)atof(args) : 6.0f;
	CWorld::Remove(v);
	v->GetMatrix().GetPosition().z += dz;
	v->m_vecMoveSpeed = CVector(0.0f, 0.0f, 0.0f);
	v->m_vecTurnSpeed = CVector(0.0f, 0.0f, 0.0f);
	v->SetIsStatic(false);
	CWorld::Add(v);
	printf("[COOP] test: step carup: my car %.1f m up to z %.2f at wall %u\n", dz, v->GetPosition().z, NowMs());
}

// synced (either side): the clock the planes, trains and traffic lights run off, against the box's wall clock (the same difference on
// both games = in step)
static void
Step_synced(CPed *me, const char *verb, char *args)
{
	printf("[COOP] test: step synced: synced ms %u less wall %u = %d, lights %d %d %d\n",
		CCoop::SyncedMs(), NowMs(), (int32)(CCoop::SyncedMs() - NowMs()), (int)CTrafficLights::LightForCars1(),
		(int)CTrafficLights::LightForCars2(), (int)CTrafficLights::LightForPeds());
}


// the mission's plane, not one of the sky's ambient ones (the pool holds several of that model)
bool
GameShootPlane(CPed *me, char *args, CVector &at, float &dist)
{
		// shoot:plane:wait waits for the plane, then fires every 400 ms until it is no longer flying (25 s): one blast aimed at where the
		// plane would be when the guest's
		// event arrives missed under load (the plane's far position updates every 8th frame and the one-way delay varies)
		bool wait = strstr(args, "wait") != nil;
		if(!stepRetrying) shootFired = false;
		if(wait) stepRetryMs = 25000;
		int32 st[4];
		CPlane::CoopState(st);
		if(st[0] != 1){
			if(shootFired){
				printf("[COOP] test: step shoot: the drug plane is down (status %d)\n", (int)st[0]);
				return false;
			}
			if(!stepRetrying) printf("[COOP] test: step shoot: the drug plane is not flying (status %d)\n", (int)st[0]);
			stepRetry = wait;
			return false;
		}
		if(shootFired && (int32)(NowMs() - shootLastMs) < 400){
			stepRetry = true;
			return false;
		}
		at = CPlane::FindDrugPlaneCoordinates();
		// the plane sits at its creation spot (-2111,517) until its first path update, 1100 m from where it really is, and a far plane
		// moves every 8th frame: fire on a frame its position just changed
		{
			static CVector lastPlane;
			static bool haveLastPlane;
			bool moved = haveLastPlane && (at - lastPlane).MagnitudeSqr() > 0.01f;
			lastPlane = at;
			haveLastPlane = true;
			if(!moved){
				stepRetry = strstr(args, "wait") != nil;
				if(!stepRetry) haveLastPlane = false;
				if(!stepRetry) printf("[COOP] test: step shoot: the drug plane is not moving yet\n");
				return false;
			}
			haveLastPlane = false;
		}
		// a plane's test reaches 25 m and a blast on its middle wrecks it before the script's crash sequence runs: the rocket goes off
		// above it. The guest's blast reaches the host a
		// one-way delay later (the plane flies 45-65 m/s): it goes off 12 m up, 0 or 10 m ahead in turn, so one of them is near the plane
		// when it arrives at any delay up to ~400 ms
		at.z += isHost ? 15.0f : 12.0f;
		if(!isHost){
			CPool<CVehicle,CAutomobile> *pp = CPools::GetVehiclePool();
			for(int i = 0; i < pp->GetSize(); i++){
				CVehicle *v = pp->GetSlot(i);
				// leads of 0 and 10 m in turn: the plane flies ~48 m/s, a fixed 15 m put the blast 26 m off (the test reaches 25) when the
				// event came at once
				if(v && v->GetModelIndex() == MI_DEADDODO && (v->GetPosition() - CPlane::FindDrugPlaneCoordinates()).Magnitude() < 5.0f){
					static int lead;
					at += v->GetForward()*((lead++ & 1) ? 10.0f : 0.0f);
					break;
				}
			}
		}
		dist = (at - me->GetPosition()).Magnitude();
	return true;
}

bool GamePlaneRocketTest(CVector *at) { return CPlane::TestRocketCollision(at); }

void
GameShotFired(bool heli, char *args)
{
	shootWatchUntil = NowMs() + 20000;
	// again in 400 ms while the plane flies
	if(!heli && strstr(args, "wait")){
		shootFired = true;
		shootLastMs = NowMs();
		stepRetry = true;
	}
}

void
GameTestWatch(void)
{
	// after shoot:, the drug plane's status changes (its crash is frame-counted in CPlane::ProcessControl)
	if(shootWatchUntil && (int32)(NowMs() - shootWatchUntil) < 0 && CoopEvery(shootWatchLast, 0)){
		int32 st[4];
		CPlane::CoopState(st);
		static int32 lastSt = -9;
		if(st[0] != lastSt){
			lastSt = st[0];
			printf("[COOP] test: shoot watch: drug plane status %d, frame %d\n", (int)st[0], (int)CTimer::GetFrameCounter());
		}
	}
	// the firstperson step: held as a look-around key held it (before the camera's Process), until the script's camera takes over; the
	// pad's camera bit read 1 s after that
	if(fpOn){
		uint32 now = NowMs();
		if(!fpOffSince && TheCamera.m_bLookingAtPlayer && (int32)(now - fpUntil) < 0){
			// the free camera has no first person either
			CCamera::m_bUseMouse3rdPerson = false;
			CCamera::bFreeCam = false;
			TheCamera.m_bFirstPersonBeingUsed = true;
			TheCamera.m_uiFirstPersonCamLastInputTime = CTimer::GetTimeInMilliseconds();
			static uint32 fpLogged;
			if(CoopEveryAt(now, fpLogged, 1000)){
				printf("[COOP] test: firstperson: camera mode %d, pad camera bit %d, in control %d, move speed %.2f\n",
					(int)TheCamera.Cams[TheCamera.ActiveCam].Mode, (int)CPad::GetPad(0)->IsPlayerControlsDisabledBy(PLAYERCONTROL_CAMERA),
					FindPlayerPed() ? (int)FindPlayerPed()->IsPedInControl() : -1, FindPlayerPed() ? FindPlayerPed()->m_fMoveSpeed : 0.0f);
			}
		}else if(!fpOffSince && !TheCamera.m_bLookingAtPlayer){
			fpOffSince = now;
			printf("[COOP] test: firstperson: the script's camera took over, the pad's camera bit %d\n",
				(int)CPad::GetPad(0)->IsPlayerControlsDisabledBy(PLAYERCONTROL_CAMERA));
		}
		if(fpOffSince && (int32)(now - fpOffSince) > 1000 || !fpOffSince && (int32)(now - fpUntil) >= 0){
			fpOn = false;
			CCamera::m_bUseMouse3rdPerson = fpMouse;
			CCamera::bFreeCam = fpFree;
			printf("[COOP] test: firstperson: done, the pad's camera bit %d%s\n",
				(int)CPad::GetPad(0)->IsPlayerControlsDisabledBy(PLAYERCONTROL_CAMERA),
				fpOffSince ? " 1 s into the script's camera" : " (no script camera came)");
		}
	}
	if(foamUntil){	// the boatfoam step
		CObject *o = CPools::GetObjectPool()->GetAt(foamObjRef);
		if(!o || (int32)(NowMs() - foamUntil) > 0){
			foamUntil = 0;
			printf("[COOP] test: boatfoam: done\n");
		}
		else{
			CSpecialParticleStuff::UpdateBoatFoamAnimation(&o->GetMatrix());
			CCoop::BoatFoam(o);
		}
	}
	if(airUntil){	// the inair step
		CVehicle *v = isHost ? (host.guestCurVeh >= 0 && host.guestCurSeat == 0 ? CPools::GetVehicle(host.guestCurVeh) : nil)
			: FindPlayerVehicle();
		if(!v || (int32)(NowMs() - airUntil) > 0){
			airUntil = 0;
			printf("[COOP] test: inair: done%s\n", v ? "" : " (no car)");
		}
		else{
			bool air = v->m_nCollisionRecords == 0;
			if(isHost) air = CCoop::ScriptCarInAir(v, air);	// the command's own call
			if(airCand != (int8)air){
				airCand = (int8)air;
				airCandN = 0;
				airCandAt = NowMs();
			}
			if(++airCandN == 3 && airCand != airLast){
				airLast = airCand;
				printf("[COOP] test: inair: %s car %d in the air %d at wall %u, z %.2f\n",
					isHost ? "the guest's" : "my", CPools::GetVehiclePool()->GetIndex(v), (int)air, airCandAt, v->GetPosition().z);
			}
		}
	}
	if(dmgObjRef){	// the dmgobj step: what HAS_OBJECT_BEEN_DAMAGED says of its object
		CObject *o = CPools::GetObjectPool()->GetAt(dmgObjRef);
		int d = !o ? 3 : (o->bRenderDamaged || !o->bIsVisible) ? 2 : 1;
		if(d != dmgObjLast){
			dmgObjLast = d;
			printf("[COOP] test: dmgobj: object %d %s\n", dmgObjRef, d == 3 ? "gone" : d == 2 ? "has been damaged" : "not damaged");
		}
		if(d == 3) dmgObjRef = 0;
	}
	if(bodyCastWatch && CObject::nBodyCastHealth != bodyCastLast){
		printf("[COOP] test: body cast health %d (was %d)\n", (int)CObject::nBodyCastHealth, bodyCastLast);
		bodyCastLast = CObject::nBodyCastHealth;
	}
	for(int i = 0; i < scriptOrderN; i++){	// the scriptdriver/scriptpassenger steps' peds: once seated in the car they were ordered into
		if(scriptOrder[i].done) continue;
		CPed *p = CPools::GetPed(scriptOrder[i].ped);
		CVehicle *v = CPools::GetVehicle(scriptOrder[i].veh);
		if(!p || !v){
			scriptOrder[i].done = true;
			printf("[COOP] test: scriptorder: ped or car %d is gone\n", scriptOrder[i].veh);
			continue;
		}
		if(!p->bInVehicle || p->m_pMyVehicle != v) continue;
		int seat = -1;
		if(v->pDriver == p) seat = 0;
		for(int s = 0; s < (int)ARRAY_SIZE(v->pPassengers); s++) if(v->pPassengers[s] == p) seat = s + 1;
		scriptOrder[i].done = true;
		printf("[COOP] test: scriptorder: %s %d sits in car %d %s (seat %d), driver %s\n",
			scriptOrder[i].host ? "the host" : "script ped", CPools::GetPedPool()->GetIndex(p), HandleOfVehicle(v),
			seat == 0 ? "as driver" : "as passenger", seat,
			!v->pDriver ? "nobody" : v->pDriver == proxy ? "the guest" : v->pDriver->IsPlayer() ? "the host" : "a ped");
	}
}

bool
GameSpotFix(const char *name, CVector &to)
{
	if(strcmp(name, "station0")) return false;
	to = CTrain::aStationCoors[0] + CVector(5.0f, 0.0f, 3.0f);	// the station point lies 2 m under the platform, on the rails
	return true;	// the platform's edge reads as the street under it
}

void GameDropMissionCleanup(void) {}

int
GameTestCivModel(void)
{
	CStreaming::RequestSpecialChar(0, "eight", 0);
	return MI_SPECIAL01;
}

void
GameGarageShape(CGarage &g, CVector2D &mid, CVector2D &along, float &l1, float &l2)	// III garages are axis-aligned boxes
{
	mid = CVector2D((g.m_fX1 + g.m_fX2)/2, (g.m_fY1 + g.m_fY2)/2);
	l1 = g.m_fX2 - g.m_fX1;
	l2 = g.m_fY2 - g.m_fY1;
	along = l1 >= l2 ? CVector2D(1.0f, 0.0f) : CVector2D(0.0f, 1.0f);
}

CVehicle *GameNewVehicle(int model, uint8 createdBy) { return new CAutomobile(model, createdBy); }
bool GameFlyableHeli(int model) { return false; }	// (the police and Catalina's helicopters fly themselves)

#define COOP_DROPMISSION_MOMENT M_HOSTLINKED

// test only (a linked guest): COOP_GUESTSAVE=<when>[,slot] calls the exe's save function as another mod would (default slot 7);
// COOP_GUESTLOADFLAGS=<when>[,slot] sets the menu's load flags as another mod would (slot 1). Both are to be refused (GuestRefusesSave)
static int
TestSlot(const char *name, int fallback)
{
	const char *comma = strchr(getenv(name), ',');
	return comma ? atoi(comma + 1) : fallback;
}
static bool
Hook_COOP_GUESTSAVE(void)
{
	if(!getenv("COOP_GUESTSAVE") || isHost || !guest.guestActive || frames != EnvFrame("COOP_GUESTSAVE")) return false;
	int slot = TestSlot("COOP_GUESTSAVE", 7);
	CFileMgr::SetDir("");
	bool ok = GameSaveSlot(slot - 1);
	printf("[COOP] test: guest's save in slot %d asked of the exe: %s (error %d)\n", slot, ok ? "saved" : "not saved",
		(int)PcSaveHelper.nErrorCode);
	return false;
}
static bool
Hook_COOP_GUESTLOADFLAGS(void)
{
	if(!getenv("COOP_GUESTLOADFLAGS") || isHost || !guest.guestActive || frames != EnvFrame("COOP_GUESTLOADFLAGS")) return false;
	int slot = TestSlot("COOP_GUESTLOADFLAGS", 1);
	void *menu = &FrontEndMenuManager;
	FrontEndMenuManager.m_nCurrentSaveSlot = slot - 1;
	*(bool *)ADDR_b_FoundRecentSavedGameWantToLoad = true;
	MenuWantToLoad(menu) = true;
	MenuWantToRestart(menu) = true;
	printf("[COOP] test: guest's load flags set for slot %d\n", slot);
	return false;
}

static bool
Hook_COOP_PARAFETCH(void)
{
	static bool fetched;
	// test only: the guest's car is put beside the nearest patient its radar shows (a char blip, or a coord blip for a ped out of mirror
	// range)
	if(fetched || !getenv("COOP_PARAFETCH") || isHost || !guest.guestActive || frames < EnvFrame("COOP_PARAFETCH") || !FindPlayerVehicle())
		return false;
	CVehicle *v = FindPlayerVehicle();
	int fb = friendBlip >= 0 ? CRadar::GetActualBlipArrayIndex(friendBlip) : -1;
	int best = -1;
	float bestD = 1.0e9f;
	for(int i = 0; i < NUMRADARBLIPS; i++){
		sRadarTrace &t = CRadar::ms_RadarTrace[i];
		if(!t.m_bInUse || i == fb || (t.m_eBlipType != BLIP_CHAR && t.m_eBlipType != BLIP_COORD)) continue;
		CVector at = t.m_eBlipType == BLIP_CHAR && CPools::GetPed(t.m_nEntityHandle) ? CPools::GetPed(t.m_nEntityHandle)->GetPosition()
			: t.m_vecPos;
		float d = (at - v->GetPosition()).Magnitude2D();
		if(d < bestD){
			bestD = d;
			best = i;
		}
	}
	if(best < 0) return false;
	sRadarTrace &t = CRadar::ms_RadarTrace[best];
	CPed *c = t.m_eBlipType == BLIP_CHAR ? CPools::GetPed(t.m_nEntityHandle) : nil;
	CVector at = c ? TaxiSpotBeside(c, 0) : t.m_vecPos + CVector(3.5f, 0.0f, 1.0f);
	v->Teleport(at);
	v->SetMoveSpeed(0.0f, 0.0f, 0.0f);
	fetched = true;
	printf("[COOP] test: my car put beside the patient (blip type %d) at %.0f %.0f %.0f\n", t.m_eBlipType, at.x, at.y, at.z);
	return false;
}

static bool
Hook_COOP_TESTCESNA(void)
{
	// test only: what START_DRUG_RUN does
	if(getenv("COOP_TESTCESNA") && isHost && frames == EnvFrame("COOP_TESTCESNA")){
		CPlane::CreateIncomingCesna();
		printf("[COOP] test: drug plane started\n");
	}
	return false;
}

static bool
Hook_COOP_TESTINDUSTRIAL(void)
{	// test only: COOP_TESTINDUSTRIAL=+ms (host): what INDUSTRIAL_PASSED does (the flag, the radio announcement and its co-op event)
	if(getenv("COOP_TESTINDUSTRIAL") && isHost && frames == EnvFrame("COOP_TESTINDUSTRIAL")){
		const int announce = STREAMED_SOUND_ANNOUNCE_COMMERCIAL_OPEN;
		CStats::IndustrialPassed = true;
		DMAudio.PlayRadioAnnouncement(announce);
		CCoop::CutEvent(CUT_ISLAND_ANNOUNCEMENT, announce);
		printf("[COOP] test: industrial passed\n");
	}
	return false;
}

static bool
Hook_COOP_PACPILL(void)
{
	static CObject *touchObj;
	// test only: a power pill and, past it, a box on the road ahead of the guest's car
	if(getenv("COOP_PACPILL") && frames == EnvFrame("COOP_PACPILL") && host.guestCurVeh >= 0){
		CVehicle *gv = CPools::GetVehicle(host.guestCurVeh);
		CPacManPickups::ResetPowerPillsEatenInRace();
		CPacManPickups::GenerateOnePMPickUp(gv->GetPosition() + gv->GetForward()*15.0f);
		CStreaming::RequestModel(MI_BULLION, 0);
		CStreaming::LoadAllRequestedModels(false);
		touchObj = new CObject(MI_BULLION, true);
		touchObj->ObjectCreatedBy = MISSION_OBJECT;
		touchObj->SetPosition(gv->GetPosition() + gv->GetForward()*30.0f + CVector(0.0f, 0.0f, 0.2f));
		touchObj->GetMatrix().UpdateRW();
		touchObj->UpdateRwFrame();
		CWorld::Add(touchObj);
		printf("[COOP] test: pill and box ahead of the guest's car\n");
	}
	if(getenv("COOP_PACPILL") && frames > EnvFrame("COOP_PACPILL")){
		static bool saidPill, saidTouch;
		if(!saidPill && CPacManPickups::QueryPowerPillsEatenInRace() > 0){
			saidPill = true;
			printf("[COOP] test: pill eaten (%u)\n", CPacManPickups::QueryPowerPillsEatenInRace());
		}
		if(!saidTouch && touchObj && CCoop::GuestTouching(touchObj)){
			saidTouch = true;
			printf("[COOP] test: the guest touches the box\n");
		}
	}
	return false;
}

static bool
Hook_COOP_BRIDGETEST(void)
{
	// test only: the lift bridge cycles (CommercialPassed, synced via the stats); both sides log its state changes
	if(getenv("COOP_BRIDGETEST")){
		if(isHost && frames == EnvFrame("COOP_BRIDGETEST")) CStats::CommercialPassed = 1;
		static int lastState = -1;
		if(CBridge::State != lastState){
			lastState = CBridge::State;
			printf("[COOP] bridge state %d lift %.1f at wall %u\n", CBridge::State, CBridge::OldLift, NowMs());
		}
	}
	return false;
}

static bool
Hook_COOP_PEDTRAIN(void)
{
	// test only: the spawned civilian rides the nearest train (within 40 m)
	if(getenv("COOP_PEDTRAIN") && isHost && frames >= EnvFrame("COOP_PEDTRAIN") && TestPed() && !TestPed()->bInVehicle){
		CVehicle *best = nil;
		float bd = 40.0f;
		CPool<CVehicle,CAutomobile> *vp = CPools::GetVehiclePool();
		for(int i = 0; i < vp->GetSize(); i++){
			CVehicle *v = vp->GetSlot(i);
			if(v && v->IsTrain() && (v->GetPosition() - TestPed()->GetPosition()).Magnitude() < bd){
				bd = (v->GetPosition() - TestPed()->GetPosition()).Magnitude();
				best = v;
			}
		}
		if(best){
			CVector door;
			TestPed()->GetNearestTrainPedPosition(best, door);
			CWorld::Remove(TestPed());
			TestPed()->SetPosition(door);
			CWorld::Add(TestPed());
			TestPed()->m_pMyVehicle = best;
			TestPed()->m_pMyVehicle->RegisterReference((CEntity**)&TestPed()->m_pMyVehicle);
			TestPed()->bInVehicle = true;
			TestPed()->SetPedState(PED_DRIVING);
			TestPed()->bUsesCollision = false;
			TestPed()->SetMoveState(PEDMOVE_STILL);
			((CTrain*)best)->AddPassenger(TestPed());
			printf("[COOP] test: civilian put on train %d\n", vp->GetIndex(best));
		}
	}
	return false;
}

static bool
Hook_COOP_TRAINRIDE(void)
{
	// test only: wait on the first El station and board the next train standing there with its doors open
	if(getenv("COOP_TRAINRIDE") && FindPlayerPed() && (isHost || guest.guestActive)){
		int f = EnvFrame("COOP_TRAINRIDE");
		CPlayerPed *me = FindPlayerPed();
		static bool boarded;
		if(frames == f){
			// beside the rails (the station point lies 2 m under the platform; COOP_GOTO=station0 is the same spot)
			CVector st = CTrain::aStationCoors[0] + CVector(5.0f, 0.0f, 3.0f);
			CStreaming::LoadScene(st);
			me->Teleport(st);
			printf("[COOP] test: waiting for a train at %.0f %.0f %.0f\n", st.x, st.y, st.z);
		}
		if(frames > f && !boarded && !FindPlayerVehicle() && me->m_nPedState != PED_ENTER_TRAIN){
			CPool<CVehicle,CAutomobile> *vp = CPools::GetVehiclePool();
			static uint32 lastW;
			if(NowMs() - lastW > 5000){	// how long the wait will be
				lastW = NowMs();
				CVehicle *nt = nil;
				for(int i = 0; i < vp->GetSize(); i++){
					CVehicle *v = vp->GetSlot(i);
					if(v && v->IsTrain()
						&& (!nt
							|| (v->GetPosition() - me->GetPosition()).Magnitude() < (nt->GetPosition() - me->GetPosition()).Magnitude()))
						nt = v;
				}
				if(nt)
					printf("[COOP] test: nearest train %.0f m, status %d, doors open %d; me at %.0f %.0f %.0f\n",
						(nt->GetPosition() - me->GetPosition()).Magnitude(), nt->GetStatus(), (int)((CTrain*)nt)->Doors[0].IsFullyOpen(),
						me->GetPosition().x, me->GetPosition().y, me->GetPosition().z);
				else printf("[COOP] test: no trains in this game\n");
			}
			for(int i = 0; i < vp->GetSize(); i++){
				CVehicle *v = vp->GetSlot(i);
				if(v && v->IsTrain() && v->GetStatus() == STATUS_TRAIN_NOT_MOVING && ((CTrain*)v)->Doors[0].IsFullyOpen()
					&& (v->GetPosition() - me->GetPosition()).Magnitude() < 30.0f){
					CVector door;	// stand at its nearest door and step in (the walk there from the platform got stuck)
					me->GetNearestTrainPedPosition(v, door);
					me->Teleport(door);
					me->SetEnterTrain(v, 0);
					printf("[COOP] test: boarding train %d, %.1f m away (state %d objective %d)\n",
						vp->GetIndex(v), (v->GetPosition() - me->GetPosition()).Magnitude(), me->m_nPedState, me->m_objective);
					break;
				}
			}
		}
		if(!boarded && FindPlayerTrain()){
			boarded = true;
			printf("[COOP] test: riding train %d at %.0f %.0f %.0f\n",
				CPools::GetVehiclePool()->GetIndex(FindPlayerTrain()), FindPlayerTrain()->GetPosition().x,
				FindPlayerTrain()->GetPosition().y, FindPlayerTrain()->GetPosition().z);
		}
	}
	return false;
}

static bool
Hook_COOP_TRAINLOG(void)
{
	if(getenv("COOP_TRAINLOG") && FindPlayerPed() && (isHost || guest.guestActive)){
		static uint32 lastT;
		if(CoopEvery(lastT, 1500)){
			CVehicle *t = FindPlayerTrain();
			CVehicle *a = proxy && proxy->bInVehicle && proxy->m_pMyVehicle && proxy->m_pMyVehicle->IsTrain() ? proxy->m_pMyVehicle : nil;
			printf("[COOP] train log: mine %s %.1f %.1f %.1f, avatar's %s %.1f %.1f %.1f (state %d, avatar %.1f m from it, moving list %d, anim %p, slot %d)\n",
				t ? "at" : "none", t ? t->GetPosition().x : 0.0f, t ? t->GetPosition().y : 0.0f, t ? t->GetPosition().z : 0.0f,
				a ? "at" : "none", a ? a->GetPosition().x : 0.0f, a ? a->GetPosition().y : 0.0f, a ? a->GetPosition().z : 0.0f,
				proxy ? proxy->m_nPedState : -1, a ? (proxy->GetPosition() - a->GetPosition()).Magnitude() : -1.0f,
				proxy && proxy->m_movingListNode, proxy ? (void*)proxy->m_pVehicleAnim : nil, proxy ? (int)proxy->m_vehDoor : -1);
		}
	}
	return false;
}

static bool
Hook_COOP_RCGIVE(void)
{
	static uint32 last;
	static int given;
	CPlayerInfo &pl = CWorld::Players[0];
	// test only (host): the script's GIVE_REMOTE_CONTROLLED_CAR_TO_PLAYER 10 m ahead of the player; again 500 ms after each of the host's
	// is gone, as RC Toyz does (COOP_RCGIVE_N: how many, default 1)
	if(!getenv("COOP_RCGIVE") || !isHost || coopState != COOP_LINKED || !haveRemote || frames < EnvFrame("COOP_RCGIVE") || !FindPlayerPed())
		return false;
	if(given >= (getenv("COOP_RCGIVE_N") ? atoi(getenv("COOP_RCGIVE_N")) : 1) || pl.m_pRemoteVehicle || pl.m_bInRemoteMode){
		if(pl.m_pRemoteVehicle || pl.m_bInRemoteMode) last = NowMs();
		return false;
	}
	if(last && (int32)(NowMs() - last) < 500) return false;
	static CVector at;
	static float head;
	if(!given){
		at = FindPlayerCoors() + FindPlayerPed()->GetForward()*10.0f;
		head = FindPlayerPed()->GetForward().Heading();
	}
	// the script loads it first
	CStreaming::RequestModel(MI_RCBANDIT, STREAMFLAGS_DONT_REMOVE);
	CStreaming::LoadAllRequestedModels(false);
	CRemote::GivePlayerRemoteControlledCar(at.x, at.y, at.z + 1.0f, head, MI_RCBANDIT);
	given++;
	printf("[COOP] test: the host's RC car given (%d)\n", given);
	return false;
}

static bool
Hook_COOP_RCFLY(void)
{
	// test only (both sides): in an RC car hold the throttle for COOP_RCFLYMS ms (default 3000), then let go; COOP_RCFIRE=<ms>: the fire
	// button that long after the car came (it blows up), for each car; COOP_RCENDS=<ms after the first car>: the script's BLOW_UP_RC_BUGGY
	// (host); once a second every RC car this game knows is logged
	if(!getenv("COOP_RCFLY") || frames < EnvFrame("COOP_RCFLY") || !(isHost || guest.guestActive)) return false;
	CPlayerInfo &pl = CWorld::Players[0];
	static uint32 from, said, first;
	static CVehicle *mine;
	uint32 now = NowMs();
	if(pl.m_pRemoteVehicle && !pl.m_bInRemoteMode){
		if(mine != pl.m_pRemoteVehicle){
			mine = pl.m_pRemoteVehicle;
			from = now;
			if(!first) first = now;
		}
		if((int32)(now - from) < (getenv("COOP_RCFLYMS") ? atoi(getenv("COOP_RCFLYMS")) : 3000)) CPad::GetPad(0)->NewState.Cross = 255;
		if(getenv("COOP_RCFIRE") && (int32)(now - from) > atoi(getenv("COOP_RCFIRE")) && (frames % 30) < 3)
			CPad::GetPad(0)->NewState.Circle = 255;
	}else mine = nil;
	if(isHost && getenv("COOP_RCENDS") && first && (int32)(now - first) > atoi(getenv("COOP_RCENDS"))){
		first = now + 1000000;
		printf("[COOP] test: the script's BLOW_UP_RC_BUGGY\n");
		CCoop::RcTake(true);
		pl.BlowUpRCBuggy();
	}
	if(CoopEveryAt(now, said, 1000)){
		for(int i = 0; i < CPools::GetVehiclePool()->GetSize(); i++){
			CVehicle *v = CPools::GetVehiclePool()->GetSlot(i);
			if(v && v->GetModelIndex() == MI_RCBANDIT){
				// where each one was first seen here: how far it drove
				static int32 seenRef[8];
				static CVector seenAt[8];
				static int seen;
				int ref = CPools::GetVehicleRef(v), k = 0;
				while(k < seen && seenRef[k] != ref) k++;
				if(k == seen){
					if(seen == 8) seen = 0;
					k = seen++;
					seenRef[k] = ref;
					seenAt[k] = v->GetPosition();
				}
				printf("[COOP] test: RC car %d%s at %.1f %.1f %.1f status %d, moved %.1f m%s\n",
					ref, v == pl.m_pRemoteVehicle ? " (mine)" : "", v->GetPosition().x, v->GetPosition().y, v->GetPosition().z,
					v->GetStatus(), (v->GetPosition() - seenAt[k]).Magnitude2D(),
					v == pl.m_pRemoteVehicle && CPad::GetPad(0)->ArePlayerControlsDisabled() ? ", controls off" : "");
			}
		}
	}
	return false;
}

// test only: each change of the traffic lights' car phase, linked, with the wall time (both games must change together)
static bool
Hook_COOP_LIGHTLOG(void)
{
	static uint8 last = 0xFF;
	if(coopState != COOP_LINKED || !(isHost || guest.guestActive)) return false;
	uint8 now = CTrafficLights::LightForCars1();
	if(now != last){
		last = now;
		printf("[COOP] test: car lights 1 now %d at wall %u\n", (int)now, NowMs());
	}
	return false;
}

static bool
Hook_COOP_TESTHEADSHOT(void)
{
	// test only: the host's sniper takes the test civilian's head off (the guest's copy kept it)
	if(getenv("COOP_TESTHEADSHOT") && isHost && TestPed() && frames == EnvFrame("COOP_TESTHEADSHOT")){
		TestPed()->InflictDamage(FindPlayerPed(), WEAPONTYPE_SNIPERRIFLE, 1000.0f, PEDPIECE_HEAD, 0);
		printf("[COOP] test: headshot on the test ped: body part %d off, nasty %d\n", TestPed()->m_bodyPartBleeding, (int)CGame::nastyGame);
	}
	return false;
}

static bool
Hook_COOP_TESTGUESTCRIME(void)
{
	// test only: a crime of the guest's, registered on its stand-in as its hit events do
	if(getenv("COOP_TESTGUESTCRIME") && isHost && host.sensor && host.sensor->m_pWanted && frames == EnvFrame("COOP_TESTGUESTCRIME")){
		host.sensor->m_pWanted->RegisterCrime_Immediately(CRIME_HIT_COP, host.sensor->GetPosition(), 0x7E57C0DE, false);
		printf("[COOP] test: the guest's crime registered on its stand-in (wanted %d)\n", host.sensor->m_pWanted->GetWantedLevel());
	}
	return false;
}

// the player state III's script sets and the text channels: tools/iiisync/a.sh
static bool
Hook_COOP_TESTMAXWANTED(void)
{
	// test only: SET_MAX_WANTED_LEVEL 2 (no event: MiscGame.gameState carries it)
	if(getenv("COOP_TESTMAXWANTED") && isHost && frames == EnvFrame("COOP_TESTMAXWANTED")){
		CWanted::SetMaximumWantedLevel(2);
		printf("[COOP] test: max wanted level 2 set\n");
	}
	return false;
}

static bool
Hook_COOP_TESTFLASH(void)
{
	if(getenv("COOP_TESTFLASH") && isHost && frames == EnvFrame("COOP_TESTFLASH")){	// test only: FLASH_HUD_OBJECT 3 as the command does it
		if(CHud::m_ItemToFlash != 3) CCoop::CutEvent(CUT_FLASH_HUD, 3);
		CHud::m_ItemToFlash = 3;
		printf("[COOP] test: HUD item 3 flashes\n");
	}
	return false;
}

static bool
Hook_COOP_TESTRECORDS(void)
{
	// test only: a stunt jump record and a taxi shift, as REGISTER_JUMP_DISTANCE / REGISTER_PASSENGER_DROPPED_OFF_TAXI leave them
	if(getenv("COOP_TESTRECORDS") && isHost && frames == EnvFrame("COOP_TESTRECORDS")){
		CStats::MaximumJumpDistance = 123.0f;
		CStats::PassengersDroppedOffWithTaxi = 7;
		printf("[COOP] test: records set: jump 123 m, taxi fares 7\n");
	}
	return false;
}

static bool
Hook_COOP_TESTCROSSEDGE(void)
{
	// test only: what MESSAGE_WAIT's skip sees of the guest's cross (asked every frame, as a waiting script does)
	if(getenv("COOP_TESTCROSSEDGE") && isHost && frames >= EnvFrame("COOP_TESTCROSSEDGE")){
		static int downs;
		if(CCoop::GuestCrossJustDown()) printf("[COOP] test: the guest's cross went down (%d)\n", ++downs);
	}
	return false;
}

static bool
Hook_COOP_TESTAMMO(void)
{
	// test only: the guest's ammo as GET_AMMO_IN_PLAYER_WEAPON adds it
	if(getenv("COOP_TESTAMMO") && isHost && frames >= EnvFrame("COOP_TESTAMMO") && frames % 60 == 0){
		static int32 lastUzi = -2, lastRocket = -2;
		int32 uzi = CCoop::GuestAmmo(COOP_WEAPON_UZI), rocket = CCoop::GuestAmmo(COOP_WEAPON_ROCKETLAUNCHER);
		if(uzi != lastUzi || rocket != lastRocket){
			lastUzi = uzi;
			lastRocket = rocket;
			printf("[COOP] test: guest ammo: uzi %d, rocket %d\n", uzi, rocket);
		}
	}
	return false;
}

static bool
Hook_COOP_TESTTEXTS(void)
{
	// test only: six big texts, a brief and a help text up at once (eight channels: two text packets)
	if(getenv("COOP_TESTTEXTS") && isHost){
		int f = EnvFrame("COOP_TESTTEXTS");
		static wchar big[NUMBIGMESSAGES][8], small[8] = { 'B', 'R', 'I', 'E', 'F', 0 }, help[8] = { 'H', 'E', 'L', 'P', 0 };
		if(frames == f){
			CCoop::textFor = CCoop::textForTitle = 0;	// everyone's, as a story mission's
			for(int i = 0; i < NUMBIGMESSAGES; i++){
				big[i][0] = 'B';
				big[i][1] = 'I';
				big[i][2] = 'G';
				big[i][3] = '0' + i;
				big[i][4] = 0;
				CMessages::AddBigMessage(big[i], 20000, i);
			}
			CMessages::AddMessage(small, 20000, 0);
			CHud::SetHelpMessage(help, true);
			CCoop::textFor = CCoop::textForTitle = 1;
			printf("[COOP] test: eight texts shown\n");
		}
	}
	return false;
}

static bool
Hook_COOP_TESTADRENALINE(void)
{
	static bool taken, cleared;
	if(!getenv("COOP_TESTADRENALINE") || !(isHost ? coopState == COOP_LINKED : guest.guestActive) || !FindPlayerPed()) return false;
	// test only (either side): this player takes an adrenaline pill, as its pickup gives it
	if(!taken && frames >= EnvFrame("COOP_TESTADRENALINE")){
		taken = true;
		CPickups::GivePlayerGoodiesWithPickUpMI(COOP_MODEL_PICKUP_ADRENALINE, 0);
		printf("[COOP] test: %s took adrenaline (time scale %.2f)\n", isHost ? "host" : "guest", CTimer::GetTimeScale());
	}
	// ... and loses it at that moment, as getting into a car does (ClearAdrenaline)
	if(taken && !cleared && getenv("COOP_TESTADRENALINEOFF") && frames >= EnvFrame("COOP_TESTADRENALINEOFF")){
		cleared = true;
		FindPlayerPed()->ClearAdrenaline();
		printf("[COOP] test: %s adrenaline cleared\n", isHost ? "host" : "guest");
	}
	return false;
}

static bool
Hook_COOP_TESTADRENALINESEATED(void)
{
	static bool done;
	if(done || !getenv("COOP_TESTADRENALINESEATED") || isHost || !guest.guestActive || !FindPlayerVehicle()
		|| frames < EnvFrame("COOP_TESTADRENALINESEATED"))
		return false;
	// test only (guest): its player, seated, collects the nearest adrenaline pickup within 30 m as CPickups::Update does (the goodies,
	// then CCoop::PickupTaken): the pill a player picks up while getting in, whose clock never runs on foot before the seat
	int best = -1;
	float bestD = 30.0f*30.0f;
	CVector me = FindPlayerCoors();
	for(int i = 0; i < NUMPICKUPS; i++){
		CPickup &p = CPickups::aPickUps[i];
		if(p.m_eType == PICKUP_NONE || p.m_bRemoved || p.m_eModelIndex != COOP_MODEL_PICKUP_ADRENALINE) continue;
		float d = (p.m_vecPos - me).MagnitudeSqr();
		if(d < bestD){
			bestD = d;
			best = i;
		}
	}
	if(best < 0) return false;	// not here yet (the host's list brings it)
	done = true;
	CPickup &p = CPickups::aPickUps[best];
	CPickups::GivePlayerGoodiesWithPickUpMI(p.m_eModelIndex, 0);
	CCoop::PickupTaken(p.m_eModelIndex, p.m_vecPos);
	printf("[COOP] test: guest took the adrenaline pickup at %.0f %.0f %.0f seated in its car (time scale %.2f)\n",
		p.m_vecPos.x, p.m_vecPos.y, p.m_vecPos.z, CTimer::GetTimeScale());
	return false;
}

// gbursttyre:w (guest): tyre w of the nearest host car's copy bursts here, as the guest's bullet does it
static void
Step_gbursttyre(CPed *me, const char *verb, char *args)
{
	if(isHost) return;
	CVehicle *best = nil;
	float bd = 900.0f;
	for(int i = 0; i < COOP_MIRROR_VEHS; i++){
		CVehicle *v = guest.mirrorVehs[i].veh;
		if(!v || !v->IsCar() || v == FindPlayerVehicle()) continue;
		float d = (v->GetPosition() - me->GetPosition()).MagnitudeSqr();
		if(d < bd){
			bd = d;
			best = v;
		}
	}
	if(best) best->BurstTyre(atoi(args));
	printf("[COOP] test: step gbursttyre: %s\n", best ? "burst" : "no host car near");
}

// COOP_BADGROUND=<frame>: for a second the triangle the test's ped (COOP_SPAWNPED) remembers standing on (CPed+0x128: three corners, a valid
// byte at +0x24, the ped's distance from it at +0x150) is an upright one whose plane goes exactly through the ped: the exe's ground check
// divides 0 by 0 on it. Not a player's (as Vice City's hook of this name)
static bool
Hook_COOP_BADGROUND(void)
{
	enum { STORED_TRIANGLE = 0x128, STORED_TRIANGLE_VALID = 0x14C, STORED_TRIANGLE_DISTANCE = 0x150, LASTS_FRAMES = 30 };
	CPed *ped = TestPed();
	int from = EnvFrame("COOP_BADGROUND");
	if(!getenv("COOP_BADGROUND") || !ped || ped->bInVehicle || frames < from || frames >= from + LASTS_FRAMES) return false;
	CVector p = ped->GetPosition(), *corner = (CVector *)((char *)ped + STORED_TRIANGLE);
	corner[0] = CVector(p.x, p.y - 2.0f, p.z - 3.0f);
	corner[1] = CVector(p.x, p.y + 2.0f, p.z - 3.0f);
	corner[2] = CVector(p.x, p.y, p.z + 3.0f);
	*((char *)ped + STORED_TRIANGLE_VALID) = 1;
	*(float *)((char *)ped + STORED_TRIANGLE_DISTANCE) = 0.0f;
	ped->m_vecMoveSpeed.z = -0.02f;
	if(frames == from) printf("[COOP] test: ped %d stands in the plane of an upright triangle at %.2f %.2f %.2f\n", CPools::GetPedRef(ped), p.x, p.y, p.z);
	if(frames == from + LASTS_FRAMES - 1) printf("[COOP] test: the upright triangle is over, ped at %.2f %.2f %.2f\n", p.x, p.y, p.z);
	return false;
}

#define COOP_GAME_STEPS \
	{ "gbursttyre", Step_gbursttyre, "gbursttyre:w (guest)" }, \
	{ "plane", Step_plane, "plane:ms (host)" }, \
	{ "planepos", Step_planepos, "planepos (either side)" }, \
	{ "jets", Step_jets, "jets (either side)" }, \
	{ "warpfromcar", Step_warpfromcar, "warpfromcar:x,y,z (host)" }, \
	{ "bodycast", Step_bodycast, "bodycast:x,y (host)" }, \
	{ "throw", Step_throw, "throw:rocket|molotov|grenade (either side)" }, \
	{ "fires", Step_fires, "fires (either side)" }, \
	{ "missionped", Step_missionped, "missionped (host)" }, \
	{ "throwpower", Step_throwpower, "throwpower:p (either side)" }, \
	{ "faceped", Step_faceped, "faceped[:m=model] (host)" }, \
	{ "lookped", Step_faceped, "lookped (host)" }, \
	{ "stoplook", Step_stoplook, "stoplook (host)" }, \
	{ "overriderestart", Step_overriderestart, "overriderestart:x,y,z,h (host)" }, \
	{ "critrestart", Step_overriderestart, "critrestart (host)" }, \
	{ "cancelrestart", Step_cancelrestart, "cancelrestart (host)" }, \
	{ "ctrlcamera", Step_ctrlcamera, "ctrlcamera (host)" }, \
	{ "restorecam", Step_restorecam, "restorecam (host)" }, \
	{ "firstperson", Step_firstperson, "firstperson:ms (guest or host)" }, \
	{ "carstatus", Step_carstatus, "carstatus (host)" }, \
	{ "carheading", Step_carstatus, "carheading (host)" }, \
	{ "carmove", Step_carstatus, "carmove (host)" }, \
	{ "explodecar", Step_carstatus, "explodecar (host)" }, \
	{ "clearcars", Step_clearcars, "clearcars (host)" }, \
	{ "forcerain", Step_forcerain, "forcerain:0|1 (host)" }, \
	{ "wideword", Step_wideword, "wideword (host)" }, \
	{ "waitskip", Step_waitskip, "waitskip (host)" }, \
	{ "mp3start", Step_mp3start, "mp3start (host)" }, \
	{ "fadepeds", Step_fadepeds, "fadepeds[:check] (guest)" }, \
	{ "boatfoam", Step_boatfoam, "boatfoam:ms (host)" }, \
	{ "dmgobj", Step_dmgobj, "dmgobj:model:m (host)" }, \
	{ "obscured", Step_obscured, "obscured[:car] (host)" }, \
	{ "inair", Step_inair, "inair[:ms] (either side)" }, \
	{ "carup", Step_carup, "carup:m (either side)" }, \
	{ "synced", Step_synced, "synced (either side)" },
#define COOP_GAME_FRAME_HOOKS \
	{ "COOP_BADGROUND", M_FRAME, Hook_COOP_BADGROUND }, \
	{ "COOP_GUESTSAVE", M_FRAME, Hook_COOP_GUESTSAVE }, \
	{ "COOP_GUESTLOADFLAGS", M_FRAME, Hook_COOP_GUESTLOADFLAGS }, \
	{ "COOP_TESTADRENALINE", M_FRAME, Hook_COOP_TESTADRENALINE }, \
	{ "COOP_TESTADRENALINESEATED", M_FRAME, Hook_COOP_TESTADRENALINESEATED }, \
	{ "COOP_RCGIVE", M_FRAME, Hook_COOP_RCGIVE }, \
	{ "COOP_RCFLY", M_FRAME, Hook_COOP_RCFLY }, \
	{ "COOP_PARAFETCH", M_FRAME, Hook_COOP_PARAFETCH }, \
	{ "COOP_LIGHTLOG", M_FRAME, Hook_COOP_LIGHTLOG },
#define COOP_GAME_HOSTLINKED_HOOKS \
	{ "COOP_TESTGUESTCRIME", M_HOSTLINKED, Hook_COOP_TESTGUESTCRIME }, \
	{ "COOP_TESTHEADSHOT", M_HOSTLINKED, Hook_COOP_TESTHEADSHOT }, \
	{ nil, M_HOSTLINKED, Hook_COOP_PACPILL },
#define COOP_GAME_FRAMEEND_HOOKS \
	{ "COOP_STAGELOG", M_FRAMEEND, Hook_COOP_STAGELOG }, \
	{ "COOP_TESTTEXTS", M_FRAMEEND, Hook_COOP_TESTTEXTS }, \
	{ "COOP_TESTAMMO", M_FRAMEEND, Hook_COOP_TESTAMMO }, \
	{ "COOP_TESTCROSSEDGE", M_FRAMEEND, Hook_COOP_TESTCROSSEDGE }, \
	{ "COOP_TESTRECORDS", M_FRAMEEND, Hook_COOP_TESTRECORDS }, \
	{ "COOP_TESTFLASH", M_FRAMEEND, Hook_COOP_TESTFLASH }, \
	{ "COOP_TESTMAXWANTED", M_FRAMEEND, Hook_COOP_TESTMAXWANTED }, \
	{ "COOP_BRIDGETEST", M_FRAMEEND, Hook_COOP_BRIDGETEST }, \
	{ "COOP_PEDTRAIN", M_FRAMEEND, Hook_COOP_PEDTRAIN }, \
	{ "COOP_TESTCESNA", M_FRAMEEND, Hook_COOP_TESTCESNA }, \
	{ "COOP_TESTINDUSTRIAL", M_FRAMEEND, Hook_COOP_TESTINDUSTRIAL }, \
	{ nil, M_FRAMEEND, Hook_COOP_TRAINRIDE }, \
	{ nil, M_FRAMEEND, Hook_COOP_TRAINLOG },

void GameLoadCollisionAt(float x, float y) {}	// III keeps the whole map's collision loaded
