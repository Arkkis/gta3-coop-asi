// game.cpp -- GTA III: which gta3.exe this is, its addresses and the hooks in its frame. Addresses are the 1.0 exe's
// (iii/addr/addr.tsv, checked with tools/asi-exe.py).
#include <stdio.h>
#include <windows.h>
#include <stdlib.h>
#include "game.h"
#include "patch.h"
#include "addr.h"

enum { EXE_UNKNOWN, EXE_10, EXE_11, EXE_STEAM, EXE_THIS = EXE_PICK(EXE_10, EXE_11) };	// EXE_THIS: the exe this plugin is built for

// the .text section's bounds in the 1.0 exe
// the pools the crash log names (core.cpp): where the pool pointer is, a slot's size. Entry sizes are the 1.0 exe's
static const GamePool pools[] = {
	{ "ped", ADDR_CPools_ms_pPedPool, 0x5F0 }, { "vehicle", ADDR_CPools_ms_pVehiclePool, 0x5A8 },
	{ "object", ADDR_CPools_ms_pObjectPool, 0x19C }, { "dummy", ADDR_CPools_ms_pDummyPool, 0x70 },
	{ "building", ADDR_CPools_ms_pBuildingPool, 0x64 }, { "treadable", ADDR_CPools_ms_pTreadablePool, 0x6C },
	{ "ptrnode", ADDR_CPools_ms_pPtrNodePool, 8 }, { "entryinfo", ADDR_CPools_ms_pEntryInfoNodePool, 0x14 } };

const GameInfo gameInfo = { "GTA III", (int*)ADDR_gGameState, (int*)ADDR_ForegroundApp, { 2, 4 }, ADDR_text_begin, ADDR_text_end,
	// the entry point of 1.0, 1.1 and Steam, as plugin-sdk's GetGameVersion reads them (image base 0x400000)
	{ ADDR_entry_point_10 - ADDR_image_base, ADDR_entry_point_11 - ADDR_image_base, ADDR_entry_point_steam - ADDR_image_base },
	pools, sizeof(pools) / sizeof(*pools),
	"GTA3.WidescreenFix.asi", "GTA3.FusionFix.asi",
	EXE_PICK("1.0", "1.1"), "https://www.pcgamingwiki.com/wiki/Grand_Theft_Auto_III",
	EXE_PICK("1.1", "1.0"), EXE_PICK("GTA3-exe1.1-Coop", "GTA3-Coop"), EXE_PICK("coop3-1.1.asi", "coop3.asi") };

// the exe's own functions; this file does without the engine headers and their calls.h
static void *PlayerPed(void) { return ((void *(__cdecl*)(void))FN_FindPlayerPed)(); }
static void SelectScreenVM(int mode) { ((void (__cdecl*)(int))FN_psSelectScreenVM)(mode); }
static void DoSettingsBeforeStartingAGame(void *menu) { ((void (__thiscall*)(void*))FN_CMenuManager_DoSettingsBeforeStartingAGame)(menu); }
static int NumVideoModes(void) { return ((int (__cdecl*)(void))FN_RwEngineGetNumVideoModes)(); }

const float *
GamePlayerPos(void)
{
	void *ped = PlayerPed();
	return ped ? (float*)((char*)ped + 0x34) : nullptr;	// style-ok: field-offset, no engine headers here; CPlaceable: the matrix's position
}

static void (__cdecl *gameProcess)(void);
void GameMenuPadBack(void);	// ui.cpp
static void (__cdecl *updatePads)(void);
static void (__cdecl *worldProcess)(void);
static void (__cdecl *frontendIdle)(void);

// coopframe.cpp
void GameCoopBefore(void);
void GameCoopAfter(void);
void GameCoopHooks(void);
// hooks.cpp
void GameCoreEngineHooks(void);
void GameStartupEngineHooks(void);
void GameReadWaitHooks(void);	// fixes.cpp
void GameVideoModeHooks(void);	// fixes.cpp
void GameModelFileHooks(void);
void GameOptionalEngineHooks(void);
void GameCoreVehHooks(void);	// veh.cpp
void GameUiHooks(void);	// ui.cpp

// the co-op frame sits where co-op has it: after the pads are read (a test's key press set before would be overwritten),
// and right after the world step
static void __cdecl
UpdatePadsHook(void)
{
	updatePads();
	GameCoopBefore();
}
static void __cdecl
WorldProcessHook(void)
{
	worldProcess();
	GameCoopAfter();
}

static void __cdecl
GameProcessHook(void)
{
	// the rest of the hooks, once every plugin's DllMain has run: where we hook what another mod hooked, ours wraps theirs
	static bool late;
	if(!late){
		late = true;
		GameOptionalEngineHooks();
	}
	gameProcess();
	GameMenuPadBack();
	CoreFrame();
}

static int videoModeFrames;	// menu frames counted for the test switch COOP_VIDEOMODE
static void __cdecl
FrontendIdleHook(void)
{
	frontendIdle();
	// test only, COOP_VIDEOMODE=n: the menu changes to video mode n before a game is loaded (999: one the display refuses)
	if(const char *e = TestEnv("COOP_VIDEOMODE")) if(++videoModeFrames == 3){
		SelectScreenVM(atoi(e));
		Log("[COOP] test: video mode %s asked for in the menu, back in it", e);
	}
	CoreMenuFrame();
}
// menu > New Game (the core's COOP_AUTOSTART)
void
GameMenuNewGame(void)
{
	DoSettingsBeforeStartingAGame((void*)ADDR_FrontEndMenuManager);
}

// COOP_RES=WxH (asi-run.sh's ASI_SIZE): the exe starts in 640x480x16 unless its settings file says otherwise; its mode choice (the index at
// 0x6510CC, read back by psSelectDevice right after this call) becomes the deepest full-screen mode of that size.
struct VideoMode { int w, h, depth, flags; };
static void (__cdecl *modeInfo)(VideoMode *, int);
static bool modeStarted;	// the exe has asked for its first mode
static void __cdecl ModeInfoHook(VideoMode *vm, int idx)
{
	int w, h, best = -1, depth = 0;
	const char *e = TestEnv("COOP_RES");
	if(modeStarted && TestEnv("COOP_VIDEOMODE")) e = nullptr;	// the mode asked for after the start stays the one tried
	modeStarted = true;
	if(e && sscanf(e, "%dx%d", &w, &h) == 2)
		for(int i = 0, n = NumVideoModes(); i < n; i++){
			modeInfo(vm, i);
			if(vm->w == w && vm->h == h && (vm->flags & 1) && vm->depth > depth){
				best = i;
				depth = vm->depth;
			}
			if(TestEnv("COOP_MODELIST")) Log("[COOP] video mode %d: %dx%dx%d flags %x", i, vm->w, vm->h, vm->depth, vm->flags);
		}
	if(e) Log("[COOP] video mode %s: %s", e, best < 0 ? "not offered, the game's own stays" : "set");
	if(best >= 0) idx = *(int *)ADDR_psSelectDevice_modeIndex = best;	// the mode index psSelectDevice (0x581D80) stores and reads back
	modeInfo(vm, idx);
}

bool
GameHooks(int build)
{
	if(build != EXE_THIS){
		Log("[COOP] no hooks placed: this plugin is for the " EXE_PICK("1.0", "1.1") " exe (coop3.asi: 1.0, coop3-1.1.asi: 1.1)");
		return false;
	}
	// the core: co-op does not run without any of it, so it goes in whole or not at all (docs/PLAN-asi-compat.md)
	patch::Begin("core", true);
	gameProcess = (void (__cdecl*)(void))patch::Call(SITE_Idle_GameProcess_call, GameProcessHook);
	frontendIdle = (void (__cdecl*)(void))patch::Call(SITE_EventHandler_FrontendIdle_call, FrontendIdleHook);
	updatePads = (void (__cdecl*)(void))patch::Call(SITE_CGame_Process_UpdatePads_call, UpdatePadsHook);
	worldProcess = (void (__cdecl*)(void))patch::Call(SITE_CGame_Process_WorldProcess_call, WorldProcessHook);
	GameCoopHooks();
	GameCoreEngineHooks();
	GameCoreVehHooks();
	GameUiHooks();
	if(!patch::End()){
		Log("[COOP] co-op is off: another mod's patches are in the way of its core (the lines above name each site)");
		return false;
	}
	// psSelectDevice's call to RwEngineGetVideoModeInfo (0x5A0F00, plugin-sdk RenderWare.cpp)
	if(TestEnv("COOP_RES")){
		patch::Begin("test: video mode");
		modeInfo = (void (__cdecl*)(VideoMode *, int))patch::Call(SITE_ModeInfoHook_call, ModeInfoHook);
		patch::End();
	}
	GameStartupEngineHooks();
	GameReadWaitHooks();
	GameVideoModeHooks();
	GameModelFileHooks();
	return true;
}
