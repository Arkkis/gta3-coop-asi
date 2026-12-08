// hooks.cpp -- GTA III 1.0: the co-op hooks co-op has inside engine functions, placed in the original's code.
// Own code; what each hook does is the shared files' (coop.h).
#include "engine.h"
#include "coop.h"
#include "coop_rules.h"	// the time compares on the NowMs clock (CoopEveryAt)
#include "../core/src/patch.h"

// --- damage (the top of CPed::InflictDamage and CVehicle::InflictDamage)
typedef bool (__thiscall *PedDamageFn)(CPed *, CEntity *, int, float, int, uint8);
typedef void (__thiscall *VehDamageFn)(CVehicle *, CEntity *, int, float);
static PedDamageFn pedDamage;
static VehDamageFn vehDamage;

static bool __fastcall
PedDamageHook(CPed *ped, void *, CEntity *by, int method, float damage, int piece, uint8 dir)
{
	// a boat gun's round is its driver's hit (FixedGunBegin/End around the rounds; nil outside them)
	if(!by) by = CCoop::FixedGunShooter();
	// what hurt the local player (logs it in InflictDamage)
	if(ped == FindPlayerPed() && damage > 0.0f
		&& (method == WEAPONTYPE_FALL || method == WEAPONTYPE_RAMMEDBYCAR || method == WEAPONTYPE_RUNOVERBYCAR)){
		static uint32 said;
		if((int32)(CTimer::GetTimeInMilliseconds() - said) > 300){
			said = CTimer::GetTimeInMilliseconds();
			printf("[COOP] player hurt: weapon %d damage %.1f by %s, health %.0f\n",
				method, damage, !by ? "nothing" : by->IsVehicle() ? "vehicle" : by->IsPed() ? "ped" : "object", ped->m_fHealth);
		}
	}
	if(CCoop::RedirectSensorDamage(ped, by, method, damage, piece, dir)) return false;
	CCoop::HostTakesBack(ped, by, "hit");
	if(CCoop::AvatarHit(ped, by, method, damage, piece, dir)) return false;
	// a player burning in its own game burns (the other player's flames lit it)
	if(!CCoop::ApplyingRemoteHit() && !(ped->IsPlayer() && method == WEAPONTYPE_FLAMETHROWER && ped->m_pFire)
		&& (CCoop::IsAvatarHarmless(by) || (CCoop::IsProxy(by) && ped->IsPlayer())))
		return false;
	if(CCoop::OnDamage(ped, by, method, damage, piece)) return false;
	return pedDamage(ped, by, method, damage, piece, dir);
}

extern bool coopAudit;
uint32 NowMs(void);
typedef bool (__thiscall *StrikeFn)(CPed *, CVector *);
static StrikeFn fightStrike;
// audit: the guest player's blow and the peds it could land on (CPed::FightStrike, co-op logs it inside)
static bool __fastcall FightStrikeHook(CPed *p, void *, CVector *at)
{
	bool hit = fightStrike(p, at);
	if(coopAudit && CCoop::IsGuest() && p == FindPlayerPed()){
		CPed **nearPeds = PedNearPeds(p);
		int n = PedNumNearPeds(p);
		char buf[600];
		int k = 0;
		for(int i = 0; i < n && i < 10 && k < 500; i++)
			if(nearPeds[i])
				k += snprintf(buf + k, sizeof(buf) - k, " %s%d(%.1f m, col %d, state %d, fist off %.2f %.2f %.2f)",
					CCoop::IsMirrorPed(nearPeds[i]) ? "mirror " : "", CPools::GetPedRef(nearPeds[i]),
					(nearPeds[i]->GetPosition() - p->GetPosition()).Magnitude(), (int)nearPeds[i]->bUsesCollision,
					(int)nearPeds[i]->m_nPedState, at->x - nearPeds[i]->GetPosition().x, at->y - nearPeds[i]->GetPosition().y,
					at->z - nearPeds[i]->GetPosition().z);
		buf[k] =
			0; printf("[COOP] AUDIT my blow at %.1f %.1f %.1f %s; near peds %d:%s; me at %.1f %.1f heading %.2f (dest %.2f), cam mode %d beta %.2f mouse %d, forward %.2f %.2f, state %d\n",
			at->x, at->y, at->z, hit ? "landed" : "missed", n, buf, p->GetPosition().x, p->GetPosition().y, p->m_fRotationCur,
			p->m_fRotationDest, (int)TheCamera.Cams[TheCamera.ActiveCam].Mode, TheCamera.Cams[TheCamera.ActiveCam].Beta,
			(int)CCamera::m_bUseMouse3rdPerson, p->GetForward().x, p->GetForward().y, (int)p->m_nPedState);
		uint8_t *clump = *(uint8_t **)((char *)p + 0x4C), *fr = clump ? *(uint8_t **)(clump + 4) : nil;	// m_rwObject; RpClumpGetFrame
		if(fr)
			printf("[COOP] AUDIT my blow: rw frame up %.2f %.2f pos %.1f %.1f, ltm up %.2f %.2f pos %.1f %.1f\n",
				*(float *)(fr + 0x20), *(float *)(fr + 0x24), *(float *)(fr + 0x40), *(float *)(fr + 0x44), *(float *)(fr + 0x60),
				*(float *)(fr + 0x64), *(float *)(fr + 0x80), *(float *)(fr + 0x84));
	}
	return hit;
}

typedef void (__thiscall *ExitFn)(CPed *, CVehicle *, int);
static ExitFn setExitCar;
static void __fastcall SetExitHook(CPed *p, void *, CVehicle *v, int door)	// audit: a mirrored ped told to get out here (CPed::SetExitCar)
{
	int st = p->m_nPedState;
	setExitCar(p, v, door);
	if(coopAudit && CCoop::IsGuest() && CCoop::IsMirrorPed(p))
		printf("[COOP] AUDIT SetExitCar of mirror ped %d: state %d -> %d, vehanim %d, door %d, car up %.2f, from +0x%x\n",
			CPools::GetPedRef(p), st, (int)p->m_nPedState,
			p->m_pVehicleAnim ? p->m_pVehicleAnim->animId : -1, p->m_vehDoor, v ? v->GetUp().z : 0.0f, (unsigned)(uintptr_t)__builtin_return_address(0));
}
typedef void (__thiscall *DragFn)(CPed *);
static DragFn beingDragged;
// audit: a mirrored ped pulled out of its car by this game's jack (CPed::BeingDraggedFromCar, every frame of it)
static void __fastcall BeingDraggedHook(CPed *p)
{
	CAnimBlendAssociation *before = p->m_pVehicleAnim;
	beingDragged(p);
	if(coopAudit && CCoop::IsGuest() && CCoop::IsMirrorPed(p)){
		static uint32 said;
		uint32 now = NowMs();
		if(CoopEveryAt(now, said, 250)){
			printf("[COOP] AUDIT dragged mirror ped %d: vehanim %d -> %d (time %.2f), door %d, state %d, inVeh %d\n",
				CPools::GetPedRef(p), before ? before->animId : -1, p->m_pVehicleAnim ? p->m_pVehicleAnim->animId : -1,
				p->m_pVehicleAnim ? p->m_pVehicleAnim->currentTime : -1.0f, p->m_vehDoor, (int)p->m_nPedState, (int)p->bInVehicle);
		}
	}
}

static bool
VehProof(CVehicle *v, int w)	// the original's own proof rules, needed before GuestCarHit (it must come after them)
{
	switch(w){
	case 0: case 1: return v->bMeleeProof;
	case 2: case 3: case 4: case 5: case 6: case 7: case 13: case 15: return v->bBulletProof;
	case 8: case 10: case 11: case 18: return v->bExplosionProof;
	case 9: return v->bFireProof;
	case 16: return v->bCollisionProof;
	}
	return false;
}

static void __fastcall
VehDamageHook(CVehicle *v, void *, CEntity *by, int weapon, float damage)
{
	if(!by) by = CCoop::FixedGunShooter();	// a boat gun's round (Weapon.cpp)
	if(CCoop::IsAvatarHarmless(by) || (CCoop::IsProxy(by) && v == FindPlayerVehicle())) return;
	if(CCoop::OnDamage(v, by, weapon, damage, 0)) return;
	if(!v->bCanBeDamaged) return;
	if(CCoop::HostTakesBack(v, by, "hit")) {}
	else if(CCoop::IsHostLinked() && CCoop::IsMirror(v)) return;
	if(v->bOnlyDamagedByPlayer && by != FindPlayerPed() && by != FindPlayerVehicle()){
		if(!CCoop::IsPlayersCar(by)) return;
		if(!VehProof(v, weapon)) CCoop::GuestCarHit(v, damage);	// the original refuses the guest's car as attacker: its rule is passed here
		bool only = v->bOnlyDamagedByPlayer;
		v->bOnlyDamagedByPlayer = false;
		vehDamage(v, by, weapon, damage);
		v->bOnlyDamagedByPlayer = only;
		return;
	}
	if(!VehProof(v, weapon)) CCoop::GuestCarHit(v, damage);
	vehDamage(v, by, weapon, damage);
}

// --- shots (CCoop::PlayerFired/PedFired in CWeapon::Fire and FireFromCar, PlayerShot and AvatarShotTarget in the Fire* functions).
// The original's bullets all go through CWeapon::ProcessLineOfSight (static), so the line is read and bent there.
typedef bool (__thiscall *FireFn)(CWeapon *, CEntity *, CVector *);
typedef bool (__thiscall *FireCarFn)(CWeapon *, CVehicle *, bool);
typedef bool (__thiscall *FireProjFn)(CWeapon *, CEntity *, CVector *, float);
typedef bool (__thiscall *FireSniperFn)(CWeapon *, CEntity *);
typedef bool (__cdecl *LineFn)(const CVector &, const CVector &, CColPoint &, CEntity *&, int, CEntity *, bool, bool, bool, bool, bool,
	bool, bool);
static FireFn fire;
static FireCarFn fireCar;
static FireProjFn fireProj;
static FireSniperFn fireSniper;
static LineFn line;
// this Fire call's: shotgun pellets so far, PlayerShot said, its source
static int pellet;
static bool shotSaid;
static CVector *fireFrom;
// CWeaponInfo::m_fRange
static float
Range(int type)
{
	return AsiAt<float>(CWeaponInfo::GetWeaponInfo((eWeaponType)type), 4);
}
static CCam &Cam(void) { return TheCamera.Cams[TheCamera.ActiveCam]; }
static CVector &CamSource(void) { return AsiAt<CVector>(&Cam(), 0x14C); }	// CCam::Source

static bool __fastcall
FireHook(CWeapon *w, void *, CEntity *shooter, CVector *source)
{
	pellet = 0;
	shotSaid = false;
	fireFrom = source;
	bool fired = fire(w, shooter, source);
	if(fired){
		if(shooter == FindPlayerPed()) CCoop::PlayerFired();
		else if(shooter && shooter->IsPed()) CCoop::PedFired((CPed *)shooter);
	}
	return fired;
}

static bool __fastcall
FireCarHook(CWeapon *w, void *, CVehicle *shooter, bool left)
{
	pellet = 0;
	shotSaid = false;
	bool fired = fireCar(w, shooter, left);
	if(fired && shooter == FindPlayerVehicle()) CCoop::PlayerFired();
	return fired;
}

static bool __fastcall
FireProjHook(CWeapon *w, void *, CEntity *shooter, CVector *source, float power)
{
	CVector from = source ? *source : CVector(0.0f, 0.0f, 0.0f);
	// the avatar on the other screen throws as hard
	if(shooter && shooter == (CEntity *)FindPlayerPed() && w->m_eWeaponType != WEAPONTYPE_ROCKETLAUNCHER) CCoop::Threw(power);
	// and the other player's avatar throws with that power (0.3 when unknown)
	else if(CCoop::IsProxy(shooter)) power = CCoop::AvatarThrowPower();
	bool fired = fireProj(w, shooter, source, power);
	// first person: the original fires no rocket otherwise
	if(fired && shooter == FindPlayerPed() && w->m_eWeaponType == WEAPONTYPE_ROCKETLAUNCHER){
		float r = Range(w->m_eWeaponType) * 10.0f;
		CVector f = Cam().Front;
		CCoop::PlayerShot(CVector(from.x + f.x*r, from.y + f.y*r, from.z + f.z*r));
	}
	return fired;
}

static bool __fastcall
FireSniperHook(CWeapon *w, void *, CEntity *shooter)
{
	if(CCoop::IsProxy(shooter)){	// the other player's avatar: FireSniper shoots from this side's own camera
		CVector from = shooter->GetPosition();
		from.z += 0.5f;
		// CWeapon::FireInstantHit
		return (w->*AsiFn<bool (CWeapon::*)(CEntity *, CVector *)>(FN_CWeapon_FireInstantHit))(shooter, fireFrom ? fireFrom : &from);
	}
	bool fired = fireSniper(w, shooter);
	if(fired && shooter == FindPlayerPed()){
		CVector s = CamSource(), d = Cam().Front;
		float l = sqrtf(d.x*d.x + d.y*d.y + d.z*d.z), r = Range(w->m_eWeaponType);
		if(l > 0.0f) CCoop::PlayerShot(CVector(s.x + d.x/l*r, s.y + d.y/l*r, s.z + d.z/l*r));
	}
	return fired;
}

// the heli bullet test after the line (FireInstantHit 0x55D93F/0x55DB0F, FireSniper's 0x56233D): for the avatar's shot the shared code ran
// it already, watched, as the guest's (CCoop::AvatarShotTarget): a second, unwatched run doubled the damage and brought the heli down as nobody's
static bool lineByAvatar;
typedef bool (__cdecl *HeliBulletFn)(CVector *, CVector *, CVector *, int);
static HeliBulletFn heliBullet;
static bool __cdecl
HeliBulletHook(CVector *a, CVector *b, CVector *at, int dmg)
{
	if(lineByAvatar && CCoop::IsHostLinked()) return false;
	return heliBullet(a, b, at, dmg);
}

static bool __cdecl
LineHook(const CVector &from, const CVector &to, CColPoint &point, CEntity *&entity, int type, CEntity *shooter, bool a, bool b, bool c, bool d,
	bool e, bool f, bool g)
{
	CVector &target = const_cast<CVector &>(to), shot;	// the caller's own target: what it draws and reports follows
	lineByAvatar = CCoop::IsProxy(shooter);
	int i = type == 4 ? pellet++ : 2;	// 4: the shotgun, five pellets, the middle one is the shot
	if(CCoop::AvatarShotTarget(shooter, from, shot, Range(type))){
		target = shot;
		if(type == 4){	// the pellets fan out around the other player's own shot
			float dx = shot.x - from.x, dy = shot.y - from.y, l = sqrtf(dx*dx + dy*dy),
				k = (i - 2) * (7.5f * 3.14159265f / 180.0f / 2.0f) * Range(type);
			if(l > 0.0f){
				target.x += -dy/l * k;
				target.y += dx/l * k;
			}
		}
	// test only (aimlock): this player's shot at the locked target
	}else if(CCoop::TestAimPoint(shooter, const_cast<CVector &>(from), shot)){
		target = shot;
		if(i == 2 && !shotSaid){
			shotSaid = true;
			CCoop::PlayerShot(target);
		}
	}else if(shooter && shooter == (CEntity *)FindPlayerPed() && type != 4 && FindPlayerPed()->m_pPointGunAt
		&& CCoop::IsProxy(FindPlayerPed()->m_pPointGunAt)){
		// locked on to the other player's avatar: the exe aims at its PED_MID frame, 0.4 m beside the puppet's body (its pose drawn in the past),
		// and every shot missed (hit_react_uzi): at its body instead, as far as the exe's own line reaches
		CVector at = FindPlayerPed()->m_pPointGunAt->GetPosition();
		at.z += 0.3f;
		CVector dir = at - from;
		float l = dir.Magnitude(), reach = (to - from).Magnitude();
		if(l > 0.0f) target = from + dir * (reach / l);
		if(!shotSaid){
			shotSaid = true;
			CCoop::PlayerShot(target);
		}
	}else if(i == 2 && !shotSaid && shooter && (shooter == FindPlayerPed() || shooter == FindPlayerVehicle())){
		shotSaid = true;
		CCoop::PlayerShot(target);
	}
	return line(from, target, point, entity, type, shooter, a, b, c, d, e, f, g);
}

// --- pickups (CPickups::Update, after a CPickup::Update that says the player took it)
typedef bool (__thiscall *PickupFn)(CPickup *, CPlayerPed *, CVehicle *, int);
static PickupFn pickupUpdate[2];	// the two calls in CPickups::Update: another mod may have hooked one of them

static bool Pickup(PickupFn fn, CPickup *pickup, CPlayerPed *player, CVehicle *vehicle, int playerId)
{
	bool taken = fn(pickup, player, vehicle, playerId);
	if(taken) CCoop::PickupTaken(pickup->m_eModelIndex, pickup->m_vecPos);
	return taken;
}
static bool __fastcall
PickupHook0(CPickup *p, void *, CPlayerPed *pl, CVehicle *v, int id)
{
	return Pickup(pickupUpdate[0], p, pl, v, id);
}
static bool __fastcall
PickupHook1(CPickup *p, void *, CPlayerPed *pl, CVehicle *v, int id)
{
	return Pickup(pickupUpdate[1], p, pl, v, id);
}

// --- cars
// CPlayerInfo::Process, the enter key beside a car: the seat rule decides driver or passenger
static void __fastcall EnterHook(CPed *ped, void *, int, void *v) { CCoop::EnterObjective(ped, (CVehicle *)v); }

// CPlayerInfo::FindClosestCarSectorList skips cars without collision, a guest's mirrors excepted. The exe's `mov al,[ebp+0x51]; and al,1`
// (ebp the car, a je after it) becomes a call here: al and the zero flag say "has collision or is a mirror", every other register kept
static int __cdecl CarEnterable(CEntity *e) { return e->bUsesCollision || CCoop::IsMirror(e); }
static __declspec(naked) void CarSearchStub(void)
{
	__asm {
		pushad
		push ebp
		call CarEnterable
		add esp, 4
		mov [esp + 28], eax
		popad
		test al, al
		ret
	}
}

typedef void (__thiscall *VehFn)(CVehicle *);
typedef void *(__thiscall *VehDtorFn)(CVehicle *);
static VehFn autoControl, autoBlowUp, boatBlowUp;
static VehDtorFn vehDtor;

// CAutomobile::ProcessControl gives the car the guest drives the guest's pedals, steering, horn and siren. The exe reads no pad for a
// driver that is not a player ped, and what its horn code took from pad 0 is replaced here, after the step
// co-op also keeps this game's horn key and hydraulics off a car the other player drives (CCoop::KeysNotMine in the horn code and
// HydraulicControl): the exe reads pad 0 for any STATUS_PLAYER car, so its pad is blank for that car's step
// CPed::ProcessControl leans a driver into turns and looks back reversing only for a player at the wheel; the other player's
// avatar does it too (co-op's coopAvatar). The call of IsPlayer on the driver in its PED_DRIVING case (0x4CB22A).
// CWorld::TriggerExplosion of a blast the guest made (the stand-in its culprit) hurts as the guest: kills, crimes, mission
// checks are its (GuestBlastBegin/End). Its two calls in CExplosion::Update (0x559FD3, 0x55A185).
typedef void (__cdecl *TriggerExplFn)(const CVector &, float, float, CEntity *, bool);
static TriggerExplFn triggerExpl;
static void __cdecl TriggerExplHook(const CVector &at, float radius, float power, CEntity *by, bool bombTimer)
{
	bool guestBlast = CCoop::GuestBlastBegin(by);
	triggerExpl(at, radius, power, by, bombTimer);
	if(guestBlast) CCoop::GuestBlastEnd();
}
// the end of CEventList::RegisterEvent reports a crime of the player; a crime of the guest's avatar (its car ran someone
// over, it hit someone) goes on the guest's wanted level (GuestCrime), and none while the guest is out of play or its stand-in is swapped in
// as the player (GuestCrimeBlocked). The exe's test and call (0x475DD6: cmp [esp+28h],eax; jne) lead here; back at the function's end.
static void __cdecl CrimeAt(int type, CEntity *ent, CPed *criminal, int copsDontCare)
{
	if(criminal == FindPlayerPed()){
		// CEventList::ReportCrimeForEvent
		if(!CCoop::GuestCrimeBlocked(criminal))
			((void (__cdecl *)(int, intptr, bool))AsiFn<uintptr_t>(FN_CEventList_ReportCrimeForEvent))(type, (intptr)ent, (copsDontCare & 0xFF) != 0);
	}else CCoop::GuestCrime(criminal, type, (intptr)ent, (copsDontCare & 0xFF) != 0);
}
static __declspec(naked) void CrimeStub(void) { __asm {
	push dword ptr [esp+0x8]
	push dword ptr [esp+0x30]
	push dword ptr [esp+0x30]
	push dword ptr [esp+0x2C]
	call CrimeAt
	add esp, 16
	mov dword ptr [esp], SITE_CEventList_RegisterEvent_plus1A0	// in CEventList::RegisterEvent (0x475C50)+0x1A0
	ret } }
// a script just warped the player into a car (CCoop::exitKeyHeldAtWarp) while the exit key, which also skips
// cutscenes, is still down: the key is ignored until let go (else the host gets straight back out). CPlayerInfo::Process's two reads of it
// (0x49FEED ExitVehicleJustDown, 0x49FF00 GetExitVehicle).
static bool ExitKeyFilter(bool down)
{
	if(!CCoop::exitKeyHeldAtWarp) return down;
	CPad *p = CPad::GetPad(0);
	// 0x4935F0 CPad::GetExitVehicle; 0x493650 CPad::ExitVehicleJustDown
	if(!((bool (__thiscall *)(CPad *))FN_CPad_GetExitVehicle)(p) && !((bool (__thiscall *)(CPad *))FN_CPad_ExitVehicleJustDown)(p))
		CCoop::exitKeyHeldAtWarp = false;
	else if(down){
		printf("[COOP] exit key still down from before the script's warp into the car: ignored\n");
		down = false;
	}
	return down;
}
// CPad::ExitVehicleJustDown
static bool __fastcall
ExitJustDownHook(CPad *p)
{
	return ExitKeyFilter(((bool (__thiscall *)(CPad *))FN_CPad_ExitVehicleJustDown)(p));
}
// CPad::GetExitVehicle
static bool __fastcall
ExitHeldHook(CPad *p)
{
	return ExitKeyFilter(((bool (__thiscall *)(CPad *))FN_CPad_GetExitVehicle)(p));
}
void GameTextOwnerHooks(void);	// below
void GameReplayHooks(void);	// ui.cpp
void GameMenuPageHooks(void);	// ui.cpp: the CO-OP menu page
void GameParityHooks(void);	// parity.cpp
static bool __fastcall DriverLeansHook(CPed *p) { return p->IsPlayer() || CCoop::IsProxy(p); }
static void __fastcall AutoControlHook(CVehicle *v)
{
	static CPad keep;
	bool blank = CCoop::IsLinked() && v->GetStatus() == STATUS_PLAYER && !CCoop::LocalPlayerDrives(v);
	if(blank){
		CCoop::KeysNotMine(v, "horn");
		if(v->GetModelIndex() == 135) CCoop::KeysNotMine(v, "hydraulics");	// MI_YARDIE: the exe's only HydraulicControl car
		CPad *p = CPad::GetPad(0);
		keep = *p;
		memset(&p->NewState, 0, sizeof(p->NewState));
		memset(&p->OldState, 0, sizeof(p->OldState));
		memset(p->bHornHistory, 0, sizeof(p->bHornHistory));
	}
	autoControl(v);
	if(blank) *CPad::GetPad(0) = keep;
	if(CCoop::PrepareGuestPad(v)){
		CCoop::GuestCarPedals(v);
		CCoop::GuestHornState(v);
	}
}
extern bool coopAudit;
static void *__fastcall VehDtorHook(CVehicle *v)
{
	// the exe's return addresses on the stack name who deletes it
	// 0x401000 CAnimBlendAssocGroup::ctor; 0x5F0000 data, used at 0x5BE6D0
	if(coopAudit && v->bIsLawEnforcer && CCoop::IsHostLinked()){
		static int n;
		if(n++ < 40){
			volatile uint32 mark = 0;
			uint32 *sp = (uint32 *)&mark;
			char buf[200];
			int k = 0, found = 0;
			for(int i = 0; i < 96 && found < 6; i++) if(sp[i] >= ADDR_text_begin && sp[i] < ADDR_text_scan_end){
				k += snprintf(buf + k, sizeof(buf) - k, " 0x%x", sp[i]);
				found++;
			}
			buf[k] = 0;
			printf("[COOP] AUDIT law car %d at %.0f %.0f deleted, stack:%s\n",
				CPools::GetVehiclePool()->GetIndex(v), v->GetPosition().x, v->GetPosition().y, buf);
		}
	}
	CCoop::VehicleDeleted(v);
	return vehDtor(v);
}
static void __fastcall
AutoBlowUpHook(CVehicle *v, void *, CEntity *by)
{
	if(!CCoop::BlowUpBlocked(v, __builtin_return_address(0))) ((void (__thiscall *)(CVehicle *, CEntity *))autoBlowUp)(v, by);
}
static void __fastcall
BoatBlowUpHook(CVehicle *v, void *, CEntity *by)
{
	if(!CCoop::BlowUpBlocked(v, __builtin_return_address(0))) ((void (__thiscall *)(CVehicle *, CEntity *))boatBlowUp)(v, by);
}

typedef void (__cdecl *SeatFn)(void *, void *);
static SeatFn pedSetInCar;
static void __cdecl SeatHook(void *anim, void *arg)	// CPed::PedSetInCarCB, after a passenger was given the seat behind its door
{
	CPed *ped = (CPed *)arg;
	CVehicle *v = ped->m_pMyVehicle;
	bool passenger = v && ped->m_objective == OBJECTIVE_ENTER_CAR_AS_PASSENGER;
	pedSetInCar(anim, arg);
	// PEDTYPE_PROSTITUTE (logs it there)
	if(ped->m_nPedType == 20 && ped->bInVehicle && ped->m_pMyVehicle && ped->m_pMyVehicle->pDriver == FindPlayerPed() && CCoop::IsLinked())
		printf("[COOP] a prostitute (ped %d) sits in my car\n", CPools::GetPedPool()->GetIndex(ped));
	// only when the callback seated it (calls it there), not after its early return
	if(passenger && ped->bInVehicle && ped->m_pMyVehicle == v) CCoop::PassengerSeated(ped, v);
}

// --- explosions (CExplosion::AddExplosion)
typedef bool (__cdecl *ExplFn)(CEntity *, CEntity *, int, const CVector &, uint32);
static ExplFn addExplosion;
static bool __cdecl ExplHook(CEntity *victim, CEntity *culprit, int type, const CVector &pos, uint32 life)
{
	// the host's rocket or grenade, flown here by its avatar: the blast comes as the host's event
	if(CCoop::IsGuest() && culprit && CCoop::IsProxy(culprit)){
		printf("[COOP] the avatar's projectile ends here without a blast (the host's comes as an event)\n");
		return false;
	}
	// a copy of a host ped threw or fired it: the host's ped's own blast comes as an event
	if(CCoop::IsGuest() && culprit && CCoop::IsMirrorPed(culprit)){
		printf("[COOP] a mirrored ped's projectile (type %d) ends here without a blast (the host's comes as an event)\n", type);
		return false;
	}
	if(!addExplosion(victim, culprit, type, pos, life)) return false;
	CCoop::OnExplosion((eExplosionType)type, pos, culprit);
	return true;
}

// --- the AI's player (CWorld::Process around each entity's ProcessControl, CAutomobile::ProcessControl around the drive-by)
static CEntity *aiEntity;	// the entity whose ProcessControl runs (the police heli's shot needs its heli)
static void __cdecl AiStep(CEntity *e)
// an entity in the moving list whose model has no model info (GetBoundRect in HealNaNMirrorEntity would crash):
// named in the log, and no pose check for it (always on)
{
	int mi = e->GetModelIndex();
	if(mi < 0 || mi >= 5500 || !((void **)0x83D408)[mi]){	// CModelInfo::ms_modelInfoPtrs
		static int said;
		if(said++ < 5)
			printf("[COOP] moving entity %p has model %d with no model info: type %d, vtable %08x, flags %08x %08x\n",
				e, mi, (int)e->m_type, *(uint32 *)e, *(uint32 *)((uint8 *)e + 0x50), *(uint32 *)((uint8 *)e + 0x54));
	}else CCoop::HealNaNMirrorEntity(e);
	CCoop::AiBegin(e);
	aiEntity = e;
	((void (__thiscall *)(CEntity *))(*(void ***)e)[8])(e);	// ProcessControl
	aiEntity = nullptr;
	CCoop::AiEnd();
}
static __declspec(naked) void AiStepStub(void) { __asm { push ebp
	call AiStep
	add esp, 4
	ret } }
// --- police helis (CHeli::UpdateHelis, GenerateHeli, ProcessControl): the guest's stars call helis too, a new one goes to the
// player that needs it, one stays when only the host goes below the sea, its shot is logged and seen by the guest, and a heli shot
// down is the crime of the player who shot it
// for CWanted::NumOfHelisRequired (thiscall, the host's wanted)
static int __fastcall
HelisNeeded(void *, void *)
{
	return CCoop::HelisRequired();
}
// GenerateHeli's FindPlayerCoors
static CVector *__cdecl
HeliCoors(CVector *out)
{
	*out = CCoop::HeliTarget();
	return out;
}
typedef CVector *(__cdecl *CoorsFn)(CVector *);
static CoorsFn playerCoors;
static CVector *__cdecl
HeliKeepCoors(CVector *out)
{
	playerCoors(out);
	if(CCoop::GuestKeepsHelis() && out->z < -2.0f) out->z = 0.0f;
	return out;
}
typedef void (__cdecl *RoundFn)(CVector *, CVector *, int);
static RoundFn heliRound;
static void __cdecl HeliRound(CVector *a, CVector *b, int dmg)
{
	if(aiEntity){
		CCoop::HeliShot(aiEntity);
		CCoop::VehGunFired((CVehicle *)aiEntity, 2, b);
	}
	heliRound(a, b, dmg);
}
typedef void (__thiscall *CrimeFn)(CWanted *, int, const CVector *, uint32, bool);
static CrimeFn heliCrime;
static void __fastcall HeliCrime(CWanted *w, void *, int type, const CVector *pos, uint32 id, bool b)	// id is the heli's slot + 19843
{
	CPlayerPed *culprit = CCoop::HeliCulprit((int)id - 19843);
	if(culprit && culprit->m_pWanted){
		CVector at = culprit->GetPosition();
		heliCrime(culprit->m_pWanted, type, &at, id, b);
	}
	else heliCrime(w, type, pos, id, b);
}
// CCoop::LawCarCount / CopCount: apart, the police cars and cops nearer to the player of this pass count against its stars' limits
// (the world's counts kept a far guest's police away). The compares in GenerateOneRandomCar (0x41676B) and AddToPopulation (0x4F4A94
// cops, 0x4F4AB1 cars) read these instead of CCarCtrl::NumLawEnforcerCars (0x8F1B38) and CPopulation::ms_nNumCop (0x885AFC)
static int32 lawCarsHere, copsHere;
static void LawCountsHere(bool peds)	// peds: the population's call (counts the cops only there; the car generator's calls every frame
{					// took CopCount's one log line for the host's pass every time)
	CPlayerPed *p = FindPlayerPed();
	lawCarsHere = p && p->m_pWanted ? CCoop::LawCarCount(p->m_pWanted) : *(int32 *)0x8F1B38;	// CCarCtrl::NumLawEnforcerCars
	// co-op asks above two stars only, where the exe reads it
	if(peds)
		copsHere = p && p->m_pWanted && *(int32 *)((uint8 *)p->m_pWanted + 0x18) > 2 ? CCoop::CopCount(p->m_pWanted) : *(int32 *)0x885AFC;
}
// FindPlayerCentreOfWorld(PlayerInFocus): the stand-in during the pass
static CVector
PassCentre(void)
{
	return *((CVector *(__cdecl *)(int))FN_FindPlayerCentreOfWorld)(*(uint8 *)0x95CD61);
}
typedef void (__cdecl *AddPopFn)(float, float, float, float);
void	// called by fixes.cpp's AddToPopulation hook (one hook on that function), after its free-slot check
AsiAddToPopulation(AddPopFn addPop, float a, float b, float c, float d)
{	// two populated areas (the host's, the pass around the guest) share one count: while linked the pass counts the people of its own area
	LawCountsHere(true);
	if(!CCoop::IsLinked()){
		addPop(a, b, c, d);
		return;
	}
	CVector centre = PassCentre();
	CPedPool *pool = CPools::GetPedPool();
	int32 &total = *(int32 *)0x95CB50, mine = 0;	// CPopulation::ms_nTotalPeds
	for(int i = pool->GetSize() - 1; i >= 0; i--){
		CPed *p = pool->GetSlot(i);
		if(p && !p->IsPlayer() && (p->GetPosition() - centre).MagnitudeSqr() < 120.0f*120.0f) mine++;
	}
	int32 was = total;
	total = mine;
	addPop(a, b, c, d);
	total = was + (total - mine);
}
// Cars the same way (co-op's GenerateOneRandomCar): linked, the random-car cap counts the random cars within 120 m of the pass's player,
// and a police car this player's stars call is made past the traffic caps while the players are apart (the other's traffic kept it away)

// Lightning (CWeather::Update): the host's strike and the end of its burst go to the guest (cut events 180, 181); the guest's own
// roll starts none, and its burst lasts until the host's ends (60 frames at most), so both screens flash and thunder together
typedef void (__cdecl *VoidFn0)(void);
static VoidFn0 weatherUpdate;
static void __cdecl WeatherHook(void)
{
	bool burst = CWeather::LightningBurst, flash = CWeather::LightningFlash;
	int32 dur = CWeather::LightningDuration;
	uint32 when = CWeather::WhenToPlayLightningSound;
	weatherUpdate();
	if(CCoop::IsHostLinked()){
		if(!burst && CWeather::LightningBurst) CCoop::CutEvent(CUT_LIGHTNING);
		else if(burst && !CWeather::LightningBurst && CWeather::WhenToPlayLightningSound != when)
			CCoop::CutEvent(CUT_LIGHTNING_END, CWeather::LightningDuration);
	}else if(CCoop::IsGuest()){
		// its own strike: none
		if(!burst && CWeather::LightningBurst){
			CWeather::LightningBurst = false;
			CWeather::LightningFlash = flash;
		}
		// ended by its own roll: the host's 181 ends it
		else if(burst && !CWeather::LightningBurst && CTimer::GetFrameCounter() - CWeather::LightningStart < 60
			&& CWeather::NewWeatherType == 2 && CWeather::OldWeatherType == 2){
			CWeather::LightningBurst = true;
			CWeather::LightningDuration = dur;
			CWeather::WhenToPlayLightningSound = when;
		}
	}
}

static int32 maxCarsHere;	// the cars-in-use compare reads this instead of CCarCtrl::MaxNumberOfCarsInUse (0x5EC8B8)
typedef void (__cdecl *OneCarFn)(void);
static OneCarFn oneCar;
static void __cdecl
OneCarHook(void)
{
	int32 &cap = *(int32 *)ADDR_maxCarsHere_orig;	// CCarCtrl::MaxNumberOfCarsInUse
	maxCarsHere = cap;
	LawCountsHere(false);
	if(!CCoop::IsLinked()){
		oneCar();
		return;
	}
	bool copPasses = false;
	CPlayerPed *pl = FindPlayerPed();
	if(pl && pl->m_pWanted && CCoop::LawApart()){
		uint8 *w = (uint8 *)pl->m_pWanted;
		int32 level = *(int32 *)(w + 0x18);
		// CTimer::m_snTimeInMilliseconds, CCarCtrl::LastTimeLawEnforcerCreated
		// (the exe's own CTimer clock, compared in the exe's form: it starts at 0 each game, not a NowMs time)
		uint32 now = *(uint32 *)0x885B48, last = *(uint32 *)0x8F5FF0;
		copPasses = level > 1 && lawCarsHere < w[0x12] && w[0x10] < w[0x11]
			&& (level > 3 || level > 2 && now > last + 5000 || now > last + 8000);
	}
	if(copPasses) maxCarsHere = cap + 6;
	CVector centre = PassCentre();
	int32 &total = *(int32 *)0x943118, mine = 0;	// CCarCtrl::NumRandomCars
	CVehiclePool *pool = CPools::GetVehiclePool();
	for(int i = pool->GetSize() - 1; i >= 0; i--){
		CVehicle *v = pool->GetSlot(i);
		if(v && v->VehicleCreatedBy == RANDOM_VEHICLE && (v->GetPosition() - centre).MagnitudeSqr2D() < 120.0f*120.0f) mine++;
	}
	int32 was = total;
	total = copPasses ? 0 : mine;	// the density compare reads it; the cars-in-use sum too
	int32 set = total;
	oneCar();
	total = was + (total - set);
}
// a police car among the random cars (GenerateOneRandomCar, LastTimeLawEnforcerCreated set at 0x417D26, car in ebx)
static void __cdecl PoliceCarC(CVehicle *v) { CCoop::LawCarMade("police car", v); }
static __declspec(naked) void PoliceCarStub(void) { __asm {
	mov eax, dword ptr ds:[0x885B48]	// CTimer::m_snTimeInMilliseconds
	mov dword ptr ds:[0x8F5FF0], eax	// CCarCtrl::LastTimeLawEnforcerCreated
	pushad
	push ebx
	call PoliceCarC
	add esp, 4
	popad
	ret } }
// --- the guest's flamethrower (CShotInfo::Update, 0x55BFF0): a host ped's copy it reaches is set alight by the host (CCoop::GuestFlame
// sends it), not here: fireproof for the update. gaShotInfo 0x64F0D0, 100 of 0x2C: start +4, radius +0x1C, source +0x20, in use +0x28
extern bool coopAudit;
uint32 NowMs(void);
typedef void (__cdecl *ShotFn)(void);
static ShotFn shotUpdate;
#define COOP_SPARED_MAX 64	// peds a blast spares at once (the guest's flame-proof ones)
static void __cdecl ShotHook(void)
{
	static CPed *spared[COOP_SPARED_MAX];
	static bool wasProof[COOP_SPARED_MAX];
	int n = 0;
	CPed *me = CCoop::IsGuest() ? FindPlayerPed() : nil;
	for(int i = 0; me && i < 100; i++){
		char *shot = (char *)ADDR_gaShotInfo + i*0x2C;	// gaShotInfo
		if(!shot[0x28] || *(CEntity **)(shot + 0x20) != me) continue;
		CVector start = *(CVector *)(shot + 4);
		float radius = *(float *)(shot + 0x1C);
		if(radius < 1.0f) radius = 1.0f;
		CPedPool *pool = CPools::GetPedPool();
		for(int j = pool->GetSize() - 1; j >= 0 && n < COOP_SPARED_MAX; j--){
			CPed *p = pool->GetSlot(j);
			// (a mirror may be fireproof already: GuestFlame first)
			if(!p || p == me || (p->GetPosition() - start).MagnitudeSqr() > 15.0f*15.0f) continue;
			bool spareDone = false;
			for(int k = 0; k < n; k++) spareDone |= spared[k] == p;
			if(spareDone) continue;
			if(CCoop::GuestFlame(p, me, (p->GetPosition() - start).MagnitudeSqr() < radius)){
				wasProof[n] = p->bFireProof;
				p->bFireProof = true;
				spared[n++] = p;
			}
		}
	}
	// gaShotInfo
	if(coopAudit && me){
		static uint32 said;
		int mine = 0;
		for(int i = 0; i < 100; i++){
			char *shot = (char *)ADDR_gaShotInfo + i*0x2C;
			mine += shot[0x28] && *(CEntity **)(shot + 0x20) == me;
		}
		if(mine && CoopEveryAt(NowMs(), said, 500)){
			printf("[COOP] AUDIT flame: %d shot(s) of mine, %d mirror ped(s) handed to the host\n", mine, n);
		}
	}
	shotUpdate();
	for(int i = 0; i < n; i++) spared[i]->bFireProof = wasProof[i];
}
// --- contacts neither side's physics should take (CCoop::SkipContact in CPhysical: the host's copy of the guest's car is drawn in the
// past; on the guest two things placed from the host). B's bUsesCollision test (+0x51 bit 0) in ProcessCollisionSectorList_SimpleCar
// (0x49E8A2, A at [esp+4], B in ebx, next at 0x49F710) and ProcessCollisionSectorList (0x49B705, A in ebx, B in ecx, next at 0x49D898)
static bool __cdecl ContactOff(CEntity *a, CEntity *b) { return !(((uint8 *)b)[0x51] & 1) || CCoop::SkipContact(a, b); }
static __declspec(naked) void SimpleContactStub(void) { __asm {
	pushad
	push ebx
	push dword ptr [esp+0x2C]	// A: [esp+4] at the site, past the return address, pushad and B
	call ContactOff
	add esp, 8
	test al, al
	popad
	jz on
	add esp, 4
	push SITE_CPhysical_ProcessCollisionSectorList_SimpleCar_plusF80	// in CPhysical::ProcessCollisionSectorList_SimpleCar (0x49E790)+0xF80
on:	ret } }
static __declspec(naked) void ListContactStub(void) { __asm {
	pushad
	push ecx	// B
	push ebx	// A
	call ContactOff
	add esp, 8
	test al, al
	popad
	jz on
	add esp, 4
	push SITE_CPhysical_ProcessCollisionSectorList_plus2278	// in CPhysical::ProcessCollisionSectorList (0x49B620)+0x2278
on:	ret } }
// --- the guest's kills (CDarkel::RegisterKillByPlayer, 0x420F60): a rampage counts it, the host's stats do not (they are the guest's own)
typedef void (__cdecl *KillFn)(CPed *, int, int);
static KillFn killOrig;
static void __cdecl KillHook(CPed *victim, int weapon, int headshot)
{
	// CStats
	int32 *const people = (int32 *)0x8F1B7C, *const types = (int32 *)0x880DBC, *const heads = (int32 *)0x8F647C,
		*const since = (int32 *)0x8F2C8C;
	// PedsKilledOfThisType[NUM_PEDTYPES]
	int32 p = *people, h = *heads, s = *since, t[23];
	memcpy(t, types, sizeof(t));
	if(CCoop::IsProxy(victim)) return;	// the other player's avatar is not a kill here (BlowUpCar: its player dies in its own game)
	killOrig(victim, weapon, headshot);
	if(CCoop::CreditGuestKill(victim, (headshot & 0xFF) != 0)){
		*people = p;
		*heads = h;
		*since = s;
		memcpy(types, t, sizeof(t));
	}
}
static VehFn driveBy;
// The exe's drive-by is the driver's alone. The shooter is the local player in any seat (CCoop::DriveByShooter): a passenger takes
// the driver's place for the call and leans out of its own side only (rear left: left; the others: right); a driver with the other
// player riding along holds fire. The look flags are CCam's at +8 (left) and +9 (right). A rear seat's shot starts at the front one's.
static void __fastcall DriveByHook(CVehicle *v)
{
	CCoop::UnswapPlayer();
	int seat;
	bool mayFire;
	CPed *me = CCoop::DriveByShooter(v, seat, mayFire);
	// a seated player undressed by a replayed UNDRESS_CHAR has no clump until its DRESS_CHAR: the exe reads its anims
	if(me && me->m_rwObject){
		CCam *cam = &TheCamera.Cams[TheCamera.ActiveCam];
		bool &left = AsiAt<bool>(cam, 8), &right = AsiAt<bool>(cam, 9), wasLeft = left, wasRight = right;
		CPed *driver = v->pDriver, *front = v->pPassengers[0];
		if(!mayFire) left = right = false;
		else if(seat == 1) right = false;
		else if(seat >= 0) left = false;
		if(seat >= 0){
			v->pDriver = me;
			v->pPassengers[0] = nil;
		}
		driveBy(v);
		v->pDriver = driver;
		v->pPassengers[0] = front;
		left = wasLeft;
		right = wasRight;
	}
	CCoop::ReswapPlayer();
}

// --- one-shot sounds: the exe never frees a sound object no audio slot took (with no sound device: every one), and writes into
// nil once its pool of 256 is full (crash at 0x57C60A in a gunfight). Both functions are replaced whole.
static void __fastcall OneShotCreate(void *, void *, uint16_t *o)
{
	void *am = (void *)0x880FC0;	// AudioManager
	int e = ((int (__thiscall *)(void *, int, void *))FN_cAudioManager_CreateEntity)(am, 5, o);	// cAudioManager::CreateEntity, 5: a script object
	// cAudioScriptObject::operator delete (sdk cAudioScriptObject.cpp:23)
	if(e < 0){
		((void (__cdecl *)(void *))FN_cAudioScriptObject_operator_delete)(o);
		return;
	}
	((void (__thiscall *)(void *, int, int))FN_cAudioManager_SetEntityStatus)(am, e, 1);	// SetEntityStatus
	((void (__thiscall *)(void *, int, int, float))FN_cAudioManager_PlayOneShot)(am, e, *o, 0.0f);	// PlayOneShot
}
static void __cdecl OneShotPlay(uint8_t id, const float *pos)
{
	uint16_t *o = ((uint16_t *(__cdecl *)(int))FN_cAudioScriptObject_operator_new)(0x14);	// cAudioScriptObject
	if(!o) return;
	((void (__thiscall *)(void *))FN_cAudioScriptObject_ctor)(o);	// cAudioScriptObject::ctor
	*o = id;
	memcpy(o + 2, pos, 12);
	AsiAt<int32_t>(o, 0x10) = -5;
	OneShotCreate(nil, nil, o);
}

// --- the exe spares a ped of the shooter's own type (bullets: CWeapon::DoBulletImpact; fists and bats: CWeapon::FireMelee), and the
// avatar is a male civilian: for the call it is of another type, so a script's civilian hurts it as it would the player.
typedef bool (__thiscall *ImpactFn)(CWeapon *, CEntity *, CEntity *, CVector *, CVector *, void *, float, float);
typedef bool (__thiscall *MeleeFn)(CWeapon *, CEntity *, CVector *);
static ImpactFn impact;
static MeleeFn melee;
static CPed *SameTypeAvatar(CEntity *shooter, CEntity *victim)
{
	if(!shooter || !victim || shooter == victim || !shooter->IsPed() || !victim->IsPed() || !CCoop::IsProxy((CPed *)victim)) return nil;
	return ((CPed *)shooter)->m_nPedType == ((CPed *)victim)->m_nPedType ? (CPed *)victim : nil;
}
CEntity *impactShooter;	// the shooter of the DoBulletImpact running (parity.cpp: a shot object)
static bool __fastcall ImpactHook(CWeapon *w, void *, CEntity *shooter, CEntity *victim, CVector *src, CVector *tgt, void *point, float ax,
	float ay)
{
	CEntity *was = impactShooter;
	impactShooter = shooter;
	CPed *a = SameTypeAvatar(shooter, victim);
	uint32 type = a ? a->m_nPedType : 0;
	if(a) a->m_nPedType = type + 1;
	bool r = impact(w, shooter, victim, src, tgt, point, ax, ay);
	if(a) a->m_nPedType = type;
	impactShooter = was;
	return r;
}
static bool __fastcall MeleeHook(CWeapon *w, void *, CEntity *shooter, CVector *src)
{
	CPed *a = nil;
	if(shooter && shooter->IsPed())
		// its near peds
		for(int i = 0; i < (uint16_t)PedNumNearPeds(shooter) && i < 10 && !a; i++)
			a = SameTypeAvatar(shooter, PedNearPeds(shooter)[i]);
	if(!a) return melee(w, shooter, src);
	uint32 type = a->m_nPedType;
	a->m_nPedType = type + 1;
	bool r = melee(w, shooter, src);
	a->m_nPedType = type;
	return r;
}



// Script commands. The original's ProcessOneCommand becomes the shared files' ProcessOneCommandInner; linked, a command goes through
// CCoop::RunScriptCommand (whose it is, who it runs as: a check on "the player" is tried again as the guest's stand-in), and each
// UpdateCompareFlag tells the shared files its result. The list of player checks is the mod's own.
// what the player rides in, asked of one player (RunKindCheck): none in III's scripts, as co-op
bool
IsPlayerKindCommand(int32)
{
	return false;
}
// by opcode: the IS_PLAYER_IN_*, LOCATE_*PLAYER_*, IS_PLAYER_STOPPED*, IS_CURRENT_PLAYER_WEAPON, IS_PLAYER_SHOOTING_IN_AREA family
bool IsPlayerCheckCommand(int32 c)
{
	static const uint16 checks[] = {
		0x056, 0x057, 0x0DC, 0x0DE, 0x0E0, 0x0E3, 0x0E4, 0x0E5, 0x0E6, 0x0E7, 0x0E8, 0x0E9, 0x0EA, 0x0EB, 0x0F5, 0x0F6,
		0x0F7, 0x0F8, 0x0F9, 0x0FA, 0x0FB, 0x0FC, 0x0FD, 0x121, 0x197, 0x198, 0x199, 0x19A, 0x19B, 0x19C, 0x19D, 0x19E,
		0x19F, 0x1A0, 0x1FC, 0x1FD, 0x1FE, 0x1FF, 0x200, 0x201, 0x287, 0x288, 0x289, 0x29F, 0x2AD, 0x2AE, 0x2AF, 0x2B0,
		0x2B1, 0x2B2, 0x2B3, 0x2B4, 0x2B5, 0x2B6, 0x2B7, 0x2B8, 0x2D5, 0x2D7, 0x2DE, 0x442, 0x443, 0x44A,
	};
	for(uint16 o : checks) if(o == c) return true;
	return false;
}

typedef int8 (__fastcall *CmdFn)(CRunningScript *, void *);
static CmdFn cmdOrig;
typedef void (__fastcall *CmpFn)(CRunningScript *, void *, int);
static CmpFn cmpOrig;
// script.cpp
int8 GameScriptCommand(CRunningScript *s, int8 (*run)(CRunningScript *));
void GameScriptHooks(void);
// fixes.cpp, veh.cpp
void GameFixHooks(void);
void GameVehHooks(void);
static int8 CmdRun(CRunningScript *s) { return cmdOrig(s, nil); }
// a side job's radar blips are its driver's own (CCoop::BlipCreated in SetCoordBlip/SetEntityBlip): the slots a command
// set are tagged while the shared files' owner of the command is set (a race turn sets it around this call only)
static uint32 blipWas[NUMRADARBLIPS];
static uint32
BlipKey(int i)
{
	sRadarTrace &t = CRadar::ms_RadarTrace[i];
	return t.m_bInUse ? 0x10000u | t.m_BlipIndex : 0;
}
static void
BlipsTag(void)
{
	for(int i = 0; i < NUMRADARBLIPS; i++){
		uint32 k = BlipKey(i);
		if(k && k != blipWas[i]) CCoop::BlipCreated(i);
		blipWas[i] = k;
	}
}
int8
CRunningScript::ProcessOneCommandInner(void)
{
	BlipsTag();
	int8 r = GameScriptCommand(this, CmdRun);
	BlipsTag();
	return r;
}
// the other driver's side-job blips (its fare, its destination) are neither on this radar nor marked in the world (BlipHiddenHere)
static bool blipHid[NUMRADARBLIPS];
static int blipHideDepth;	// the 3D markers' call runs inside the HUD's (VC): the inner pair must not forget what the outer hid
static void
HideBlips(void)
{
	if(blipHideDepth++) return;
	for(int i = 0; i < NUMRADARBLIPS; i++){
		sRadarTrace &t = CRadar::ms_RadarTrace[i];
		blipHid[i] = t.m_bInUse && CCoop::BlipHiddenHere(i);
		if(blipHid[i]) t.m_bInUse = false;
	}
}
static void
ShowBlips(void)
{
	if(--blipHideDepth) return;
	for(int i = 0; i < NUMRADARBLIPS; i++) if(blipHid[i]) CRadar::ms_RadarTrace[i].m_bInUse = true;
}
// SetHelpMessage: the raw text goes to the other screen (it names its own keys); its number moves on unless the same text
// is set again while it shows (a shop sets its help every frame: the other screen restarted it every frame)
static void HelpNote(const wchar *msg)
{
	bool same = msg && CHud::m_HelpMessage[0] && CHud::m_HelpFor == CCoop::TextFor();
	for(int i = 0; same && i < 255 && (msg[i] || CHud::m_HelpMessageRaw[i]); i++) same = msg[i] == CHud::m_HelpMessageRaw[i];
	if(!same) CHud::m_HelpSeq++;
	CHud::m_HelpFor = CCoop::TextFor();
	int i = 0;
	for(; msg && i < 255 && msg[i]; i++) CHud::m_HelpMessageRaw[i] = msg[i];
	CHud::m_HelpMessageRaw[i] = 0;
}
typedef void (__cdecl *HelpFn)(wchar *, int);
static HelpFn setHelp;
static void __cdecl
SetHelpHook(wchar *msg, int quick)
{
	HelpNote(msg);
	setHelp(msg, quick);
}
typedef void (__cdecl *BlipDrawFn)(void);
static BlipDrawFn drawBlipsOrig, draw3dOrig;
static void __cdecl
DrawBlipsHook(void)
{
	HideBlips();
	drawBlipsOrig();
	ShowBlips();
}
// CRadar::ShowRadarTrace (0x4A5870, every radar dot): the other player's is drawn as an arrow turned to its heading (CCoop::RadarTrace)
typedef void (__cdecl *TraceFn)(float, float, uint32, uint8, uint8, uint8, uint8);
static TraceFn traceOrig;
static void __cdecl TraceHook(float x, float y, uint32 size, uint8 r, uint8 g, uint8 b, uint8 a)
{
	if(TheCamera.m_WideScreenOn || !CCoop::RadarTrace(x, y, r, g, b)) traceOrig(x, y, size, r, g, b, a);
}
// on the guest a coordinate blip standing in for a car, ped or object the host marked with no copy here keeps its arrow (Radar.cpp)
static void __cdecl Draw3dHook(void)
{
	HideBlips();
	draw3dOrig();
	ShowBlips();
	for(int i = 0; i < NUMRADARBLIPS; i++){
		sRadarTrace &t = CRadar::ms_RadarTrace[i];
		// BLIP_COORD; BLIP_DISPLAY_BOTH, _MARKER_ONLY
		if(!t.m_bInUse || blipHid[i] || t.m_eBlipType != 4 || (t.m_eBlipDisplay != 3 && t.m_eBlipDisplay != 1)) continue;
		int was = CCoop::BlipStandsFor(i);
		if(!was) continue;
		CVector pos = t.m_vecPos;
		pos.z += was == 1 ? 4.5f : was == 2 ? 3.0f : 2.5f;	// BLIP_CAR, BLIP_CHAR
		// C3dMarkers::PlaceMarker
		((void (__cdecl *)(uint32, uint16, CVector &, float, uint8, uint8, uint8, uint8, uint16, float, int16))FN_C3dMarkers_PlaceMarker)
			// MARKERTYPE_ARROW
			(i | (t.m_BlipIndex << 16), 1, pos, was == 1 ? 2.5f : was == 2 ? 1.5f : 1.0f, 0, 128, 255, 255, 1024, 0.2f, 5);
	}
}
static int8 __fastcall CmdHook(CRunningScript *s, void *)
{
	CCoop::runningScript = s;
	CCoop::TextForScript(s);
	return CCoop::IsHostLinked() || CCoop::HoldMode() ? CCoop::RunScriptCommand(s) : s->ProcessOneCommandInner();
}
static void __fastcall
CmpHook(CRunningScript *s, void *, int flag)
{
	CCoop::NoteCompare(flag & 0xFF);
	cmpOrig(s, nil, flag);
}

// test only (COOP_NOSOUND, set by asi-run.sh for a game without a sound driver): a mission sample never ends there, and the prologue
// script waits for each one with the player's controls off. Every sample is finished at once there.
typedef bool (__thiscall *AudioDoneFn)(void *);
static AudioDoneFn audioDone;
static bool __fastcall
AudioDoneHook(void *am, void *)
{
	static bool silent = TestEnv("COOP_NOSOUND") != nil;
	return silent || audioDone(am);
}

// What co-op cannot run without (game.cpp opens the core feature around this): damage and explosions go to their player,
// the guest's car and the avatar's seat, cars deleted or blown up.
void
GameCoreEngineHooks(void)
{
	pedDamage = (PedDamageFn)patch::Hook(FN_CPed_InflictDamage, PedDamageHook, 6);	// CPed::InflictDamage
	fightStrike = (StrikeFn)patch::Hook(FN_CPed_FightStrike, FightStrikeHook, 6);	// CPed::FightStrike
	beingDragged = (DragFn)patch::Hook(FN_CPed_BeingDraggedFromCar, BeingDraggedHook, 9);	// CPed::BeingDraggedFromCar
	setExitCar = (ExitFn)patch::Hook(FN_CPed_SetExitCar, SetExitHook, 10);	// CPed::SetExitCar
	vehDamage = (VehDamageFn)patch::Hook(FN_CVehicle_InflictDamage, VehDamageHook, 5);	// CVehicle::InflictDamage
	addExplosion = (ExplFn)patch::Hook(FN_CExplosion_AddExplosion, ExplHook, 5);	// CExplosion::AddExplosion
	autoControl = (VehFn)patch::Hook(FN_CAutomobile_ProcessControl, AutoControlHook, 6);	// CAutomobile::ProcessControl
	vehDtor = (VehDtorFn)patch::Hook(FN_CVehicle_dtor, VehDtorHook, 9);	// CVehicle::dtor
	autoBlowUp = (VehFn)patch::Hook(FN_CAutomobile_BlowUpCar, AutoBlowUpHook, 6);	// CAutomobile::BlowUpCar
	boatBlowUp = (VehFn)patch::Hook(FN_CBoat_BlowUpCar, BoatBlowUpHook, 6);	// CBoat::BlowUpCar
	pedSetInCar = (SeatFn)patch::Hook(FN_CPed_PedSetInCarCB, SeatHook, 6);	// CPed::PedSetInCarCB
	patch::Call(SITE_EnterHook_call, EnterHook);	// call to CPed::SetObjective in CPlayerInfo::Process (0x49FD30)+0x874
	patch::CallAt(SITE_CarSearchStub_call, CarSearchStub, "\x8A\x45\x51\x24\x01", 5);	// mov al,[ebp+0x51]; and al,1
	// mov ecx,ebp; mov edi,[ecx]; call [edi+0x20]
	patch::CallAt(SITE_AiStepStub_call_4B1B95, AiStepStub, "\x89\xE9\x8B\x39\xFF\x57\x20", 7);
	patch::CallAt(SITE_AiStepStub_call_4B1BE0, AiStepStub, "\x89\xE9\x8B\x39\xFF\x57\x20", 7);
}

// What the game's start-up runs through, so it cannot wait for the first CGame::Process: CGame::Initialise runs the main script
// once (the menu start's hold sits in it).
void
GameStartupEngineHooks(void)
{
	patch::Begin("script commands");	// whose command it is and which player it asks about; the menu start's hold
	// 0x439500 CRunningScript::ProcessOneCommand; 0x44FD90 CRunningScript::UpdateCompareFlag
	cmdOrig = (CmdFn)patch::Hook(FN_CRunningScript_ProcessOneCommand, CmdHook, 7);
	cmpOrig = (CmpFn)patch::Hook(FN_CRunningScript_UpdateCompareFlag, CmpHook, 7);
	patch::End();
}

// --- windows (CGlass: WindowRespondsToCollision, ...SoftCollision, WasGlassHitByBullet, WindowRespondsToExplosion): one the guest
// cracks or breaks goes on the host too (CCoop::GlassChanged). The flags are compared around the outermost call (a bullet that breaks calls
// the collision one)
static int glassDepth;
struct GlassWas { bool on, broken, cracked; };
static GlassWas GlassBefore(CEntity *e)
{
	GlassWas w = {};
	if(e && e->IsObject()){
		w.on = true;
		w.broken = ((CObject *)e)->bGlassBroken;
		w.cracked = ((CObject *)e)->bGlassCracked;
	}
	glassDepth++;
	return w;
}
static void GlassAfter(CEntity *e, const GlassWas &w, const CVector &pt)
{
	if(--glassDepth > 0 || !w.on) return;
	CObject *o = (CObject *)e;
	if(!w.broken && o->bGlassBroken) CCoop::GlassChanged(e, 2, pt);
	else if(!w.cracked && o->bGlassCracked) CCoop::GlassChanged(e, 1, pt);
}
typedef void (__cdecl *GlassCollFn)(CEntity *, float, float, float, float, float, float, float, int);
static GlassCollFn glassColl;
typedef void (__cdecl *GlassSoftFn)(CEntity *, float);
static GlassSoftFn glassSoft;
typedef void (__cdecl *GlassPointFn)(CEntity *, float, float, float);
static GlassPointFn glassBullet, glassBlast;
static void __cdecl GlassCollHook(CEntity *e, float amount, float sx, float sy, float sz, float px, float py, float pz, int expl)
{ GlassWas w = GlassBefore(e); glassColl(e, amount, sx, sy, sz, px, py, pz, expl); GlassAfter(e, w, CVector(px, py, pz)); }
static void __cdecl GlassSoftHook(CEntity *e, float amount)
{ GlassWas w = GlassBefore(e); glassSoft(e, amount); GlassAfter(e, w, e->GetPosition()); }
static void __cdecl GlassBulletHook(CEntity *e, float x, float y, float z)
{ GlassWas w = GlassBefore(e); glassBullet(e, x, y, z); GlassAfter(e, w, CVector(x, y, z)); }
static void __cdecl GlassBlastHook(CEntity *e, float x, float y, float z)
{ GlassWas w = GlassBefore(e); glassBlast(e, x, y, z); GlassAfter(e, w, CVector(x, y, z)); }

// The rest, one feature each: a feature another mod's patches are in the way of is off, and the game runs on without it.
// Placed at the first CGame::Process (game.cpp), after every plugin's DllMain.
// help text and radar blips go to the screen of the player they are for
static void
ScreenSideHooks(void)
{
	patch::Begin("help text to the other screen");	// CHud::SetHelpMessage (cmp byte [0x95CD5B], 7 bytes)
	setHelp = (HelpFn)patch::Hook(FN_CHud_SetHelpMessage, SetHelpHook, 7);	// CHud::SetHelpMessage
	patch::End();
	patch::Begin("radar blips by side");	// the calls of CRadar::DrawBlips and Draw3dMarkers (CHud::Draw)
	// 0x508499 call to CRadar::DrawBlips in 0x506D70+0x1729 (an unnamed function a table points to); 0x5084C4 call to CRadar::Draw3dMarkers
	// in 0x506D70+0x1754 (an unnamed function a table points to)
	drawBlipsOrig = (BlipDrawFn)patch::Call(SITE_DrawBlipsHook_call, DrawBlipsHook);
	draw3dOrig = (BlipDrawFn)patch::Call(SITE_Draw3dHook_call, Draw3dHook);
	traceOrig = (TraceFn)patch::Hook(FN_CRadar_ShowRadarTrace, TraceHook, 5);	// CRadar::ShowRadarTrace
	patch::End();
}

// the avatar's shots, the guest's crimes, a warp's held exit key, the guest's blasts and kills, windows it breaks
static void
GuestCreditHooks(void)
{
	patch::Begin("shots");	// the avatar's shots, bullet lines and melee as its player made them
	fire = (FireFn)patch::Hook(FN_CWeapon_Fire, FireHook, 7);	// CWeapon::Fire
	fireCar = (FireCarFn)patch::Hook(FN_CWeapon_FireFromCar, FireCarHook, 8);	// CWeapon::FireFromCar
	fireProj = (FireProjFn)patch::Hook(FN_CWeapon_FireProjectile, FireProjHook, 6);	// CWeapon::FireProjectile
	fireSniper = (FireSniperFn)patch::Hook(FN_CWeapon_FireSniper, FireSniperHook, 7);	// CWeapon::FireSniper
	line = (LineFn)patch::Hook(FN_CWeapon_ProcessLineOfSight, LineHook, 8);	// CWeapon::ProcessLineOfSight
	// 0x55F950 CWeapon::DoBulletImpact; 0x55CA20 CWeapon::FireMelee
	impact = (ImpactFn)patch::Hook(FN_CWeapon_DoBulletImpact, ImpactHook, 10);
	melee = (MeleeFn)patch::Hook(FN_CWeapon_FireMelee, MeleeHook, 10);
	patch::End();
	// in CEventList::RegisterEvent (0x475C50)+0x186
	patch::Begin("the guest's crimes");
	patch::CallAt(SITE_CrimeStub_call, CrimeStub, "\x39\x44\x24\x28\x75\x14", 6);
	patch::End();
	// 0x49FEED call to CPad::ExitVehicleJustDown in CPlayerInfo::Process (0x49FD30)+0x1BD; 0x49FF00 call to CPad::GetExitVehicle in
	// CPlayerInfo::Process (0x49FD30)+0x1D0
	patch::Begin("exit key held at a warp");
	patch::Call(SITE_ExitJustDownHook_call, ExitJustDownHook);
	patch::Call(SITE_ExitHeldHook_call, ExitHeldHook);
	patch::End();
	// 0x559FD3 call to CWorld::TriggerExplosion in 0x559340+0xC93 (an unnamed function a table points to); 0x55A185 call to
	// CWorld::TriggerExplosion in CExplosion::Update (0x55A0C0)+0xC5
	patch::Begin("the guest's blasts");
	triggerExpl = (TriggerExplFn)patch::Call(SITE_TriggerExplHook_call_559FD3, TriggerExplHook);
	patch::Call(SITE_TriggerExplHook_call_55A185, TriggerExplHook);
	patch::End();
	// CDarkel::RegisterKillByPlayer
	patch::Begin("the guest's kills");
	killOrig = (KillFn)patch::Hook(FN_CDarkel_RegisterKillByPlayer, KillHook, 8);
	patch::End();
	patch::Begin("windows the guest breaks");
	// 0x503F10 CGlass::WindowRespondsToCollision; 0x504630 CGlass::WindowRespondsToSoftCollision
	glassColl = (GlassCollFn)patch::Hook(FN_CGlass_WindowRespondsToCollision, GlassCollHook, 9);
	glassSoft = (GlassSoftFn)patch::Hook(FN_CGlass_WindowRespondsToSoftCollision, GlassSoftHook, 10);
	// 0x504670 CGlass::WasGlassHitByBullet; 0x504790 CGlass::WindowRespondsToExplosion
	glassBullet = (GlassPointFn)patch::Hook(FN_CGlass_WasGlassHitByBullet, GlassBulletHook, 5);
	glassBlast = (GlassPointFn)patch::Hook(FN_CGlass_WindowRespondsToExplosion, GlassBlastHook, 7);
	patch::End();
}

// pickups, contacts the other side decides, the avatar's bullets on helis, the flamethrower
static void
WorldSideHooks(void)
{
	patch::Begin("pickups");
	// 0x43042F call to CPickup::Update in CPickups::Update (0x4303D0)+0x5F; 0x43047F call to CPickup::Update in CPickups::Update
	// (0x4303D0)+0xAF
	pickupUpdate[0] = (PickupFn)patch::Call(SITE_PickupHook0_call, PickupHook0);
	pickupUpdate[1] = (PickupFn)patch::Call(SITE_PickupHook1_call, PickupHook1);
	patch::End();
	patch::Begin("contacts the other side decides");
	// in CPhysical::ProcessCollisionSectorList_SimpleCar (0x49E790)+0x112
	patch::CallAt(SITE_SimpleContactStub_call, SimpleContactStub, "\x8A\x43\x51\x24\x01\x0F\x84\x63\x0E\x00\x00", 11);
	// in CPhysical::ProcessCollisionSectorList (0x49B620)+0xE5
	patch::CallAt(SITE_ListContactStub_call, ListContactStub, "\x8A\x51\x51\x80\xE2\x01\x0F\x84\x87\x21\x00\x00", 12);
	patch::End();
	patch::Begin("the avatar's bullets on helis");
	// 0x55D93F call to CHeli::TestBulletCollision in 0x55D3D0+0x56F (an unnamed function a table points to); 0x55DB0F call to
	// CHeli::TestBulletCollision in 0x55D3D0+0x73F (an unnamed function a table points to); 0x56233D call to CHeli::TestBulletCollision in
	// CWeapon::FireM16_1stPerson (0x562180)+0x1BD
	heliBullet = (HeliBulletFn)patch::Call(SITE_HeliBulletHook_call_55D93F, HeliBulletHook);
	patch::Call(SITE_HeliBulletHook_call_55DB0F, HeliBulletHook);
	patch::Call(SITE_HeliBulletHook_call_56233D, HeliBulletHook);
	patch::End();
	patch::Begin("flamethrower");
	shotUpdate = (ShotFn)patch::Hook(FN_CShotInfo_Update, ShotHook, 7);	// CShotInfo::Update
	patch::End();
}

// police helis, lightning, police counts by area
static void
PoliceWeatherHooks(void)
{
	patch::Begin("police helis");
	patch::Call(SITE_HelisNeeded_call_549A18, HelisNeeded);	// UpdateHelis: FindPlayerPed()->m_pWanted->NumOfHelisRequired()
	patch::Call(SITE_HelisNeeded_call_40AFA8, HelisNeeded);	// CStreaming::StreamCopModels: the heli model loaded for either player's stars (Streaming.cpp)
	// GenerateHeli: where it is sent
	patch::Call(SITE_HeliCoors_call_54A6B9, HeliCoors);
	patch::Call(SITE_HeliCoors_call_54A75C, HeliCoors);
	playerCoors = (CoorsFn)patch::Call(SITE_HeliKeepCoors_call, HeliKeepCoors);	// UpdateHelis: the player under the sea sends them home
	heliRound = (RoundFn)patch::Call(SITE_HeliRound_call, HeliRound);	// CHeli::ProcessControl: its shot
	heliCrime = (CrimeFn)patch::Call(SITE_HeliCrime_call, HeliCrime);	// UpdateHelis: shot down
	patch::End();
	// CWeather::Update
	patch::Begin("lightning");
	weatherUpdate = (VoidFn0)patch::Hook(FN_CWeather_Update, WeatherHook, 6);
	patch::End();
	patch::Begin("police counts by area");
	oneCar = (OneCarFn)patch::Hook(FN_CCarCtrl_GenerateOneRandomCar, OneCarHook, 6);	// CCarCtrl::GenerateOneRandomCar
	patch::Pointer(SITE_maxCarsHere_pointer, ADDR_maxCarsHere_orig, &maxCarsHere);	// its cars-in-use compare
	// the law's limits
	patch::Pointer(SITE_lawCarsHere_pointer_41676D, ADDR_lawCarsHere_orig, &lawCarsHere);
	patch::Pointer(SITE_copsHere_pointer, ADDR_copsHere_orig, &copsHere);
	patch::Pointer(SITE_lawCarsHere_pointer_4F4AB3, ADDR_lawCarsHere_orig, &lawCarsHere);
	// in CCarCtrl::GenerateOneRandomCar (0x4165F0)+0x1736
	patch::CallAt(SITE_PoliceCarStub_call, PoliceCarStub, "\xA1\x48\x5B\x88\x00\xA3\xF0\x5F\x8F\x00", 10);
	patch::End();
}

// the avatar in a blown-up car, its lean at the wheel, the passenger drive-by; the one-shot sound leak fix
static void
AvatarCarHooks(void)
{
	// co-op BlowUpCar: the avatar is not the engine's to delete (its IsPlayer test before FlagToDestroyWhenNextProcessed)
	patch::Begin("the avatar in a car blown up");
	patch::Call(SITE_DriverLeansHook_call_53BDD8, DriverLeansHook);
	patch::Call(SITE_DriverLeansHook_call_53BE3B, DriverLeansHook);
	patch::End();
	// call to CPed::IsPlayer in CPed::ProcessControl (0x4C8910)+0x291A
	patch::Begin("the avatar leans at the wheel");
	patch::Call(SITE_DriverLeansHook_call_4CB22A, DriverLeansHook);
	patch::End();
	patch::Begin("passenger drive-by");
	// call to CAutomobile::DoDriveByShootings in 0x5319F0+0x6D (an unnamed function a table points to)
	driveBy = (VehFn)patch::Call(SITE_DriveByHook_call, DriveByHook);
	patch::End();
	patch::Begin("fix: one-shot sound leak");
	// 0x57CB60 cDMAudio::CreateOneShotScriptObject; 0x57C5F0 PlayOneShotScriptObject
	patch::Jump(FN_cDMAudio_CreateOneShotScriptObject, OneShotCreate);
	patch::Jump(FN_PlayOneShotScriptObject, OneShotPlay);
	patch::End();
}

void
GameOptionalEngineHooks(void)
{
	ScreenSideHooks();
	GuestCreditHooks();
	WorldSideHooks();
	PoliceWeatherHooks();
	AvatarCarHooks();
	// call to 0x579650 in cDMAudio::IsMissionAudioSampleFinished (0x57CE00)+0xC
	if(TestEnv("COOP_NOSOUND")){
		patch::Begin("test: no sound driver");
		audioDone = (AudioDoneFn)patch::Call(SITE_AudioDoneHook_call, AudioDoneHook);
		patch::End();
	}
	GameScriptHooks();
	GameFixHooks();
	GameVehHooks();
	GameTextOwnerHooks();
	GameReplayHooks();
	GameParityHooks();
	GameMenuPageHooks();
}

// tMessage::m_nCoopFor (tools/asi-headers.py OWN_SIDE): kept by the message's text (the exe shifts its queues), set by every CMessages::Add*
// as does (CCoop::TextFor: 1 the host's own, not sent; 2 the guest's, sent and not shown on the host; 0 both)
static std::unordered_map<const void *, uint8> &TextOwners(void) {
	static std::unordered_map<const void *, uint8> owner;
	return owner;
}
uint8 &AsiMessageFor(const void *m) { return TextOwners()[*(const void *const *)m]; }
// every Add*: text, time, flag or style, then up to six numbers or a string (cdecl: unused ones are the caller's stack, passed along
// unread)
typedef void (__cdecl *MsgFn)(void *, uint32, uint32, int32, int32, int32, int32, int32, int32);
static MsgFn msgOrig[12];
template<int N, bool big> static void __cdecl
MsgAddHook(void *t, uint32 time, uint32 s, int32 a, int32 b, int32 c, int32 d, int32 e, int32 f)
{
	if(t) TextOwners()[t] = CCoop::TextFor(big ? (int)(uint16)s : -1);
	msgOrig[N](t, time, s, a, b, c, d, e, f);
}
static void (__cdecl *msgDisplay)(void);
static void __cdecl MsgDisplayHook(void)	// CMessages::Display: the guest's text is sent, not shown on the host
{
	msgDisplay();
	if(CCoop::IsGuest()) return;
	for(int i = 0; i < 6; i++)
		if(CMessages::BIGMessages[i].m_Stack[0].m_pText && CMessages::BIGMessages[i].m_Stack[0].m_nCoopFor == 2)
			CHud::m_BigMessage[i][0] = 0;
	if(CMessages::BriefMessages[0].m_pText && CMessages::BriefMessages[0].m_nCoopFor == 2) ((wchar *)ADDR_CHud_m_Message)[0] = 0;	// CHud::m_Message
}
void
GameTextOwnerHooks(void)
{
	patch::Begin("text audience");
	msgOrig[0] = (MsgFn)patch::Hook(FN_CMessages_AddBigMessage, (void *)MsgAddHook<0, true>, 7);	// AddBigMessage
	msgOrig[1] = (MsgFn)patch::Hook(FN_CMessages_AddBigMessageQ, (void *)MsgAddHook<1, true>, 9);	// AddBigMessageQ
	msgOrig[2] = (MsgFn)patch::Hook(FN_CMessages_AddBigMessageWithNumber, (void *)MsgAddHook<2, true>, 10);	// AddBigMessageWithNumber
	msgOrig[3] = (MsgFn)patch::Hook(FN_CMessages_AddBigMessageWithNumberQ, (void *)MsgAddHook<3, true>, 10);	// AddBigMessageWithNumberQ
	msgOrig[4] = (MsgFn)patch::Hook(FN_CMessages_AddMessage, (void *)MsgAddHook<4, false>, 7);	// AddMessage
	msgOrig[5] = (MsgFn)patch::Hook(FN_CMessages_AddMessageJumpQ, (void *)MsgAddHook<5, false>, 7);	// AddMessageJumpQ
	msgOrig[6] = (MsgFn)patch::Hook(FN_CMessages_AddMessageJumpQWithNumber, (void *)MsgAddHook<6, false>, 10);	// AddMessageJumpQWithNumber
	msgOrig[7] = (MsgFn)patch::Hook(FN_CMessages_AddMessageJumpQWithString, (void *)MsgAddHook<7, false>, 8);	// AddMessageJumpQWithString
	msgOrig[8] = (MsgFn)patch::Hook(FN_CMessages_AddMessageSoon, (void *)MsgAddHook<8, false>, 10);	// AddMessageSoon
	msgOrig[9] = (MsgFn)patch::Hook(FN_CMessages_AddMessageSoonWithNumber, (void *)MsgAddHook<9, false>, 10);	// AddMessageSoonWithNumber
	msgOrig[10] = (MsgFn)patch::Hook(FN_CMessages_AddMessageWithNumber, (void *)MsgAddHook<10, false>, 10);	// AddMessageWithNumber
	msgOrig[11] = (MsgFn)patch::Hook(FN_CMessages_AddMessageWithString, (void *)MsgAddHook<11, false>, 8);	// AddMessageWithString
	msgDisplay = (void (__cdecl *)(void))patch::Hook(FN_CMessages_Display, (void *)MsgDisplayHook, 8);	// CMessages::Display
	patch::End();
}
