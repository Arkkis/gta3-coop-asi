// sync.cpp -- GTA III 1.0: the engine-side hooks of the smaller co-op features (object damage, the avatar's gait and aim, saves, burning cars,
// the player's cheats, police and ped reactions to the avatar, garage cameras, the horn, population distances, the guest's flamethrower, kills
// and broken windows, contacts the other side decides), one hook each, named by the exe's function it sits in.
#include <intrin.h>
#include <windows.h>
#include "engine.h"
#include "coop.h"
#include "coop_multi.h"
#include "coop_game.h"
#include "coop_rules.h"	// the time compares on the NowMs clock (CoopEveryAt)
#include "../core/src/patch.h"
#define COOP_GUN_AT_COP_M 15.0f	// a gun pointed at a cop from within this makes it react (metres, the exe's own)

// CObject::ObjectDamage: on the guest the host smashes things and sends the result, except what the car this guest
// drives runs into (ApplyingObjects: the host's result being applied here)
typedef void (__thiscall *ObjDamageFn)(CObject *, float);
static ObjDamageFn objDamage;
static void __fastcall ObjectDamageHook(CObject *o, void *, float amount)
{
	if(CCoop::IsGuest() && !CCoop::ApplyingObjects() && !CCoop::OwnCarMayBreak(o)) return;
	objDamage(o, amount);
}

// CObject::CObject(int, bool): every object is made by it, also one a mod makes with a call straight to ProcessOneCommand, past CmdHook
typedef CObject *(__fastcall *ObjCtorFn)(CObject *, void *, int, bool);
static ObjCtorFn objCtor;
static CObject *__fastcall
ObjCtorHook(CObject *o, void *, int model, bool create)
{
	GiveCollision(model);
	return objCtor(o, nil, model, create);
}

// CPed::SetMoveAnim: the avatar's gait comes with its player's animation set
typedef void (__thiscall *PedFn)(CPed *);
static PedFn setMoveAnim;
// the guest's world is the host's copy: a ped dying here drops its money and weapons on the host only (as VC): the guest's own drops were
// free cash and full-ammo guns its pickups never took back
static PedFn deadPedMoney, deadPedWeapons;
static void __fastcall DeadPedMoneyHook(CPed *p, void *) { if(!CCoop::IsGuest()) deadPedMoney(p); }
static void __fastcall DeadPedWeaponsHook(CPed *p, void *) { if(!CCoop::IsGuest()) deadPedWeapons(p); }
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

// the leg turn of a player walking aslant under the mouse camera: CPed::CalculateNewVelocity turns both thighs, the local player's alone
void CoopLegsTurned(float a);	// coop_game.cpp
typedef void (__thiscall *TurnLimbFn)(void *, AnimBlendFrameData *, const float *, bool);
static TurnLimbFn legTurn;
static void __fastcall LegTurnHook(void *ik, void *, AnimBlendFrameData *node, const float *yawPitch, bool changeRoll)
{
	CoopLegsTurned(yawPitch[0]);
	legTurn(ik, node, yawPitch, changeRoll);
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
// no game save or load for a linked guest (CCoop::GuestRefusesSave): at the exe's save function's entry, so a call from another mod is
// caught too (it opens the slot's file for writing before it saves: refused there, the file would be left empty), and where WinMain acts
// on the menu's restart and load flags, whoever set them.
// A refused save reads as one whose file could not be created: SAVESTATUS_ERR_SAVE_CREATE (plugin-sdk), the exe returning false then
enum { SAVE_REFUSED_CODE = 1 };
// who called: the module holding the return address, with the exe's own address
static void
CallerName(const void *ret, char *out, size_t size)
{
	HMODULE m;
	char path[MAX_PATH];
	if(!GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, (LPCSTR)ret, &m)
		|| !GetModuleFileNameA(m, path, sizeof(path))){
		snprintf(out, size, "code at %p", ret);
		return;
	}
	const char *base = strrchr(path, '\\');
	if(m == GetModuleHandleA(nil)) snprintf(out, size, "the game at %p", ret);
	else snprintf(out, size, "%s", base ? base + 1 : path);
}
static bool __fastcall SaveSlotHook(void *pcs, void *, int32 slot)
{
	char who[MAX_PATH];
	CallerName(_ReturnAddress(), who, sizeof(who));
	char what[48];
	snprintf(what, sizeof(what), "a game save in slot %d", slot + 1);
	if(CCoop::GuestRefusesSave(what, who, true)){
		PcSaveHelper.nErrorCode = SAVE_REFUSED_CODE;
		return false;
	}
	CCoop::BeforeGameSave();
	CCoop::SkinOffForSave(true);
	bool ok = saveSlot(pcs, slot);
	CCoop::SkinOffForSave(false);
	if(ok) CCoop::OnGameSaved();
	return ok;
}
// WinMain restarts the game when the menu's m_bWantToRestart is set, loading the menu's slot when m_bWantToLoad or
// b_FoundRecentSavedGameWantToLoad is: a load is called off by clearing the three. Returns RsGlobal.quit for the compare it replaces
static int32 __cdecl
GuestLoadFlags(void)
{
	void *menu = (void *)ADDR_FrontEndMenuManager;
	bool &found = *(bool *)ADDR_b_FoundRecentSavedGameWantToLoad;
	if(MenuWantToLoad(menu) || found){
		char what[48];
		snprintf(what, sizeof(what), "loading the saved game in slot %d", FrontEndMenuManager.m_nCurrentSaveSlot + 1);
		if(CCoop::GuestRefusesSave(what, "the menu's load flags (the menu or another mod)")){
			MenuWantToLoad(menu) = false;
			MenuWantToRestart(menu) = false;
			found = false;
		}
	}
	return *(int32 *)ADDR_RsGlobal_quit;
}
static __declspec(naked) void GuestLoadStub(void) { __asm {	// the flags of the original cmp: test of the same value (popad keeps them)
	pushad
	call GuestLoadFlags
	test eax, eax
	popad
	ret } }

// CAutomobile::BlowUpCar: on the host the blast of the guest's RC car is the guest's own (it comes from its game,
// CCoop::OnExplosion); this copy's would be a second one (the explosion call shared by both branches, 0x53BF2A; type 4 the RC's)
typedef bool (__cdecl *AddExplFn)(CEntity *, CEntity *, int, const CVector &, uint32);
static AddExplFn addExplosion;
static bool __cdecl BlowUpExplosion(CEntity *car, CEntity *culprit, int type, const CVector &pos, uint32 time)
{
	if(type == 4 && car && CCoop::IsGuestRc((CVehicle *)car)) return false;
	return addExplosion(car, culprit, type, pos, time);
}

// CFireManager::StartFire(target, source, ...): the guest's avatar setting a ped or car alight here starts the stand-in's fire (CCoop::FireSource),
// as the guest's own flame hits are; the avatar's fire would hurt nobody (its attacks are harmless) and credit no one
typedef void *(__thiscall *StartFireFn)(void *, CEntity *, CEntity *, float, uint8);
static StartFireFn startFireOrig;
static void *__fastcall StartFireHook(void *fm, void *, CEntity *target, CEntity *source, float strength, uint8 spread)
{
	return startFireOrig(fm, target, CCoop::FireSource(source), strength, spread);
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
blow:	movzx ecx, byte ptr ds:[ADDR_CWorld_PlayerInFocus]	// CWorld::PlayerInFocus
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

// --- wasted or busted, the clock runs on (CGameLogic::Update's PassTime(720)): both players share the clock
typedef void (__cdecl *PassTimeFn)(uint32);
static PassTimeFn passTime;
static void __cdecl RespawnPassTime(uint32 minutes)
{
	if(CCoop::IsLinked()){
		printf("[COOP] wasted or busted: the clock runs on (no 12 hours passed)\n");
		return;
	}
	passTime(minutes);
}

// the host's wasted/busted restart clears the whole world (radius 4000 round the host): the guest still stands in it. What is near the
// guest, and its car, is a mission entity for the call; a script's CLEAR_AREA (a small radius) spares the car only
typedef void (__cdecl *ClearAreaFn)(const CVector &, float, bool);
static ClearAreaFn clearExciting;
static void __cdecl ClearExcitingHook(const CVector &at, float r, bool particles)
{
	static CPed *peds[256];	// style-ok: function-static, scratch, refilled every call
	static CVehicle *cars[256];	// style-ok: function-static, scratch, refilled every call
	static uint8 pedWas[256], carWas[256];	// style-ok: function-static, scratch, refilled every call
	int np = 0, nc = 0;
	if(CCoop::IsHostLinked()){
		bool all = r >= 1000.0f;
		CPedPool *pp = CPools::GetPedPool();
		for(int i = pp->GetSize() - 1; all && i >= 0 && np < 256; i--){
			CPed *p = pp->GetSlot(i);
			if(p && p->CharCreatedBy != 2 && CCoop::GuestNear(p->GetPosition(), COOP_CLEAR_KEEP_M)){
				pedWas[np] = p->CharCreatedBy;
				p->CharCreatedBy = 2;	// MISSION_CHAR
				peds[np++] = p;
			}
		}
		CVehiclePool *vp = CPools::GetVehiclePool();
		for(int i = vp->GetSize() - 1; i >= 0 && nc < 256; i--){
			CVehicle *v = vp->GetSlot(i);
			if(v && v->VehicleCreatedBy != 2 && (CCoop::IsGuestCar(v) || all && CCoop::GuestNear(v->GetPosition(), COOP_CLEAR_KEEP_M))){
				carWas[nc] = v->VehicleCreatedBy;
				v->VehicleCreatedBy = 2;	// MISSION_VEHICLE
				cars[nc++] = v;
			}
		}
		if(all) printf("[COOP] restart clear: %d peds and %d cars near the guest kept\n", np, nc);	// always on
	}
	clearExciting(at, r, particles);
	while(np){
		np--;
		peds[np]->CharCreatedBy = pedWas[np];
	}
	while(nc){
		nc--;
		cars[nc]->VehicleCreatedBy = carWas[nc];
	}
}

// --- the guest's world is the host's copy: its mission timer, rampage clock and time of day come from the host
typedef void (__thiscall *TimerFn)(void *);
static TimerFn timerProcess;
static int32 timerSecondsShown = -1;	// the guest's, for its beeps
static void __fastcall TimerProcessHook(void *e)
{
	int32 off = *(int32 *)e;
	if(!CCoop::IsGuest()){
		// the guest's taxi clock ticks here unseen, and its last seconds aloud: the exe beeps under 12 s, so it counts down from an hour more
		int32 *left = off && CCoop::HideTimer() ? CTheScripts::GetPointerToScriptVariable(off) : nil;
		if(!left || *left >= 13000){
			timerProcess(e);
			return;
		}
		enum { HOUR_MS = 3600000 };
		*left += HOUR_MS;
		timerProcess(e);
		*left -= HOUR_MS;
		if(*left > 0) return;
		*left = 0;	// run out: the exe ends the clock itself
		timerProcess(e);
		return;
	}
	// the host's value only (text packet); counting down here too ran ahead and the second flicked back
	if(!off){
		timerSecondsShown = -1;
		return;
	}
	int32 seconds = *CTheScripts::GetPointerToScriptVariable(off) / 1000;
	if(timerSecondsShown < 12 && seconds < timerSecondsShown) DMAudio.PlayFrontEndSound(0x93, seconds);	// SOUND_CLOCK_TICK
	timerSecondsShown = seconds;
}
typedef void (__cdecl *PlainFn)(void);
static PlainFn darkelUpdate, clockUpdate, loadRequested;
static void __cdecl DarkelHook(void)
{
	// the host says when time is up
	if(CCoop::IsGuest() && CDarkel::Status == 1 && CDarkel::TimeLimit >= 0
		&& (int32)(CDarkel::TimeLimit - (CTimer::GetTimeInMilliseconds() - CDarkel::TimeOfFrenzyStart)) <= 0)
		return;
	darkelUpdate();
}
// the host's clock arrives with every state packet
static void __cdecl ClockHook(void)
{
	if(!CCoop::IsGuest()) clockUpdate();
}

// a tyre burst here is told to the game that owns the car's wheels (CCoop::TyreBurst): the wheel statuses before and after the call
typedef void (__thiscall *TyreFn)(CVehicle *, uint8);
static TyreFn burstTyre;
static void __fastcall BurstTyreHook(CVehicle *v, void *, uint8 tyre)
{
	const uint8 *wheels = ((CAutomobile *)v)->Damage.m_wheelStatus;
	uint8 was[4];
	memcpy(was, wheels, 4);
	burstTyre(v, tyre);
	for(int i = 0; i < 4; i++) if(was[i] == 0 && wheels[i] == 1) CCoop::TyreBurst(v, i);
}

// --- the guest's zone models (CStreaming::Update): a far guest's zone loads its own ped group, gangs and car classes, with its own
// record of what that pass loaded (shared, two zones alternated it every frame and each pass marked the other's models deletable)
#define PED_GRP (*(int32 *)ADDR_CStreaming_ms_currentPedGrp)
#define GANGS (*(uint16 *)ADDR_CStreaming_ms_loadedGangs)
#define GANG_CARS (*(uint16 *)ADDR_CStreaming_ms_loadedGangCars)
static void StreamZone(void)
{
	CVector at = FindPlayerCoors();
	exe::StreamingStreamZoneModels(at);
}
static void Deletable(int32 mi)
{
	if(mi < 0) return;
	exe::StreamingSetModelIsDeletable(mi);
	exe::StreamingSetModelTxdIsDeletable(mi);
}
// kept across a relink: the pass's end gives its models back and clears it
static int32 guestPedGrp = -1;
static uint16 guestGangs, guestGangCars;
static void GuestZonePass(void)
{
	// CStreaming::Update's own conditions
	if(*(bool *)ADDR_CStreaming_ms_disableStreaming || *(bool *)ADDR_CStreaming_Update_cutsceneProcessing
		|| *(bool *)ADDR_CStreaming_Update_playingIntro || *(bool *)ADDR_CStreaming_Update_replay
		|| *(int32 *)ADDR_CStreaming_ms_numModelsRequested >= 5)
		return;
	int32 hostGrp = PED_GRP;
	uint16 hostGangs = GANGS, hostGangCars = GANG_CARS;
	bool changed = false;
	if(CCoop::PassBegin()){
		PED_GRP = guestPedGrp;
		GANGS = guestGangs;
		GANG_CARS = guestGangCars;
		exe::StreamingStreamVehiclesAndPeds();
		StreamZone();
		changed = PED_GRP != guestPedGrp || GANGS != guestGangs || GANG_CARS != guestGangCars;
		guestPedGrp = PED_GRP;
		guestGangs = GANGS;
		guestGangCars = GANG_CARS;
		CCoop::PassEnd();
	}else if(guestPedGrp != -1 || guestGangs || guestGangCars){	// the pass ended (the guest near again, or gone): its models may go
		const int32 *group = (const int32 *)ADDR_CPopulation_ms_pPedGroups + guestPedGrp*8;
		for(int i = 0; guestPedGrp != -1 && i < 8 && group[i] != -1; i++) Deletable(group[i]);
		for(int i = 0; i < 9; i++){	// NUM_GANGS; a gang's two ped models are 10 + 2i and the next
			if(guestGangs & 1<<i){
				Deletable(10 + 2*i);
				Deletable(11 + 2*i);
			}
			if(guestGangCars & 1<<i) Deletable(*(const int32 *)(ADDR_CGangs_Gang_vehicle + i*0x10));
		}
		guestPedGrp = -1;
		guestGangs = guestGangCars = 0;
		changed = true;
	}
	if(changed){	// the host's own models asked for again: the guest's pass may have marked them deletable
		PED_GRP = -1;
		GANGS = GANG_CARS = 0;
		StreamZone();
	}else{
		PED_GRP = hostGrp;
		GANGS = hostGangs;
		GANG_CARS = hostGangCars;
	}
}
static void __cdecl LoadRequestedHook(void)
{
	GuestZonePass();
	loadRequested();
}

// CHud::Draw: the guest's side mission's clock is the guest's (0x5077F2: cmp OnscnTimer.m_bProcessed, 1; the jne after it
// skips the timer; the flags this stub leaves say so)
static bool __cdecl TimerHidden(void) { return *(uint8 *)ADDR_CUserDisplay_OnscnTimer_m_bProcessed != 1 || CCoop::HideTimer(); }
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
pressed:
	xor eax, eax	// the exe's instruction behind the test, under the call as well
	ret } }

// cAudioManager::ProcessVehicleHorn: a player on the host holds this mirrored car's horn: it sounds as long as it is
// held, not in the AI's pattern (the call sees the car as a player's with its timer running)
typedef bool (__thiscall *HornFn)(void *, void *);
static HornFn vehicleHorn;
static bool __fastcall HornHook(void *am, void *, void *params)
{
	CVehicle *v = AudioParamsVehicle(params);
	if(!v || !CCoop::HornHeld(v)) return vehicleHorn(am, params);
	uint8 *status = &EntityTypeAndStatus(v), *timer = &v->m_nCarHornTimer;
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
	enum { N = 2*MULTI_MAX };
	CPed *p[N];
	uint32 type[N];
	ThreatScope(CPed *self) {
		memset(p, 0, sizeof(p));
		if(!CCoop::IsHostLinked()) return;
		CPed *c[N] = {};
		CoopPlace g;
		for(int i = 0; i < MULTI_MAX; i++) if(CoopMultiPlace(i, g) && g.sensor){
			CPed *av = CCoop::AttackTarget(g.sensor);
			c[2*i] = av != g.sensor ? av : nil;
			c[2*i + 1] = g.sensor;
		}
		for(int i = 0; i < N; i++)
			if(c[i] && c[i] != self && CCoop::ThreatFlag(c[i]) == 1u
				&& c[i]->m_nPedType != 0){ p[i] = c[i]; type[i] = c[i]->m_nPedType; c[i]->m_nPedType = 0; }
	}
	~ThreatScope() { for(int i = 0; i < N; i++) if(p[i]) p[i]->m_nPedType = type[i]; }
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
		&& (p->GetPosition() - e->GetPosition()).MagnitudeSqr2D() <= COOP_GUN_AT_COP_M*COOP_GUN_AT_COP_M)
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
static bool __cdecl InGuestView(CEntity *e) { return CCoop::CarSpawnInOtherView(e); }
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
		if(!ShotInfoInUse(shot) || ShotInfoSource(shot) != me) continue;
		CVector start = ShotInfoStartPos(shot);
		float radius = ShotInfoRadius(shot);
		if(radius < 1.0f) radius = 1.0f;
		CPedPool *pool = CPools::GetPedPool();
		for(int j = pool->GetSize() - 1; j >= 0 && n < COOP_SPARED_MAX; j--){
			CPed *p = pool->GetSlot(j);
			// (a mirror may be fireproof already: GuestFlame first)
			if(!p || p == me || (p->GetPosition() - start).MagnitudeSqr() > COOP_FLAME_SPARE_M*COOP_FLAME_SPARE_M) continue;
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
			mine += ShotInfoInUse(shot) && ShotInfoSource(shot) == me;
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
static bool __cdecl ContactOff(CEntity *a, CEntity *b) { return !b->bUsesCollision || CCoop::SkipContact(a, b); }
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
	int32 *const people = (int32 *)ADDR_CStats_PeopleKilledByPlayer, *const types = (int32 *)ADDR_CStats_PedsKilledOfThisType,
		*const heads = (int32 *)ADDR_CStats_HeadsPopped, *const since = (int32 *)ADDR_CStats_KillsSinceLastCheckpoint;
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

// The game's room for people and cars is its own 140 and 110. Every further player is a ped more, in a car of its own, on every machine:
// room for them on top of whatever size is asked for here (another mod's included), so that they take none from the city's
typedef void *(__fastcall *PoolFn)(void *, int, int);
static PoolFn pedPool, vehPool;
static void *__fastcall
PedPoolHook(void *pool, int edx, int size)
{
	return pedPool(pool, edx, size + 2*MULTI_MAX);	// a player and a passenger or bodyguard
}
static void *__fastcall
VehPoolHook(void *pool, int edx, int size)
{
	return vehPool(pool, edx, size + MULTI_MAX);
}

void
PoolHooks(void)	// hooks.cpp GameStartupEngineHooks: before the game makes its pools
{
	patch::Begin("room for more players");
	pedPool = (PoolFn)patch::Call(EXE_AT(0x4A17BD), PedPoolHook);	// call to the ped pool's constructor in CPools::Initialise
	vehPool = (PoolFn)patch::Call(EXE_AT(0x4A17D7), VehPoolHook);	// the vehicle pool's
	patch::End();
}

// ---- the other player's vehicle motor. cAudioManager::ProcessVehicleEngine gives the car FindPlayerVehicle finds the player's own engine
// sound, worked by pad 0: a passenger heard the driver's engine idle, and revved it with the accelerate key. With CReplay::Mode 1 that sound
// goes by the car's own m_fGasPedal; the plane's and the boat's go by the vehicle too once FindPlayerVehicle finds none. A car placed from
// the other side gets its gear from its speed and its wheels on the ground, which the engine sound of any other car goes by
typedef void (__thiscall *VehEngineFn)(void *, void *);
typedef void (__thiscall *PlayerEngineFn)(void *, void *, CVehicle *);
typedef CVehicle *(__cdecl *FindVehicleFn)(void);
static VehEngineFn vehEngine;
static PlayerEngineFn playerEngine;
static FindVehicleFn audioPlayerVehicle;
static void __fastcall
VehEngineHook(void *mgr, void *, void *params)
{
	CVehicle *v = AudioParamsVehicle(params);
	if(!v || !v->IsCar() || v->GetStatus() != STATUS_PLAYER || !VehicleHandling(v) || !CCoop::IsLinked() || CCoop::LocalPlayerDrives(v)){
		vehEngine(mgr, params);
		return;
	}
	void *transmission = HandlingTransmission(VehicleHandling(v));
	uint8 *gear = &VehicleCurrentGear(v), top = Min(TransmissionNumGears(transmission), 5);	// the table holds 6 gears, 0 is reverse
	exe::TransmissionCalculateGearForSimpleCar(
		transmission, DotProduct(v->m_vecMoveSpeed, v->GetForward()), gear);
	static uint32 said;
	if(coopAudit && CoopElapsed(NowMs(), said) >= 1000){
		said = NowMs();
		printf("[COOP] the other player's motor: gear %d, speed %.2f, gas %.2f\n", (int)*gear, v->m_vecMoveSpeed.Magnitude(), v->m_fGasPedal);
	}
	if(*gear > top) *gear = top;	// the exe's has no top: past the last gear's speed it shifts up each time
	uint8 *wheels = AutomobileWheelsOnGround(v), saved[3];	// m_nWheelsOnGround, m_nDriveWheelsOnGround, the last frame's
	memcpy(saved, wheels, 3);
	if(Abs(v->m_vecMoveSpeed.z) < 0.15f && wheels[1] == 0){
		wheels[0] = 4;
		wheels[1] = wheels[2] = 2;
	}
	vehEngine(mgr, params);
	memcpy(wheels, saved, 3);
}
static void __fastcall
PlayerEngineHook(void *mgr, void *, void *params, CVehicle *v)
{
	uint8 &mode = *(uint8 *)ADDR_CReplay_Mode, was = mode;
	if(v && CCoop::IsLinked() && !CCoop::LocalPlayerDrives(v)) mode = 1;
	playerEngine(mgr, params, v);
	mode = was;
}
static CVehicle *__cdecl
AudioPlayerVehicleHook(void)
{
	CVehicle *v = audioPlayerVehicle();
	return v && CCoop::IsLinked() && !CCoop::LocalPlayerDrives(v) ? nil : v;
}

static void
SyncWorldHooks(void)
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
	patch::Begin("no time passes at a respawn");
	passTime = (PassTimeFn)patch::Call(SITE_RespawnPassTime_call_4215B8, RespawnPassTime);
	patch::Call(SITE_RespawnPassTime_call_4217D5, RespawnPassTime);
	patch::End();
	patch::Begin("the guest's surroundings outlive the host");
	clearExciting = (ClearAreaFn)patch::Hook(FN_CWorld_ClearExcitingStuffFromArea, ClearExcitingHook, 8);
	patch::End();
	patch::Begin("the guest's clocks are the host's");
	timerProcess = (TimerFn)patch::Hook(FN_COnscreenTimerEntry_Process, TimerProcessHook, 7);
	darkelUpdate = (PlainFn)patch::Hook(FN_CDarkel_Update, DarkelHook, 7);
	clockUpdate = (PlainFn)patch::Call(SITE_ClockHook_call, ClockHook);
	patch::End();
	patch::Begin("a burst tyre is told to the car's owner");
	burstTyre = (TyreFn)patch::Hook(FN_CAutomobile_BurstTyre, BurstTyreHook, 5);
	patch::End();
	patch::Begin("the guest's zone models");
	loadRequested = (PlainFn)patch::Call(SITE_GuestZonePass_call, LoadRequestedHook);
	patch::End();
	// in 0x506D70+0xA82 (an unnamed function a table points to)
	patch::Begin("the guest's side job clock");
	patch::CallAt(SITE_TimerStub_call, TimerStub, EXE_PICK("\x80\x3D\xAC\x22\x86\x00\x01", "\x80\x3D\x5C\x22\x86\x00\x01"), 7);
	patch::End();
	// call to CCamera::SetCameraDirectlyBehindForFollowPed_CamOnAString in 0x423760+0x323 (an unnamed function a table points to)
	patch::Begin("the guest's garage camera");
	patch::Call(SITE_GarageCamStub_call, GarageCamStub);
	patch::End();
	// in CTheScripts::IsPlayerOnAMission (0x439410)+0xA5
	patch::Begin("the guest's cross skips a message wait");
	patch::CallAt(SITE_CrossStub_call, CrossStub, "\x84\xC9\x74\x3E\x31\xC0", 6);
	patch::End();
	// call to CExplosion::AddExplosion in CAutomobile::BlowUpCar (0x53BC60)+0x2CA
	patch::Begin("the guest's RC blast is its own");
	addExplosion = (AddExplFn)patch::Call(SITE_BlowUpExplosion_call, BlowUpExplosion);
	patch::End();
	patch::Begin("the guest's avatar's fires are the stand-in's");
	startFireOrig = (StartFireFn)patch::Hook(FN_CFireManager_StartFire_entity, StartFireHook, 7);
	patch::End();
	// in 0x5319F0+0x2D97 (an unnamed function a table points to)
	patch::Begin("a burning car blows up on its owner's side");
	patch::CallAt(SITE_FireStub_call, FireStub, EXE_PICK("\x0F\xB6\x0D\x61\xCD\x95\x00", "\x0F\xB6\x0D\x19\xCF\x95\x00"), 7);
	patch::End();
	// call to CPed::SetDie in CPed::ProcessControl (0x4C8910)+0x518
	patch::Begin("a mirror ped dies on the host");
	setDie = (SetDieFn)patch::Call(SITE_DieHook_call, DieHook);
	patch::End();
}

void
GameSyncHooks(void)	// hooks.cpp GameOptionalEngineHooks
{
	SyncWorldHooks();
	// CObject::ObjectDamage
	patch::Begin("the host smashes things for the guest");
	objDamage = (ObjDamageFn)patch::Hook(FN_CObject_ObjectDamage, ObjectDamageHook, 10);
	patch::End();
	patch::Begin("objects of a model without collision");
	objCtor = (ObjCtorFn)patch::Detour(FN_CObject_CObject, ObjCtorHook, 8);	// the entry: a mod may call it directly
	patch::End();
	// CPed::SetMoveAnim
	patch::Begin("the avatar's gait is its player's");
	setMoveAnim = (PedFn)patch::Hook(FN_CPed_SetMoveAnim, SetMoveAnimHook, 5);
	patch::End();
	patch::Begin("dead peds drop their money and weapons on the host only");
	deadPedMoney = (PedFn)patch::Hook(FN_CPed_CreateDeadPedMoney, DeadPedMoneyHook, 7);
	deadPedWeapons = (PedFn)patch::Hook(FN_CPed_CreateDeadPedWeaponPickups, DeadPedWeaponsHook, 6);
	patch::End();
	// CPedIK::PointGunInDirection
	patch::Begin("the avatar aims up and down");
	pointGun = (PointGunFn)patch::Hook(FN_CPedIK_PointGunInDirection, PointGunHook, 7);
	patch::End();
	patch::Begin("the avatar's legs turn when walking diagonally");
	// calls to CPedIK::RotateTorso in CPed::CalculateNewVelocity (0x4C73F0)+0x4B7 (left thigh) and +0x4D2 (right)
	legTurn = (TurnLimbFn)patch::Call(SITE_LegTurnHook_call_4C78A7, LegTurnHook);
	patch::Call(SITE_LegTurnHook_call_4C78C2, LegTurnHook);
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
	patch::Begin("the guest saves with the host, and no game save or load for the guest");
	saveSlot = (SaveFn)patch::Hook(FN_C_PcSave_SaveSlot, SaveSlotHook, 5);
	patch::CallAt(SITE_GuestLoadStub_call, GuestLoadStub, EXE_PICK("\x83\x3D\x78\x43\x8F\x00\x00", "\x83\x3D\x2C\x44\x8F\x00\x00"), 7);
	patch::End();
	patch::Begin("contacts the other side decides");
	// in CPhysical::ProcessCollisionSectorList_SimpleCar (0x49E790)+0x112
	patch::CallAt(SITE_SimpleContactStub_call, SimpleContactStub, "\x8A\x43\x51\x24\x01\x0F\x84\x63\x0E\x00\x00", 11);
	// in CPhysical::ProcessCollisionSectorList (0x49B620)+0xE5
	patch::CallAt(SITE_ListContactStub_call, ListContactStub, "\x8A\x51\x51\x80\xE2\x01\x0F\x84\x87\x21\x00\x00", 12);
	patch::End();
	patch::Begin("flamethrower");
	shotUpdate = (ShotFn)patch::Hook(FN_CShotInfo_Update, ShotHook, 7);	// CShotInfo::Update
	patch::End();
	patch::Begin("the other player's vehicle audio");
	vehEngine = (VehEngineFn)patch::Call(SITE_VehEngineHook_call, VehEngineHook);
	playerEngine = (PlayerEngineFn)patch::Call(SITE_PlayerEngineHook_call, PlayerEngineHook);
	audioPlayerVehicle = (FindVehicleFn)patch::Call(SITE_AudioPlayerVehicle_call_56AE1D, AudioPlayerVehicleHook);
	patch::Call(SITE_AudioPlayerVehicle_call_56DFB6, AudioPlayerVehicleHook);
	patch::Call(SITE_AudioPlayerVehicle_call_56E202, AudioPlayerVehicleHook);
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
