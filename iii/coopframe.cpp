// coopframe.cpp -- GTA III: the shared co-op code's frame, called around the game's own (game.cpp's hook).
#include "engine.h"
#include "coop.h"
#include "coop_multi.h"
#include "../core/src/patch.h"
#include "../core/src/game.h"
#include "coop_plugins.h"	// PluginRole
#include <string.h>

// a passenger's radio key (cMusicManager::Service logs it): the station is the driver's, its car's copy here follows that
static void RadioKeyWatch(void)
{
	CVehicle *v = FindPlayerVehicle();
	if(!CCoop::IsLinked() || !v || v->pDriver == FindPlayerPed()) return;
	// CPad::ChangeStationJustDown
	if(((bool (__thiscall *)(CPad *))FN_CPad_ChangeStationJustDown)(CPad::GetPad(0))) printf("[COOP] radio: only the driver changes the station\n");
}
// (ProcessObjective, a follower of its leader): a follower copies its leader's fight; the guest's stand-in never attacks (the
// guest's blows arrive as hits), so a follower of the guest goes for whom the guest last fought (CCoop::LeaderTarget, nil for any other
// leader). The exe's objective code has no seat for it: the host does the same once a frame for every follower on foot
static void
FollowersDefend(void)
{
	if(CCoop::IsGuest() || !CCoop::IsLinked()) return;
	CPool<CPed, CPlayerPed> *pool = CPools::GetPedPool();
	for(int i = 0; i < pool->GetSize(); i++){
		CPed *p = pool->GetSlot(i);
		if(!p || !p->m_leader || p->bInVehicle || p->DyingOrDead()) continue;
		// (FollowPed's leader in a car): a mission follower with no seat left in its leader's car asks the other player riding along out
		CPed *l = p->m_leader;
		if(l->bInVehicle && l->m_nPedState == PED_DRIVING && l->m_pMyVehicle && p->CharCreatedBy == MISSION_CHAR
			&& p->m_objective != OBJECTIVE_ENTER_CAR_AS_PASSENGER && p->m_objective != OBJECTIVE_ENTER_CAR_AS_DRIVER
			&& l->m_pMyVehicle->m_nNumPassengers >= l->m_pMyVehicle->m_nNumMaxPassengers){
			CCoop::ScriptPedWantsSeat(p, l->m_pMyVehicle);
			continue;
		}
		if(p->m_objective == OBJECTIVE_KILL_CHAR_ON_FOOT) continue;
		CEntity *t = CCoop::LeaderTarget(p->m_leader);
		if(!t || !t->IsPed() || t == p) continue;
		p->SetObjective(OBJECTIVE_KILL_CHAR_ON_FOOT, t);
		p->m_objectiveTimer = CTimer::GetTimeInMilliseconds() + 8000;	// SetObjectiveTimer(8000)
		p->SetLookFlag(t, false);
		p->SetLookTimer(500);
	}
}
void GameReadKeys(void);	// ui.cpp
// test switch COOP_GUARDMI: once linked, the pages of CModelInfo::ms_modelInfoPtrs (0x83D408, 5500 entries) are made read-only, so a
// stray write into them crashes at its writer (a stray float in an entry crashes GetBoundRect)
extern "C" __declspec(dllimport) int __stdcall VirtualProtect(void *, unsigned long, unsigned long, unsigned long *);
static void GuardModelInfoTable(void)
{
	static bool done;
	if(done || !CCoop::IsLinked() || !TestEnv("COOP_GUARDMI")) return;
	done = true;
	unsigned long old;
	bool ok = VirtualProtect((void *)0x83D000, 0x842000 - 0x83D000, 2 /* PAGE_READONLY */, &old) != 0;
	printf("[COOP] test: the model info table's pages are read-only (%s)\n", ok ? "ok" : "failed");
}
static bool coopInited;	// CCoop::Init ran: the first start's call is here, a restart's in CGame::Initialise or ReInitGameObjectVariables
void
GameCoopBefore(void)
{
	if(!coopInited){
		coopInited = true;
		CCoop::Init();
		GameReadKeys();
		printf("[COOP] pools: %d peds, %d vehicles, %d objects\n",
			CPools::GetPedPool()->GetSize(), CPools::GetVehiclePool()->GetSize(), CPools::GetObjectPool()->GetSize());
	}
	// a co-op session runs on with its window in the background (core.cpp FocusKeep); what the player types meanwhile is for another
	// program, and a key held when the focus went would never be let go here
	CoreKeepRunning(PluginRole() != COOP_ROLE_NONE);
	if(CoreInBackground()){
		memset(&CPad::NewKeyState, 0, sizeof(CPad::NewKeyState));
		memset(&CPad::NewMouseControllerState, 0, sizeof(CPad::NewMouseControllerState));
		memset(&CPad::GetPad(0)->NewState, 0, sizeof(CPad::GetPad(0)->NewState));
	}
	CCoop::MissionPassedWatch();
	GuardModelInfoTable();
	CoopMultiProcess();
	RadioKeyWatch();
	FollowersDefend();
	CCoop::ApplyFrameCap(CMenuManager::m_PrefsFrameLimiter);
}
void GameCoopAfter(void) { CoopMultiPostWorld(); }
// CGame::ShutDownForRestart (0x48C6B0) before the world is cleared: the stand-in goes with the old world. Done later (from
// Init, after the load) it deleted the slot the loaded game's player had taken in the ped pool: that player's ped was gone and the first
// script check of it read nil (host crash 0x446AB2, a save loaded after a mission). On the first call of the function (0x48C6B2).
static void (__cdecl *restartFirstOrig)(void);
static void __cdecl
RestartFirst(void)
{
	CCoop::BeforeRestart();
	restartFirstOrig();
}
// CGame::ShutDown (0x48C3A0) before CWorld::ShutDown (a quit, and New Game from the pause menu): that deletes only what is in the
// world and the pools are freed without destructors, so the stand-in's clump was left to RwEngineStop (the VC host crashed on quit there)
static void (__cdecl *shutDownWorldOrig)(void);
static void __cdecl
ShutDownWorld(void)
{
	CCoop::BeforeRestart();
	shutDownWorldOrig();
}
// the hang watch's heartbeat: the two CTimer::Update calls of the main loop (0x48E483 in the game's idle, 0x48E703 in the menu's)
void CoreBeat(void);	// asi/src/game.h
static void (__cdecl *timerUpdate)(void);
static void __cdecl
TimerBeat(void)
{
	CoreBeat();
	timerUpdate();
}

// The calls of CGame::Process (1.0) co-op guards: the guest runs no scripts, street life, traffic, helis or
// cranes of its own, a quiet test run no street life, and the host runs a second pass around a far guest.
typedef void (__cdecl *Fn)(void);

// CPopulation::ManageObjects, in line in the exe's ManagePopulation: the guest and a quiet test host skip the population, but
// street objects (windows, lamp posts, bins) still turn real within 80 m of a player (collision, breaking) and back to dummies past it
static void
ManageObjects(void)
{
	int frameMod32 = CTimer::GetFrameCounter() & 31;
	CVector playerPos = FindPlayerCoors();
	int n = CPools::GetObjectPool()->GetSize();
	for(int i = n * frameMod32 / 32; i < n * (frameMod32 + 1) / 32; i++){
		CObject *obj = CPools::GetObjectPool()->GetSlot(i);
		if(!obj || !((bool (__thiscall *)(CObject *))FN_CObject_CanBeDeleted)(obj)) continue;	// CObject::CanBeDeleted
		CVector nearest = CCoop::NearestPlayer(obj->m_objectMatrix.GetPosition(), playerPos);
		uint32 endOfLife = *(uint32 *)((char *)&obj->m_objectMatrix + 0x5C);	// m_nEndOfLifeTime (0x184)
		bool temp = obj->ObjectCreatedBy == 3;	// TEMP_OBJECT
		if((obj->GetPosition() - nearest).Magnitude() <= 80.0f || (obj->m_objectMatrix.GetPosition() - nearest).Magnitude() <= 80.0f){
			if(temp && CTimer::GetTimeInMilliseconds() > endOfLife){
				CWorld::Remove(obj);
				delete obj;
			}
		}else if(temp){
			CWorld::Remove(obj);
			delete obj;
		}
		// not a cutscene object; TestRoomForDummyObject
		else if(obj->ObjectCreatedBy != 4 && ((bool (__cdecl *)(CObject *))FN_CPopulation_TestRoomForDummyObject)(obj))
			((void (__cdecl *)(CObject *))FN_CPopulation_ConvertToDummyObject)(obj);	// ConvertToDummyObject
	}
	n = CPools::GetDummyPool()->GetSize();
	for(int i = n * frameMod32 / 32; i < n * (frameMod32 + 1) / 32; i++){
		CDummy *d = CPools::GetDummyPool()->GetSlot(i);
		// not a CDummyObject: a destroyed entity in a slot still marked used (CPlaceable's vtable: CWorld::Remove crashes on it)
		if(d && *(uint32 *)d != ADDR_CDummyObject_vtable){
			static int said;
			if(said++ < 5) printf("[COOP] dummy pool slot %d holds no live dummy (vtable %x): skipped\n", i, *(uint32 *)d);
			continue;
		}
		if(d && (d->GetPosition() - CCoop::NearestPlayer(d->GetPosition(), playerPos)).Magnitude() < 80.0f)
			((void (__cdecl *)(CDummy *))FN_CPopulation_ConvertToRealObject)(d);	// ConvertToRealObject
	}
}
// Another mod's scripts (CLEO's .cs files: a trainer, a spawner) sit in the game's active list beside its own; the guest skips
// CTheScripts::Process, so it runs just those: every script outside the game's 128, timers stepped as the exe's loop does. The
// array's place and stride are read from CTheScripts::Init, which builds the free list from them: CLEO moves the array into
// its own memory with bigger entries and points those two operands there.
static void
GuestModScripts(void)
{
	// Init: mov ebx, ScriptsArray; add ebx, sizeof
	uint8 *arr = *(uint8 **)SITE_CTheScripts_Init_ScriptsArray_operand;
	uint8 *end = arr + 128 * *(int32 *)SITE_CTheScripts_Init_ScriptsArray_size_operand;
	int32 step = (int32)(CTimer::GetTimeStep() * 50.0f / 3.0f);
	for(uint8 *s = *(uint8 **)EXE_AT(0x8E2BF4), *next; s; s = next){	// CTheScripts::pActiveScripts; next at 0
		next = *(uint8 **)s;
		if(s >= arr && s < end) continue;
		*(int32 *)(s + 0x70) += step;	// its two timers
		*(int32 *)(s + 0x74) += step;
		((void (__thiscall *)(void *))FN_CRunningScript_Process)(s);	// CRunningScript::Process
	}
}
// The exe keeps one island's collision in memory (loads all three, NO_ISLAND_LOADING), and its CCollision::Update loads
// another island only once the player stands where that island's collision is around it: a script or a co-op warp to another
// island while linked (a mission the guest started, a guest brought to the host) would leave the player on no ground, falling
// through the map, and below z -4 the exe never loads it. Linked, a player
// standing in another level's zone with nothing under it gets that level loaded at once, on the frame it arrived.
// Linked, every island's collision stays in memory, as in co-op (NO_ISLAND_LOADING): a host on one island would run the other player's
// island with no ground or walls there. CModelInfo::RemoveColModelsFromOtherLevels (0x50BBC0) does nothing while linked and
// CFileLoader::LoadCollisionFromDatFile (0x476520) loads the other two islands once; unlinked, the next island change frees them as the exe always did.
typedef void (__cdecl *LevelFn)(int32);
static LevelFn removeColOrig, loadColOrig;
static bool allIslands;
// CCoop::LevelInMemory: a ped's, car's or boat's ProcessControl does nothing in a level whose collision is not the one in memory, and
// CPopulation::MoveCarsAndPedsOutOfAbandonedZones moves them out of such a level. With every island in memory, each such check passes:
// its jump over the "level not in memory" case becomes unconditional (AM5's Staunton ped never ran to its mark with the host in Portland)
// je +2 (CCivilianPed, CCopPed, CEmergencyPed, CPed, CAutomobile, CBoat)
static const uintptr_t (&levelJe)[6] = SITES_level_je;
static const uintptr_t (&levelJeNear)[2] = SITES_level_je_rel32;	// je rel32 (the population's two)
static bool levelChecksOk;
static void
LevelChecks(bool all)
{
	if(!levelChecksOk) return;
	for(uintptr_t at : levelJe){
		uint8_t b = all ? 0xEB : 0x74;
		patch::Bytes(at, &b, 1);
	}
	// nop; jmp rel32: the same target
	for(uintptr_t at : levelJeNear){
		uint8_t b[2] = { (uint8_t)(all ? 0x90 : 0x0F), (uint8_t)(all ? 0xE9 : 0x84) };
		patch::Bytes(at, b, 2);
	}
}
static void
SetAllIslands(bool all)
{
	if(allIslands != all){
		allIslands = all;
		LevelChecks(all);
	}
}
static void
AllIslands(void)
{
	int32 inMemory = *(int32 *)EXE_AT(0x8F6250);	// CCollision::ms_collisionInMemory: that island's is loaded already
	printf("[COOP] collision: linked, every island's collision kept in memory (level %d had it)\n", inMemory);
	for(int32 l = 1; l <= 3; l++) if(l != inMemory) loadColOrig(l);
	SetAllIslands(true);
}
static void __cdecl
RemoveColHook(int32 level)
{
	if(CCoop::IsLinked()) return;
	SetAllIslands(false);
	removeColOrig(level);
}
static void __cdecl
LoadColHook(int32 level)
{
	if(!CCoop::IsLinked()){
		loadColOrig(level);
		return;
	}
	if(!allIslands) AllIslands();
}
static void
CollisionHere(void)
{
	// in a cutscene too: Ray's places the player at his door before it starts (the exe's own rule waits for its end)
	if(!CCoop::IsLinked() || CTimer::GetTimeInMilliseconds() < 2000) return;
	if(!allIslands && *(int32 *)EXE_AT(0x8F6250) != 0) AllIslands();	// CCollision::ms_collisionInMemory
	CVehicle *veh = FindPlayerVehicle();
	if(veh && veh->IsBoat()) return;	// on water between islands: the exe's own rule
	CVector p = FindPlayerCoors();
	int32 &inMemory = *(int32 *)EXE_AT(0x8F6250), &currLevel = *(int32 *)EXE_AT(0x941514);	// CCollision::ms_collisionInMemory, CGame::currLevel
	int32 level = ((int32 (__cdecl *)(const CVector &))FN_CTheZones_GetLevelFromPosition)(p);	// CTheZones::GetLevelFromPosition
	if(level == 0 || level == inMemory || p.z < -4.0f) return;
	bool found = false;
	float ground = CWorld::FindGroundZFor3DCoord(p.x, p.y, p.z + 2.0f, &found);
	// something far below (the sea bed, a lower island part) is no ground: the guest fell 60 m at Kenji's
	if(found && ground > p.z - 5.0f) return;
	printf("[COOP] collision: the player is at %.0f %.0f %.0f in level %d with no ground under it (%s %.0f), level %d in memory: loading its own\n",
		p.x, p.y, p.z, level, found ? "nearest" : "none", found ? ground : 0.0f, inMemory);
	currLevel = level;
	((void (__cdecl *)(bool))FN_CCollision_LoadCollisionWhenINeedIt)(true);	// CCollision::LoadCollisionWhenINeedIt(forceChange)
}
// CStreaming::LoadScene (0x40A6D0; LOAD_SCENE, a restart, every test warp before it looks for the ground there): linked, a scene in
// another level gets that level's collision with it, or the ground found there was the wrong level's (Shoreside's z 21, not 53)
typedef void (__cdecl *SceneFn)(const CVector &);
static SceneFn sceneOrig;
static void __cdecl
LoadSceneHook(const CVector &pos)
{
	sceneOrig(pos);
	if(!CCoop::IsLinked()) return;
	// 0x8F6250 CCollision::ms_collisionInMemory; 0x941514 CGame::currLevel
	int32 &inMemory = *(int32 *)EXE_AT(0x8F6250), &currLevel = *(int32 *)EXE_AT(0x941514);
	int32 level = ((int32 (__cdecl *)(const CVector &))FN_CTheZones_GetLevelFromPosition)(pos);	// CTheZones::GetLevelFromPosition
	if(level == 0 || level == inMemory) return;
	printf("[COOP] collision: a scene loaded at %.0f %.0f %.0f in level %d, level %d in memory: loading its own\n",
		pos.x, pos.y, pos.z, level, inMemory);
	currLevel = level;
	((void (__cdecl *)(bool))FN_CCollision_LoadCollisionWhenINeedIt)(true);	// CCollision::LoadCollisionWhenINeedIt
}
static bool Street(void) { return !CCoop::IsGuest() && !CCoop::IsQuiet(); }
#define SITE(name, at, ...) static Fn name##Orig; static void __cdecl name(void) { Fn orig = name##Orig; __VA_ARGS__ }
#define SITES \
	X(Scripts, SITE_CGame_Process_Scripts_call, if(!CCoop::IsGuest()) orig(); else GuestModScripts(); CoopMultiScriptsDone(); CCoop::TextForScript(nil);) \
		/* a call in CGame::Process (the macro names it) */ \
	X(Collision, SITE_CGame_Process_Collision_call, orig(); CollisionHere();) /* call to CCollision::Update in CGame::Process */ \
	X(Helis, SITE_CGame_Process_Helis_call, if(!CCoop::IsGuest()) orig();) /* call to CHeli::UpdateHelis in CGame::Process */ \
	X(Population, SITE_CGame_Process_Population_call, if(Street()){ orig(); if(CCoop::PassBegin()){ orig(); CCoop::PassEnd(); } } \
		else ManageObjects();) \
	X(CarGens, SITE_CGame_Process_CarGens_call, if(Street()){ orig(); if(CCoop::PassBegin()){ /* call to CTheCarGenerators::Process in CGame::Process */ \
		uint8 &counter = *(uint8 *)EXE_AT(0x95CDAF), &close = *(uint8 *)EXE_AT(0x95CDC6), c = counter, e = close; \
		/* ProcessCounter, GenerateEvenIfPlayerIsCloseCounter: the pass takes the same quarter as the host's call */ \
		counter = (c + 3) % 4; close = e ? e + 1 : 0; orig(); counter = c; close = e; CCoop::PassEnd(); } }) \
	X(Cranes, SITE_CGame_Process_Cranes_call, if(!CCoop::IsGuest()) orig();) /* call to CCranes::UpdateCranes in CGame::Process */ \
	X(RandomCars, SITE_CGame_Process_RandomCars_call, if(Street()){ orig(); if(CCoop::PassBegin(true)){ orig(); CCoop::PassEnd(); } }) \
		/* call to CCarCtrl::GenerateRandomCars in CGame::Process */ \
	X(RoadBlocks, SITE_CGame_Process_RoadBlocks_call, if(Street()){ orig(); if(CCoop::PassBegin(true)){ orig(); CCoop::PassEnd(); } }) \
		/* call to CRoadBlocks::GenerateRoadBlocks in CGame::Process */ \
		/* call to CCarCtrl::RemoveDistantCars in CGame::Process (0x48C850)+0x1B3 */ \
	X(RemoveDistantCars, SITE_CGame_Process_RemoveDistantCars_call, if(Street()) orig();)
#define X SITE
SITES
#undef X

// CGame::ReInitGameObjectVariables (a load or a new game) calls CCoop::Init after CStats::Init, as does: a game restarted
// while linked hosts or joins again by itself (guest_pause_loadgame); the first start's call is GameCoopBefore's
static Fn statsInit;
static void __cdecl
StatsInitThenCoop(void)
{
	statsInit();
	CCoop::Init();
}
// New Game from the pause menu is CGame::ShutDown and CGame::Initialise (calls CCoop::Init there too): without it the link
// went on with the old game's mirror tables and the first world packet read a freed entity (HandleWorldPacket crashes).
// The first start's Init stays GameCoopBefore's
static Fn statsInitFirst;
static void __cdecl
StatsInitFirstThenCoop(void)
{
	statsInitFirst();
	if(coopInited) CCoop::Init();
}
void
GameCoopHooks(void)	// part of the core feature (game.cpp)
{
	// call to 0x595B20 in CGame::ShutDownForRestart (0x48C6B0)+0x2
	restartFirstOrig = (void (__cdecl *)(void))patch::Call(SITE_RestartFirst_call, RestartFirst);
	shutDownWorldOrig = (void (__cdecl *)(void))patch::Call(SITE_ShutDownWorld_call, ShutDownWorld);
	// 0x48E483 call to CTimer::Update in 0x48E470+0x13 (an unnamed function); 0x48E703 call to CTimer::Update in 0x48E470+0x293 (an unnamed
	// function)
	timerUpdate = (void (__cdecl *)(void))patch::Call(SITE_TimerBeat_call_48E483, TimerBeat);
	patch::Call(SITE_TimerBeat_call_48E703, TimerBeat);
#define X(name, at, ...) name##Orig = (Fn)patch::Call(at, name);
	SITES
#undef X
	sceneOrig = (SceneFn)patch::Hook(FN_CStreaming_LoadScene, LoadSceneHook, 5);	// CStreaming::LoadScene
	statsInit = (Fn)patch::Call(SITE_StatsInitThenCoop_call, StatsInitThenCoop);	// in ReInitGameObjectVariables
	statsInitFirst = (Fn)patch::Call(SITE_StatsInitFirstThenCoop_call, StatsInitFirstThenCoop);	// in CGame::Initialise
	// every island's collision while linked (AllIslands)
	removeColOrig = (LevelFn)patch::Hook(FN_CModelInfo_RemoveColModelsFromOtherLevels, RemoveColHook, 8);
	// part of the core too: a linked player on another island stands on its ground
	loadColOrig = (LevelFn)patch::Hook(FN_CFileLoader_LoadCollisionFromDatFile, LoadColHook, 6);
	levelChecksOk = true;
	for(uintptr_t at : levelJe) if(*(uint8_t *)at != 0x74 || *(uint8_t *)(at + 1) != 2 || !patch::Untouched(at, 2)) levelChecksOk = false;
	for(uintptr_t at : levelJeNear)
		if(*(uint8_t *)at != 0x0F || *(uint8_t *)(at + 1) != 0x84 || !patch::Untouched(at, 6)) levelChecksOk = false;
	printf("[COOP] collision: level checks %s\n",
		levelChecksOk ? "found (every island runs while linked)" : "changed by another mod: an island the host left stands still");
}
