// GTA III's side of the co-op code (see coop_game.h)
#include "coop_internal.h"
#include "Garages.h"

// host: the guest's rocket, as the stand-in (GuestRocketAt): the Cesnas only its rocket test sees
void
GameRocketAt(CVector pos)
{
	bool plane = CPlane::TestRocketCollision(&pos);
	if(plane)
		printf("[COOP] guest's rocket hit a plane at %.0f %.0f %.0f (guest wanted %d)\n",
			pos.x, pos.y, pos.z, host.sensor ? host.sensor->m_pWanted->GetWantedLevel() : -1);
	else if(coopAudit){	// a miss: where this game's drug plane is (the guest aims at its own copy, flown off the synced clock)
		int32 st[4];
		CPlane::CoopState(st);
		if(st[0] == 1){
			CVector d = CPlane::FindDrugPlaneCoordinates();
			printf("[COOP] guest's rocket at %.0f %.0f %.0f missed: the drug plane here is at %.0f %.0f %.0f (%.0f m), synced ms %u, start %d\n",
				pos.x, pos.y, pos.z, d.x, d.y, d.z, (d - pos).Magnitude(), CCoop::SyncedMs(), (int)st[1]);
		}
	}
}

void GameMarkPhotographed(CPed *ped) {}	// III has no camera
// III's bullets smash no object (CWeapon::DoBulletImpact pushes it)
bool
GameBulletSmashes(CObject *o)
{
	return false;
}
// host: the guest's bullet on a mission object, as CWeapon::DoBulletImpact's object case: a push away from the shooter
// (HAS_OBJECT_BEEN_DAMAGED then comes from what it falls on or hits)
void
GameBulletOnObject(CObject *o, const CVector &from)
{
	if(o->bInfiniteMass){
		printf("[COOP] the guest's bullet on mission object model %d: infinite mass, not pushed\n", o->GetModelIndex());
		return;
	}
	if(o->GetIsStatic() && o->m_fUprootLimit <= 0.0f){
		o->SetIsStatic(false);
		o->AddToMovingList();
	}
	if(o->GetIsStatic()){
		printf("[COOP] the guest's bullet on mission object model %d: rooted, not pushed\n", o->GetModelIndex());
		return;
	}
	CVector dir = o->GetPosition() - from;
	if(dir.MagnitudeSqr() < 0.01f) dir = CVector(0.0f, 0.0f, -1.0f);
	dir.Normalise();
	o->ApplyMoveForce(dir.x*4.0f, dir.y*4.0f, dir.z*4.0f);	// the impact normal faces the shooter: -4 * normal
	printf("[COOP] the guest's bullet pushed mission object model %d\n", o->GetModelIndex());
}
void GameProjGhost(int type, const CVector &pos) {}
void GameBikeWheels(CVehicle *v, uint8 *wheels, bool apply) {}	// III has no bikes
void GameBurstTyre(CVehicle *v, int wheel) { v->BurstTyre(wheel); }
void GameFixBike(CVehicle *v) {}	// III has no bikes
float GameMaxArmour(void) { return 100.0f; }
bool
GameDrawWeaponIcon(int weapon, const CRect &to, uint8 alpha)
{
	if(weapon < 0 || weapon > WEAPONTYPE_DETONATOR) return false;
	void **icon = (void **)A3(0x95CB9C, 0, 0) + weapon;	// CHud::Sprites, a texture each: the first ones are the weapons' by their number
	if(!*icon) return false;
	CRGBA white(255, 255, 255, alpha);
	CRect upright(to.left, to.top, to.right, to.bottom);	// the sprite's upper edge goes to the rect's top, which holds the larger y in ours
	// CSprite2d::Draw(const CRect &, const CRGBA &)
	AsiFn<void (__thiscall *)(void *, const CRect &, const CRGBA &)>(A3(0x51ED50, 0x51EF80, 0x51EF10))(icon, upright, white);
	return true;
}

void GameFontNoShadow(void) { AsiFn<void (__cdecl *)(int16)>(A3(0x501E70, 0, 0))(0); }	// CFont::SetDropShadowPosition
bool
GameWorldToScreen(const CVector &at, float &x, float &y)
{
	RwV3d in = { at.x, at.y, at.z }, out;
	float w, h;
	// CSprite::CalcScreenCoors; false: no test against the far plane
	if(!AsiFn<bool (__cdecl *)(const RwV3d &, RwV3d *, float *, float *, bool)>(A3(0x51C3A0, 0x51C5D0, 0x51C560))(in, &out, &w, &h, false) || out.z <= 0.0f)
		return false;
	x = out.x;
	y = out.y;
	return true;
}
// event 63's game flags on the car this guest drives (its own copy collides and takes the pad): VC's numbers where VC has the command, 14
// III's own
void
GameCarFlag(CVehicle *v, int flag, int value)
{
	bool on = value != 0;
	if(flag == 8) v->bIsHeavy = on;	// SET_CAR_HEAVY (III sets only the flag)
	else if(flag == 9){ if(v->IsBoat()) ((CBoat*)v)->m_bIsAnchored = on; }	// ANCHOR_BOAT
	else if(flag == 14) v->m_bSirenOrAlarm = on;	// SWITCH_CAR_SIREN (the host's copy takes the siren from this car's state packet)
	printf("[COOP] script car flag %d value %d for the car the guest drives\n", flag, value);
}
uint32 GamePickupExtra(const CPickup &p) { return 0; }	// (VC: an asset's revenue)
void GamePickupApply(CPickup &p, uint32 extra) {}
bool GamePickupEmptied(CPickup &p) { return false; }

// A prostitute in III picks the car herself (CPed::ScanForInterestingStuff, a wandering street ped within 5 m of a car), talks through its window,
// takes the driver as her leader and works on PlayerInFocus once seated beside a player driver (money, health, m_pHooker: PedSetInCarCB,
// CCivilianPed::ProcessControl). On the host the guest's driver is the civilian avatar, so the guest got the window talk at most; the host's
// scan leaves the guest's car alone now, and the guest's game takes the ped over (ownership) when it drives up to one: her whole approach,
// the service and the charge then run where the player she goes to is the real one (the money through the shared wallet).
static void
GuestHookerFrame(void)
{
	if(!CCoop::IsGuest() || coopState != COOP_LINKED || !guest.guestActive) return;
	uint32 now = NowMs();
	if(guest.game.hooker){	// the one I took: given back once her business with my car is over
		CPed *p = CPools::GetPed(guest.game.hooker);
		MirrorPed *m = p ? FindMirrorPed(p) : nil;
		if(!m || !m->owned){
			guest.game.hooker = 0;
			guest.game.hookerSat = false;
			return;
		}
		CPlayerPed *me = FindPlayerPed();
		if(p->bInVehicle && me && p->m_pMyVehicle && p->m_pMyVehicle == me->m_pMyVehicle) guest.game.hookerSat = true;
		bool busy = p->bInVehicle || p->m_nPedState == PED_SOLICIT || p->m_objective == OBJECTIVE_SOLICIT_VEHICLE
			|| p->m_objective == OBJECTIVE_ENTER_CAR_AS_PASSENGER || p->EnteringCar() || p->m_nPedState == PED_EXIT_CAR;
		float d = me ? (p->GetPosition() - me->GetPosition()).Magnitude() : 999.0f;
		const char *why = p->DyingOrDead() ? "dead" : d > 40.0f ? "far" : !busy && guest.game.hookerSat ? "done"
			: !busy && (int32)(now - guest.game.hookerAt) > 15000 ? "never came" : nil;
		if(why){
			printf("[COOP] the prostitute (ped %d) I took goes back to the host: %s\n", m->id, why);	// always on
			p->m_nPedType = PEDTYPE_CIVMALE;	// a mirror again (MirrorPedFor makes every one a plain civilian)
			GiveBackOwn(m);
			guest.game.hooker = 0;
			guest.game.hookerSat = false;
			guest.game.hookerAt = now;
		}
		return;
	}
	CVehicle *v = FindPlayerVehicle();
	CPlayerPed *me = FindPlayerPed();
	if(!v || !me || v->pDriver != me || !v->IsCar() || !v->IsVehicleNormal() || CGame::noProstitutes || CTheScripts::IsPlayerOnAMission())
		return;
	if(guest.game.hookerAt && (int32)(now - guest.game.hookerAt) < 2000) return;
	for(int k = 0; k < COOP_MIRROR_PEDS; k++){
		MirrorPed *m = &guest.mirrorPeds[k];
		CPed *p = m->ped;
		if(!p || m->owned || p->bInVehicle || p->DyingOrDead()
			|| (p->GetModelIndex() != MI_PROSTITUTE && p->GetModelIndex() != MI_PROSTITUTE2))
			continue;
		if((p->GetPosition() - v->GetPosition()).MagnitudeSqr() > SQR(5.0f) || !v->IsRoomForPedToLeaveCar(CAR_DOOR_LF, nil)) continue;
		guest.game.hookerAt = now;
		if(!RequestOwn(m)) return;
		m->autoOwned = 0;
		p->m_nPedType = PEDTYPE_PROSTITUTE;	// a copy is a plain civilian: her scan, her seat, the charge and the service go by the type
		p->m_objectiveTimer = 0;
		// her scan for a car runs while she wanders
		if(p->m_nPedState != PED_WANDER_PATH) p->SetWanderPath(CGeneral::GetRandomNumber() & 7);
		guest.game.hooker = CPools::GetPedRef(p);
		guest.game.hookerSat = false;
		printf("[COOP] a prostitute (ped %d) near my car is the host's: taken over so she can come to me\n", m->id);	// always on
		return;
	}
}

// The adrenaline pill slows the shared world: one time scale, the host's (it reaches the guest in the misc header).
// The host's own pill runs as vanilla. The guest's sets no time scale while linked: it tells the host (EV_GAME 5 on, with its game ms
// left) and the host slows as for its own (coop.cpp's guestAdrenalineUntil block), until the guest's own clock ends it (EV_GAME 5 off:
// run out, or ClearAdrenaline: a car, a train, death). The pill's strong punch and quick legs stay the taker's (m_bAdrenalineActive).
bool
GameAdrenalineTimeScale(CPlayerPed *p, bool on)
{
	if(coopState != COOP_LINKED) return true;
	if(isHost){
		if(on || !host.guestAdrenalineUntil || (int32)(host.guestAdrenalineUntil - NowMs()) <= 0) return true;
		printf("[COOP] my adrenaline ran out: the guest's still slows the world\n");	// always on
		return false;
	}
	if(!guest.guestActive) return true;	// not in the host's world yet: the own one
	bool &sent = coopLink.game.adrenalineSent;
	if(on == sent) return false;
	int32 left = on ? (int32)(p->m_nAdrenalineTime - CTimer::GetTimeInMilliseconds()) : 0;
	CoopEvent e = {};
	e.kind = EV_GAME;
	e.game.what = EVG_ADRENALINE;
	e.game.i[0] = on;
	e.game.i[1] = Max(0, left);
	QueueEvent(e);
	sent = on;
	if(on) printf("[COOP] my adrenaline: the host slows the world for both (%d ms of my game time left)\n", left);	// always on
	else printf("[COOP] my adrenaline ended: sent to the host\n");
	return false;
}

static void
GuestAdrenaline(const EvGame &g)	// host: EV_GAME 5, the guest's pill began (i[0] 1, i[1] its game ms left) or ended (0)
{
	if(g.i[0]){
		int32 left = Max(0, Min((int)g.i[1], 20000));
		// the guest's own clock ends it (EV_GAME 5 off); this is the cap if that never comes: 20 s of game time at a third of the speed
		host.guestAdrenalineUntil = NowMs() + left*3 + 5000;
		if(!host.guestAdrenalineUntil) host.guestAdrenalineUntil = 1;	// (0 is never)
		printf("[COOP] the guest took adrenaline: the world slows for both (%d ms of its game time left)\n", left);	// always on
	}else{
		host.guestAdrenalineUntil = 0;	// coop.cpp's block puts the time scale back unless the host's own pill still runs
		// always on
		printf("[COOP] the guest's adrenaline ended%s\n",
			FindPlayerPed() && FindPlayerPed()->m_bAdrenalineActive ? ": the host's own still slows the world"
				: ": the world back to full speed");
	}
}

static void
AdrenalineFrame(void)	// both, linked: the time scale on each change (the host's adrenaline, the guest's, a script's)
{
	if(coopState != COOP_LINKED) return;
	float &said = coopLink.game.timeScaleSaid, now = CTimer::GetTimeScale();
	if(said == now) return;
	if(said != 0.0f) printf("[COOP] time scale %.2f here (was %.2f)\n", now, said);	// always on
	said = now;
}

static void GarageFollowFrame(void);
void
GameFrameStart(void)
{
	GuestHookerFrame();
	AdrenalineFrame();
	GarageFollowFrame();
}
// Host: a police heli's round (III's only vehicle gun nobody plays: the players' own travel as a counter in the state packet). It has no
// packet of its own, so it goes as an event, at most one per heli every 150 ms carrying the rounds since; the guest draws it on its copy:
// trace and sound, no damage (the host's hits arrive as hits). Before, the guest's copy fired nothing and made no sound (VC's way).
void
CCoop::VehGunFired(CVehicle *v, int kind, const CVector *to)
{
	if(!isHost || coopState != COOP_LINKED || !v) return;
	if(v->pDriver && (v->pDriver->IsPlayer() || IsProxyEntity(v->pDriver))) return;	// a player's: the state packet's counter
	CoopLinkGame &lg = coopLink.game;
	int32 id = CPools::GetVehicleRef(v);
	uint32 now = NowMs();
	int k = -1;
	for(int i = 0; i < (int)ARRAY_SIZE(lg.vehGun); i++) if(lg.vehGun[i].veh == id) k = i;
	if(k < 0){
		k = lg.vehGunNext;
		lg.vehGunNext = (lg.vehGunNext + 1) % ARRAY_SIZE(lg.vehGun);
		lg.vehGun[k].veh = id;
		lg.vehGun[k].at = 0;
		lg.vehGun[k].n = 0;
	}
	lg.vehGun[k].n++;
	if(lg.vehGun[k].at && (int32)(now - lg.vehGun[k].at) < 150) return;
	CoopEvent e = {};
	e.kind = EV_GAME;
	e.game.what = EVG_VEHGUN;
	e.game.i[0] = id;
	e.game.i[1] = kind;
	e.game.i[2] = Min((int)lg.vehGun[k].n, 3);
	if(to){
		e.game.f[0] = to->x;
		e.game.f[1] = to->y;
		e.game.f[2] = to->z;
	}
	QueueEvent(e);
	if(coopAudit) printf("[COOP] vehicle %d (model %d) nobody plays fired its gun (kind %d): sent\n", id, v->GetModelIndex(), kind);
	lg.vehGun[k].at = now;
	lg.vehGun[k].n = 0;
}

static void
ShowVehGun(const EvGame &g)
{
	MirrorVeh *m = FindMirrorVehById(g.i[0]);
	CVehicle *v = m ? m->veh : nil;
	if(!v){
		if(coopAudit) printf("[COOP] gun of vehicle %d not shown: no copy\n", g.i[0]);
		return;
	}
	int n = Max(1, Min(g.i[2], 3));
	CVector to(g.f[0], g.f[1], g.f[2]), d = to - v->GetPosition();
	if(d.MagnitudeSqr() > 0.01f){
		d.Normalise();
		GameAddTrace(v->GetPosition() + d*3.0f, to);
	}
	DMAudio.PlayOneShot(v->m_audioEntityId, SOUND_WEAPON_SHOT_FIRED, 0.0f);
	uint32 &said = coopLink.game.vehGunSaid;
	// always on
	if(CoopEvery(said, 1000)){
		printf("[COOP] the host's vehicle %d (model %d) fired its gun (kind %d, %d rounds): shown on its copy\n",
			g.i[0], v->GetModelIndex(), g.i[1], n);
	}
}


void
GameEvent(const EvGame &g)
{
	if(CoopCheatEvent(g)) return;
	// a police heli's round (the number VC uses for its vehicle guns)
	if(g.what == EVG_VEHGUN){
		if(!isHost) ShowVehGun(g);
		return;
	}
	// the guest's adrenaline pill began or ended (GameAdrenalineTimeScale)
	if(g.what == EVG_ADRENALINE){
		if(isHost) GuestAdrenaline(g);
		return;
	}
	if(g.what == EVG_MELEEBLOW) GameMeleeBlow(g);
	else if(g.what == EVG_PICKUPSOUND) GamePickupSound(g);
}

// The local player's blow landed and made its sound: the avatar's swing is only an anim and makes none, so the other game plays it there
void
CCoop::BlowSound(int sound, float volume)
{
	if(coopState != COOP_LINKED) return;
	CoopEvent e = {};
	e.kind = EV_GAME;
	e.game.what = EVG_MELEEBLOW;
	e.game.f[0] = volume;
	e.game.i[0] = sound;
	QueueEvent(e);
}

// The local player took a pickup: only the finder's game played its sound
void
CCoop::PickupSound(int sound, int param)
{
	if(coopState != COOP_LINKED) return;
	CoopEvent e = {};
	e.kind = EV_GAME;
	e.game.what = EVG_PICKUPSOUND;
	e.game.i[0] = sound;
	e.game.i[1] = param;
	QueueEvent(e);
}

void
GameMeleeBlow(const EvGame &g)
{
	if(coopAudit) printf("[COOP] the other player's blow landed (sound %d): its sound plays here\n", g.i[0]);
	if(proxy && g.i[0] >= 0 && g.i[0] < 167) DMAudio.PlayOneShot(proxy->m_audioEntityId, (uint16)g.i[0], g.f[0]);
}

void
GamePickupSound(const EvGame &g)
{
	printf("[COOP] the other player picked a pickup (sound %d): its sound plays here\n", g.i[0]);	// always on
	DMAudio.PlayFrontEndSound((uint16)g.i[0], g.i[1]);
}
bool
GameCheatIsWanted(const char *typed)
{
	static const char *const wanted[] = { "ESAELPECILOPON", "ESAELPECILOPEROM" };	// NOPOLICEPLEASE, MOREPOLICEPLEASE (reversed)
	for(const char *w : wanted) if(!strncmp(w, typed, strlen(w))) return true;
	return false;
}
int
GamePedModelRoom(void)
{
	// CStore<CPedModelInfo, PEDMODELSIZE 90>: its count first
	return 90 - *(int32*)A3(0x941600, 0x9417b8, 0x9518f8);
}
extern bool gbFastTime;
uint32
GameCheatSwitches(void)
{
	return (gbFastTime ? 1 : 0) | (CVehicle::bWheelsOnlyCheat ? 2 : 0) | (CVehicle::bAllDodosCheat ? 4 : 0) | (CVehicle::bCheat3 ? 8 : 0)
		| (CPed::bNastyLimbsCheat ? 16 : 0);
}
void
GameSetCheatSwitches(uint32 b)
{
	gbFastTime = (b & 1) != 0;
	CVehicle::bWheelsOnlyCheat = (b & 2) != 0;
	CVehicle::bAllDodosCheat = (b & 4) != 0;
	CVehicle::bCheat3 = (b & 8) != 0;
	CPed::bNastyLimbsCheat = (b & 16) != 0;
}

// A player walking aslant under the mouse camera has its thighs turned to where it walks. The engine does so for the local player only, so
// the turn goes over (coopFootTurn, gunLR on foot) and the avatar's thighs get the same turn after its anims are worked out
static float legsNow;
static uint32 legsFrame;
static struct {
	float turn;	// eased: the state comes in steps
	RwMatrix put[2], under[2];	// the thighs as turned, and as the anims had them
	RwFrame *was[2];
} avatarLegs[MULTI_MAX];	// one per guest
void
CoopLegsTurned(float a)	// the engine turned the local player's legs this frame
{
	legsNow = a;
	legsFrame = CTimer::GetFrameCounter();
}
static void
AvatarLegs(void)
{
	auto &legs = avatarLegs[CoopMultiCur()];
	float &turn = legs.turn;
	RwMatrix *put = legs.put, *under = legs.under;
	RwFrame **was = legs.was;
	coopFootTurn = legsFrame == CTimer::GetFrameCounter() ? legsNow : 0.0f;
	bool foot = proxy && proxy->m_rwObject && !proxy->bInVehicle && !proxy->DyingOrDead() && remote.guestVeh < 0 && remote.seatVeh < 0;
	float want = foot ? remote.gunLR/COOP_GUN_SCALE : 0.0f;
	if(Abs(want) > HALFPI) want = 0.0f;	// the engine's own stops at 50 degrees
	turn += (want - turn)*(1.0f - powf(0.5f, CTimer::GetTimeStep()/(50.0f/30.0f)));
	static uint32 said;
	if(coopAudit && (coopFootTurn != 0.0f || want != 0.0f) && CoopEvery(said, 1000))
		printf("[COOP] legs turned: mine %.2f, the avatar's %.2f\n", coopFootTurn, turn);
	if(!foot || Abs(turn) < 0.01f){
		was[0] = was[1] = nil;
		return;
	}
	const float yawPitch[2] = { turn, 0.0f };
	for(int i = 0; i < 2; i++){
		AnimBlendFrameData *node = proxy->m_pFrames[i ? PED_UPPERLEGR : PED_UPPERLEGL];
		if(!node || !node->frame) continue;
		RwMatrix *m = RwFrameGetMatrix(node->frame);
		if(node->frame == was[i] && !memcmp(m, &put[i], sizeof(*m))) *m = under[i];	// the anim skipped it
		under[i] = *m;
		proxy->m_pedIK.RotateTorso(node, yawPitch, false);
		put[i] = *m;
		was[i] = node->frame;
	}
	proxy->UpdateRwFrame();
}
void
GameAfterPlacing(void)	// CCoop::PostWorld, after the avatar is placed
{
	AvatarLegs();
}
void GameResetGuestLink(void) {}	// III's guest per-link state all fits guest.link.game

// HostWaitFrame: the exe's own user pause, so the waiting screen never sees the world run
void
GameUserPause(bool on)
{
	if(on) CTimer::StartUserPause();
	else CTimer::EndUserPause();
}

void GameScriptMovesHost(const CVector &pos) {}

void
GameIntroEnded(void)	// GuestEnter: what the script does when the intro ends
{
	int bridge;
	CModelInfo::GetModelInfo("bridgefukb", &bridge);
	CStreaming::RequestModel(bridge, STREAMFLAGS_DEPENDENCY);
	CStreaming::LoadAllRequestedModels(false);
}

// The other player rides a train. Each game runs its own copy of the trains on the shared clock (CCoop::SyncedMs), so the
// avatar rides this game's copy of that carriage: stepping in or out with the engine's anim when it stands at a station
// with its doors open, else put straight in. True while the avatar is in (or stepping in/out of) a train.
static bool
AvatarTrain(void)
{
	CVehicle *in = proxy->bInVehicle && proxy->m_pMyVehicle && proxy->m_pMyVehicle->IsTrain() ? proxy->m_pMyVehicle : nil;
	if(remote.act & COOP_ACT_TRAIN){
		CVector tp(remote.trainPos[0], remote.trainPos[1], remote.trainPos[2]);
		CVehicle *best = nil;
		float bd = 40.0f;
		CPool<CVehicle,CAutomobile> *vp = CPools::GetVehiclePool();
		for(int i = 0; i < vp->GetSize(); i++){
			CVehicle *v = vp->GetSlot(i);
			if(v && v->IsTrain() && (v->GetPosition() - tp).Magnitude() < bd){
				bd = (v->GetPosition() - tp).Magnitude();
				best = v;
			}
		}
		if(proxy->m_nPedState == PED_ENTER_TRAIN) return true;
		if(best && in != best){
			if(in) in->RemovePassenger(proxy);
			CTrain *t = (CTrain*)best;
			CVector door;
			proxy->GetNearestTrainPedPosition(best, door);	// picks its entry slot (m_vehDoor): the train lines its passengers up by it
			if(!in && t->GetStatus() == STATUS_TRAIN_NOT_MOVING && t->Doors[0].IsFullyOpen()
				&& (proxy->GetPosition() - best->GetPosition()).Magnitude() < 15.0f){
				proxy->SetEnterTrain(best, 0);	// the engine's step-in (seated by its callback)
				printf("[COOP] avatar steps into train %d, %.1f m from the other player's\n", CPools::GetVehiclePool()->GetIndex(best), bd);
			}else{
				proxy->SetPosition(door);
				// a leftover (car door) anim would hold it at the station: the train line-up blends from it by its time left
				proxy->m_pVehicleAnim = nil;
				proxy->m_pMyVehicle = best;
				proxy->m_pMyVehicle->RegisterReference((CEntity**)&proxy->m_pMyVehicle);
				proxy->bInVehicle = true;
				proxy->SetPedState(PED_DRIVING);
				proxy->bUsesCollision = false;
				proxy->SetMoveState(PEDMOVE_STILL);
				t->AddPassenger(proxy);
				printf("[COOP] avatar rides train %d, %.1f m from the other player's\n", CPools::GetVehiclePool()->GetIndex(best), bd);
			}
		}else if(!best && !in){
			static uint32 lastMiss;
			if(CoopEvery(lastMiss, 2000)){
				printf("[COOP] the other player rides a train this game has no copy of near %.0f %.0f %.0f\n", tp.x, tp.y, tp.z);
			}
		}
		if(proxy->bInVehicle && proxy->m_nPedState == PED_DRIVING && proxy->m_pVehicleAnim)
			// the step-in anim stays attached after its callback seated it, and the train line-up blends toward where it started
			proxy->m_pVehicleAnim = nil;
		if(proxy->bInVehicle && proxy->m_pMyVehicle && proxy->m_pMyVehicle->IsTrain() && !proxy->m_movingListNode)
			proxy->SetPedPositionInTrain();	// the world moves riders on its moving list only; the avatar is not always on it
		return in || best || proxy->m_nPedState == PED_ENTER_TRAIN;
	}
	uint32 &exitStart = coopLink.game.trainExitStart;
	if(proxy->m_nPedState == PED_EXIT_TRAIN){
		if((exitStart && (int32)(NowMs() - exitStart) < 3000)) return true;
		proxy->SetPedState(PED_NONE);	// a stuck step-out: back on foot
	}
	if(in){
		if(in->GetStatus() == STATUS_TRAIN_NOT_MOVING && ((CTrain*)in)->Doors[0].IsFullyOpen() && proxy->m_nPedState == PED_DRIVING){
			proxy->SetExitTrain(in);	// the engine's step-out
			exitStart = NowMs();
			printf("[COOP] avatar steps off the train\n");
			return true;
		}
		in->RemovePassenger(proxy);
		proxy->bInVehicle = false;
		proxy->m_pMyVehicle = nil;
		proxy->SetPedState(PED_NONE);
		proxy->bUsesCollision = true;
		printf("[COOP] avatar off the train\n");
	}
	return false;
}
// UpdateProxy: true while the avatar rides with its player in something only this game has (a train)
bool
GameAvatarRide(void)
{
	return AvatarTrain();
}

void
GameSitAnim(CPed *ped, CVehicle *car, bool driver)	// a seated avatar's sit anim
{
	ped->m_pVehicleAnim = CAnimManager::BlendAnimation(ped->GetClump(), ASSOCGRP_STD,
		driver ? car->GetDriverAnim() : car->bLowVehicle ? ANIM_STD_CAR_SIT_P_LO : ANIM_STD_CAR_SIT_P, 100.0f);
}
// The guest sits down at the wheel: as CPed::PedSetInCarCB does for a player (its avatar is no player), the traffic's passengers get out
void
GameDriverTaken(CVehicle *v)
{
	for(int i = 0; i < v->m_nNumMaxPassengers; i++){
		CPed *p = v->pPassengers[i];
		if(p && p->CharCreatedBy == RANDOM_CHAR && p->m_leader != proxy && !p->IsPlayer() && !CCoop::IsProxy(p)
			&& p->m_objective != OBJECTIVE_LEAVE_CAR){
			p->SetObjective(OBJECTIVE_LEAVE_CAR, v);
			printf("[COOP] the guest took the wheel of %d: passenger ped %d gets out\n",	// always on
				CPools::GetVehicleRef(v), CPools::GetPedRef(p));
		}
	}
}
// III's passengers get out once the jacker sits (GameDriverTaken), not at the drag
void GameJackPassengers(CVehicle *v, CPed *dragged) {}
bool GameRideAnimOn(CPed *ped) { return false; }	// a sit anim of this game's own vehicles (no bikes here)
bool GameSeatAims(CPed *p) { return false; }	// no pillion here
bool GameAvatarSeatAim(void) { return false; }
bool GameAvatarRiderDriveBy(void) { return false; }

// --- a right-seat passenger's drive-by: the exe's right lean (DRIVEBY_R) is the driver's reach across the passenger seat, the hand far
// out past the seat. A passenger in a right seat (front or rear) gets the left lean mirrored instead, built once from the loaded
// DRIVEBY_L: each bone's rotation reflected across the body's middle (L and R bones trade sequences). Mirrored whole, the gun hand
// would stay on the wheel and the empty hand go up to the window, so the right arm has keys of its own: solved on player.dff's
// skeleton to put the right hand where the mirror puts the left, with its grip turned so the gun stays upright.
struct AnimSeq {	// CAnimBlendSequence
	void *vtbl;
	int32 type;
	char name[24];
	int32 numFrames;
	float *keys;
	int16 *packed;
};
struct AnimHier {	// CAnimBlendHierarchy
	char name[24];
	AnimSeq *seqs;
	int16 numSeqs, compressed;
	float totalLength;
	void *link;
};
struct AnimNode {	// CAnimBlendNode
	float theta, invSin;
	int32 frameA, frameB;
	float remaining;
	AnimSeq *seq;
	void *assoc;
};
static_assert(sizeof(AnimSeq) == 0x2C && sizeof(AnimHier) == 0x28 && sizeof(AnimNode) == 0x1C, "the exe's anim layouts");

static AnimHier rightLean;
static CAnimBlendHierarchy *rightLeanSrc;	// the exe's right lean it stands in for: the anim sync names that one
static int rightLeanBuilt;	// 0 not yet, 1 built, -1 failed
struct ArmKeys {
	const char *bone;
	float q[4][4];
};
static AnimSeq rightLeanSeqs[32];

// the bone a name's mirror is: ...l and ...r trade, as do SLhand and SRhand; the middle bones are their own
static void
MirrorBone(const char *name, char *out)
{
	strncpy(out, name, 23);
	out[23] = '\0';
	int n = (int)strlen(out);
	char *c = n == 6 && !_stricmp(out + 2, "hand") ? out + 1 : n > 0 ? out + n - 1 : nil;
	if(c && (*c == 'l' || *c == 'L')) *c += 'r' - 'l';
	else if(c && (*c == 'r' || *c == 'R')) *c -= 'r' - 'l';
}

// a sequence's keys as floats: rotation x y z w, the time since the last key, and (KF_TRANS) a translation
static float *
SeqKeys(const AnimSeq *s, int &stride)
{
	stride = s->type & 2 ? 8 : 5;
	float *k = new float[s->numFrames*stride];
	for(int i = 0; i < s->numFrames; i++){
		float *d = k + i*stride;
		if(s->keys){
			memcpy(d, s->keys + i*stride, stride*sizeof(float));
			continue;
		}
		const int16 *p = s->packed + i*(s->type & 2 ? 8 : 5);	// compressed: rotation /4096, time /60, translation /128
		for(int j = 0; j < 4; j++) d[j] = p[j]/4096.0f;
		d[4] = p[4]/60.0f;
		for(int j = 5; j < stride; j++) d[j] = p[j]/128.0f;
	}
	return k;
}

static bool
BuildRightLean(void)
{
	if(rightLeanBuilt) return rightLeanBuilt > 0;
	rightLeanBuilt = -1;
	CAnimBlendAssociation *base = CAnimManager::GetAnimAssociation(ASSOCGRP_STD, ANIM_STD_CAR_DRIVEBY_LEFT);
	AnimHier *src = base ? (AnimHier *)base->hierarchy : nil;
	if(!src || !src->seqs || src->numSeqs <= 0 || src->numSeqs > 32){
		printf("[COOP] right-seat drive-by: no left lean to mirror, the exe's right lean stays\n");
		return false;
	}
	for(int i = 0; i < src->numSeqs; i++)
		if(src->seqs[i].numFrames > 0 && !src->seqs[i].keys && !src->seqs[i].packed){	// another anim loader's keys (III_Anim.asi)
			printf("[COOP] right-seat drive-by: the left lean's keys are not the exe's (another mod loads the anims), the exe's right lean stays\n");
			return false;
		}
	// the right arm's own keys (rotations as the engine keeps them: x y z w), at 0.3, 1/3, 8/15 s and the lean's end (2/3 s)
	static const float armT[4] = { 0.3f, 1.0f/3.0f, 8.0f/15.0f, 2.0f/3.0f };
	static const ArmKeys arm[] = {
		{ "Supperarmr", { { -0.2111f, -0.4350f, 0.7082f, 0.5145f }, { -0.2735f, -0.4222f, 0.7201f, 0.4780f },
			{ -0.3880f, -0.3797f, 0.7374f, 0.4021f }, { -0.4299f, -0.3691f, 0.7428f, 0.3566f } } },
		{ "Slowerarmr", { { 0.0f, 0.0f, -0.4734f, 0.8809f }, { 0.0f, 0.0f, -0.5618f, 0.8273f },
			{ 0.0f, 0.0f, -0.7386f, 0.6741f }, { 0.0f, 0.0f, -0.7859f, 0.6184f } } },
		{ "SRhand", { { 0.6323f, 0.6844f, -0.2058f, 0.2992f }, { 0.5778f, 0.7453f, -0.2139f, 0.2548f },
			{ 0.2953f, 0.9169f, -0.2104f, 0.1665f }, { 0.1676f, 0.9643f, -0.1893f, 0.0791f } } },
	};
	snprintf(rightLean.name, sizeof(rightLean.name), "driveby_r_seat");
	rightLean.seqs = rightLeanSeqs;
	rightLean.numSeqs = src->numSeqs;
	for(int i = 0; i < src->numSeqs; i++){
		AnimSeq &d = rightLeanSeqs[i];
		const AnimSeq *from = nil;
		char want[24];
		MirrorBone(src->seqs[i].name, want);
		for(int j = 0; j < src->numSeqs && !from; j++)
			if(!_stricmp(src->seqs[j].name, want)) from = &src->seqs[j];
		d.vtbl = src->seqs[i].vtbl;
		memcpy(d.name, src->seqs[i].name, sizeof(d.name));
		if(!from || from->numFrames <= 0) continue;
		int stride;
		float *k = SeqKeys(from, stride);
		bool root = !_stricmp(d.name, "Swaist");
		for(int f = 0; f < from->numFrames; f++){
			float *q = k + f*stride, x = q[0], y = q[1], z = q[2], w = q[3];
			if(root){	// the root's frame reflects across the ped's x, its children's across their own z
				q[0] = z;
				q[1] = w;
				q[2] = x;
				q[3] = y;
			}else{
				q[0] = -x;
				q[1] = -y;
			}
			if(stride == 8) q[5] = -q[5];
		}
		float len = 0.0f;
		for(int f = 0; f < from->numFrames; f++) len += k[f*stride + 4];
		rightLean.totalLength = Max(rightLean.totalLength, len);
		d.type = from->type & 3;
		d.numFrames = from->numFrames;
		d.keys = k;
		d.packed = nil;
		for(const auto &a : arm){
			if(_stricmp(d.name, a.bone)) continue;
			// from the mirror's first key (the arm at rest) up to the window
			float *r = new float[5*5];
			memcpy(r, k, 4*sizeof(float));
			r[4] = 0.0f;
			for(int j = 0; j < 4; j++){
				float *q = r + (j + 1)*5, *last = q - 5, dot = 0.0f;
				memcpy(q, a.q[j], 4*sizeof(float));
				for(int c = 0; c < 4; c++) dot += q[c]*last[c];
				if(dot < 0.0f) for(int c = 0; c < 4; c++) q[c] = -q[c];	// the short way round
				q[4] = armT[j] - (j ? armT[j - 1] : 0.0f);
			}
			if(stride == 8){	// (an arm has no translation in the stock anims: its rest key keeps none)
				delete[] r;
				break;
			}
			delete[] k;
			d.keys = r;
			d.numFrames = 5;
			d.type = 1;
		}
	}
	// (a compressed anim's own length is not worked out until it first plays: the keys give it)
	if(fabsf(rightLean.totalLength - armT[3]) > 0.02f){
		printf("[COOP] right-seat drive-by: the left lean is %.2f s, not the %.2f s the arm's keys were made for: the exe's right lean stays\n",
			rightLean.totalLength, armT[3]);
		return false;
	}
	rightLeanBuilt = 1;
	printf("[COOP] right-seat drive-by: the left lean mirrored (%d bones, %.2f s)\n", src->numSeqs, rightLean.totalLength);
	return true;
}

// the right lean the exe (or the avatar's copy) just started on p, a passenger in a right seat: the mirrored left lean instead
void
GameSeatDriveByPose(CPed *p)
{
	CVehicle *v = p->m_pMyVehicle;
	if(!p->bInVehicle || !v || !v->IsCar() || !p->m_rwObject || (v->pPassengers[0] != p && v->pPassengers[2] != p)) return;
	CAnimBlendAssociation *a = RpAnimBlendClumpGetAssociation(p->GetClump(), ANIM_STD_CAR_DRIVEBY_RIGHT);
	if(!a || (AnimHier *)a->hierarchy == &rightLean || !BuildRightLean()) return;
	int n = AsiAt<int32>(a, 0xC);
	AnimNode *nodes = AsiAt<AnimNode *>(a, 0x10);
	for(int i = 0; i < n; i++){
		if(!nodes[i].seq) continue;
		AnimSeq *to = nil;
		for(int j = 0; j < rightLean.numSeqs && !to; j++)
			if(!_stricmp(rightLeanSeqs[j].name, nodes[i].seq->name)) to = &rightLeanSeqs[j];
		nodes[i].seq = to && to->numFrames > 0 ? to : nil;
	}
	rightLeanSrc = a->hierarchy;
	a->hierarchy = (CAnimBlendHierarchy *)&rightLean;
	a->SetCurrentTime(a->currentTime);
}

// the hierarchy an anim plays from as its group lists it: the mirrored lean goes on the wire as the exe's right lean (the other side mirrors it too)
CAnimBlendHierarchy *
GameAnimSource(CAnimBlendHierarchy *h)
{
	return h == (CAnimBlendHierarchy *)&rightLean && rightLeanSrc ? rightLeanSrc : h;
}
bool GamePillionCam(void) { return false; }
void GameSetBikeLean(CVehicle *v, float angle) {}
CVehicle *GameNewVehicle(int model) { return nil; }
bool GameSkipContact(CEntity *a, CEntity *b) { return false; }
bool GameCutHeroLeads(void) { return false; }	// Claude never speaks: the mission's starter leads, in its outfit
bool GameIsHeroOutfit(const char *name) { return name && !CGeneral::faststricmp(name, "player"); }	// Claude has no outfits

// the lowest and highest frame under f (RwFrame: child 0x98, next 0x9C)
static void
FrameSpan(RwFrame *f, CoopBodyPose *p, int depth)
{
	for(; f && depth < 32; f = AsiAt<RwFrame *>(f, 0x9C)){
		float z = RwFrameGetLTM(f)->pos.z;
		p->feetZ = Min(p->feetZ, z);
		p->topZ = Max(p->topZ, z);
		FrameSpan(AsiAt<RwFrame *>(f, 0x98), p, depth + 1);
	}
}
bool
GameTurnHead(CEntity *, float)
{
	return false;	// III's peds are frame hierarchies with no HAnim bones to turn under the anim
}

// A cutscene actor is a frame tree: the root is the first frame that branches (the hips: the legs and the spine), its turn the scene's.
// A skinned ped (III_Anim.asi) keeps its frames in the bind pose: the object's own turn then (the follower walks the way it moves)
bool
GameBodyPose(CEntity *e, CoopBodyPose *p)
{
	RpClump *clump = e->m_rwObject && RwObjectGetType(e->m_rwObject) == rpCLUMP ? (RpClump*)e->m_rwObject : nil;
	RwFrame *f = clump ? AsiAt<RwFrame *>(RpClumpGetFrame(clump), 0x98) : nil;
	if(!f) return false;
	e->GetMatrix().UpdateRW();
	e->UpdateRwFrame();
	for(int depth = 0; depth < 8; depth++){
		RwFrame *c = AsiAt<RwFrame *>(f, 0x98);
		if(!c || AsiAt<RwFrame *>(c, 0x9C)) break;
		f = c;
	}
	RwMatrix *m = RwFrameGetLTM(f);
	p->pos = CVector(m->pos.x, m->pos.y, m->pos.z);
	p->right = CVector(m->right.x, m->right.y, m->right.z);
	p->up = CVector(m->up.x, m->up.y, m->up.z);
	p->fwd = CVector(m->at.x, m->at.y, m->at.z);
	p->feetZ = p->topZ = p->pos.z;
	FrameSpan(AsiAt<RwFrame *>(RpClumpGetFrame(clump), 0x98), p, 0);
	return true;
}
// III loads collision an island at a time, not a place at a time, and linked every island's stays in memory (AllIslands, iii/coopframe.cpp):
// the floors and walls at any place are there already
void GameNeedCollision(const CVector &) {}
// A cutscene actor's face is an object of its own (CCutsceneHead) on a frame of the actor's clump, skinned, its bones played from the
// scene's .anm. Its hierarchy's frames hold each bone's turn in its parent's frame, new each step also off the screen; the jaw's parent is
// the head. An actor without such a face (a street ped's model) has no jaw to read
bool
GameJaw(CEntity *e, CVector axes[2])
{
	enum { BONE_JAW = 2002 };	// "jawD" in every head model of the game
	RpClump *body = e->m_rwObject && RwObjectGetType(e->m_rwObject) == rpCLUMP ? (RpClump*)e->m_rwObject : nil;
	if(!body) return false;
	for(uint32 i = 0; i < CCutsceneMgr::ms_numCutsceneObjs && i < ARRAY_SIZE(CCutsceneMgr::ms_pCutsceneObjects); i++){
		CObject *o = CCutsceneMgr::ms_pCutsceneObjects[i];
		if(!o || AsiAt<uintptr_t>(o, 0) != ADDR_CCutsceneHead_vtable || !o->m_rwObject) continue;
		if(!AsiFrameUnder(RpClumpGetFrame(body), AsiAt<RwFrame *>(o, 0x198))) continue;	// m_pHeadNode
		RpAtomic *face = GetFirstAtomic((RpClump*)o->m_rwObject);
		// the hierarchy: 4 its bones' number, 0x30 the bones (16 bytes each, the id first), 0x3C a frame's size, 0x5C the frames of now (8 the turn)
		uint8 *hier = face ? ((uint8 *(__cdecl *)(RpAtomic *))FN_RpSkinAtomicGetHAnimHierarchy)(face) : nil;
		if(!hier) return false;
		int32 n = AsiAt<int32>(hier, 4), size = AsiAt<int32>(hier, 0x3C);
		uint8 *bones = AsiAt<uint8 *>(hier, 0x30);
		for(int32 b = 0; bones && b < n; b++){
			if(AsiAt<int32>(bones, b*16) != BONE_JAW) continue;
			const float *q = (float *)(hier + 0x5C + b*size + 8);
			float x = q[0], y = q[1], z = q[2], w = q[3];
			axes[0] = CVector(1.0f - 2.0f*(y*y + z*z), 2.0f*(x*y + z*w), 2.0f*(x*z - y*w));
			axes[1] = CVector(2.0f*(x*y - z*w), 1.0f - 2.0f*(x*x + z*z), 2.0f*(y*z + x*w));
			return true;
		}
		return false;
	}
	return false;
}
void GameAddTrace(CVector src, CVector dst) { CBulletTraces::AddTrace(&src, &dst); }
void GameReplayVehGun(CVehicle *v, int n) {}	// III has no gunship a player flies
void GameReplayVehRockets(CVehicle *v, int n) {}

void
GameGarageBox(const CGarage &g, float *box)
{
	box[0] = g.m_fX1;
	box[1] = g.m_fX2;
	box[2] = g.m_fY1;
	box[3] = g.m_fY2;
	box[4] = g.m_fZ1;
	box[5] = g.m_fZ2;
}

#include "PCSave.h"
const char *CCoop::missionKeys[] = { "LM1", "LM2", "LM3", "LM4", "LM5", "JM1", "JM2", "JM3", "JM4", "JM5", "JM6", "TM1", "TM2", "TM3", "TM4", "TM5",
	"FM1", "FM2", "FM21", "FM3", "FM4", "DIAB1", "DIAB2", "DIAB3", "DIAB4", "AM1", "AM2", "AM3", "AM4", "AM5", "KM1", "KM2", "KM3", "KM4", "KM5",
	"RM1", "RM2", "RM3", "RM4", "RM5", "RM6", "LOVE1", "LOVE2", "LOVE3", "YD1", "YD2", "YD3", "YD4", "LOVE4", "LOVE5", "LOVE6", "LOVE7",
	"AS1", "AS2", "AS3", "HM_1", "HM_2", "HM_3", "HM_4", "HM_5", "CAT2" };
int CCoop::numMissionKeys = ARRAY_SIZE(CCoop::missionKeys);

// main.scm starts with three jumps: over the globals, over the model names, over the mission table (the main part's size after it). The
// hash is of the main part behind the globals, as the game loaded it (a mod loader may have read another file than data/main.scm). The
// mission table is in it, so a mission that moved or changed its length shows too. 0: no script loaded yet
static uint32
MainScriptHash(void)
{
	const uint8 *space = CTheScripts::ScriptSpace;
	int32 names, table, size;
	memcpy(&names, space + 3, 4);
	if(names < 8 || names > SIZE_MAIN_SCRIPT - 16) return 0;
	memcpy(&table, space + names + 3, 4);
	if(table <= names || table > SIZE_MAIN_SCRIPT - 16) return 0;
	memcpy(&size, space + table + 8, 4);
	if(size <= table || size > SIZE_MAIN_SCRIPT) return 0;
	uint32 h = 2166136261u;
	for(int32 i = names; i < size; i++) h = CoopFnv(h, space[i]);
	return h ? h : 1;
}

#define ORIGINAL_SCRIPT_HASH 0x4621DA36u
static uint32 loadedScriptHash;	// 0 until a script is loaded; the file does not change while the game runs
bool
GameScriptKnown(void)
{
	if(!loadedScriptHash){
		loadedScriptHash = MainScriptHash();
		if(!loadedScriptHash) return false;
		if(loadedScriptHash == ORIGINAL_SCRIPT_HASH) printf("[COOP] main.scm: the original\n");
		else
			printf("[COOP] main.scm: not the original (%08x): no shared side jobs, races or shop visits, no together rule, no checklist\n",
				loadedScriptHash);
	}
	return loadedScriptHash == ORIGINAL_SCRIPT_HASH;
}

// Mission script `index` of main.scm is a story mission (CCoop::missionKeys, from FIRST_STORY_MISSION: EIGHT, Give Me Liberty + Luigi's
// Girls, to CAT1, The Exchange; the phone and payphone strands, El Burro and Ray, among them), started by both players together
// (CCoop::MissionStartTogether). The rest start apart: the intro, the RC toys, the 4x4 runs, the vehicle side jobs and Marty Chonks (0-18).
bool
GameStoryMission(int index)
{
	return GameScriptKnown() && index >= FIRST_STORY_MISSION && index < FIRST_STORY_MISSION + CCoop::numMissionKeys;
}

bool
GameSaveSlot(int slot)
{
	return PcSaveHelper.SaveSlot(slot);
}

void
GameGarageWire(const CGarage &g, float *box, uint8 *pad)
{
	GameGarageBox(g, box);
	*pad = 0;
}

void
GameAddGarage(const float *box, int pad, int type, int target)
{
	CGarages::AddOne(CVector(box[0], box[2], box[4]), CVector(box[1], box[3], box[5]), type, target);
}

// the point a boat is measured from, handed back to CBoat::ProcessControl (GameBoatBurnFrom, GameBoatParkFrom)
static CVector boatFrom;
// host: CBoat::ProcessControl burns a boat under 150 health and blows it up only within 200 m (x and y) of the camera; linked, the guest's
// camera counts too (a boat the guest wrecked far from the host burned on, never blown up). The point the boat is measured from: the
// nearer camera
const CVector *
GameBoatBurnFrom(CVehicle *boat)
{
	CVector &g = boatFrom;
	static uint32 said;
	const CVector *c = &TheCamera.GetPosition();
	if(!CCoop::IsHostLinked() || !haveRemote) return c;
	const CVector &p = boat->GetPosition();
	auto off = [&](const CVector &v){
		return Max(Abs(v.x - p.x), Abs(v.y - p.y));
	};
	g = WireVec(remote.cam);
	CoopPlace o;
	for(int i = 0; i < MULTI_MAX; i++)
		if(CoopMultiPlace(i, o) && o.hasCam && off(o.cam.GetPosition()) < off(g)) g = o.cam.GetPosition();
	float dc = off(*c), dg = off(g);
	if(dg >= dc) return c;
	if(dc >= 200.0f && dg < 200.0f && CoopEvery(said, 2000))
		printf("[COOP] boat %d (health %.0f) burns by the guest's camera, %.0f m off (mine %.0f m)\n", CPools::GetVehicleRef(boat),
			boat->m_fHealth, dg, dc);
	return &g;
}
// host: CBoat::ProcessControl stops an abandoned boat over 150 m from the player (CPlayerInfo::GetPos: its RC toy, else the player) and
// skips the rest, its fire and sinking too; linked, the guest's place counts as well (the guest's boat stopped dead when it got out with
// the host far away). The point the boat is measured from: the nearer one (mine is the exe's own, given)
const CVector *
GameBoatParkFrom(CVehicle *boat, const CVector *mine)
{
	CVector &g = boatFrom;
	static uint32 said;
	if(!CCoop::IsHostLinked() || !haveRemote) return mine;
	CVehicle *rc = host.game.rcRef ? CPools::GetVehicle(host.game.rcRef) : nil;
	g = rc && rc->GetStatus() != STATUS_WRECKED ? rc->GetPosition() : CVector(remote.x, remote.y, remote.z);
	const CVector &p = boat->GetPosition();
	CoopPlace o;
	for(int i = 0; i < MULTI_MAX; i++)
		if(CoopMultiPlace(i, o) && (o.at - p).Magnitude() < (g - p).Magnitude()) g = o.at;
	float dm = (*mine - p).Magnitude(), dg = (g - p).Magnitude();
	if(dg >= dm) return mine;
	if(dm > 150.0f && dg <= 150.0f && CoopEvery(said, 2000))
		printf("[COOP] abandoned boat %d (health %.0f) kept going by the guest's %s, %.0f m off (mine %.0f m)\n", CPools::GetVehicleRef(boat),
			boat->m_fHealth, rc ? "RC toy" : "player", dg, dm);
	return &g;
}

// host: UPDATE_BOAT_FOAM_ANIMATION, run each frame by the script on one object (the foam and spray round a boat model): particles are each game's
// own, so the guest was shown the boat with no foam. Event 162 names the object at once and again every second; the guest draws the foam round
// its copy while the word is under 1.5 s old (GameBoatFoamFrame).
void
CCoop::BoatFoam(CObject *o)
{
	if(!IsHostLinked() || !o) return;
	int32 id = CPools::GetObjectPool()->GetIndex(o);
	uint32 now = NowMs();
	if(id == coopLink.game.foamObj && coopLink.game.foamAt && (int32)(now - coopLink.game.foamAt) < 1000) return;
	// always on
	if(id != coopLink.game.foamObj) printf("[COOP] script boat foam on object %d (model %d): sent to the guest\n", id, o->GetModelIndex());
	coopLink.game.foamObj = id;
	coopLink.game.foamAt = now;
	CCoop::CutEvent(CUT_BOAT_FOAM, 0, id);
}

void
GameBoatFoamEvent(int32 id)	// guest: event 162
{
	// always on
	if(id != coopLink.game.foamObj){
		printf("[COOP] script boat foam on host object %d: drawn here too\n", id);
		coopLink.game.foamDrawn = false;
	}
	coopLink.game.foamObj = id;
	coopLink.game.foamAt = NowMs();
}

// Garage cameras. A solo player in a garage gets CGarage::Update's camera (TheCamera.pToGarageWeAreIn: the camera stays outside with
// the door in view, the bomb shop's cut; pToGarageWeAreInForHackAvoidFirstPerson: no first person while the car is partly inside). The
// guest runs no garage (the host runs each for it, CCoop::GarageBegin, whose scope puts the host's camera back), so a guest driving
// into a Pay 'n' Spray, a bomb shop or a hideout kept its plain chase camera. Its copies of the host's garages (misc part 0: shape,
// type, state) are all that check needs, so the guest runs it for its own player; the one flag they lack, the script's
// NO_SPECIAL_CAMERA_FOR_THIS_GARAGE (m_bCameraFollowsPlayer), comes as event 200: the host's mask, once the guest is in this world
// and on every change. A garage snapping the camera behind its customer (an Import/Export delivery) does it to the guest's (201).
static void
GarageFollowFrame(void)	// host, linked
{
	bool &known = coopLink.game.garageFollowKnown;
	if(!isHost || coopState != COOP_LINKED || !remoteReady){
		known = false;
		return;
	}
	uint32 mask = 0;
	for(int i = 0; i < (int)CGarages::NumGarages && i < NUM_GARAGES && i < 32; i++)
		if(CGarages::aGarages[i].IsUsed() && CGarages::aGarages[i].m_bCameraFollowsPlayer) mask |= 1u << i;
	if(known && mask == coopLink.game.garageFollowSent) return;
	CCoop::CutEvent(CUT_GARAGE_CAMERA_MASK, 0, (int32)mask);
	// always on (at the link and on a change)
	printf("[COOP] garages that leave the camera to the player: %x, sent to the guest\n", (unsigned)mask);
	coopLink.game.garageFollowSent = mask;
	known = true;
}

void
GameGarageFollowEvent(uint32 mask)	// guest: event 200
{
	// always on
	if(mask != guest.link.game.garageFollow) printf("[COOP] the host's garages that leave the camera to the player: %x\n", (unsigned)mask);
	guest.link.game.garageFollow = mask;
}

void
GameGarageCameras(void)
{
	if(!guest.guestActive) return;
	uint32 follow = guest.link.game.garageFollow;
	for(int i = 0; i < (int)CGarages::NumGarages && i < NUM_GARAGES; i++){
		CGarage &g = CGarages::aGarages[i];
		if(!g.IsUsed()) continue;
		g.m_bCameraFollowsPlayer = i < 32 && (follow >> i & 1);
		g.UpdateCamera();
	}
	int8 now = TheCamera.pToGarageWeAreIn ? (int8)(TheCamera.pToGarageWeAreIn - CGarages::aGarages) + 1 : 0;
	int8 &was = guest.link.game.camGarage;
	if(now == was) return;
	if(now){
		CGarage &g = CGarages::aGarages[now - 1];
		// always on
		printf("[COOP] garage camera: my player is in garage %d (type %d, state %d): the camera stays outside, as for a solo player\n",
			now - 1, g.m_eGarageType, g.m_eGarageState);
	}else
		printf("[COOP] garage camera: my player is out of garage %d: the camera is its own again\n", was - 1);	// always on
	was = now;
}

bool
GameGarageCameraBehind(CGarage *g)
{
	if(!CCoop::IsHostLinked() || !CCoop::GuestStandIn() || FindPlayerPed() != CCoop::GuestStandIn()) return false;
	int idx = (int)(g - CGarages::aGarages);
	CCoop::CutEvent(CUT_GARAGE_CAMERA_BEHIND, 0, idx);
	printf("[COOP] garage %d puts the camera behind its customer, the guest: sent to it (the host's camera stays)\n", idx);	// always on
	return true;
}

void
GameBoatFoamFrame(void)	// guest, each frame
{
	if(!coopLink.game.foamObj || !coopLink.game.foamAt) return;
	// always on
	if((int32)(NowMs() - coopLink.game.foamAt) > 1500){
		printf("[COOP] script boat foam on host object %d ended\n", coopLink.game.foamObj);
		coopLink.game.foamObj = 0;
		coopLink.game.foamAt = 0;
		coopLink.game.foamDrawn = false;
		return;
	}
	for(int k = 0; k < COOP_WORLD_MAX_OBJS; k++)
		if(guest.mirrorObjs[k].obj && guest.mirrorObjs[k].id == coopLink.game.foamObj){
			CSpecialParticleStuff::UpdateBoatFoamAnimation(&guest.mirrorObjs[k].obj->GetMatrix());
			// always on
			if(!coopLink.game.foamDrawn){
				coopLink.game.foamDrawn = true;
				printf("[COOP] boat foam drawn round my copy of host object %d\n", coopLink.game.foamObj);
			}
			return;
		}
}


// cutscene follower shots planned by hand (coop_cutfollow.cpp): none yet
const CoopCutOverride gameCutOverrides[] = {
	{ nil, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f },
};
