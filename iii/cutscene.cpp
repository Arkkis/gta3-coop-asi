// cutscene.cpp -- GTA III 1.0: the cutscene manager's co-op parts: ForceStop (a cutscene state nothing will ever clear) and the
// skip keys, which only the host's scene takes. Hooks on the exe's manager (0x404xxx).
#include "engine.h"
#include "coop.h"
#include "../core/src/patch.h"

// leaves a cutscene state nothing will ever clear (the intro's clear never comes once its script stopped)
void
CCutsceneMgr::ForceStop(void)
{
	if(ms_loaded) DeleteCutsceneData();
	ms_running = false;
	ms_loaded = false;
	ms_cutsceneProcessing = false;
	TheCamera.RestoreWithJumpCut();
	TheCamera.SetWideScreenOff();
	CPlayerPed *pp = FindPlayerPed();
	if(pp){
		CPlayerInfo &info = CWorld::Players[CWorld::PlayerInFocus];
		info.MakePlayerSafe(false);
		CPad *pad = CPad::GetPad(0);
		pad->SetEnablePlayerControls(PLAYERCONTROL_CUTSCENE);
		pp->bIsVisible = true;
	}
}

// the skip keys' FinishCutscene call in CCutsceneMgr::Update (0x405131): the host's scene, only the host skips it (the skip reaches the guest)
typedef void (__cdecl *VoidFn)(void);
static VoidFn skipOrig;
static void __cdecl
SkipHook(void)
{
	if(CCoop::IsGuest()){
		static bool told;
		if(!told){
			told = true;
			printf("[COOP] cutscene skip refused: the host's scene\n");
		}
		return;
	}
	skipOrig();
}

void
GameCutsceneHooks(void)
{
	skipOrig = (VoidFn)patch::Call(SITE_SkipHook_call, SkipHook);	// call to CCutsceneMgr::FinishCutscene in CCutsceneMgr::Update (0x404EE0)+0x251
}
