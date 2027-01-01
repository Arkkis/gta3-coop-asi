// fixes.cpp -- GTA III 1.0: the fixes of vanilla engine bugs co-op runs into, as patches of the exe. Own code.
#include <intrin.h>
#include <algorithm>
#include "engine.h"
#include "coop.h"
#include "../core/src/game.h"	// Log
#include "coop_rules.h"	// CoopHeightOnLine
#include "coop_transport.h"	// NowMs
#include "../core/src/patch.h"
#include "../core/src/readwait.h"
#include "../core/src/soundback.h"
#include "../core/src/modelfile.h"
#include "../core/src/textguard.h"

// 1. RpAnimBlendClumpUpdateAnimations (0x4024B0) collects the clump's associations into a stack array at esp+0x10 of 12 slots (frame 0x40) with
// a terminator; a ped carrying more smashes its stack. The call at 0x40250B (the per-association test, thiscall, 1 stack arg, returns al)
// answers false once 11 are collected (esi = the count).
static __declspec(naked) void CollectStub(void)
{
	__asm {
		cmp esi, 11
		jb ok
		xor eax, eax
		ret 4
	ok:	mov eax, FN_CAnimBlendAssociation_UpdateBlend	// CAnimBlendAssociation::UpdateBlend
		jmp eax
	}
}

// 2. CAnimBlendNode::FindKeyFrame (0x4021B0): a non-repeating anim past one track's end left frameA == numFrames (jl at 0x402233 falls to 0x402240,
// "return false"), and every Update read past the keyframes. Hold the last frame instead: frameA +8, frameB +0xC, remainingTime +0x10,
// sequence +0x14 (numFrames at +0x20), CalcDeltas 0x401E70; the x87 stack holds t, popped as the other return paths do.
static __declspec(naked) void HoldLastFrameStub(void)
{
	__asm {
		fstp st(0)
		mov eax, [ecx + 0x14]
		mov eax, [eax + 0x20]
		dec eax
		mov [ecx + 8], eax
		dec eax
		mov [ecx + 0xC], eax
		mov dword ptr [ecx + 0x10], 0
		mov eax, FN_CAnimBlendNode_CalcDeltas	// CAnimBlendNode::CalcDeltas
		call eax
		pop ebp
		pop esi
		pop ebx
		xor eax, eax
		ret 4
	}
}

// 3. CPed::DeleteRwObject: the exe's ped vtables (CPed, CPlayerPed, CCivilianPed, CEmergencyPed, CCopPed: slot 4) point at CEntity's 0x473F90, which
// frees the clump and with it the seat anim m_pVehicleAnim (+0x1D8) that the ped keeps pointing at.
static void __fastcall PedDeleteRwObject(CPed *p)
{
	PedVehicleAnim(p) = nil;
	exe::EntityDeleteRwObject(p);
}

// 4. CPed::PositionPedOutOfCollision (0x4E4F30): the grid point from FindZCoorForPed (call at 0x4E4FE5, cdecl, arg = the point) can lie on the
// car's own centre (the point at esp+0x40, the car's position 12 bytes after it): the distance is 0, mult = 0.6/0 = inf, the line point NaN
// and the line-of-sight test reads a garbage sector. Such a point is moved 2 cm along x.
static const float tiny = 1e-4f, nudge = 0.02f;
static __declspec(naked) void FindZStub(void)
{
	__asm {
		push dword ptr [esp + 4]
		mov eax, FN_CPedPlacement_FindZCoorForPed	// CPedPlacement::FindZCoorForPed
		call eax
		add esp, 4
		mov ecx, [esp + 4]
		fld dword ptr [ecx]
		fsub dword ptr [ecx + 0xC]
		fmul st, st
		fld dword ptr [ecx + 4]
		fsub dword ptr [ecx + 0x10]
		fmul st, st
		faddp st(1), st
		fld dword ptr [ecx + 8]
		fsub dword ptr [ecx + 0x14]
		fmul st, st
		faddp st(1), st
		fcomp dword ptr [tiny]
		fnstsw ax
		test ah, 1
		jz done
		fld dword ptr [ecx]
		fadd dword ptr [nudge]
		fstp dword ptr [ecx]
	done:
		ret
	}
}

// 5. CPopulation::AddToPopulation (0x4F4A00, cdecl, 4 floats): with the ped pool nearly full the ped it builds comes back nil (a gang group
// takes up to 10), so keep 10 slots free.
typedef void (__cdecl *AddToPopFn)(float, float, float, float);
static AddToPopFn addToPop;
void AsiAddToPopulation(AddToPopFn orig, float a, float b, float c, float d);
static void __cdecl
AddToPopHook(float a, float b, float c, float d)
{
	CPedPool *pool = CPools::GetPedPool();
	if(pool->GetNoOfUsedSpaces() > pool->GetSize() - 10) return;
	AsiAddToPopulation(addToPop, a, b, c, d);	// hooks.cpp: the law's counts and the peds of the pass's own area
}

// 6. CPed::MoveHeadToLook (0x4C65B0): a look target that is a ped with no model (the avatar undressed by a script's outfit swap) has no bones;
// the exe goes on to read them and crashes.
typedef void (__thiscall *PedFn)(CPed *);
static PedFn moveHead;
static void __fastcall
MoveHeadHook(CPed *ped)
{
	CEntity *t = ped->m_pLookTarget;
	if(t && t->IsPed() && !t->m_rwObject){
		ped->ClearLookFlag();
		return;
	}
	moveHead(ped);
}

// each fix its own feature: one another mod (SilentPatch) already made, or patched over, is left to it
// REMOVE_SOUND (0x440C0B) looks its handle up in the audio script object pool unchecked: a global that the intro's ADD_CONTINUOUS_SOUND
// had not set yet (the prologue's script got there first: a skipped intro, a slow frame rate) held a float, its index lay far past
// the pool and the handler read through it (crash 0x442960 / 0x440C16, the Improved Classic Modpack at 4 fps). A handle outside the
// pool is no object: the exe then says "a sound that doesn't exist" and goes on. Vanilla bug.
typedef void *(__thiscall *SoundAtFn)(void *, int32);
static SoundAtFn soundAt;
static void *__fastcall SoundAtHook(void *pool, void *, int32 handle)
{
	if(handle < 0 || (handle >> 8) >= PoolSize(pool)){
		printf("[COOP] REMOVE_SOUND of handle %d (0x%X): no such sound object, skipped\n", handle, (unsigned)handle);
		return nil;
	}
	return soundAt(pool, handle);
}

// CPed::PedAnimStepOutCarCB (an anim callback: reached by pointer, so hooked at its entry): a ped that flees after getting out (a jacked
// driver) never got PedSetOutCarCB in the original (a known bug of the original): it stayed in PED_EXIT_CAR in its seat with no anim. Linked,
// a mirror ped the guest jacked sat on until the seat list unseated it (guest_jacks_npc)
typedef void (__cdecl *AnimCbFn)(CAnimBlendAssociation *, void *);
static AnimCbFn stepOutCB;
static void __cdecl StepOutHook(CAnimBlendAssociation *a, void *arg)
{
	CPed *ped = (CPed *)arg;
	// a copy of a ped that leaves the door open there: so does it, but only for this call (the flag would have it flee by itself after)
	bool open = CCoop::IsLinked() && ped && CCoop::CopyLeavesDoorOpen(ped) && !PedFleesAfterExit(ped);
	if(open) PedFleesAfterExitSet(ped, true);
	stepOutCB(a, arg);
	if(open) PedFleesAfterExitSet(ped, false);
	if(CCoop::IsLinked() && ped && ped->m_nPedState == PED_EXIT_CAR && ped->bInVehicle
		&& (!ped->m_pVehicleAnim || ped->m_pVehicleAnim == a)){
		printf("[COOP] ped %d stepped out of its car with no door anim (it flees): set out of the car\n", CPools::GetPedRef(ped));
		exe::PedPedSetOutCarCB(nil, ped);
	}
}

// CPed::PedAnimAlignCB: a ped whose m_vehEnterType is none of the four doors (11, 12, 15, 16) asked IsDoorFullyOpen with an uninitialised
// door index (vanilla; it crashes in CDoor::RetAngleWhenOpen from the align callback): it quits entering instead
static AnimCbFn alignCB;
static void __cdecl AlignHook(CAnimBlendAssociation *a, void *arg)
{
	CPed *ped = (CPed *)arg;
	uint16 door = ped->m_vehDoor;
	int32 state = ped->m_nPedState;
	if(ped->m_pMyVehicle && (state == 0x34 || state == 0x32) && door != 11 && door != 12 && door != 15 && door != 16){
		static int said;
		if(said++ < 10)
			printf("[COOP] ped %d (model %d, state %d) aligned to a car door with enter type %d: quits entering\n",
				CPools::GetPedRef(ped), ped->GetModelIndex(), state, door);
		if(a) a->blendDelta = -1000.0f;
		exe::PedQuitEnteringCar(ped);
		return;
	}
	alignCB(a, arg);
}

// 8. CPool::New (every pool's copy): `if(++m_allocPtr == m_size){ if(wrapped) return nil; ... }` leaves m_allocPtr at m_size when the pool is
// full, and the next New counts past the end for good: it hands out "free" slots read from the next pool's flags, entries inside the next
// pool's memory. Many race objects on top of every pickup's object fill the object pool, and the dummy pool behind it is
// overwritten. A known bug of the original: the test should be `>=`, here the `jne`
// turned `jl` (signed: m_allocPtr is int).
static const uintptr_t (&poolNewWrap)[10] = SITES_CPool_New_wrap_tests;


// CCarCtrl::GenerateOneRandomCar's "test for collision" flag ([esp+0x14]) is not set on one of its paths (vanilla; co-op sets it false): left
// as the stack had it, a new street car was deleted for any car within 20 m of its spot, and two players with parked cars about them saw
// 1-4 cars made out of 30 built every 5 s (pop_handtest). Cleared at the function's start (0x4165FA: `cmp byte ptr [0x62356C],0`).
static __declspec(naked) void SpawnTestStub(void) { __asm {
	mov byte ptr [esp+0x18], 0
	cmp byte ptr ds:[ADDR_GenerateOneRandomCar_flag], 0	// data, used by CCarCtrl::GenerateOneRandomCar
	ret } }


// CCarCtrl::GenerateOneRandomCar asks CPathFind::TestCoorsCloseness for a road route from the player to the new car's spot (the exe's
// call at 0x416BC9 passes the spot as the target); co-op asks from the spot to the player. One-way roads make the two differ: with
// a far spot (120 m ahead) the exe's order fails where co-op's passes, which keeps about twice the street cars around the players.
// Swapped here to co-op's order.
// Its limits (160 m by road for a car, 100 m for a ped) are the values the community bug-fix patches use, times TheCamera.GenerationDistMultiplier: the
// exe scales the distance it spawns at by that (70/FOV times the aspect over 4:3, 1.33 at 16:9: a far car 160 m ahead) but not the limit.
static float closeCarLimit = 160.0f, closePedLimit = 100.0f;	// the two compares read these (0x42C94A, 0x42C967)
typedef bool (__thiscall *CloseFn)(void *, CVector, uint8, CVector);
static CloseFn closeOrig;
static bool __fastcall CloseHook(void *paths, int, CVector spot, uint8 type, CVector player)
{
	float mult = TheCamera.GenerationDistMultiplier;
	// set at every street car's try (each frame): the ped generator's calls read the last
	closeCarLimit = 160.0f*mult;
	closePedLimit = 100.0f*mult;
	return closeOrig(paths, player, type, spot);
}

// CPopulation::ConvertToDummyObject (0x4F45A0) builds the dummy with no look at whether the pool had a slot: with a full dummy pool it wrote
// through nil. The object stays real then.
typedef void (__cdecl *ToDummyFn)(CObject *);
static ToDummyFn toDummy;
static void __cdecl
ToDummyHook(CObject *o)
{
	if(CPools::GetDummyPool()->GetNoOfUsedSpaces() < CPools::GetDummyPool()->GetSize()) toDummy(o);
}

// A restart or load turns every object back into a dummy (CPopulation::ConvertAllObjectsToDummyObjects 0x4F4410), loose car parts too, and the
// dummies of those never came free again: that is what fills the pool in a long session. A loose part is deleted here.
typedef bool (__thiscall *CanDeleteFn)(CObject *);
static CanDeleteFn canDelete;
static bool __fastcall
RestartToDummy(CObject *o)
{
	if(!canDelete(o)) return false;
	if(o->ObjectCreatedBy != 3) return true;	// TEMP_OBJECT
	CWorld::Remove(o);
	delete o;
	return false;
}

// An AI car steering round a ped or an object (CCarCtrl::WeaveForPed 0x41B2D0, WeaveForObject 0x41B640) divides by the distance to it: one
// exactly at the car's centre gives an endless angle, and the loop that brings it into range never ends (the game froze). The exe's version
// for cars passes over anything nearer than 1 m; here the distance (st0, kept at [esp+0x20] and in eax) is never less than that.
static __declspec(naked) void WeaveDistance(void)
{
	__asm {
		fld1
		fcomp st(1)
		fnstsw ax
		test ah, 0x41
		jnz far_enough
		fstp st(0)
		fld1
	far_enough:
		fstp dword ptr [esp + 0x24]
		mov eax, [esp + 0x24]
		ret
	}
}

// 9. The game's wait for a file read (CdStreamSync 0x406010) and the end of a read in the reader thread (CdStreamThread 0x406140) can
// miss each other, and the game then stands still for good while loading (core/src/readwait.h). In before the game makes the reader
// thread: DllMain runs ahead of the exe's own start, and with a reader already there the code could be running while it changes, so the
// fix stays out then.
void
GameReadWaitHooks(void)
{
	if(*(void **)ADDR_gpReadInfo){
		Log("[COOP] patch: fix: lost wake-up of a file read OFF: the game's reader thread already runs");
		return;
	}
	ReadWaitInit();
	patch::Begin("fix: lost wake-up of a file read");
	// the code round the two sites that they rely on: another mod's own cure of the same fault turns this one off
	patch::Untouched(FN_CdStreamSync, SITE_ReadWaitStub_call - FN_CdStreamSync);
	patch::Untouched(SITE_ReadWaitStub_call + 16, 10);	// busy = 0; return status
	patch::Untouched(FN_CdStreamThread, SITE_ReadDoneStub_call - FN_CdStreamThread);
	patch::Untouched(SITE_ReadDoneStub_call + 11, 21);	// je; ReleaseSemaphore; busy = 0
	patch::CallAt(SITE_ReadWaitStub_call, ReadWaitStub, "\xC6\x43\x0D\x01\x8B\x43\x14\x6A\xFF\x50\xFF\x15\x18\xD4\x61\x00", 16);
	patch::CallAt(SITE_ReadDoneStub_call, ReadDoneStub, "\xC7\x43\x04\x00\x00\x00\x00\x80\x7B\x0D\x00", 11);
	patch::End();
}

// 10. The ground under a ped or wheel (a vertical line against a triangle, CCollision 0x4105A0 for the one it stood on last and 0x410120
// for a model's) is worked out as a share of the line, divided by how steep the triangle is to it. Exactly in the plane of an upright
// triangle that is 0/0 or x/0, and with Direct3D's 24-bit FPU nearly so gives any height at all: the exe says "hit" with a height that is no
// number, or metres off the line, and writes it into the ped (the guest's camera took the NaN over: a freeze of 37 s, then a crash).
// A hit whose height is not on the line is no hit.
struct StoredTriangle {	// CStoredCollPoly
	CVector verts[3];
	bool valid;
	char pad[3];
};
static_assert(sizeof(StoredTriangle) == 0x28, "CStoredCollPoly");
typedef bool (__cdecl *StoredGroundFn)(const CVector *, float, CColPoint *, StoredTriangle *);
typedef bool (__cdecl *ModelGroundFn)(const float *, void *, void *, CColPoint *, float *, bool, StoredTriangle *);
static StoredGroundFn storedGround;
static ModelGroundFn modelGround;

static void
SayGroundMiss(const char *which, float x, float y, float z, float hit)
{
	static uint32 saidAt;
	uint32 now = NowMs();
	if(saidAt && CoopElapsed(now, saidAt) < 10000) return;
	saidAt = now;
	printf("[COOP] fix: ground hit of an upright triangle passed over (%s) at %.2f %.2f %.2f: its height came out as %.2f\n", which, x, y, z, hit);
}

static bool __cdecl
StoredGroundHook(const CVector *from, float zEnd, CColPoint *hit, StoredTriangle *tri)
{
	if(!storedGround(from, zEnd, hit, tri)) return false;
	if(CoopHeightOnLine(hit->point.z, from->z, zEnd)) return true;
	SayGroundMiss("stood on", from->x, from->y, from->z, hit->point.z);
	tri->valid = false;	// as the exe leaves it at a miss: the caller goes on to the models
	return false;
}

// line: a CColLine, its start at 0 and its end at 0x10
static bool __cdecl
ModelGroundHook(const float *line, void *mat, void *model, CColPoint *hit, float *nearest, bool ignoreSeeThrough, StoredTriangle *tri)
{
	CColPoint hitWas = *hit;
	float nearestWas = *nearest;
	StoredTriangle triWas;
	if(tri) triWas = *tri;
	if(!modelGround(line, mat, model, hit, nearest, ignoreSeeThrough, tri)) return false;
	if(CoopHeightOnLine(hit->point.z, line[2], line[6])) return true;
	SayGroundMiss("model", line[0], line[1], line[2], hit->point.z);
	// the nearest hit so far stays the one found before this model
	*hit = hitWas;
	*nearest = nearestWas;
	if(tri) *tri = triWas;
	return false;
}

// 11. CFont::GetNumberLines (0x501260) and CFont::GetTextRect (0x5013B0), used for text with a background, start a new line for a word that does
// not fit, over and over for one wider than a whole line: the game froze. The line is made wide enough for the widest word while they count.
static float
WidestWord(wchar *text)
{
	float widest = 0.0f;
	while(*text){
		widest = std::max(widest, CFont::GetStringWidth(text, false));
		while(*text && *text != ' '){
			if(*text == '~'){	// a token, ~ to ~
				text++;
				while(*text && *text != '~') text++;
				if(!*text) return widest;
			}
			text++;
		}
		if(*text) text++;
	}
	return widest;
}
struct WideLine {
	float *limit, was;
	WideLine(float start, wchar *text)
	{
		limit = (float *)(*(bool *)ADDR_CFont_centre ? ADDR_CFont_centreSize : ADDR_CFont_wrapX);
		was = *limit;
		float needed = start + WidestWord(text);
		if(needed > was) *limit = needed + 1.0f;	// 1: the exe adds the letters up in another order
	}
	~WideLine() { *limit = was; }
};
typedef int (__cdecl *NumberLinesFn)(float x, float y, wchar *text);
static NumberLinesFn numberLines;
static int __cdecl
NumberLinesHook(float x, float y, wchar *text)
{
	TextGuard guard((uint16_t *&)text, "GetNumberLines", _ReturnAddress());
	WideLine wide(*(bool *)ADDR_CFont_centre || *(bool *)ADDR_CFont_rightJustify ? 0.0f : x, text);
	return numberLines(x, y, text);
}
typedef void (__cdecl *TextRectFn)(void *rect, float x, float y, wchar *text);
static TextRectFn textRect;
static void __cdecl
TextRectHook(void *rect, float x, float y, wchar *text)
{
	TextGuard guard((uint16_t *&)text, "GetTextRect", _ReturnAddress());
	WideLine wide(*(bool *)ADDR_CFont_centre ? 0.0f : x, text);
	textRect(rect, x, y, text);
}

// 12. The video mode change (0x581F90) shuts the engine down and starts it in the new mode. When the display refuses that mode the exe asks
// to quit and shows a message, with no camera left, and whatever still draws then (WindowedMode 1.x clears the camera after the change)
// crashes. The engine is started in another mode instead: 640x480 full screen, the one the exe itself takes at its first start, in 32 then
// 16 bits, the desktop's own size, the refused one once more (a refusal can pass), then every other full screen mode, the smallest first.
// With none of them the game ends right after the exe's message.
enum { VIDEOMODE_EXCLUSIVE = 1, VIDEOMODES_MAX = 128, ENGINE_DOWN = 0, ENGINE_INITIALISED = 1 };
struct SafeMode {
	int id, width, height, depth;
};
static SafeMode safeModes[VIDEOMODES_MAX];
static int numSafeModes, videoModesListed;
typedef int (__cdecl *RsEventFn)(int event, void *param);
static RsEventFn rsEventStop, rsEvent;

// the order they are tried in: lower is earlier
static int
SafeModeRank(const SafeMode &m, int refused, int deskWidth, int deskHeight)
{
	if(m.width == 640 && m.height == 480) return m.depth == 32 ? 0 : 1;
	if(m.width == deskWidth && m.height == deskHeight && m.depth == 32) return 2;
	if(m.id == refused) return 3;
	return m.depth == 32 ? 4 : 5;
}

// the refused mode is known, and the engine is down: only the order is left to make
static void
OrderSafeModes(int refused)
{
	DEVMODEA desk = {};
	desk.dmSize = sizeof(desk);
	if(!EnumDisplaySettingsA(nullptr, ENUM_REGISTRY_SETTINGS, &desk)) desk.dmPelsWidth = desk.dmPelsHeight = 0;
	int width = desk.dmPelsWidth, height = desk.dmPelsHeight;
	std::stable_sort(safeModes, safeModes + numSafeModes, [=](const SafeMode &a, const SafeMode &b){
		int ra = SafeModeRank(a, refused, width, height), rb = SafeModeRank(b, refused, width, height);
		return ra != rb ? ra < rb : a.width*a.height < b.width*b.height;
	});
}

// the engine is still up here: only now can it list the modes
static int __cdecl
VideoModeSafeHook(int event, void *param)
{
	videoModesListed = exe::RwEngineGetNumVideoModes();
	numSafeModes = 0;
	for(int i = 0; i < videoModesListed && numSafeModes < VIDEOMODES_MAX; i++){
		int mode[4];	// width, height, depth, flags
		if(!exe::RwEngineGetVideoModeInfo(mode, i)) continue;
		if(mode[3] & VIDEOMODE_EXCLUSIVE) safeModes[numSafeModes++] = { i, mode[0], mode[1], mode[2] };
	}
	return rsEventStop(event, param);
}

static int __cdecl
VideoModeStartHook(int event, void *window)
{
	int *mode = (int *)ADDR_psSelectDevice_modeIndex;
	int refused = *mode;
	int ok = rsEvent(event, window);
	if(ok) return ok;
	Log("[COOP] video mode %d could not be set; the display lists %d modes, %d of them full screen", refused, videoModesListed, numSafeModes);
	OrderSafeModes(refused);
	if(numSafeModes == 0 || safeModes[0].width != 640 || safeModes[0].height != 480) Log("[COOP] no 640x480 full screen mode among them");
	for(int i = 0; i < numSafeModes; i++){
		const SafeMode &m = safeModes[i];
		// a start that failed early leaves the engine initialised, and the next start would refuse that
		int state = RwEngineStatus();
		if(state == ENGINE_INITIALISED){
			exe::RwEngineTerm();
			state = RwEngineStatus();
		}
		// one that came up and failed later cannot be started over
		if(state != ENGINE_DOWN){
			Log("[COOP] no other video mode tried: the engine is still up (state %d)", state);
			break;
		}
		*mode = m.id;
		ok = rsEvent(event, window);
		Log("[COOP] video mode %d (%dx%d, %d bits): %s", m.id, m.width, m.height, m.depth, ok ? "set instead" : "could not be set either");
		if(!ok) continue;
		*(int *)ADDR_FrontEndMenuManager_videoMode = *(int *)ADDR_FrontEndMenuManager_videoModeWanted = m.id;
		return ok;
	}
	return 0;	// the exe's own message, then VideoModeFailedHook ends the game
}

typedef int (WINAPI *MessageBoxFn)(HWND, LPCWSTR, LPCWSTR, UINT);
static MessageBoxFn videoModeMessage;
static int WINAPI
VideoModeFailedHook(HWND window, LPCWSTR text, LPCWSTR title, UINT type)
{
	Log("[COOP] no video mode could be set: the game shows its message and ends");
	videoModeMessage(window, text, title, type);
	Log("[COOP] process exits normally");	// ExitProcess skips the atexit line
	ExitProcess(0);	// going back would draw and shut down with no engine
}

// the message lets window messages through, and other mods may draw on those: a clear with no camera is a failed one
typedef void *(__cdecl *CameraClearFn)(void *camera, void *colour, int flags);
static CameraClearFn cameraClear;
static void *__cdecl
CameraClearHook(void *camera, void *colour, int flags)
{
	return camera ? cameraClear(camera, colour, flags) : nil;
}

// from DllMain: the mode can change before the first frame
void
GameVideoModeHooks(void)
{
	patch::Begin("fix: video mode the display refuses");
	rsEventStop = (RsEventFn)patch::Call(SITE_VideoModeSafeHook_call, VideoModeSafeHook);
	rsEvent = (RsEventFn)patch::Call(SITE_VideoModeStartHook_call, VideoModeStartHook);
	videoModeMessage = (MessageBoxFn)patch::Call(SITE_VideoModeFailedHook_call, (const void *)VideoModeFailedHook);
	patch::End();
	// of its own: another mod at this entry must not cost the fallback. Detour, as mods call the address itself
	patch::Begin("fix: clear with no camera");
	cameraClear = (CameraClearFn)patch::Detour(FN_RwCameraClear, (const void *)CameraClearHook, 9);
	patch::End();
}

// 13. The radio's MP3 station with no MP3 files on this machine (the other player picked it, or the files are gone): starting it from its beginning
// falls back to the first station, starting it part way in (0x567F00) walks the empty list and reads through nil. Same fallback there.
static __declspec(naked) void Mp3ListStub(void) { __asm {
	mov edi, ds:[ADDR_mp3List]
	test edi, edi
	jz none
	ret
none:
	add esp, 4
	push SITE_StartStreamedFile_noMp3
	ret } }

// 14. Each opening of the menu loads its pictures. With the display taken away (Alt-Tab out of full screen: co-op runs on behind) or out of memory
// Direct3D refuses the buffer for a picture, and the exe copied the picture to address 0. Such a picture is now skipped in the file and stays
// empty. The menu's own pictures wait for the display, and are loaded again when some were refused.
typedef int (__cdecl *StreamReadFn)(void *, void *, int);
static StreamReadFn pixelRead;
static int picturesRefused;
static struct {
	int tries;
	uint32 tryAt;
	bool waiting;
} menuLoad;
static int __cdecl
PixelReadHook(void *stream, void *to, int size)
{
	if(to) return pixelRead(stream, to, size);
	if(picturesRefused++ == 0) Log("[COOP] Direct3D gave no buffer for a picture of %d bytes: left empty", size);
	return exe::RwStreamSkip(stream, size) ? size : 0;
}

enum { MENUPICTURES_TRIES = 5, MENUPICTURES_WAIT_MS = 1000, MENU_PICTURES_LOADED = 0x457 };
static void __fastcall
MenuPicturesHook(uint8 *menu)
{
	if(menu[MENU_PICTURES_LOADED]) return;
	if(menuLoad.tries && (int32)(NowMs() - menuLoad.tryAt) < 0) return;
	void **device = *(void ***)ADDR_D3DDevice;
	HRESULT state = device ? ((HRESULT (WINAPI *)(void *))(*(void ***)device)[3])(device) : S_OK;	// TestCooperativeLevel
	if(FAILED(state)){
		if(!menuLoad.waiting) Log("[COOP] menu pictures wait for the display (0x%lx)", (unsigned long)state);
		menuLoad.waiting = true;
		return;
	}
	menuLoad.waiting = false;
	int before = picturesRefused;
	exe::MenuManagerLoadAllTextures(menu);
	int refused = picturesRefused - before;
	if(refused == 0 || ++menuLoad.tries >= MENUPICTURES_TRIES){
		if(refused) Log("[COOP] %d menu pictures stay empty", refused);
		menuLoad.tries = 0;
		return;
	}
	Log("[COOP] %d menu pictures refused: loading them again", refused);
	exe::MenuManagerUnloadTextures(menu);
	menuLoad.tryAt = NowMs() + MENUPICTURES_WAIT_MS;
}

// The loader reads default.dat before the game's first frame: in with the patches DllMain makes.
void
GameModelFileHooks(void)
{
	static const char *const needed[] = { "AIR_VLO", "LOPLYGUY", "WEAPONS", "WHEELS", nullptr };
	static const ModelFileSites sites = { SITE_modelFile_open, SITE_clumpFile_open, SITE_markerFile_open, FN_RwStreamOpen };
	ModelFileHooks(sites, needed);
}

void
GameFixHooks(void)
{
	SoundBackHooks(FN_cSampleManager_ReleaseDigitalHandle, 10, FN_cSampleManager_ReacquireDigitalHandle, FN_psCameraBeginUpdate);
	patch::Begin("fix: dummy pool full");
	toDummy = (ToDummyFn)patch::Hook(FN_CPopulation_ConvertToDummyObject, ToDummyHook, 8);
	canDelete = (CanDeleteFn)patch::Call(SITE_RestartToDummy_call, RestartToDummy);	// the call to CObject::CanBeDeleted
	patch::End();
	patch::Begin("fix: steering round a ped or object at the car's centre");
	patch::CallAt(SITE_WeaveDistance_ped, WeaveDistance, "\xD9\x5C\x24\x20\x8B\x44\x24\x20", 8);
	patch::CallAt(SITE_WeaveDistance_object, WeaveDistance, "\xD9\x5C\x24\x20\x8B\x44\x24\x20", 8);
	patch::End();
	// Untouched: these two stubs call the original function themselves, so over another mod's call they would cut that mod off
	patch::Begin("fix: street car spawn route test");
	closeOrig = (CloseFn)patch::Call(SITE_CloseHook_call, CloseHook);
	patch::Pointer(SITE_closeCarLimit_pointer, ADDR_closeCarLimit_orig, &closeCarLimit);
	patch::Pointer(SITE_closePedLimit_pointer, ADDR_closePedLimit_orig, &closePedLimit);
	patch::End();
	// in CCarCtrl::GenerateOneRandomCar (0x4165F0)+0xA
	patch::Begin("fix: street car spawn collision test");
	patch::CallAt(SITE_SpawnTestStub_call, SpawnTestStub, "\x80\x3D\x6C\x35\x62\x00\x00", 7);
	patch::End();
	patch::Begin("fix: full pool overrun");
	for(uintptr_t at : poolNewWrap) if(*(uint8 *)at == 0x75 && *(uint8 *)(at - 2) == 0x39 && patch::Untouched(at, 1)){
		static const uint8 jl = 0x7C;
		patch::Bytes(at, &jl, 1);
	}
	patch::End();
	// call to CAnimBlendAssociation::UpdateBlend in RpAnimBlendClumpUpdateAnimations (0x4024B0)+0x5B
	patch::Begin("fix: anim update stack array");
	if(patch::Untouched(SITE_CollectStub_call, 5)) patch::Call(SITE_CollectStub_call, CollectStub);
	patch::End();
	// in CAnimBlendNode::FindKeyFrame (0x4021B0)+0x90
	patch::Begin("fix: anim keyframe overrun");
	patch::Jump(SITE_HoldLastFrameStub_jump, HoldLastFrameStub);
	patch::End();
	patch::Begin("fix: seat anim of a deleted ped model");
	// slot 6 (DeleteRwObject) of the vtables CCivilianPed, CCopPed, CEmergencyPed, CPed and CPlayerPed's constructors store (0x5F819C,
	// 0x5F82A4, 0x5F8374, 0x5F8C2C, 0x5FA500)
	static const uintptr_t (&pedVtables)[5] = SITES_ped_DeleteRwObject_vtable_slots;
	for(uintptr_t v : pedVtables) patch::Pointer(v, FN_CEntity_DeleteRwObject, (const void *)PedDeleteRwObject);	// CEntity::DeleteRwObject
	patch::End();
	// call to CPedPlacement::FindZCoorForPed in CPed::PositionPedOutOfCollision (0x4E4F30)+0xB5
	patch::Begin("fix: ped out of collision NaN");
	if(patch::Untouched(SITE_FindZStub_call, 5)) patch::Call(SITE_FindZStub_call, FindZStub);
	patch::End();
	// CPed::PedAnimStepOutCarCB
	patch::Begin("fix: fleeing ped stuck getting out");
	stepOutCB = (AnimCbFn)patch::Detour(FN_CPed_PedAnimStepOutCarCB, StepOutHook, 7);
	patch::End();
	// CPed::PedAnimAlignCB
	patch::Begin("fix: align to a door that is none");
	alignCB = (AnimCbFn)patch::Detour(FN_CPed_PedAnimAlignCB, AlignHook, 7);
	patch::End();
	// CPopulation::AddToPopulation
	patch::Begin("fix: population keeps ped slots free");
	addToPop = (AddToPopFn)patch::Hook(FN_CPopulation_AddToPopulation, AddToPopHook, 6);
	patch::End();
	// call to 0x442950 in 0x440B70+0x9B (an unnamed function a table points to)
	patch::Begin("fix: REMOVE_SOUND of a handle never made");
	soundAt = (SoundAtFn)patch::Call(SITE_SoundAtHook_call, SoundAtHook);
	patch::End();
	// CPed::MoveHeadToLook
	patch::Begin("fix: head turn to a ped without a model");
	moveHead = (PedFn)patch::Hook(FN_CPed_MoveHeadToLook, MoveHeadHook, 6);
	patch::End();
	patch::Begin("fix: ground hit of an upright triangle");
	storedGround = (StoredGroundFn)patch::Hook(FN_CCollision_IsStoredPolyStillValidVerticalLine, StoredGroundHook, 10);
	modelGround = (ModelGroundFn)patch::Hook(FN_CCollision_ProcessVerticalLine, ModelGroundHook, 7);
	patch::End();
	patch::Begin("fix: text with a word wider than its line");
	numberLines = (NumberLinesFn)patch::Hook(FN_CFont_GetNumberLines, NumberLinesHook, 5);
	textRect = (TextRectFn)patch::Hook(FN_CFont_GetTextRect, TextRectHook, 6);
	patch::End();
	static const TextGuardSites textSites = { FN_CFont_PrintString, 7, FN_CFont_GetStringWidth, 7 };
	TextGuardHooks(textSites);
	patch::Begin("fix: MP3 station without MP3 files");
	patch::CallAt(SITE_Mp3ListStub_call, Mp3ListStub, EXE_PICK("\x8B\x3D\x7C\x2C\x8E\x00", "\x8B\x3D\x30\x2D\x8E\x00"), 6);
	patch::End();
	patch::Begin("fix: menu pictures with the display gone");
	pixelRead = (StreamReadFn)patch::Call(SITE_D3D8NativeTextureRead_pixels, PixelReadHook);
	patch::Call(SITE_CMenuManager_Process_LoadAllTextures, MenuPicturesHook);
	patch::Call(SITE_unnamed_5816A0_LoadAllTextures, MenuPicturesHook);
	patch::End();
}
