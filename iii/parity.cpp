// parity.cpp -- GTA III 1.0: the engine-side hooks of the smaller co-op features (object damage, the avatar's gait and aim, saves, burning cars,
// the player's cheats, police and ped reactions to the avatar, garage cameras, the horn, population distances), one hook each, named by the
// exe's function it sits in.
#include "engine.h"
#include "coop.h"
#include "coop_game.h"
#include "../core/src/patch.h"

// CObject::ObjectDamage: on the guest the host smashes things and sends the result, except what the car this guest
// drives runs into (ApplyingObjects: the host's result being applied here)
typedef void (__thiscall *ObjDamageFn)(CObject *, float);
static ObjDamageFn objDamage;
static void __fastcall ObjectDamageHook(CObject *o, void *, float amount)
{
	if(CCoop::IsGuest() && !CCoop::ApplyingObjects() && !CCoop::OwnCarMayBreak(o)) return;
	objDamage(o, amount);
}

// CPed::SetMoveAnim: the avatar's gait comes with its player's animation set
typedef void (__thiscall *PedFn)(CPed *);
static PedFn setMoveAnim;
static void __fastcall SetMoveAnimHook(CPed *p, void *) { if(!CCoop::AvatarPuppet(p)) setMoveAnim(p); }

// (CPed::PointGunAt's call): the avatar aims up and down like its player (CPedIK's ped is its first member)
typedef bool (__thiscall *PointGunFn)(void *, float, float);
static PointGunFn pointGun;
static bool __fastcall PointGunHook(void *ik, void *, float dir, float pitch)
{
	CPed *p = *(CPed **)ik;
	if(p && CCoop::IsProxy(p)) pitch = CCoop::AvatarAimPitch();
	return pointGun(ik, dir, pitch);
}

// the other player's cheat run here (CCoop::cheatRemote) skips a look (its typer's own) and the money (one wallet: the
// typer's game adds it once)
typedef void (__cdecl *VoidFn)(void);
static VoidFn changePlayerCheat, moneyCheat;
static void __cdecl ChangePlayerCheatHook(void) { if(!CCoop::cheatRemote) changePlayerCheat(); }
static void __cdecl MoneyCheatHook(void) { if(!CCoop::cheatRemote) moneyCheat(); }

// CPlayerPed::GetPlayerInfoForThisPlayerPed: the guest's stand-in shares the host's player info slot
typedef CPlayerInfo *(__thiscall *InfoFn)(CPlayerPed *);
static InfoFn playerInfo;
static CPlayerInfo *__fastcall
PlayerInfoHook(CPlayerPed *p, void *)
{
	return CCoop::IsSensor(p) ? &CWorld::Players[0] : playerInfo(p);
}

// C_PcSave::SaveSlot: the guest keeps its own progress (money, weapons, stats) at the same moment
typedef bool (__thiscall *SaveFn)(void *, int32);
static SaveFn saveSlot;
static bool __fastcall SaveSlotHook(void *pcs, void *, int32 slot)
{
	bool ok = saveSlot(pcs, slot);
	if(ok) CCoop::OnGameSaved();
	return ok;
}

// CAutomobile::BlowUpCar: on the host the blast of the guest's RC car is the guest's own (it comes from its game,
// CCoop::OnExplosion); this copy's would be a second one (the explosion call shared by both branches, 0x53BF2A; type 4 the RC's)
typedef bool (__cdecl *AddExplFn)(CEntity *, CEntity *, int, const CVector &, uint32);
static AddExplFn addExplosion;
static bool __cdecl BlowUpExplosion(CEntity *car, CEntity *culprit, int type, const CVector &pos, uint32 time)
{
	if(type == 4 && car && CCoop::IsGuestRc((CVehicle *)car)) return false;
	return addExplosion(car, culprit, type, pos, time);
}

// CAutomobile::ProcessControl: a burning car blows up after 5 s on the side that owns it, which pays for it
// (0x534787: the timer's test passed, the reward and BlowUpCar follow; ebp the car)
static bool __cdecl FireBlowsHere(CVehicle *v) { return CCoop::OwnsCarFire(v); }
static __declspec(naked) void FireStub(void) { __asm {
	pushad
	push ebp
	call FireBlowsHere
	add esp, 4
	test al, al
	popad
	jnz blow
	mov dword ptr [esp], SITE_unnamed_5319F0_plus2DCA	// in 0x5319F0+0x2DCA (an unnamed function a table points to)
	ret
blow:	movzx ecx, byte ptr ds:[0x95CD61]	// CWorld::PlayerInFocus
	ret } }

// CPed::ProcessControl: a mirror's death is the host's (the list holds it in PED_NONE or PED_DEAD); dying here every frame
// said the death line every frame (the SetDie call at 0x4C8E28)
typedef void (__thiscall *SetDieFn)(CPed *, int, float, float);
static SetDieFn setDie;
static void __fastcall DieHook(CPed *p, void *, int anim, float delta, float speed)
{
	if(CCoop::IsMirrorPed(p)){
		CCoop::MirrorPedDiesHere(p);
		p->m_fHealth = 100.0f;
		return;
	}
	setDie(p, anim, delta, speed);
}

// CStreaming::StreamCopModels: a SWAT, FBI or army model a mirror ped wears stays loaded (its three SetModelIsDeletable
// calls of the ped models 2, 3, 4)
typedef void (__cdecl *DeletableFn)(int);
static DeletableFn setDeletable;
static void __cdecl CopModelDeletable(int id) { if(!CCoop::MirrorWantsModel(id)) setDeletable(id); }

// CHud::Draw: the guest's side mission's clock is the guest's (0x5077F2: cmp OnscnTimer.m_bProcessed, 1; the jne after it
// skips the timer; the flags this stub leaves say so)
static bool __cdecl TimerHidden(void) { return *(uint8 *)0x8622AC != 1 || CCoop::HideTimer(); }
static __declspec(naked) void TimerStub(void) { __asm {
	pushad
	call TimerHidden
	test al, al
	popad
	jnz hidden
	cmp eax, eax
	ret
hidden:	or esp, esp
	ret } }

// CGarage::Update: the guest is the customer: its camera goes behind it, not the host's (0x423A83; ebp the garage)
static bool __cdecl GarageCamHere(CGarage *g) { return !GameGarageCameraBehind(g); }
static __declspec(naked) void GarageCamStub(void) { __asm {
	push ebp
	call GarageCamHere
	add esp, 4
	test al, al
	jz skip
	mov ecx, ADDR_TheCamera	// TheCamera
	mov eax, FN_CCamera_SetCameraDirectlyBehindForFollowPed_CamOnAString	// CCamera::SetCameraDirectlyBehindForFollowPed_CamOnAString
	jmp eax
skip:	ret } }

// CRunningScript::Process: the guest's cross skips a message wait too (it reads the same text); 0x4394B5 tests the
// exe's own cross (cl), ebx the script
static bool __cdecl GuestCrossSkips(CRunningScript *s)
{
	if(!CCoop::GuestCrossJustDown()) return false;
	printf("[COOP] message wait of %.8s skipped by the guest's cross\n", s->m_abScriptName);
	return true;
}
static __declspec(naked) void CrossStub(void) { __asm {
	test cl, cl
	jnz pressed
	pushad
	push ebx
	call GuestCrossSkips
	add esp, 4
	test al, al
	popad
	jnz pressed
	mov dword ptr [esp], SITE_CTheScripts_IsPlayerOnAMission_plusE7	// in CTheScripts::IsPlayerOnAMission (0x439410)+0xE7
pressed:	ret } }

// cAudioManager::ProcessVehicleHorn: a player on the host holds this mirrored car's horn: it sounds as long as it is
// held, not in the AI's pattern (the call sees the car as a player's with its timer running)
typedef bool (__thiscall *HornFn)(void *, void *);
static HornFn vehicleHorn;
static bool __fastcall HornHook(void *am, void *, void *params)
{
	CVehicle *v = *(CVehicle **)((char *)params + 8);
	if(!v || !CCoop::HornHeld(v)) return vehicleHorn(am, params);
	uint8 *status = (uint8 *)v + 0x50, *timer = (uint8 *)v + 0x22C;
	uint8 was = *status, t = *timer;
	// STATUS_PLAYER
	*status &= 7;
	if(!*timer) *timer = 1;
	bool r = vehicleHorn(am, params);
	*status = was;
	*timer = t;
	return r;
}

// CWeapon::DoBulletImpact: the guest's own hit on a mission object goes to the host (which pushes it there); the avatar's
// copy of that shot does nothing there (0x56047A: after the sparks, before the push; [esp+0x140] the object)
extern CEntity *impactShooter;	// hooks.cpp ImpactHook
static bool __cdecl ShotObjectSkips(CObject *o) { return CCoop::GuestShotObject(impactShooter, o); }
static __declspec(naked) void ShotObjectStub(void) { __asm {
	pushad
	push dword ptr [esp + 0x144 + 0x20]
	call ShotObjectSkips
	add esp, 4
	test al, al
	popad
	mov ebx, dword ptr [esp + 0x144]
	jz push_it
	mov dword ptr [esp], SITE_CWeapon_DoBulletImpact_plusBAC	// in CWeapon::DoBulletImpact (0x55F950)+0xBAC
push_it:	ret } }

// CPed::ScanForThreats, CPed::RegisterThreatWithGangPeds (CCoop::ThreatFlag): on the host the guest's avatar and
// stand-in are a player to the peds around them (fear, a random ped's view of a mission character). The exe reads the type's flag in line:
// for the call they are of type PLAYER1 (nothing there casts on it; the avatar's own scan keeps its type)
struct ThreatScope {
	CPed *p[2]; uint32 type[2];
	ThreatScope(CPed *self) {
		p[0] = p[1] = nil;
		if(!CCoop::IsHostLinked()) return;
		CPlayerPed *si = CCoop::GuestStandIn(); CPed *av = si ? CCoop::AttackTarget(si) : nil;
		CPed *c[2] = { av != si ? av : nil, si };
		for(int i = 0; i < 2; i++)
			if(c[i] && c[i] != self && CCoop::ThreatFlag(c[i]) == 1u
				&& c[i]->m_nPedType != 0){ p[i] = c[i]; type[i] = c[i]->m_nPedType; c[i]->m_nPedType = 0; }
	}
	~ThreatScope() { for(int i = 0; i < 2; i++) if(p[i]) p[i]->m_nPedType = type[i]; }
};
typedef uint32 (__thiscall *ScanFn)(CPed *);
static ScanFn scanThreats;
static uint32 __fastcall
ScanThreatsHook(CPed *p, void *)
{
	ThreatScope t(p);
	return scanThreats(p);
}
typedef void (__thiscall *GangThreatFn)(CPed *, CEntity *);
static GangThreatFn gangThreat;
static void __fastcall
GangThreatHook(CPed *p, void *, CEntity *attacker)
{
	ThreatScope t(p);
	gangThreat(p, attacker);
}

// CCoop::WantedOf: a cop's reaction to the guest's avatar is the guest's stars (the stand-in's wanted)
typedef void (__thiscall *WantedLevelFn)(CWanted *, int32);
static const WantedLevelFn wantedNoDrop = (WantedLevelFn)FN_CWanted_SetWantedLevelNoDrop;
// CWanted::RegisterCrime_Immediately
typedef void (__thiscall *CrimeFn)(CWanted *, int32, const CVector &, uint32, bool);
static const CrimeFn crimeNow = (CrimeFn)FN_CWanted_RegisterCrime_Immediately;
// CPed::IsPlayer
typedef bool (__thiscall *IsPlayerFn)(CPed *);
static const IsPlayerFn isPlayer = (IsPlayerFn)FN_CPed_IsPlayer;
// CPed::ReactToPointGun: the avatar pointing a gun at a cop (the exe casts a player's ped to CPlayerPed for it: the check is here)
typedef void (__thiscall *PointedFn)(CPed *, CEntity *);
static PointedFn reactToGun;
static void __fastcall ReactToGunHook(CPed *p, void *, CEntity *e)
{
	CWanted *w;
	if(e && e->IsPed() && p->m_nPedType == PEDTYPE_COP && !isPlayer(p) && p->CharCreatedBy != MISSION_CHAR && p->IsPedInControl()
		&& !CCoop::IsMirrorPed(p) && !isPlayer((CPed *)e) && (w = CCoop::WantedOf((CPed *)e))
		&& (p->GetPosition() - e->GetPosition()).MagnitudeSqr2D() <= 225.0f)
		wantedNoDrop(w, 2);
	reactToGun(p, e);
}
// CCopPed::ProcessControl: a cop walking to its car finds the guest at the wheel (0x4C2540: IsPlayer of the driver)
static bool __fastcall CopCarDriverHook(CPed *d)
{
	if(isPlayer(d)) return true;
	if(CWanted *w = CCoop::WantedOf(d)) wantedNoDrop(w, 1);
	return false;
}
// CPed::SetEvasiveDive: a cop diving from the guest's car (0x4D3680: IsPlayer of the driver, ebp the cop)
static bool __cdecl DiveDriverC(CPed *d, CPed *cop)
{
	if(isPlayer(d)) return true;
	// reckless driving, speeding
	if(CWanted *w = CCoop::WantedOf(d)){
		crimeNow(w, 8, cop->GetPosition(), (uint32)cop, false);
		crimeNow(w, 9, cop->GetPosition(), (uint32)cop, false);
	}
	return false;
}
static __declspec(naked) void DiveDriverStub(void) { __asm {
	push ebp
	push ecx
	call DiveDriverC
	add esp, 8
	ret } }

// CPed::PedAnimDoorOpenCB: the guest's player jacks a mirror driver that is already on its way out (the host's list has it
// leaving): the pull goes on, not quit (0x4DE85B, 0x4DE901: cmp [ebx+0x224], PED_DRIVING; ebx the ped pulled out, ebp the jacker)
static bool __cdecl AlreadyLeaving(CPed *jacker, CPed *victim) { return CCoop::CopyAlreadyLeaving(jacker, victim); }
static __declspec(naked) void LeavingStub(void) { __asm {
	cmp dword ptr [ebx + 0x224], 0x2C
	jz done
	pushad
	push ebx
	push ebp
	call AlreadyLeaving
	add esp, 8
	test al, al
	popad
	jz still
	cmp eax, eax
	ret
still:	or esp, esp
done:	ret } }

// CPopulation::ManagePopulation: the nearer player's creation distance (a fast guest's peds are made further out; the
// three PedCreationDistMultiplier calls of the ped loop, ebx the ped)
typedef float (__cdecl *MultFn)(void);
static MultFn pedCreationMult;
static float __cdecl PedMultC(CPed *p) { return CCoop::PedDistMultiplier(p->GetPosition(), pedCreationMult()); }
static __declspec(naked) void PedMultStub(void) { __asm {
	push ebx
	call PedMultC
	add esp, 4
	ret } }

// CCarCtrl::GenerateOneRandomCar: a new car in the guest's view goes (0x417BE4: the three distance tests passed; ebx the
// car, two values on the FPU stack, the function's frame 0x188 + four registers)
static bool __cdecl InGuestView(CEntity *e) { return CCoop::SpawnInGuestView(e); }
static __declspec(naked) void SpawnViewStub(void) { __asm {
	pushad
	push ebx
	call InGuestView
	add esp, 4
	test al, al
	popad
	jnz gone
	cmp byte ptr [esp + 0x18], 0
	ret
gone:	add esp, 4
	fcompp
	mov ecx, ebx
	mov eax, dword ptr [ecx]
	push 1
	call dword ptr [eax]
	add esp, 0x188
	pop ebp
	pop edi
	pop esi
	pop ebx
	ret } }

void
GameParityHooks(void)
{
	// in 0x56C120+0xE0 (an unnamed function)
	patch::Begin("the guest's horn on the host's car");
	vehicleHorn = (HornFn)patch::Hook(FN_unnamed_56C200, HornHook, 5);
	patch::End();
	// in CWeapon::DoBulletImpact (0x55F950)+0xB2A
	patch::Begin("the guest's shot at a mission object");
	patch::CallAt(SITE_ShotObjectStub_call, ShotObjectStub, "\x8B\x9C\x24\x40\x01\x00\x00", 7);
	patch::End();
	patch::Begin("the guest is a player to the peds");
	// 0x4C5FE0 CPed::ScanForThreats; 0x4E3870 CPed::RegisterThreatWithGangPeds
	scanThreats = (ScanFn)patch::Hook(FN_CPed_ScanForThreats, ScanThreatsHook, 5);
	gangThreat = (GangThreatFn)patch::Hook(FN_CPed_RegisterThreatWithGangPeds, GangThreatHook, 5);
	patch::End();
	patch::Begin("cops give the guest its stars");
	// 0x4DD980 CPed::ReactToPointGun; 0x4C2540 call to CPed::IsPlayer in CCopPed::CopAI (0x4C1B50)+0x9F0; 0x4D3680 call to CPed::IsPlayer
	// in CPed::SetEvasiveDive (0x4D33A0)+0x2E0
	reactToGun = (PointedFn)patch::Hook(FN_CPed_ReactToPointGun, ReactToGunHook, 6);
	patch::Call(SITE_CopCarDriverHook_call, CopCarDriverHook);
	patch::Call(SITE_DiveDriverStub_call, DiveDriverStub);
	patch::End();
	patch::Begin("the guest pulls out a leaving driver");
	// 0x4DE85B in CPed::PedAnimDoorOpenCB (0x4DE500)+0x35B; 0x4DE901 in CPed::PedAnimDoorOpenCB (0x4DE500)+0x401
	patch::CallAt(SITE_LeavingStub_call_4DE85B, LeavingStub, "\x83\xBB\x24\x02\x00\x00\x2C", 7);
	patch::CallAt(SITE_LeavingStub_call_4DE901, LeavingStub, "\x83\xBB\x24\x02\x00\x00\x2C", 7);
	patch::End();
	patch::Begin("peds made by the nearer player's distance");
	// 0x4F3F5D call to CPopulation::PedCreationDistMultiplier in CPopulation::ManagePopulation (0x4F3B90)+0x3CD; 0x4F3F8F call to
	// CPopulation::PedCreationDistMultiplier in CPopulation::ManagePopulation (0x4F3B90)+0x3FF; 0x4F3FAE call to
	// CPopulation::PedCreationDistMultiplier in CPopulation::ManagePopulation (0x4F3B90)+0x41E
	pedCreationMult = (MultFn)patch::Call(SITE_PedMultStub_call_4F3F5D, PedMultStub);
	patch::Call(SITE_PedMultStub_call_4F3F8F, PedMultStub);
	patch::Call(SITE_PedMultStub_call_4F3FAE, PedMultStub);
	patch::End();
	// in CCarCtrl::GenerateOneRandomCar (0x4165F0)+0x15F4
	patch::Begin("no traffic made in the guest's view");
	patch::CallAt(SITE_SpawnViewStub_call, SpawnViewStub, "\x80\x7C\x24\x14\x00", 5);
	patch::End();
	patch::Begin("police models a mirror wears stay loaded");
	// 0x40AEF3 call to CStreaming::SetModelIsDeletable in CStreaming::StreamVehiclesAndPeds (0x40AE60)+0x93; 0x40AF37 call to
	// CStreaming::SetModelIsDeletable in CStreaming::StreamVehiclesAndPeds (0x40AE60)+0xD7; 0x40AF97 call to
	// CStreaming::SetModelIsDeletable in CStreaming::StreamVehiclesAndPeds (0x40AE60)+0x137
	setDeletable = (DeletableFn)patch::Call(SITE_CopModelDeletable_call_40AEF3, CopModelDeletable);
	patch::Call(SITE_CopModelDeletable_call_40AF37, CopModelDeletable);
	patch::Call(SITE_CopModelDeletable_call_40AF97, CopModelDeletable);
	patch::End();
	// in 0x506D70+0xA82 (an unnamed function a table points to)
	patch::Begin("the guest's side job clock");
	patch::CallAt(SITE_TimerStub_call, TimerStub, "\x80\x3D\xAC\x22\x86\x00\x01", 7);
	patch::End();
	// call to CCamera::SetCameraDirectlyBehindForFollowPed_CamOnAString in 0x423760+0x323 (an unnamed function a table points to)
	patch::Begin("the guest's garage camera");
	patch::Call(SITE_GarageCamStub_call, GarageCamStub);
	patch::End();
	// in CTheScripts::IsPlayerOnAMission (0x439410)+0xA5
	patch::Begin("the guest's cross skips a message wait");
	patch::CallAt(SITE_CrossStub_call, CrossStub, "\x84\xC9\x74\x3E", 4);
	patch::End();
	// call to CExplosion::AddExplosion in CAutomobile::BlowUpCar (0x53BC60)+0x2CA
	patch::Begin("the guest's RC blast is its own");
	addExplosion = (AddExplFn)patch::Call(SITE_BlowUpExplosion_call, BlowUpExplosion);
	patch::End();
	// in 0x5319F0+0x2D97 (an unnamed function a table points to)
	patch::Begin("a burning car blows up on its owner's side");
	patch::CallAt(SITE_FireStub_call, FireStub, "\x0F\xB6\x0D\x61\xCD\x95\x00", 7);
	patch::End();
	// call to CPed::SetDie in CPed::ProcessControl (0x4C8910)+0x518
	patch::Begin("a mirror ped dies on the host");
	setDie = (SetDieFn)patch::Call(SITE_DieHook_call, DieHook);
	patch::End();
	// CObject::ObjectDamage
	patch::Begin("the host smashes things for the guest");
	objDamage = (ObjDamageFn)patch::Hook(FN_CObject_ObjectDamage, ObjectDamageHook, 10);
	patch::End();
	// CPed::SetMoveAnim
	patch::Begin("the avatar's gait is its player's");
	setMoveAnim = (PedFn)patch::Hook(FN_CPed_SetMoveAnim, SetMoveAnimHook, 5);
	patch::End();
	// CPedIK::PointGunInDirection
	patch::Begin("the avatar aims up and down");
	pointGun = (PointGunFn)patch::Hook(FN_CPedIK_PointGunInDirection, PointGunHook, 7);
	patch::End();
	patch::Begin("the other player's look and money cheats");
	// 0x4910B0 ChangePlayerCheat; 0x491430 MoneyCheat
	changePlayerCheat = (VoidFn)patch::Hook(FN_ChangePlayerCheat, ChangePlayerCheatHook, 7);
	moneyCheat = (VoidFn)patch::Hook(FN_MoneyCheat, MoneyCheatHook, 7);
	patch::End();
	// CPlayerPed::GetPlayerInfoForThisPlayerPed
	patch::Begin("the stand-in's player info");
	playerInfo = (InfoFn)patch::Hook(FN_CPlayerPed_GetPlayerInfoForThisPlayerPed, PlayerInfoHook, 6);
	patch::End();
	// C_PcSave::SaveSlot
	patch::Begin("the guest saves with the host");
	saveSlot = (SaveFn)patch::Hook(FN_C_PcSave_SaveSlot, SaveSlotHook, 5);
	patch::End();
}
