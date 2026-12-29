// veh.cpp -- GTA III 1.0: the co-op hooks in the exe's vehicle, cop and road-block code. Own code.
#include "engine.h"
#include "coop.h"
#include "coop_multi.h"
#include "coop_game.h"
#include "../core/src/patch.h"

typedef void (__thiscall *VFn)(CVehicle *);
static uint32 &Now(void) { return *(uint32 *)EXE_AT(0x885B48); }	// CTimer::m_snTimeInMilliseconds


// --- boats (CBoat::ProcessControl, STATUS_PLAYER). The exe's `push 0; call [edi+0x48]` (ProcessControlInputs of pad 0) at 0x53F305 and its
// call of DoFixedMachineGuns at 0x53F319: the guest's boat reads pad 1 (a blank one), and only the driver's game steers and fires
static void __fastcall BoatInputs(CVehicle *v)
{
	bool guest = CCoop::PrepareGuestPad(v);
	if(guest || CCoop::LocalPlayerDrives(v)) ((void (__thiscall *)(CVehicle *, int))(*(void ***)v)[18])(v, guest ? 1 : 0);
}
// the rounds are the driver's hits (FixedGunBegin/End)
// CVehicle::DoFixedMachineGuns
static void __fastcall
BoatGuns(CVehicle *v)
{
	if(!CCoop::PrepareGuestPad(v) && CCoop::LocalPlayerDrives(v)){
		CCoop::FixedGunBegin(v);
		((VFn)FN_CVehicle_DoFixedMachineGuns)(v);
		CCoop::FixedGunEnd();
	}
}

// --- flying (CVehicle::FlyingControl reads the pad's up/down for the car it flies: the guest's pad 1 for the guest's car).
// 0x552BB0 sets the car for the `call CPad::GetPad` at 0x552EDE
static CVehicle *flyV;
static CPad *__cdecl FlyPad(int) { return CPad::GetPad(CCoop::PrepareGuestPad(flyV) ? 1 : 0); }
typedef void (__thiscall *FlyFn)(CVehicle *, int);
static FlyFn flyOrig;
static void __fastcall
FlyHook(CVehicle *v, void *, int model)
{
	CVehicle *was = flyV;
	flyV = v;
	flyOrig(v, model);
	flyV = was;
}

// --- the tank turret (0x53D530) and the fire truck's cannon (0x522590). The exe works the gun of FindPlayerVehicle() with pad 0; here the
// gunner (CCoop::GunnerPad: the local player alone or riding along, or the guest, whose angles, shots and spray arrive as state) is "the
// player" for the call: the car test, the pad lookups, the shot and the culprit are replaced; GunnerPad nil: nobody works it
static CVehicle *gunV;
static CPad *gunPad;
static CVehicle *__cdecl GunCar(void) { return gunV; }
static CPad *__cdecl GunPad(int) { return gunPad; }
static CEntity *__cdecl GunCulprit(void)
{
	CPlayerPed *si = gunPad == CPad::GetPad(1) ? CCoop::GuestStandIn() : nil;
	return si ? (CEntity *)si : (CEntity *)FindPlayerPed();
}
typedef bool (__thiscall *PadFn)(CPad *);
static PadFn tankJustDown, fireSpray;
// CPad::CarGunJustDown at 0x53D6ED: the guest's shot is a counter; on the guest the copy says "fired" and the host shoots
static int __fastcall TankShot(CPad *pad)
{
	uint32 &last = *(uint32 *)(EXE_AT(0x9413E0) + 0x13C * CWorld::PlayerInFocus);	// CPlayerInfo::m_nTimeTankShotGun
	if(CCoop::IsMirror(gunV)){
		if(tankJustDown(pad) && Now() > last + 800){
			last = Now();
			CCoop::GunFired();
		}
		return 0;
	}
	return pad == CPad::GetPad(1) ? CCoop::GuestGunShot(gunV) : tankJustDown(pad);
}
// CPad::GetWeapon at 0x5225B1
static int __fastcall
FireSpray(CPad *pad)
{
	return pad == CPad::GetPad(1) ? CCoop::GuestCannonOn(gunV) : fireSpray(pad);
}
static VFn tankOrig, fireOrig;
void SwapKeptPad(void);	// hooks.cpp
static void RunGun(VFn orig, CVehicle *v)
{
	// a gunner riding along: the car is not its to drive, so the car's step blanked pad 0 (AutoControlHook)
	SwapKeptPad();
	gunPad = CCoop::GunnerPad(v);
	bool mine = gunPad == CPad::GetPad(0);
	if(!mine) SwapKeptPad();
	gunV = gunPad ? v : nil;
	if(gunPad){
		CAutomobile *a = (CAutomobile *)v;
		CCoop::GuestGunAngles(v, &a->m_fCarGunLR, &a->m_fCarGunUD);
	}
	orig(v);
	if(mine) SwapKeptPad();
	gunV = nil;
	gunPad = nil;
}
static void __fastcall TankHook(CVehicle *v) { RunGun(tankOrig, v); }
static void __fastcall FireHook(CVehicle *v) { RunGun(fireOrig, v); }

// CWaterCannon::PushPeds, called one frame in four for each jet: the exe looks only at peds inside the box round the jet's points, so a jet
// along a street (a box with no width) or over the heads of peds nearer than its end knocked nobody down. Here every ped within WATER_REACH
// of a point of the jet, on the side that runs the ped: a copy shows the fall its own side sends.
static const int WATER_POINTS = 16, WATER_FALL_MS = 2000;
static const float WATER_REACH = 2.24f, WATER_TOP_SPEED = 0.2f;
struct WaterJet	// CWaterCannon
{
	int32 id;
	int16 cur;
	uint32 madeAt;
	CVector pos[WATER_POINTS], speed[WATER_POINTS];
	bool used[WATER_POINTS];
};
static_assert(sizeof(WaterJet) == 0x19C, "WaterJet");

static void
WaterHit(CPed *p, const CVector &water)
{
	int dir = p->GetLocalDirection(CVector2D(-water.x, -water.y));
	p->bIsStanding = false;
	p->ApplyMoveForce(0.0f, 0.0f, 2.0f*CTimer::GetTimeStep());
	CVector &v = p->m_vecMoveSpeed;
	v.x = (v.x + 0.6f*water.x)*0.5f;
	v.y = (v.y + 0.6f*water.y)*0.5f;
	float speed = Sqrt(v.x*v.x + v.y*v.y);
	if(speed > WATER_TOP_SPEED){
		v.x *= WATER_TOP_SPEED/speed;
		v.y *= WATER_TOP_SPEED/speed;
	}
	p->SetFall(WATER_FALL_MS, (AnimationId)(ANIM_STD_HIGHIMPACT_FRONT + dir), 0);
	if(p->m_pFire) p->m_pFire->Extinguish();
}

static void __fastcall
WaterPush(WaterJet *jet)
{
	auto *pool = CPools::GetPedPool();
	for(int k = 0; k < pool->GetSize(); k++){
		CPed *p = pool->GetSlot(k);
		if(!p || p->bInVehicle || CCoop::IsMirrorPed(p) || CCoop::IsProxy(p)) continue;
		for(int i = 0; i < WATER_POINTS; i++){
			if(!jet->used[i] || (jet->pos[i] - p->GetPosition()).MagnitudeSqr() > WATER_REACH*WATER_REACH) continue;
			WaterHit(p, jet->speed[i]);
			break;
		}
	}
}

// --- road blocks (CRoadBlocks). The second pass for the guest keeps its own in-or-out table (the exe's at 0x733810, 600 flags); a cop
// car's target is never the hidden stand-in (the inlined FindPlayerPed at 0x4377F0); a road block car made for the guest is logged
static bool guestInOrOut[MULTI_MAX][600];
typedef void (__cdecl *RoadFn)(void);
static RoadFn roadOrig;
static void __cdecl RoadHook(void)
{
	// CRoadBlocks::InOrOut
	CVector p;
	bool *io = (bool *)ADDR_CRoadBlocks_InOrOut, host[600];
	if(!CCoop::PassPos(&p)){
		roadOrig();
		return;
	}
	memcpy(host, io, sizeof(host));
	memcpy(io, guestInOrOut[CoopMultiCur()], sizeof(host));
	roadOrig();
	memcpy(guestInOrOut[CoopMultiCur()], io, sizeof(host));
	memcpy(io, host, sizeof(host));
}
static CPed *__cdecl RoadTarget(void) { return CCoop::AttackTarget(FindPlayerPed()); }
static void __cdecl
RoadCarAdd(CEntity *e)
{
	CWorld::Add(e);
	CCoop::LawCarMade("road block car", (CVehicle *)e);
}

// --- a cop leaves the world (~CCopPed): out of the stand-in's pursuit list too, before the exe's ClearPursuit (call at 0x4C13E9)
typedef void (__thiscall *CopFn)(CCopPed *);
static CopFn clearPursuit;
static void __fastcall
CopGone(CCopPed *c)
{
	CCoop::CopDeleted(c);
	clearPursuit(c);
}

// --- the player takes the driver seat of a mirrored car through the passenger door (CPed::PedAnimDoorCloseCB, before the seat is
// given): the exe's function at 0x4DF1B0 is told first
typedef void (__cdecl *DoorFn)(void *, void *);
static DoorFn doorClose;
static void __cdecl DoorCloseHook(void *anim, void *arg)
{
	CPed *ped = (CPed *)arg;
	CVehicle *v = ped->m_pMyVehicle;
	if(v && v->GetStatus() != STATUS_WRECKED && ped->EnteringCar() && !ped->DyingOrDead() && ped->m_vehDoor == CAR_DOOR_RF
		&& ped->m_objective == OBJECTIVE_ENTER_CAR_AS_DRIVER && v->pDriver && ped == FindPlayerPed()) CCoop::JackMirrorDriver(v);
	doorClose(anim, arg);
}

// --- door flags and the seat search (CPed::SetEnterCar, SeekCar, GetNearestPassengerDoor). Door flags left on a mirrored car by a copy's
// entry are no reason for a linked player to stand outside; a full car whose player passenger is on its way out is waited at; a mirrored
// driver is jacked by the player (STATUS_ABANDONED); no free door qualifying: the first free seat's door anyway
static bool LinkedPlayer(CPed *p) { return p->IsPlayer() && CCoop::IsLinked(); }
static bool __cdecl LinkedPlayerC(CPed *p) { return LinkedPlayer(p); }
static bool __cdecl SeatFreedC(CVehicle *v) { return CCoop::SeatBeingFreed(v); }
static bool __cdecl BlockedC(CPed *p) { return (((uint8_t *)p)[0x155] >> 7) && !LinkedPlayer(p); }
static bool __cdecl JackC(CPed *p, CVehicle *v)
{
	return p->m_vehDoor == CAR_DOOR_LF && v->pDriver && LinkedPlayer(p) && CCoop::IsMirrorPed(v->pDriver) && !v->pDriver->bDontDragMeOutCar;
}
// SetEnterCar at 0x4E09C2 / 0x4E09CD: `movzx eax,[ebp+0x1ca|0x1cb]; and eax,esi` (the car's getting in / out flags against the door's), ped in ebx
static __declspec(naked) void GettingInStub(void) { __asm {
	push ecx
	push edx
	push ebx
	call LinkedPlayerC
	add esp, 4
	test al, al
	pop edx
	pop ecx
	jnz clear
	movzx eax, byte ptr [ebp + 0x1ca]
	and eax, esi
	ret
	clear: xor eax, eax
	ret } }
static __declspec(naked) void GettingOutStub(void) { __asm {
	push ecx
	push edx
	push ebx
	call LinkedPlayerC
	add esp, 4
	test al, al
	pop edx
	pop ecx
	jnz clear
	movzx eax, byte ptr [ebp + 0x1cb]
	and eax, esi
	ret
	clear: xor eax, eax
	ret } }
// SeekCar at 0x4D445C: `mov al,[ebx+0x155]; shr al,7; test al,al` (bVehEnterDoorIsBlocked), ped in ebx
static __declspec(naked) void BlockedStub(void) { __asm {
	push ecx
	push edx
	push ebx
	call BlockedC
	add esp, 4
	pop edx
	pop ecx
	test al, al
	ret } }
// SeekCar at 0x4D40A1: `mov al,[ebp+0x1cc]; mov cl,[ebp+0x1c8]; cmp cl,al` (seats against passengers), car in ebp: equal (ZF) only when nobody is leaving
static __declspec(naked) void SeatFullStub(void) { __asm {
	mov al, [ebp + 0x1cc]
	mov cl, [ebp + 0x1c8]
	cmp cl, al
	jne done
	pushad
	push ebp
	call SeatFreedC
	add esp, 4
	test al, al
	popad
	done: ret } }
// SeekCar's STATUS_ABANDONED case at 0x4D45B3 (`mov di,[ebx+0x2e8]`): a mirror driver is jacked, the rest of SeekCar skipped
static __declspec(naked) void AbandonedStub(void) { __asm {
	mov di, [ebx + 0x2e8]
	pushad
	push ebp
	push ebx
	call JackC
	add esp, 8
	mov [esp + 28], eax
	popad
	test al, al
	jnz jack
	ret
	jack: push ebp
	mov ecx, ebx
	mov eax, FN_CPed_SetCarJack	// CPed::SetCarJack
	call eax
	add esp, 4
	mov eax, SITE_unnamed_4D43A0_plus27E	// in 0x4D43A0+0x27E (an unnamed function a table points to)
	jmp eax } }
typedef bool (__thiscall *NearDoorFn)(CPed *, CVehicle *, CVector &);
static NearDoorFn nearDoor;
static bool __fastcall NearDoorHook(CPed *p, void *, CVehicle *v, CVector &pos)
{
	bool ok = nearDoor(p, v, pos);
	int fell = 0;
	if(!ok && (p == FindPlayerPed() || CCoop::IsMirrorPed(p)) && CCoop::IsLinked()){
		int doors = ((CVehicleModelInfo *)CModelInfo::GetModelInfo(v->GetModelIndex()))->m_numDoors;
		int door = !v->pPassengers[0] ? CAR_DOOR_RF : doors == 4 && !v->pPassengers[1] ? CAR_DOOR_LR
			: doors == 4 && !v->pPassengers[2] ? CAR_DOOR_RR : 0;
		if(door){
			p->m_vehDoor = door;
			pos = CPed::GetPositionToOpenCarDoor(v, door);
			fell = door;
			ok = true;
		}
	}
	if(p == FindPlayerPed() && CCoop::IsLinked()){	// always on, once a second: why a player stands at a car (passenger_with_host_npc2)
		static uint32 said;
		uint32 now = CTimer::GetTimeInMilliseconds();
		if(!said || (int32)(now - said) > 1000){
			said = now;
			uint8 *b = (uint8 *)p;
			printf("[COOP] passenger door for the player: %s door %d%s, to %.1f %.1f from %.1f %.1f, blocked %d, stay %02x, getting in %02x out %02x, seats %d/%d\n",
				ok ? "found" : "none", p->m_vehDoor, fell ? " (first free seat)" : "", pos.x, pos.y, p->GetPosition().x, p->GetPosition().y,
				b[0x155] >> 7, b[0x158], ((uint8 *)v)[0x1ca], ((uint8 *)v)[0x1cb], v->m_nNumPassengers, v->m_nNumMaxPassengers);
		}
	}
	return ok;
}

// a linked player seeking a passenger seat walks round the car it bumps into, as one seeking the driver's (CPed::ProcessControl's vehicle
// collision: the exe's test at 0x4C945F takes GOTO_AREA_ON_FOOT, ENTER_CAR_AS_DRIVER and RUN_TO_AREA only, objective in eax, ped in ebx;
// the guest stood at the far side of 8-Ball's Kuruma for good, passenger_with_host_npc2)
static bool __cdecl LinkedC(void) { return CCoop::IsLinked(); }
// CWorld::ClearCarsFromArea's CanBeDeleted call (0x4B51DC): not the car the guest gets into or out of (its avatar does no engine entry, so
// the car looked empty; CLEAR_AREA call CCoop::GuestKeepsCar)
typedef bool (__thiscall *VehBoolFn)(CVehicle *);
static VehBoolFn canBeDeleted;
static bool __fastcall ClearCanDelete(CVehicle *v) { return canBeDeleted(v) && !CCoop::GuestKeepsCar(v); }

// CPed::SetCarJack's "may this ped jack" test (0x4E033D is its give-up exit): a script ped sent to drive the mission car the guest drives
// pulls the guest out (CCoop::ScriptPedJacksAvatar; it stood at the door for ever). esi the ped, ebx the car, ebp the seated
static bool __cdecl
ScriptJackC(CPed *jacker, CVehicle *v, CPed *inSeat)
{
	return CCoop::ScriptPedJacksAvatar(jacker, v, inSeat);
}
static __declspec(naked) void ScriptJackStub(void) { __asm {
	pushad
	push ebp
	push ebx
	push esi
	call ScriptJackC
	add esp, 12
	test al, al
	popad
	jnz yes
	pop eax
	add esp, 8
	pop ebp
	pop edi
	jmp eax
yes:	add esp, 4
	mov eax, SITE_CPed_SetCarJack_plus127	// in CPed::SetCarJack (0x4E0220)+0x127
	jmp eax } }

// CPed::ProcessObjective's ENTER_CAR_AS_DRIVER: a driver of the ped's own type makes it a passenger (0x4D9E14 reads the driver's type, edx
// the driver, eax the ped's): the avatar is a civilian by type only, so a civilian script ped sent to drive the car the guest drives sat in
// the back instead of pulling the guest out (!CCoop::IsProxy; iii_script_driver_ped_jacks_guest)
static bool __cdecl ProxyC(CPed *p) { return CCoop::IsProxy(p); }
static __declspec(naked) void DriverTypeStub(void) { __asm {
	pushad
	push edx
	call ProxyC
	add esp, 4
	test al, al
	popad
	mov edi, [edx+0x32C]
	jz done
	mov edi, eax
	not edi
done:	ret } }

static __declspec(naked) void WalkRoundStub(void) { __asm {
	cmp eax, 0xF
	je yes
	cmp eax, 0xE
	jne no
	pushad
	call LinkedC
	test al, al
	popad
	jz no
yes:	add esp, 4
	push SITE_CPed_ProcessControl_plusB68	// in CPed::ProcessControl (0x4C8910)+0xB68
no:	ret } }

// --- a road block is manned for the player it stands near (CCarCtrl::RemoveDistantCars): the AI's player is swapped in before the exe
// reads the player's centre (call at 0x418390, car in ebx) and out at the loop's tail (0x418402); the exe's call of GenerateRoadBlockCopsForCar
// (0x4183EC) is followed by the log line
static void __cdecl AiBeginC(CVehicle *v) { CCoop::AiBegin(v); }
static void __cdecl AiEndC(void) { CCoop::AiEnd(); }
static __declspec(naked) void RoadCentreStub(void) { __asm {
	push ebx
	call AiBeginC
	add esp, 4
	mov eax, FN_FindPlayerCentreOfWorld	// FindPlayerCentreOfWorld
	jmp eax } }
static __declspec(naked) void RoadTailStub(void) { __asm {
	call AiEndC
	sub dword ptr [esp + 8], 0x5A8
	ret } }
typedef void (__cdecl *ManFn)(CVehicle *, int, int);
static ManFn manCops;
static void __cdecl
ManCops(CVehicle *v, int type, int node)
{
	manCops(v, type, node);
	CCoop::LawCarMade("road block manned, car", v);
}

// --- a boat's guns fire a pair (CVehicle::DoFixedMachineGuns, after the shot sound): the other game draws it. The sound call at 0x564619
// is followed by the hook, the boat in ebx
static uintptr_t boatSound;
static void *boatRet;
static void __cdecl BoatFiredC(CVehicle *v) { CCoop::BoatGunFired(v); }
static __declspec(naked) void BoatSoundStub(void) { __asm {
	pop eax
	mov dword ptr [boatRet], eax
	call dword ptr [boatSound]
	pushad
	push ebx
	call BoatFiredC
	add esp, 4
	popad
	jmp dword ptr [boatRet] } }

// a damaged boat's fire and blow-up: CBoat::ProcessControl (0x53EF10) takes them only within 200 m of the camera, measured from
// `mov ebx,0x6FAD2C` (TheCamera's position) at 0x53F65F; GameBoatBurnFrom picks the nearer of the two players' cameras. The x87 stack
// holds the three fldz of 0x53F621 there: dropped around the call, pushed again
const CVector *GameBoatBurnFrom(CVehicle *boat);	// coop_game.cpp
static __declspec(naked) void BoatBurnStub(void) { __asm {
	fstp st(0)
	fstp st(0)
	fstp st(0)
	pushad
	push ebp
	call GameBoatBurnFrom
	add esp, 4
	mov [esp + 16], eax	// pushad's ebx
	popad
	lea edi, [ebp + 0x34]
	fldz
	fldz
	fldz
	ret } }
// an abandoned boat over 150 m from CPlayerInfo::GetPos (called at 0x53F40A, the result into [esp+4]) is held still and skips the rest of
// CBoat::ProcessControl (fire, sinking); GameBoatParkFrom picks the nearer of the two players' places
const CVector *GameBoatParkFrom(CVehicle *boat, const CVector *mine);	// coop_game.cpp
static CVector *__cdecl
BoatParkFrom(void *info, CVector *out, CVehicle *boat)
{
	((CVector *(__thiscall *)(void *, CVector *))FN_CPlayerInfo_GetPos)(info, out);
	const CVector *from = GameBoatParkFrom(boat, out);
	if(from != out) *out = *from;
	return out;
}
static __declspec(naked) void BoatParkStub(void) { __asm {
	push ebp
	push dword ptr [esp + 8]
	push ecx
	call BoatParkFrom
	add esp, 12
	ret 4 } }
// --- boats entered as a passenger (CPlayerInfo::Process). The exe's SeekBoatPosition call at 0x4A0339 (on a boat's deck, ped = *ebx) and its
// "someone drives it: do nothing" test at 0x4A05B4 (the enter key beside a boat, boat in eax) board a boat its driver holds as its passenger
typedef void (__thiscall *SeekBoatFn)(CPed *, CVehicle *);
static SeekBoatFn seekBoat;
static void __fastcall
SeekBoatHook(CPed *p, void *, CVehicle *boat)
{
	if(!CCoop::BoardBoatAsPassenger(p, boat)) seekBoat(p, boat);
}
static void __cdecl BoardC(CPed *p, CVehicle *boat) { CCoop::BoardBoatAsPassenger(p, boat); }
static __declspec(naked) void BoatDriverStub(void) { __asm {
	cmp dword ptr [eax + 0x1a4], 0
	je free
	push eax
	push dword ptr [ebx]
	call BoardC
	add esp, 12
	mov eax, SITE_CPlayerInfo_Process_plus8AC	// in CPlayerInfo::Process (0x49FD30)+0x8AC
	jmp eax
	free: ret } }

// --- an arrest of the guest's avatar is the stand-in's (CCopPed::SetArrestPlayer / ArrestPlayer). SetArrestPlayer (0x4C2B00) is told the
// stand-in; ArrestPlayer reads the seek target at 0x4C2CA3 (`mov esi,[ebx+0x30C]`, cop in ebx)
typedef void (__thiscall *ArrestFn)(CCopPed *, CPed *);
static ArrestFn arrestOrig;
static void __fastcall SetArrestHook(CCopPed *c, void *, CPed *p) { arrestOrig(c, CCoop::ArrestTarget(p)); }
static CPed *__cdecl ArrestC(CPed *p) { return CCoop::ArrestTarget(p); }
static __declspec(naked) void SeekTargetStub(void) { __asm {
	push ecx
	push edx
	push dword ptr [ebx + 0x30c]
	call ArrestC
	add esp, 4
	mov esi, eax
	pop edx
	pop ecx
	ret } }

// --- what a vehicle's driver sits like (an inline of the original, CVehicle::GetDriverAnim)
AnimationId CVehicle::GetDriverAnim(void)
{
	return IsCar() && bLowVehicle ? ANIM_STD_CAR_SIT_LO : IsBoat() && GetModelIndex() != MI_SPEEDER ? ANIM_STD_BOAT_DRIVE
		: ANIM_STD_CAR_SIT;
}

// --- the two Cesna missions for the guest, who runs no script (CPlane::CoopState/CoopApply). The exe's: CesnaMissionStatus/StartTime
// 0x64CFE8/EC, DropOff 0x64CFF0/F4, the planes 0x8F5F80 (drug run) and 0x8E2A38 (drop-off); CPlane +0x294 m_nFrameWhenHit, +0x298 m_bHasBeenHit
static int32 *CesnaVars(void) { return (int32 *)ADDR_CesnaMissionStatus; }	// status, start, drop-off status, drop-off start
void CPlane::CoopState(int32 *out) { memcpy(out, CesnaVars(), 16); }
void CPlane::CoopApply(const int32 *in)
{
	// the host's values this game's planes were last set to: they live on in this game across a relink
	static int32 last[4];
	for(int k = 0; k < 2; k++){
		int32 status = in[k * 2], start = in[k * 2 + 1];
		if(status == last[k * 2] && start == last[k * 2 + 1]) continue;
		last[k * 2] = status;
		last[k * 2 + 1] = start;
		// 0x8E2A38 pDropOffCesna; 0x8F5F80 pDrugRunCesna
		int32 *mv = CesnaVars() + k * 2;
		CPlane *&plane = *(CPlane **)(k ? EXE_AT(0x8E2A38) : EXE_AT(0x8F5F80));
		printf("[COOP] %s plane: host status %d\n", k ? "drop-off" : "drug", (int)status);
		if(status == 1){	// flying
			// CPlane::CreateDropOffCesna
			if(k) ((void (__cdecl *)(void))FN_CPlane_CreateDropOffCesna)();
			else CreateIncomingCesna();
			mv[1] = start;
		}else if(status == 2){	// destroyed: it blows up here too, and sets the status itself when it is done
			if(plane){
				uint8_t *b = (uint8_t *)plane;
				if(!b[0x298]){
					b[0x298] = 1;
					*(uint32 *)(b + 0x294) = CTimer::GetFrameCounter();
				}
			}
			else mv[0] = status;
		}else{
			if(plane){
				CWorld::Remove(plane);
				delete plane;
				plane = nil;
			}
			mv[0] = status;
		}
	}
}

// ---- garages: none run on the guest; on the host each one's update is the guest's when the guest is its customer (the call in
// CGarages::Update's loop), its messages then go to the guest, a respray tells the guest to fix its own copy of its car (the Fix call
// of the respray), and a hideout does not store the car the guest sits in (it is a mission car for the length of the call)
typedef void (__thiscall *GarFn)(CGarage *);
static GarFn garUpdate, garFix;
static void __fastcall GarageUpd(CGarage *g, void *)
{
	if(CCoop::IsGuest()){	// co-op calls GarageCameras after the loop: here at the loop's first garage of the frame (the guest runs none)
		static uint32 frame;
		if(frame != CTimer::GetFrameCounter()){
			frame = CTimer::GetFrameCounter();
			GameGarageCameras();
		}
		return;
	}
	// CGarages::aGarages
	bool forGuest = CCoop::GarageBegin(g - (CGarage *)ADDR_CGarages_aGarages, (g->m_fX1 + g->m_fX2) / 2.0f, (g->m_fY1 + g->m_fY2) / 2.0f);
	int was = g->m_eGarageState, model = g->m_pTarget ? g->m_pTarget->GetModelIndex() : -1;
	garUpdate(g);
	// GARAGE_COLLECTCARS_1..3, GS_CLOSING -> GS_FULLYCLOSED with its car
	if(g->m_eGarageType >= 8 && g->m_eGarageType <= 10 && was == 2 && g->m_eGarageState == 0 && model >= 0)
		printf("[COOP] import garage type %d took model %d\n", g->m_eGarageType, model);	// always on
	// co-op: the check in the update was the guest's; the host's own player gets its own too
	if(forGuest){
		CCoop::GarageEnd();
		g->UpdateCamera();
	}
}
extern int cutOnlyFor;	// coop_script.cpp
static void
GuestCarFixed(CVehicle *v)
{
	if(!CCoop::IsGuestCar(v)) return;
	cutOnlyFor = CoopMultiCur() + 1;
	CCoop::CutEvent(CUT_CAR_FIXED);
	cutOnlyFor = 0;
}
static void __fastcall
GarageFix(CVehicle *v, void *)
{
	garFix((CGarage *)v);
	GuestCarFixed(v);
}
typedef void (__cdecl *GarMsgFn)(const char *, int16, uint16, int16);
static GarMsgFn garMsg;
static bool bombForGuest;	// the guest's car-gun press armed this bomb: its GA_12 line is the guest's (CAutomobile::ProcessControl)
static void __cdecl GarageMsg(const char *text, int16 n1, uint16 time, int16 n2)
{
	if(bombForGuest){
		bombForGuest = false;
		CCoop::TextToGuest(text, time);
		return;
	}
	if(!CCoop::GarageMessage(text, n1, time, n2)) garMsg(text, n1, time, n2);
}
// --- a car bomb armed by the car gun (CAutomobile::ProcessControl). The host's copy of the guest's car is "the player's" under the AI swap:
// the host's own press does not arm its bomb; the guest's press (CarGunPressed, counted in its packet) does, the blast is its stand-in's,
// and the guest reads GA_12. At 0x533384 `call CPad::CarGunJustDown` (pad in ecx, car in ebp); FindPlayerPed for m_pBlowUpEntity at 0x5333B6
static bool __cdecl CarGunC(CPad *pad, CVehicle *car)
{
	bombForGuest = false;
	if(CCoop::GuestCarGun(car)){
		bombForGuest = true;
		printf("[COOP] timed bomb armed by the guest: the blast is its stand-in's\n");
		return true;
	}
	if(CCoop::IsGuestCar(car) || !(pad->*AsiFn<bool (CPad::*)(void)>(FN_CPad_CarGunJustDown))()) return false;	// CPad::CarGunJustDown
	CCoop::CarGunPressed();
	return true;
}
static __declspec(naked) void CarGunStub(void) { __asm {
	push ebp
	push ecx
	call CarGunC
	add esp, 8
	ret } }
static CPed *__cdecl
BlowUpPed(void)
{
	return bombForGuest && CCoop::GuestStandIn() ? (CPed *)CCoop::GuestStandIn() : (CPed *)FindPlayerPed();
}
typedef void (__thiscall *StoreFn)(CGarage *, void *, int32);
static StoreFn garStore;
static void __fastcall GarageStore(CGarage *g, void *, void *cars, int32 max)
{
	CVehicle *gc = nil;
	uint8 was = 0;
	for(int i = CPools::GetVehiclePool()->GetSize(); i--;){
		CVehicle *v = CPools::GetVehiclePool()->GetSlot(i);
		if(v && CCoop::IsGuestCar(v)){
			gc = v;
			break;
		}
	}
	if(gc && gc->VehicleCreatedBy != MISSION_VEHICLE){
		was = gc->VehicleCreatedBy;
		gc->VehicleCreatedBy = MISSION_VEHICLE;
	} else gc = nil;
	garStore(g, cars, max);
	if(gc) gc->VehicleCreatedBy = was;
}
// the guest's own entry into a mirror car (co-op's door-flag and seat-search changes): part of the core feature (game.cpp)
void
GameCoreVehHooks(void)
{
	doorClose = (DoorFn)patch::Hook(FN_CPed_PedAnimDoorCloseCB, DoorCloseHook, 7);	// CPed::PedAnimDoorCloseCB
	nearDoor = (NearDoorFn)patch::Hook(FN_CPed_GetNearestPassengerDoor, NearDoorHook, 7);	// CPed::GetNearestPassengerDoor
	patch::CallAt(SITE_WalkRoundStub_call, WalkRoundStub, "\x83\xF8\x0F\x74\x09", 5);	// in CPed::ProcessControl (0x4C8910)+0xB5A
	// 0x4E09C2 in CPed::SetEnterCar (0x4E0920)+0xA2; 0x4E09CD in CPed::SetEnterCar (0x4E0920)+0xAD
	patch::CallAt(SITE_GettingInStub_call, GettingInStub, "\x0F\xB6\x85\xCA\x01\x00\x00\x21\xF0", 9);
	patch::CallAt(SITE_GettingOutStub_call, GettingOutStub, "\x0F\xB6\x85\xCB\x01\x00\x00\x21\xF0", 9);
	// in 0x4D43A0+0xBC (an unnamed function a table points to)
	patch::CallAt(SITE_BlockedStub_call, BlockedStub, "\x8A\x83\x55\x01\x00\x00\xC0\xE8\x07\x84\xC0", 11);
	// in CPed::SeekCar (0x4D3F90)+0x111
	patch::CallAt(SITE_SeatFullStub_call, SeatFullStub, "\x8A\x85\xCC\x01\x00\x00\x8A\x8D\xC8\x01\x00\x00\x38\xC1", 14);
	patch::CallAt(SITE_AbandonedStub_call, AbandonedStub, "\x66\x8B\xBB\xE8\x02\x00\x00", 7);	// in 0x4D43A0+0x213 (an unnamed function a table points to)
}

// the audit line co-op prints in CCarCtrl::SlowCarDownForPedsSectorList (0x419300): the host's copy of the guest's car honking at a ped,
// what the danger scan sees of it (horn_peds_guest)
extern bool coopAudit;
typedef void (__cdecl *ScanFn)(CVehicle *);
static ScanFn scanDanger;
// CAutomobile::ProcessControl's ped danger scan (0x534B14) comes after its horn code read the blank pad: the guest's horn goes on first
// (peds flee it)
static void __cdecl ScanDangerHook(CVehicle *v)
{
	CCoop::GuestHornState(v);
	if(coopAudit && CCoop::IsGuestCar(v)){
		static uint32 said;
		uint32 now = CTimer::GetTimeInMilliseconds();
		if(!said || (int32)(now - said) > 2000){
			said = now;
			printf("[COOP] AUDIT danger scan of the guest car copy: horn %d, status %d\n", (int)v->m_nCarHornTimer, (int)v->GetStatus());
		}
	}
	scanDanger(v);
}
typedef void (__cdecl *SlowPedsFn)(void *, CVehicle *, float, float, float, float, float *, float);
static SlowPedsFn slowPeds;
static void __cdecl
SlowPedsHook(void *lst, CVehicle *v, float x0, float y0, float x1, float y1, float *speed, float cur)
{
	if(coopAudit && v->m_nCarHornTimer && CCoop::IsGuestCar(v)){
		static uint32 said;
		static int saidPed = -1;
		for(void **node = *(void ***)lst; node; node = (void **)node[2]){	// CPtrNode: item, prev, next
			CPed *p = (CPed *)node[0];
			CVector to = p->GetPosition() - v->GetPosition();
			int pid = CPools::GetPedPool()->GetJustIndex_NoFreeAssert(p);
			uint32 now = CTimer::GetTimeInMilliseconds();
			if(pid != saidPed || (int32)(now - said) > 1000){
				said = now;
				saidPed = pid;
				printf("[COOP] horn scan: guest car copy vs ped %d: ahead %.1f m, aside %.1f m, ped state %d\n",
					pid, DotProduct(v->GetForward(), to), fabsf(DotProduct(v->GetRight(), to)), (int)p->m_nPedState);
			}
		}
	}
	slowPeds(lst, v, x0, y0, x1, y1, speed, cur);
}

// a guest's mirror keeps the host's steering (its front wheels, its driver's lean): CAutomobile::ProcessControl zeroes an unmanned car's
// m_fSteerAngle (+0x1E8) at 0x531B98 (`mov [ebp+0x1E8], 0`, car in ebp); co-op skips it for mirrors
static void __cdecl SteerZeroC(CVehicle *v) { if(!CCoop::IsMirror(v)) v->m_fSteerAngle = 0.0f; }
static __declspec(naked) void SteerZeroStub(void) { __asm {
	pushad
	push ebp
	call SteerZeroC
	add esp, 4
	popad
	ret } }

// --- a car the guest sees or stands near stays (CCarCtrl::PossiblyRemoveVehicle 0x418430 reads the nearer player's centre and counts
// the guest's screen as on screen; without it the guest's own police and street cars were removed the moment they were made).
// The car is kept while the function runs; its player centre call (0x4184B8) and its three on-screen calls (0x418504, 0x4185D9, 0x41865C) ask both players.
typedef void (__cdecl *RemoveFn)(CVehicle *);
static RemoveFn removeOrig;
static CVehicle *removeVeh;
static void __cdecl
RemoveHook(CVehicle *v)
{
	removeVeh = v;
	removeOrig(v);
	removeVeh = nil;
}
typedef bool (__thiscall *OnScrFn)(CEntity *);
static OnScrFn onScreen;
// host: inside either camera (false unlinked)
static bool __fastcall
OnScreenEither(CEntity *e)
{
	return onScreen(e) || CCoop::OnGuestScreen(e, true);
}
// host, linked: nothing is removed out of view near a player. The exe drops a car out of view past 50 m (a parked-still car past 25 m, a
// wreck past 7.5 m), a ped past 25 m: a player turning fast saw the street behind it empty. Linked, these calls answer "in view", so only
// the in-view distance from the nearer player (cars 130 m x GenerationDistMultiplier, peds 51-65 m) removes; the street's caps (hooks.cpp)
// count what is kept out of view only up to twice the game's
static bool __fastcall
KeptNearPlayer(CEntity *e)
{
	return CCoop::IsHostLinked() || onScreen(e);
}
typedef CVector *(__cdecl *RemCentreFn)(int);
static RemCentreFn removeCentre;
static CVector removeNear;
static CVector *__cdecl RemoveCentre(int idx)
{
	CVector *c = removeCentre(idx);
	if(!removeVeh) return c;
	removeNear = CCoop::NearestPlayer(removeVeh->GetPosition(), *c);
	return &removeNear;
}

// --- the people around the guest (CPopulation::ManagePopulation): removing is the normal pass's (returns on PassPos), which knows
// both players: a ped is far by the nearer player (centre at [esp+0x34], from the call at 0x4F3BBE; the ped loop's `lea ebp,[ebx+0x34]; fldz`
// at 0x4F3F27, ped in ebx) and on screen in either camera (0x4F3FC9, 0x4F4351); the call in CPopulation::Update is at 0x4F39B0
static void (__cdecl *managePop)(void);
static void __cdecl
ManagePop(void)
{
	CVector at;
	if(!CCoop::PassPos(&at)) managePop();
}
static RemCentreFn manageCentre;
static CVector manageFrom;
static CVector *__cdecl
ManageCentre(int id)
{
	CVector *c = manageCentre(id);
	manageFrom = *c;
	return c;
}
static void __cdecl
ManageNearC(CPed *p, float *centre)
{
	CVector n = CCoop::NearestPlayer(p->GetPosition(), manageFrom);
	centre[0] = n.x;
	centre[1] = n.y;
	centre[2] = n.z;
}
static __declspec(naked) void ManageNearStub(void) { __asm {
	pushad
	lea eax, [esp + 0x34 + 0x24]
	push eax
	push ebx
	call ManageNearC
	add esp, 8
	popad
	lea ebp, [ebx + 0x34]
	fldz
	ret } }

// --- RC cars (split in two as in Vice City): the exe's CRemote::GivePlayerRemoteControlledCar (0x435C30) has both halves
// in line; the host makes a second car for the guest (MakeRemoteCar, CCoop::RcGive), which the guest drives as its own (PutPlayerInRemoteCar)
CAutomobile *CRemote::MakeRemoteCar(float x, float y, float z, float rot, uint16 model)
{
	CAutomobile *car = new CAutomobile(model, MISSION_VEHICLE);
	car->bIsLocked = true;
	bool found;
	z = car->GetDistanceFromCentreOfMassToBaseOfModel() + CWorld::FindGroundZFor3DCoord(x, y, z + 2.0f, &found);
	car->GetMatrix().SetRotateZOnly(rot);
	car->SetPosition(CVector(x, y, z));
	car->SetStatus(STATUS_PLAYER_REMOTE);
	CCarCtrl::JoinCarWithRoadSystem(car);
	uint8 *ap = (uint8 *)&car->AutoPilot;
	// m_nCarMission MISSION_NONE, m_nTempAction TEMPACT_NONE, m_nDrivingStyle DRIVINGSTYLE_STOP_FOR_CARS
	ap[0x2E] = 0;
	ap[0x2F] = 0;
	ap[0x2D] = 0;
	car->AutoPilot.m_nCruiseSpeed = 9;
	car->AutoPilot.m_fMaxTrafficSpeed = 9.0f;
	ap[0x2C] = ap[0x2B] = 0;	// m_nNextLane, m_nCurrentLane
	car->bEngineOn = true;
	CWorld::Add(car);
	return car;
}
void CRemote::PutPlayerInRemoteCar(CAutomobile *car)
{
	if(FindPlayerVehicle()) FindPlayerVehicle()->SetStatus(STATUS_PLAYER_DISABLED);
	CPlayerInfo &pl = CWorld::Players[CWorld::PlayerInFocus];
	pl.m_pRemoteVehicle = car;
	car->RegisterReference((CEntity **)&pl.m_pRemoteVehicle);
	TheCamera.TakeControl(car, 3, 1, 1);	// MODE_BEHINDCAR, INTERPOLATION, CAMCONTROL_SCRIPT (as the exe's own call)
}
static void (__cdecl *rcGive)(float, float, float, float, uint16);
static void __cdecl RcGiveHook(float x, float y, float z, float rot, uint16 model)
{
	rcGive(x, y, z, rot, model);
	CAutomobile *car = (CAutomobile *)CWorld::Players[CWorld::PlayerInFocus].m_pRemoteVehicle;
	if(car) CCoop::RcGive(car);
}
// CRemote::TakeRemoteControlledCarFromPlayer (0x435DA0): the guest's RC car is its copy of a host car (no mission car in this game's
// counts) and goes when the host removes the car it copies (the counts only for a mission car, no removal on the guest)
static void (__cdecl *rcTake)(void);
static void __cdecl RcTakeHook(void)
{
	CVehicle *v = CWorld::Players[CWorld::PlayerInFocus].m_pRemoteVehicle;
	if(!v){
		rcTake();
		return;
	}
	// 0x8F1B54 CCarCtrl::NumMissionCars; 0x943118 CCarCtrl::NumRandomCars
	int32 &missionCars = *(int32 *)EXE_AT(0x8F1B54), &randomCars = *(int32 *)EXE_AT(0x943118);
	int32 m = missionCars, r = randomCars;
	uint8 by = v->VehicleCreatedBy;
	rcTake();
	if(by != MISSION_VEHICLE){
		missionCars = m;
		randomCars = r;
		v->VehicleCreatedBy = by;
	}
	if(CCoop::IsGuest()) v->bRemoveFromWorld = false;
}

// --- shared cheats: a cheat either player types on the keyboard runs in both games (CCoop::CheatTyped sends what was typed,
// CPad::CoopReplayCheat runs it here). A look is the typer's own, the money cheat pays the one wallet once, the tank is the host's, made
// beside whoever typed it, and the host's blow-up-cars spares what the guest's game simulates. CPad::AddToPCCheatString 0x492450,
// KeyBoardCheatString 0x885B90 (20, newest first; the exe blanks nothing on a match: the hook compares the list itself)
static const char *const pcCheats[] = { "SNUGSNUGSNUG", "NAMHCIRAEREWIFI", "TIEHDNUSEG", "ESAELPECILOPEROM", "ESAELPECILOPON", "KNATASUEVIG",
	"GNABGNABGNAB", "PUGNISSERDEKILI", "DAAAMGNIOGLLASTI", "EMSEKILYDOBON", "LLAROFSNOPAEW", "UOYNEHWSEILFEMIT", "GNIROOOOOB", "ESIOTRUT",
	"ESIOTROT", "EMROFRECNACNIKS", "DNALTOCSEKILI", "DNALTOCSEVOLI", "PUOSAEP", "REHTAEWDAM", "SLEEHWFOTESECINA", "BBYTTIHCYTTIHC",
	"DAMEKILSRENROC", "TAEHCSBMILYTSAN" };	// reversed, as the buffer holds them
// a look (ILIKEDRESSINGUP); the money (one wallet: paid once)
static const char *const ownCheats[] = { "PUGNISSERDEKILI", "NAMHCIRAEREWIFI" };
typedef void (__thiscall *CheatFn)(void *, char);
static CheatFn pcCheat;
static void __fastcall PcCheatHook(void *pad, void *, char c)
{
	if(CCoop::NameTyping() || CCoop::SettingsTyping()) return;	// a player name with a cheat in it is no cheat
	char *kb = (char *)EXE_AT(0x885B90);	// CPad::KeyBoardCheatString
	static bool chatted;	// style-ok: function-static, a chat line was typed since the last letter here
	if(CCoop::ChatOpen()){	// a chat line is text (GameLineCheat runs what is not)
		chatted = true;
		return;
	}
	if(chatted) memset(kb, ' ', 19);	// letters from before the line complete nothing after it
	chatted = false;
	char typed[30];
	memset(typed, 0, sizeof(typed));
	typed[0] = c;
	memcpy(typed + 1, kb, 19);
	pcCheat(pad, c);
	for(const char *ch : pcCheats) if(!strncmp(ch, typed, strlen(ch))){
		CCoop::CheatTyped(typed);
		break;
	}
}
bool
GameLineCheat(const char *line)
{
	char *kb = (char *)EXE_AT(0x885B90);	// CPad::KeyBoardCheatString as it was when the chat opened: newest first, the chat's key in front
	char typed[30] = "";	// and the line's letters in front of those
	int len = (int)strlen(line);
	if(len >= 19) return false;
	for(int i = 0; i < len; i++) typed[i] = line[len - 1 - i] & ~0x20;	// capitals
	memcpy(typed + len, kb, 20 - len);
	for(const char *ch : pcCheats){
		int n = (int)strlen(ch);
		if(n <= len || strncmp(ch, typed, n)) continue;	// all of it in the line: that is text
		memcpy(kb, typed + 1, 19);
		pcCheat(CPad::GetPad(0), typed[0]);
		CCoop::CheatTyped(typed);
		return true;
	}
	return false;
}
void
CPad::CoopReplayCheat(const char *typed, bool buttons)
{
	if(buttons){
		printf("[COOP] the other player's controller cheat is not run here\n");
		return;
	}
	for(const char *own : ownCheats)
		if(!strncmp(own, typed, strlen(own))){
			printf("[COOP] the other player's cheat %s is its own\n", own);
			return;
		}
	char *kb = (char *)EXE_AT(0x885B90);	// CPad::KeyBoardCheatString
	memcpy(kb, typed + 1, 19);
	kb[19] = 0;
	pcCheat(CPad::GetPad(0), typed[0]);
}
typedef void (__cdecl *VoidFnC)(void);
static VoidFnC tankCheat;
static void __cdecl TankCheatHook(void)
{
	if(CCoop::IsGuest()){	// the world is the host's: the host's game makes the tank, beside whoever typed it
		// CHud::SetHelpMessage(TheText.Get)
		((void (__cdecl *)(wchar *, bool))FN_CHud_SetHelpMessage)(
		((wchar *(__thiscall *)(void *, const char *))FN_CText_Get)((void *)EXE_AT(0x941520), "CHEAT1"),
			true);
		return;
	}
	tankCheat();
}
typedef CVector *(__cdecl *CheatCoorsFn)(CVector *);
static CheatCoorsFn cheatPlayerCoors;
static CVector *__cdecl
CheatCoors(CVector *out)
{
	cheatPlayerCoors(out);
	*out = CCoop::CheatSpot(*out);
	return out;
}
static bool __cdecl SparesCar(CVehicle *v) { return CCoop::CheatSparesCar(v); }
static __declspec(naked) void BlowUpStub(void) { __asm {	// at 0x49108F `mov edi,[ecx]; push 0; call [edi+0x74]` (CVehicle::BlowUpCar(nil)), the car in ecx
	pushad
	push ecx
	call SparesCar
	add esp, 4
	test al, al
	popad
	jnz spared
	mov edi, [ecx]
	push 0
	call dword ptr [edi+0x74]
spared:	ret } }

// ---- the shared clock (CCoop::SyncedMs for the traffic lights, trains and planes): both games show the same light phase, the
// same trains and the same Cesnas. Own bodies of the three light functions; the train and plane updates run with the game's clock set
// to the shared one for the length of the call (they read it at several places, and write back what they read)
// PED_LIGHTS_DONT_WALK, _WALK, _WALK_BLINK
static uint8 __cdecl
LightForPeds(void)
{
	uint32 t = CCoop::SyncedMs() % 16384;
	return t < 12000 ? 2 : t < 16384 - 1000 ? 0 : 1;
}
// CAR_LIGHTS_GREEN, _YELLOW, _RED
static uint8 __cdecl
LightForCars1(void)
{
	uint32 t = CCoop::SyncedMs() % 16384;
	return t < 5000 ? 0 : t < 6000 ? 1 : 2;
}
static uint8 __cdecl
LightForCars2(void)
{
	uint32 t = CCoop::SyncedMs() % 16384;
	return t < 6000 ? 2 : t < 11000 ? 0 : t < 12000 ? 1 : 2;
}
typedef void (__cdecl *VoidFn)(void);
static VoidFn trainsOrig, planesOrig;
static void
SharedClock(VoidFn f)
{
	uint32 keep = CTimer::m_snTimeInMilliseconds;
	CTimer::m_snTimeInMilliseconds = CCoop::SyncedMs();
	f();
	CTimer::m_snTimeInMilliseconds = keep;
}
// the El-train runs while the camera is over Portland, or the other player is (the host's camera on another island froze
// the carriage a guest rode alone). The exe tests the camera's position (TheCamera + 0x34, 0x6FAD2C) once at the top of UpdateTrains:
// it reads the other player's for the call
static bool InElTrainBox(const CVector &p) { return p.x > 200.0f && p.x < 1600.0f && p.y > -1000.0f && p.y < 500.0f; }
static void __cdecl
TrainsHook(void)
{
	static bool elByOther;
	CVector &cam = *(CVector *)ADDR_TheCamera_plus34, other;	// TheCamera+0x34, used by CStreaming::Update
	bool otherEl = !InElTrainBox(cam) && CCoop::OtherPlayerAt(&other) && InElTrainBox(other);
	CoopPlace p;
	for(int i = 0; !otherEl && !InElTrainBox(cam) && CoopMultiMany() && i < CoopMultiCount(); i++)
		if(CoopMultiPlace(i, p) && InElTrainBox(p.at)){
			other = p.at;
			otherEl = true;
		}
	if(otherEl != elByOther){
		elByOther = otherEl;
		printf("[COOP] el-train %s for the other player (this camera is off Portland)\n", otherEl ? "runs" : "no longer runs");
	}
	CVector keep = cam;
	if(otherEl) cam = other;
	SharedClock(trainsOrig);
	if(otherEl) cam = keep;
}
static void __cdecl PlanesHook(void) { SharedClock(planesOrig); }

// ---- the adrenaline pill (GameAdrenalineTimeScale): linked, the host alone sets the shared world's time
// scale; the guest's pill tells the host. The exe writes CTimer::ms_fTimeScale with a 10-byte mov at four places: each calls here
// instead (flags and registers kept: a compare before the mov is tested after it)
static void __cdecl
AdrSet(CPlayerPed *p, int on)
{
	if(GameAdrenalineTimeScale(p, on != 0)) *(float *)EXE_AT(0x8F2C20) = on ? 1.0f / 3 : 1.0f;
}
#define ADR_STUB(name, reg, on) static __declspec(naked) void name(void) { __asm { pushfd } __asm { pushad } __asm { push on } __asm { push reg } __asm { call AdrSet } __asm { add esp, 8 } __asm { popad } __asm { popfd } __asm { ret } }
ADR_STUB(AdrOffEbp, ebp, 0)
ADR_STUB(AdrOnEbp, ebp, 1)
ADR_STUB(AdrOffEcx, ecx, 0)
ADR_STUB(AdrOffEbx, ebx, 0)

// ---- the guest's crimes on its own police scanner (CCoop::GuestCrimeReport in CWanted::ReportCrimeNow): the exe's call of
// DMAudio.ReportCrime(type, coors) at 0x4AE3EE, the CWanted in ebx
static void __cdecl ReportCrime(CWanted *w, int type, CVector *pos, void *dm)
{
	// cDMAudio::ReportCrime
	if(!CCoop::GuestCrimeReport(w, type, *pos)) ((void (__thiscall *)(void *, int, CVector *))AsiFn<uintptr_t>(FN_cDMAudio_ReportCrime))(dm, type, pos);
}
static __declspec(naked) void ReportCrimeStub(void)
{
	__asm {
		push ecx
		push dword ptr [esp+12]
		push dword ptr [esp+12]
		push ebx
		call ReportCrime
		add esp, 16
		ret 8
	}
}

// ---- a follower follows the nearer player (CCoop::FollowNearerPlayer before CPed::UpdateFromLeader in ProcessObjective; the
// exe's only call of it is at 0x4D9522)
typedef void (__thiscall *PedFn)(CPed *);
static PedFn fromLeader;
static void __fastcall
FromLeaderHook(CPed *p, void *)
{
	if(p->m_leader) CCoop::FollowNearerPlayer(p);
	fromLeader(p);
}

// ---- a ped sent at the guest's hidden stand-in goes for its avatar (CCoop::AttackTarget in CPed::SetObjective(eObjective, void *));
// the stand-in stands where the guest is but is no body to leave a car for or to shoot at (AM2's gunmen stayed seated)
typedef void (__thiscall *SetObjFn)(CPed *, int, void *);
static SetObjFn setObjOrig;
static void __fastcall SetObjHook(CPed *p, void *, int obj, void *ent)
{
	if(obj == 7 || obj == 8 || obj == 25) ent = CCoop::AttackTarget((CPed *)ent);	// kill on foot, kill any means, guard attack
	setObjOrig(p, obj, ent);
}

// ---- a crane works for the nearer player (CCoop::NearestPlayer in CCrane::Update): its six GetGameCamPosition calls (0x543AFF..
// 0x543BF3, each branch of the two Abs tests; the crane in ebx) see the guest when it is nearer than the host's camera (the guest at the
// emergency-vehicle crane, the crusher)
static CVector craneNear;
static CVector *__cdecl CraneCam(void *crane)
{
	CVector cam = *((CVector *(__thiscall *)(void *))FN_CCamera_GetGameCamPosition)(&TheCamera);	// CCamera::GetGameCamPosition
	CEntity *e = *(CEntity **)crane;
	craneNear = e ? CCoop::NearestPlayer(e->GetPosition(), cam) : cam;
	return &craneNear;
}
static __declspec(naked) void CraneCamStub(void) { __asm { push ebx } __asm { call CraneCam } __asm { add esp, 4 } __asm { ret } }
static void (__cdecl *militaryOrig)(uint32);
// co-op logs this in the function
static void __cdecl
MilitaryHook(uint32 mi)
{
	militaryOrig(mi);
	printf("[COOP] military crane collected model %d (collected mask now %x)\n", mi, *(uint32 *)EXE_AT(0x8F6248));
}

// ---- a chasing car's route (co-op's FIX_PATHFIND_BUG, CCarCtrl::PickNextNodeToChaseCar 0x41C480): the original searches its path to the
// target at height 0, so a target up a hill gets the road below it. A car sent to ram a player on a hill would go to the road far below and never arrive. The
// target's height goes where the exe writes 0 (0x41C639, mov dword [esp+80h], 0).
typedef void (__cdecl *ChaseFn)(CVehicle *, float, float, CVehicle *);
static ChaseFn chaseOrig;
static float chaseZ;
static void __cdecl ChaseHook(CVehicle *v, float x, float y, CVehicle *target)
{
	chaseZ = target ? target->GetPosition().z : FindPlayerCoors().z;	// co-op passes FindPlayerCoors().z or the target car's z
	chaseOrig(v, x, y, target);
}
static __declspec(naked) void ChaseZStub(void) { __asm { push eax
	mov eax, chaseZ
	mov [esp+8+0x80], eax
	pop eax
	ret } }
// ---- a rocket's hit on the drug plane (CPlane::TestRocketCollision 0x54DE90): the exe compares the squared distance with 25, a 5 m reach,
// where co-op has 25 m. The plane flies 45-65 m/s and the guest's rocket blast reaches the host a one-way delay later: 5 m is under 0.1 s of
// flight, so the guest's rockets would miss the plane that co-op brings down. The fcomp at 0x54DF30 reads 625 instead.
static const float rocketReachSqr = 25.0f * 25.0f;
// ---- Pac-Man pills and packages (CPacManPickups): the guest's car picks them up, carries and delivers them too; the exe's Update is run
// again with the guest's stand-in swapped in as the player
typedef void (__cdecl *VoidFn)(void);
static VoidFn pmUpdate, pmReset;
static uint32 (__cdecl *pmQuery)(void);
static void
PmUpdateGuest(const void *)
{
	// 0x95CD6F CPacManPickups::bPMActive; 0x95CC7A CollectGameState
	if(CCoop::IsHostLinked() && (*(bool *)EXE_AT(0x95CD6F) || *(bool *)EXE_AT(0x95CC7A)) && CCoop::SensorSwap(true)){
		pmUpdate();
		CCoop::SensorSwap(false);
	}
}
static void __cdecl
PmUpdateHook(void)
{
	pmUpdate();
	CoopMultiEach(PmUpdateGuest, nil);
}
struct PmCars {	// the players' cars asked so far: two players in one car count once
	CVehicle *car[MULTI_MAX + 1];
	int count;
	uint32 pills;
};
static bool
PmNewCar(PmCars &c)
{
	CVehicle *v = FindPlayerVehicle();
	for(int i = 0; i < c.count; i++) if(c.car[i] == v) return false;
	c.car[c.count++] = v;
	return true;
}
static void
PmQueryGuest(const void *arg)
{
	PmCars &c = **(PmCars *const *)arg;
	if(!CCoop::IsHostLinked() || !CCoop::SensorSwap(true)) return;
	if(FindPlayerVehicle() && PmNewCar(c)) c.pills += pmQuery();
	CCoop::SensorSwap(false);
}
static uint32 __cdecl
PmQueryHook(void)
{
	PmCars c = {}, *at = &c;
	PmNewCar(c);
	c.pills = pmQuery();
	CoopMultiEach(PmQueryGuest, &at);
	return c.pills;
}
static void
PmResetGuest(const void *arg)
{
	PmCars &c = **(PmCars *const *)arg;
	if(!CCoop::IsHostLinked() || !CCoop::SensorSwap(true)) return;
	if(PmNewCar(c)) pmReset();
	CCoop::SensorSwap(false);
}
static void __cdecl
PmResetHook(void)
{
	PmCars c = {}, *at = &c;
	PmNewCar(c);
	pmReset();
	CoopMultiEach(PmResetGuest, &at);
}

// ---- mines: on the guest a mine its copy of a car touches does not explode; the host's does and its blast comes over
// (two explosions otherwise). CPickup::Update tests its explode flag at 0x4309D1 (cmp byte [esp+0Ch], 0; the pickup in esi)
static bool __cdecl MineGuest(char *pickup)
{
	if(!CCoop::IsGuest()) return true;
	static uint32 said;
	CVector *pos = (CVector *)(*(char **)(pickup + 4) + 0x34);
	if(!said || (int32)(CTimer::GetTimeInMilliseconds() - said) > 2000){
		said = CTimer::GetTimeInMilliseconds();
		printf("[COOP] mine at %.0f %.0f touched here: the host's explodes, not this copy\n", pos->x, pos->y);
	}
	return false;
}
static __declspec(naked) void MineStub(void)
{
	__asm {
		cmp byte ptr [esp+0x10], 0
		je done
		push eax
		push ecx
		push edx
		push esi
		call MineGuest
		add esp, 4
		test al, al
		jnz keep
		mov byte ptr [esp+0x1C], 0
	keep:
		pop edx
		pop ecx
		pop eax
	done:
		cmp byte ptr [esp+0x10], 0
		ret
	}
}

// ---- the remote-bomb shop with the guest as its customer (CGarage::Update): the bomb is rigged to its stand-in and the detonator
// goes to the guest's own game; the exe's CGarages::GivePlayerDetonator call at 0x422E68 gave it to the stand-in
static void __cdecl DetonatorHook(void)
{
	if(CCoop::GuestStandIn() && FindPlayerPed() == (CPed *)CCoop::GuestStandIn()){
		CCoop::CutEvent(CUT_GIVE_WEAPON, WEAPONTYPE_DETONATOR, 1);
		printf("[COOP] bomb shop: remote bomb fitted in the guest's car %d, detonator sent to the guest\n",
			FindPlayerVehicle() ? CPools::GetVehiclePool()->GetIndex(FindPlayerVehicle()) : -1);
		// the help box that follows goes out tagged as the customer's
		printf("[COOP] bomb shop: help text for the guest (audience %d)\n", CCoop::TextFor());
		return;
	}
	((void (__cdecl *)(void))AsiFn<uintptr_t>(FN_CGarages_GivePlayerDetonator))();	// CGarages::GivePlayerDetonator
}

// ---- the searchlight of a mirrored police heli: CHeli::ProcessControl aims it near FindPlayerCoors; after the exe's step the guest's
// copy has the host's light instead (CHeli fields: plugin-sdk, CVehicle 0x288 + nodes). III's helis have no ropes and no SWAT
#define HELI_LIGHT_X(h) (*(float *)((char *)(h) + 0x2AC))
#define HELI_LIGHT_Y(h) (*(float *)((char *)(h) + 0x2B0))
#define HELI_LIGHT_BRIGHT(h) (*(float *)((char *)(h) + 0x2C4))
typedef void (__thiscall *HeliFn)(CVehicle *);
static HeliFn heliControl;
void
GameHeliState(CVehicle *h, float &x, float &y, float &bright, uint8 &ropes)
{
	x = HELI_LIGHT_X(h);
	y = HELI_LIGHT_Y(h);
	bright = HELI_LIGHT_BRIGHT(h);
	ropes = 0;
}
// this game has no ropes
bool
GameOnRope(CPed *)
{
	return false;
}
static void __fastcall HeliControlHook(CVehicle *h, void *)
{
	if(!CCoop::IsMirror(h)){
		heliControl(h);
		return;
	}
	float x = HELI_LIGHT_X(h), y = HELI_LIGHT_Y(h), bright = HELI_LIGHT_BRIGHT(h);
	heliControl(h);
	CCoop::MirrorHeliLight(h, x, y, bright);
	HELI_LIGHT_X(h) = x;
	HELI_LIGHT_Y(h) = y;
	HELI_LIGHT_BRIGHT(h) = bright;
}

// the exe draws the light (the spot on the ground, the glare at the nose) and the red tail light of the helis in CHeli::pHelis only, which
// UpdateHelis fills: the guest skips it, so its copies are drawn here
typedef void (__cdecl *HelisDrawFn)(void);
static HelisDrawFn helisDraw;
static CVehicle *litHeli;	// the copy whose light is on: logged once each time a light comes on
static void __cdecl
HelisDrawHook(void)
{
	helisDraw();
	if(!CCoop::IsGuest()) return;
	bool any = false;
	for(int i = CPools::GetVehiclePool()->GetSize(); i--;){
		CVehicle *h = CPools::GetVehiclePool()->GetSlot(i);
		if(!h || !CoopHeliModel(h->GetModelIndex()) || !CCoop::IsMirror(h)) continue;
		((HeliFn)FN_CHeli_PreRenderAlways)(h);
		if(HELI_LIGHT_BRIGHT(h) < 0.5f) continue;
		any = true;
		if(litHeli == h) continue;
		litHeli = h;
		printf("[COOP] mirror police heli lights its searchlight, %.0f m from its target\n", (CVector2D(HELI_LIGHT_X(h), HELI_LIGHT_Y(h)) - CVector2D(h->GetPosition())).Magnitude());
	}
	if(!any) litHeli = nil;
}

// ---- the police models streamed for the guest's wanted level too (CCoop::LawRequired in CStreaming::StreamCopModels): SWAT, FBI and
// army vehicles for the guest's chase; the three checks' calls there (0x40AEBB, 0x40AF04, 0x40AF48) ask the host's wanted, then the stand-in's
static bool LawAlso(uintptr_t fn, void *w)
{
	typedef bool (__thiscall *NeedFn)(void *);
	if(((NeedFn)fn)(w)) return true;
	CoopPlace p;
	for(int i = 0; CCoop::IsHostLinked() && i < MULTI_MAX; i++)
		if(CoopMultiPlace(i, p) && p.sensor && p.sensor->m_pWanted && ((NeedFn)fn)(p.sensor->m_pWanted)) return true;
	return false;
}
static bool __fastcall SwatNeed(void *w, void *) { return LawAlso(FN_CWanted_AreSwatRequired, w); }	// CWanted::AreSwatRequired
static bool __fastcall FbiNeed(void *w, void *) { return LawAlso(FN_CWanted_AreFbiRequired, w); }	// CWanted::AreFbiRequired
static bool __fastcall ArmyNeed(void *w, void *) { return LawAlso(FN_CWanted_AreArmyRequired, w); }	// CWanted::AreArmyRequired

// ---- running over and stepping away (KillPedWithCar, SetEvasiveStep/Dive): a copy of a host ped the guest's car
// hits sends the hit (the host runs the ped over) and takes no knock-back here; a ped the guest owns is run over here and logged; the other
// player's avatar and the host's copies never step or dive away on their own
typedef void (__thiscall *KillCarFn)(CPed *, CVehicle *, float);
static KillCarFn killCarOrig;
static void __fastcall KillCarHook(CPed *p, void *, CVehicle *car, float impulse)
{
	if(CCoop::IsMirrorPed(p)){
		CCoop::GuestRanOver(p, car, impulse);
		return;
	}
	CCoop::OwnedPedRunOver(p, car, impulse);
	killCarOrig(p, car, impulse);
}
typedef void (__thiscall *EvadeFn)(CPed *, CPhysical *, uint8);
static EvadeFn stepOrig, diveOrig;
static void __fastcall
StepHook(CPed *p, void *, CPhysical *from, uint8 type)
{
	CCoop::OwnedPedEvades(p, from, "step");
	if(CCoop::IsProxy(p) || CCoop::IsMirrorPed(p)) return;
	stepOrig(p, from, type);
}
static void __fastcall
DiveHook(CPed *p, void *, CPhysical *from, uint8 type)
{
	CCoop::OwnedPedEvades(p, from, "dive");
	if(CCoop::IsProxy(p) || CCoop::IsMirrorPed(p)) return;
	diveOrig(p, from, type);
}

// script clears and jacks, run-overs and evasive steps, police models and the mirrored heli's searchlight, by the guest
static void
GuestThreatHooks(void)
{
	patch::Begin("script clears and jacks spare the guest");
	// and CTheScripts::ClearSpaceForMissionEntity's
	canBeDeleted = (VehBoolFn)patch::Call(SITE_ClearCanDelete_call_4B51DC, ClearCanDelete);
	patch::Call(SITE_ClearCanDelete_call_454248, ClearCanDelete);
	patch::CallAt(SITE_ScriptJackStub_call, ScriptJackStub, "\x83\xC4\x08\x5D\x5F", 5);	// in CPed::SetCarJack (0x4E0220)+0x11D
	patch::CallAt(SITE_DriverTypeStub_call, DriverTypeStub, "\x8B\xBA\x2C\x03\x00\x00", 6);	// in CPed::ProcessObjective (0x4D94E0)+0x934
	patch::End();
	patch::Begin("running over and evasive steps");
	// 0x4EC430 CPed::KillPedWithCar; 0x4D30C0 CPed::SetEvasiveStep; 0x4D33A0 CPed::SetEvasiveDive
	killCarOrig = (KillCarFn)patch::Hook(FN_CPed_KillPedWithCar, KillCarHook, 6);
	stepOrig = (EvadeFn)patch::Hook(FN_CPed_SetEvasiveStep, StepHook, 5);
	diveOrig = (EvadeFn)patch::Hook(FN_CPed_SetEvasiveDive, DiveHook, 5);
	patch::End();
	patch::Begin("police models for the guest's wanted level");
	// 0x40AEBB call to CWanted::AreSwatRequired in CStreaming::StreamVehiclesAndPeds (0x40AE60)+0x5B; 0x40AF04 call to
	// CWanted::AreFbiRequired in CStreaming::StreamVehiclesAndPeds (0x40AE60)+0xA4; 0x40AF48 call to CWanted::AreArmyRequired in
	// CStreaming::StreamVehiclesAndPeds (0x40AE60)+0xE8
	patch::Call(SITE_SwatNeed_call, SwatNeed);
	patch::Call(SITE_FbiNeed_call, FbiNeed);
	patch::Call(SITE_ArmyNeed_call, ArmyNeed);
	patch::End();
	patch::Begin("mirrored police heli searchlight");
	heliControl = (HeliFn)patch::Hook(FN_CHeli_ProcessControl, HeliControlHook, 10);	// CHeli::ProcessControl
	helisDraw = (HelisDrawFn)patch::Call(SITE_HelisDraw_call, HelisDrawHook);
	patch::End();
	// the exe draws the searchlight's glare 7 m ahead of the heli's middle, but its nose ends at 4.2 m: put it on the nose
	static const float glareY = 4.3f, glareZ = -0.5f;
	patch::Bytes(IMM_HeliGlare_y, &glareY, 4);
	patch::Bytes(IMM_HeliGlare_z, &glareZ, 4);
}

// the guest's detonator from the bomb shop, the host's mines
static void
ExplosiveHooks(void)
{
	patch::Begin("remote bomb shop: the guest's detonator");
	// call to CGarages::GivePlayerDetonator in 0x422C00+0x268 (an unnamed function a table points to)
	patch::Call(SITE_DetonatorHook_call, DetonatorHook);
	patch::End();
	patch::Begin("mines: the host's explodes");
	patch::CallAt(SITE_MineStub_call, MineStub, "\x80\x7C\x24\x0C\x00", 5);	// in CPickup::Update (0x430860)+0x171
	patch::End();
}

// the drug plane's rocket reach and a chase route's height, as the exe has them
static void
ExeFixHooks(void)
{
	patch::Begin("rocket reach on the drug plane");
	// 0x54DF30 in CPlane::TestRocketCollision (0x54DE90)+0xA0; 0x54DF32 in CPlane::TestRocketCollision (0x54DE90)+0xA2; 0x602070 data, used
	// by CPlane::TestRocketCollision
	if(*(uint16 *)SITE_CPlane_TestRocketCollision_plusA0 == 0x1DD8
		&& *(uint32 *)SITE_CPlane_TestRocketCollision_plusA2 == ADDR_CPlane_TestRocketCollision_reach
		&& patch::Untouched(SITE_CPlane_TestRocketCollision_plusA2, 4)){
		const float *at = &rocketReachSqr;
		patch::Bytes(SITE_CPlane_TestRocketCollision_plusA2, &at, 4);
	}
	patch::End();
	patch::Begin("chase route height");
	chaseOrig = (ChaseFn)patch::Hook(FN_CCarCtrl_PickNextNodeToChaseCar, ChaseHook, 7);	// CCarCtrl::PickNextNodeToChaseCar
	// in CCarCtrl::PickNextNodeToChaseCar (0x41C480)+0x1B9
	patch::CallAt(SITE_ChaseZStub_call, ChaseZStub, "\xC7\x84\x24\x80\x00\x00\x00\x00\x00\x00\x00", 11);
	patch::End();
}

// pickups, cranes, attackers, followers and the police scanner each go by the player they concern
static void
NearerPlayerHooks(void)
{
	patch::Begin("pills and packages for the guest's car");
	// 0x432800 CPacManPickups::Update; 0x4333F0 CPacManPickups::QueryPowerPillsCarriedByPlayer; 0x433410
	// CPacManPickups::ResetPowerPillsCarriedByPlayer
	pmUpdate = (VoidFn)patch::Hook(FN_CPacManPickups_Update, PmUpdateHook, 7);
	pmQuery = (uint32 (__cdecl *)(void))patch::Hook(FN_CPacManPickups_QueryPowerPillsCarriedByPlayer, PmQueryHook, 5);
	pmReset = (VoidFn)patch::Hook(FN_CPacManPickups_ResetPowerPillsCarriedByPlayer, PmResetHook, 3);
	patch::End();
	patch::Begin("cranes work for the nearer player");
	// each sign branch of the two Abs tests asks again
	for(uintptr_t at : SITES_CCrane_Update_GetGameCamPosition_calls) patch::Call(at, CraneCamStub);
	militaryOrig = (void (__cdecl *)(uint32))patch::Hook(FN_CCranes_RegisterCarForMilitaryCrane, MilitaryHook, 7);	// CCranes::RegisterCarForMilitaryCrane
	patch::End();
	patch::Begin("attackers of the guest go for its avatar");
	setObjOrig = (SetObjFn)patch::Hook(FN_unnamed_4D83E0, SetObjHook, 9);	// CPed::SetObjective
	patch::End();
	patch::Begin("followers: the nearer player leads");
	fromLeader = (PedFn)patch::Call(SITE_FromLeaderHook_call, FromLeaderHook);	// call to CPed::UpdateFromLeader in CPed::ProcessObjective (0x4D94E0)+0x42
	patch::End();
	patch::Begin("police scanner: the guest's crimes on its own");
	patch::Call(SITE_ReportCrimeStub_call, ReportCrimeStub);	// call to cDMAudio::ReportCrime in 0x4AE390+0x5E (an unnamed function a table points to)
	patch::End();
}

// one time scale, one clock, shared cheats, RC cars
static void
SharedWorldHooks(void)
{
	patch::Begin("adrenaline: the host sets the shared time scale");
	// 0x4F11A7 in CPlayerPed::SetRealMoveAnim (0x4F0880)+0x927; 0x4F11ED in CPlayerPed::SetRealMoveAnim (0x4F0880)+0x96D
	patch::CallAt(SITE_AdrOffEbp_call, AdrOffEbp, EXE_PICK("\xC7\x05\x20\x2C\x8F\x00\x00\x00\x80\x3F", "\xC7\x05\xD4\x2C\x8F\x00\x00\x00\x80\x3F"), 10);
	patch::CallAt(SITE_AdrOnEbp_call, AdrOnEbp, EXE_PICK("\xC7\x05\x20\x2C\x8F\x00\xAB\xAA\xAA\x3E", "\xC7\x05\xD4\x2C\x8F\x00\xAB\xAA\xAA\x3E"), 10);
	// 0x4F374C in CPlayerPed::ClearAdrenaline (0x4F3730)+0x1C; 0x4EFC54 in CPlayerPed::SetInitialState (0x4EFC40)+0x14
	patch::CallAt(SITE_AdrOffEcx_call, AdrOffEcx, EXE_PICK("\xC7\x05\x20\x2C\x8F\x00\x00\x00\x80\x3F", "\xC7\x05\xD4\x2C\x8F\x00\x00\x00\x80\x3F"), 10);
	patch::CallAt(SITE_AdrOffEbx_call, AdrOffEbx, EXE_PICK("\xC7\x05\x20\x2C\x8F\x00\x00\x00\x80\x3F", "\xC7\x05\xD4\x2C\x8F\x00\x00\x00\x80\x3F"), 10);
	patch::End();
	patch::Begin("shared clock: traffic lights, trains, planes");
	// 0x4557D0 CTrafficLights::LightForPeds; 0x455760 CTrafficLights::LightForCars1; 0x455790 CTrafficLights::LightForCars2
	patch::Hook(FN_CTrafficLights_LightForPeds, LightForPeds, 5);
	patch::Hook(FN_CTrafficLights_LightForCars1, LightForCars1, 5);
	patch::Hook(FN_CTrafficLights_LightForCars2, LightForCars2, 5);
	// 0x54F3A0 CTrain::UpdateTrains; 0x54BEC0 CPlane::UpdatePlanes
	trainsOrig = (VoidFn)patch::Hook(FN_CTrain_UpdateTrains, TrainsHook, 7);
	planesOrig = (VoidFn)patch::Hook(FN_CPlane_UpdatePlanes, PlanesHook, 6);
	patch::End();
	patch::Begin("shared cheats");
	pcCheat = (CheatFn)patch::Hook(FN_CPad_AddToPCCheatString, PcCheatHook, 7);	// CPad::AddToPCCheatString
	tankCheat = (VoidFnC)patch::Hook(FN_TankCheat, TankCheatHook, 8);	// TankCheat
	cheatPlayerCoors = (CheatCoorsFn)patch::Call(SITE_CheatCoors_call, CheatCoors);	// call to FindPlayerCoors in TankCheat (0x490EE0)+0x69
	patch::CallAt(SITE_BlowUpStub_call, BlowUpStub, "\x8B\x39\x6A\x00\xFF\x57\x74", 7);	// in BlowUpCarsCheat (0x491040)+0x4F
	patch::End();
	patch::Begin("RC cars");
	// CRemote::GivePlayerRemoteControlledCar
	rcGive = (void (__cdecl *)(float, float, float, float, uint16))patch::Hook(FN_CRemote_GivePlayerRemoteControlledCar, RcGiveHook, 9);
	rcTake = (void (__cdecl *)(void))patch::Hook(FN_CRemote_TakeRemoteControlledCarFromPlayer, RcTakeHook, 7);	// CRemote::TakeRemoteControlledCarFromPlayer
	patch::End();
}

// cars and people near the guest are kept
static void
KeptForGuestHooks(void)
{
	patch::Begin("cars kept for the guest");
	removeOrig = (RemoveFn)patch::Hook(FN_CCarCtrl_PossiblyRemoveVehicle, RemoveHook, 5);	// CCarCtrl::PossiblyRemoveVehicle
	// call to FindPlayerCentreOfWorld in CCarCtrl::PossiblyRemoveVehicle (0x418430)+0x88
	removeCentre = (RemCentreFn)patch::Call(SITE_RemoveCentre_call, RemoveCentre);
	// 0x418504 call to CEntity::GetIsOnScreen in CCarCtrl::PossiblyRemoveVehicle (0x418430)+0xD4; 0x4185D9 call to CEntity::GetIsOnScreen
	// in CCarCtrl::PossiblyRemoveVehicle (0x418430)+0x1A9; 0x41865C call to CEntity::GetIsOnScreen in CCarCtrl::PossiblyRemoveVehicle
	// (0x418430)+0x22C
	// which distance applies: linked, the in-view one (KeptNearPlayer); the in-view car fades, the other goes at once
	onScreen = (OnScrFn)patch::Call(SITE_OnScreenEither_call_418504, KeptNearPlayer);
	patch::Call(SITE_OnScreenEither_call_4185D9, OnScreenEither);
	// a car standing still out of view (0x41865C) and a wreck out of view (0x418759)
	patch::Call(SITE_OnScreenEither_call_41865C, KeptNearPlayer);
	// 0x418759 call to CEntity::GetIsOnScreen in CCarCtrl::PossiblyRemoveVehicle (0x418430)+0x329
	patch::Call(SITE_KeptNearPlayer_call_418759, KeptNearPlayer);
	patch::End();
	patch::Begin("people kept for the guest");
	// call to CPopulation::ManagePopulation in CPopulation::Update (0x4F39A0)+0x10
	managePop = (void (__cdecl *)(void))patch::Call(SITE_ManagePop_call, ManagePop);
	// call to FindPlayerCentreOfWorld in CPopulation::ManagePopulation (0x4F3B90)+0x2E
	manageCentre = (RemCentreFn)patch::Call(SITE_ManageCentre_call, ManageCentre);
	patch::CallAt(SITE_ManageNearStub_call, ManageNearStub, "\x8D\x6B\x34\xD9\xEE", 5);	// in CPopulation::ManagePopulation (0x4F3B90)+0x397
	if(!onScreen) onScreen = (OnScrFn)FN_CEntity_GetIsOnScreen;	// CEntity::GetIsOnScreen
	// 0x4F3FC9 call to CEntity::GetIsOnScreen in CPopulation::ManagePopulation (0x4F3B90)+0x439; 0x4F4351 call to CEntity::GetIsOnScreen in
	// CPopulation::ManagePopulation (0x4F3B90)+0x7C1
	// the ped out of view past 25 m: linked, kept (KeptNearPlayer)
	patch::Call(SITE_OnScreenEither_call_4F3FC9, KeptNearPlayer);
	patch::Call(SITE_OnScreenEither_call_4F4351, OnScreenEither);
	patch::End();
}

// the guest's vehicle on the host: steering, horn, boat and plane controls, the tank turret, the fire truck cannon
static void
GuestVehicleHooks(void)
{
	// in 0x5319F0+0x1A8 (an unnamed function a table points to)
	patch::Begin("mirror steering");
	patch::CallAt(SITE_SteerZeroStub_call, SteerZeroStub, "\xC7\x85\xE8\x01\x00\x00\x00\x00\x00\x00", 10);
	patch::End();
	// (coopAudit is read after the hooks go in: checked inside)
	patch::Begin("the guest's horn");
	scanDanger = (ScanFn)patch::Call(SITE_ScanDangerHook_call, ScanDangerHook);
	slowPeds = (SlowPedsFn)patch::Hook(FN_CCarCtrl_SlowCarDownForPedsSectorList, SlowPedsHook, 7);
	patch::End();
	patch::Begin("boat controls");	// the guest's boat reads a blank pad here, its guns fire on the driver's side
	// 0x53F305 in 0x53F2F0+0x15 (an unnamed function a table points to); 0x53F319 call to CVehicle::DoFixedMachineGuns in 0x53F2F0+0x29 (an
	// unnamed function a table points to)
	patch::CallAt(SITE_BoatInputs_call, BoatInputs, "\x6A\x00\xFF\x57\x48", 5);
	patch::CallAt(SITE_BoatGuns_call, BoatGuns, EXE_PICK("\xE8\xE2\x4F\x02\x00", "\xE8\xD2\x4E\x02\x00"), 5);
	patch::End();
	patch::Begin("abandoned boats keep going near either player");
	// in CBoat::ProcessControl (0x53EF10)+0x4FA: call CPlayerInfo::GetPos
	patch::CallAt(SITE_BoatParkStub_call, BoatParkStub, EXE_PICK("\xE8\xD1\x1B\xF6\xFF", "\xE8\x81\x1A\xF6\xFF"), 5);
	patch::End();
	patch::Begin("damaged boats burn near either camera");
	// in CBoat::ProcessControl (0x53EF10)+0x74C: lea edi,[ebp+0x34]; mov ebx,0x6FAD2C
	patch::CallAt(SITE_BoatBurnStub_call, BoatBurnStub, "\x8D\x7D\x34\xBB\x2C\xAD\x6F\x00", 8);
	patch::End();
	patch::Begin("plane controls");
	// 0x552BB0 CVehicle::FlyingControl; 0x552EDE call to CPad::GetPad in CVehicle::FlyingControl (0x552BB0)+0x32E
	flyOrig = (FlyFn)patch::Hook(FN_CVehicle_FlyingControl, FlyHook, 12);
	patch::Call(SITE_FlyPad_call, FlyPad);
	patch::End();
	patch::Begin("tank turret");
	// 0x53D530 CAutomobile::TankControl; 0x53D6ED call to CPad::CarGunJustDown in CAutomobile::TankControl (0x53D530)+0x1BD
	tankOrig = (VFn)patch::Hook(FN_CAutomobile_TankControl, TankHook, 10);
	tankJustDown = (PadFn)patch::Call(SITE_TankShot_call, TankShot);
	// 0x53D5E5 call to FindPlayerVehicle in CAutomobile::TankControl (0x53D530)+0xB5; 0x53D958 call to FindPlayerVehicle in
	// CAutomobile::TankControl (0x53D530)+0x428; 0x53D620 call to CPad::GetPad in CAutomobile::TankControl (0x53D530)+0xF0; 0x53D6E5 call
	// to CPad::GetPad in CAutomobile::TankControl (0x53D530)+0x1B5
	patch::Call(SITE_GunCar_call_53D5E5, GunCar);
	patch::Call(SITE_GunCar_call_53D958, GunCar);
	patch::Call(SITE_GunPad_call_53D620, GunPad);
	patch::Call(SITE_GunPad_call_53D6E5, GunPad);
	// 0x53D952 call to FindPlayerPed in CAutomobile::TankControl (0x53D530)+0x422; 0x53DA34 call to FindPlayerPed in
	// CAutomobile::TankControl (0x53D530)+0x504
	patch::Call(SITE_GunCulprit_call_53D952, GunCulprit);
	patch::Call(SITE_GunCulprit_call_53DA34, GunCulprit);
	patch::End();
	patch::Begin("fire truck cannon");
	// 0x522590 CAutomobile::FireTruckControl; 0x5225B1 call to CPad::GetWeapon in CAutomobile::FireTruckControl (0x522590)+0x21
	fireOrig = (VFn)patch::Hook(FN_CAutomobile_FireTruckControl, FireHook, 8);
	patch::Call(SITE_WaterPush_call, WaterPush);	// CWaterCannon::Update_OncePerFrame: call CWaterCannon::PushPeds
	fireSpray = (PadFn)patch::Call(SITE_FireSpray_call, FireSpray);
	// 0x52259A call to FindPlayerVehicle in CAutomobile::FireTruckControl (0x522590)+0xA; 0x5225A9 call to CPad::GetPad in
	// CAutomobile::FireTruckControl (0x522590)+0x19; 0x5225CA call to CPad::GetPad in CAutomobile::FireTruckControl (0x522590)+0x3A;
	// 0x522606 call to CPad::GetPad in CAutomobile::FireTruckControl (0x522590)+0x76
	patch::Call(SITE_GunCar_call_52259A, GunCar);
	patch::Call(SITE_GunPad_call_5225A9, GunPad);
	patch::Call(SITE_GunPad_call_5225CA, GunPad);
	patch::Call(SITE_GunPad_call_522606, GunPad);
	patch::End();
}

// road blocks, police, boat passengers and garages for both players
static void
PoliceGarageHooks(void)
{
	patch::Begin("road blocks");
	// 0x436FA0 CRoadBlocks::GenerateRoadBlocks; 0x4375BE call to CWorld::Add in CRoadBlocks::GenerateRoadBlocks (0x436FA0)+0x61E
	roadOrig = (RoadFn)patch::Hook(FN_CRoadBlocks_GenerateRoadBlocks, RoadHook, 10);
	patch::Call(SITE_RoadCarAdd_call, RoadCarAdd);
	// in CRoadBlocks::GenerateRoadBlockCopsForCar (0x4376A0)+0x150
	patch::CallAt(SITE_RoadTarget_call, RoadTarget,
		EXE_PICK("\x0F\xB6\x15\x61\xCD\x95\x00\x6B\xD2\x4F\x8B\x04\x95\xF0\x12\x94\x00",
			"\x0F\xB6\x15\x19\xCF\x95\x00\x6B\xD2\x4F\x8B\x04\x95\xA8\x14\x94\x00"), 17);
	patch::End();
	patch::Begin("police");	// cops after either player, arrests of the guest
	clearPursuit = (CopFn)patch::Call(SITE_CopGone_call, CopGone);	// call to CCopPed::ClearPursuit in CCopPed::dtor (0x4C13E0)+0x9
	// call to CRoadBlocks::GenerateRoadBlockCopsForCar in CCarCtrl::RemoveDistantCars (0x418320)+0xCC
	manCops = (ManFn)patch::Call(SITE_ManCops_call, ManCops);
	// 0x418390 call to FindPlayerCentreOfWorld in CCarCtrl::RemoveDistantCars (0x418320)+0x70; 0x418402 in CCarCtrl::RemoveDistantCars
	// (0x418320)+0xE2
	patch::CallAt(SITE_RoadCentreStub_call, RoadCentreStub, EXE_PICK("\xE8\xDB\x8D\x08\x00", "\xE8\xCB\x8E\x08\x00"), 5);
	patch::CallAt(SITE_RoadTailStub_call, RoadTailStub, "\x81\x6C\x24\x04\xA8\x05\x00\x00", 8);
	// 0x4C2B00 CCopPed::SetArrestPlayer; 0x4C2CA3 in CCopPed::ArrestPlayer (0x4C2C90)+0x13
	arrestOrig = (ArrestFn)patch::Hook(FN_CCopPed_SetArrestPlayer, SetArrestHook, 8);
	patch::CallAt(SITE_SeekTargetStub_call, SeekTargetStub, "\x8B\xB3\x0C\x03\x00\x00", 6);
	patch::End();
	patch::Begin("boat passengers");
	boatSound = patch::Call(SITE_BoatSoundStub_call, BoatSoundStub);	// call to cDMAudio::PlayOneShot in CVehicle::DoFixedMachineGuns (0x564300)+0x319
	// 0x4A0339 call to CPed::SetSeekBoatPosition in CPlayerInfo::Process (0x49FD30)+0x609; 0x4A05B4 in CPlayerInfo::Process
	// (0x49FD30)+0x884
	seekBoat = (SeekBoatFn)patch::Call(SITE_SeekBoatHook_call, SeekBoatHook);
	patch::CallAt(SITE_BoatDriverStub_call, BoatDriverStub, "\x83\xB8\xA4\x01\x00\x00\x00\x75\x1F", 9);
	patch::End();
	patch::Begin("garages");
	// 0x421E9F call to CGarage::Update in CGarages::Update (0x421E40)+0x5F; 0x422787 call to CAutomobile::Fix in 0x4226B0+0xD7 (an unnamed
	// function a table points to)
	garUpdate = (GarFn)patch::Call(SITE_GarageUpd_call, GarageUpd);
	garFix = (GarFn)patch::Call(SITE_GarageFix_call, GarageFix);
	// the car bomb's press and whose blast
	patch::Call(SITE_CarGunStub_call, CarGunStub);
	patch::Call(SITE_BlowUpPed_call, BlowUpPed);
	// 0x426B20 CGarages::TriggerMessage; 0x427840 CGarage::StoreAndRemoveCarsForThisHideOut
	garMsg = (GarMsgFn)patch::Hook(FN_CGarages_TriggerMessage, GarageMsg, 7);
	garStore = (StoreFn)patch::Hook(FN_CGarage_StoreAndRemoveCarsForThisHideOut, GarageStore, 7);
	patch::End();
}

void
GameVehHooks(void)
{
	GuestThreatHooks();
	ExplosiveHooks();
	ExeFixHooks();
	NearerPlayerHooks();
	SharedWorldHooks();
	KeptForGuestHooks();
	GuestVehicleHooks();
	PoliceGarageHooks();
}

// CGarage::UpdateCamera: the exe has this part in line in CGarage::Update, which the guest does not run;
// GameGarageCameras calls it on the guest so its camera stays outside a garage it stands or drives in, as for a solo player
void
CGarage::UpdateCamera(void)
{
	if(m_eGarageType == GARAGE_CRUSHER) return;
	if(m_eGarageState > 5) return;	// GS_FULLYCLOSED .. GS_CLOSEDCONTAINSCAR
	if(!FindPlayerPed() || m_bCameraFollowsPlayer) return;
	CVehicle *v = FindPlayerVehicle();
	if(IsEntityEntirelyInside3D(FindPlayerPed(), 0.25f)){
		TheCamera.pToGarageWeAreIn = this;
		CGarages::bCamShouldBeOutisde = true;
	}
	if(!v) return;
	if(!IsEntityEntirelyOutside(v, 0.0f)) TheCamera.pToGarageWeAreInForHackAvoidFirstPerson = this;
	if(v->GetModelIndex() == 113){	// MI_MRWHOOP: DISTANCE_FOR_MRWHOOP_HACK 4 m, as CPlaceable::IsWithinArea
		const CVector &p = v->GetPosition();
		float x1 = m_fX1 - 4.0f, y1 = m_fY1 + 4.0f, x2 = m_fX2 - 4.0f, y2 = m_fY2 + 4.0f;
		if(p.x >= Min(x1, x2) && p.x <= Max(x1, x2) && p.y >= Min(y1, y2) && p.y <= Max(y1, y2)){
			TheCamera.pToGarageWeAreIn = this;
			CGarages::bCamShouldBeOutisde = true;
		}
	}
}
