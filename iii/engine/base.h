// base.h -- hand-written half of the ASI tree's engine declarations (engine.h, written by tools/asi-headers.py, is the other):
// basic types, the macros the shared co-op files use, the call helper, the maths classes and the pool template. A class
// defined here is left out of engine.h. Own code.
#pragma once
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <math.h>
#include <unordered_map>
#include "../addr/exe.h"

#define A3(v10, v11, steam) EXE_AT(v10)	// a generated thunk's address: plugin-sdk's 1.1 one, where it has it, is checked against the table by tools/addr11.py
// An address of the exe as a callable: a function pointer, or a member function pointer (which gives the method's own ABI,
// hidden return pointer included).
// A function our Hook took at its callers is reached through the hook here too, as an entry detour would have it (patch::Redirect).
namespace patch { uintptr_t Redirect(uintptr_t fn); }
template<class F> inline F
AsiFn(uintptr_t a)
{
	static_assert(sizeof(F) == sizeof(a), "member pointer of an incomplete class");
	a = patch::Redirect(a);
	F f;
	memcpy(&f, &a, sizeof(a));
	return f;
}
// a field this repo added to an engine class: the original object has no room for it, so it is kept beside it, by the object's address
template<class T, int N> inline T &AsiSide(const void *o) { static std::unordered_map<const void *, T> m; return m[o]; }

#include "../addr.h"
#include "engine_base.h"
// Constants below: provenance. World size and sector counts: plugin-sdk plugin_III/game_III/CWorld.h.
#define NUMSECTORS_X 100
#define NUMSECTORS_Y 100
#define WORLD_MIN_X (-2000.0f)
#define WORLD_MIN_Y (-2000.0f)
#define WORLD_MAX_X 2000.0f
#define WORLD_MAX_Y 2000.0f
// CD sector size (2048 bytes, the streaming unit of CdStream). SLOT_COUNT: save slots, the exe loops 0..7 in C_PcSave::PopulateSlotInfo
// (0x592090: `cmp eax, 8`).
// NUM_RESTART_POINTS: CRestart's hospital/police arrays hold 8 (plugin-sdk CRestart.h). NUMAUDIOCOLLISIONS: cAudioManager's two collision
// queues hold 10 each (plugin-sdk cAudioManager.h).
#define CDSTREAM_SECTOR_SIZE 2048
#define SLOT_COUNT 8
#define NUM_RESTART_POINTS 8
#define NUMAUDIOCOLLISIONS 10
// The script-sphere cylinder, as the exe draws it: the PlaceMarkerSet call at 0x44FB0A pushes r 0, g 128, b 255, a 128, period 0x800,
// fraction [0x5EF6F4] = 0.1f.
#define SPHERE_MARKER_R 0
#define SPHERE_MARKER_G 128
#define SPHERE_MARKER_B 255
#define SPHERE_MARKER_A 128
#define SPHERE_MARKER_PULSE_PERIOD 2048
#define SPHERE_MARKER_PULSE_FRACTION 0.1f
#define SCREEN_WIDTH (static_cast<float>(RsGlobal.width))
#define SCREEN_HEIGHT (static_cast<float>(RsGlobal.height))
// the HUD's own scale: 1, 1 in the plain exe; beside the widescreen fix its 4:3 proportions and HudWidthScale/HudHeightScale (ui.cpp)
float AsiHudScaleX(void);
float AsiHudScaleY(void);
#define SCREEN_SCALE_X(a) ((a) * SCREEN_WIDTH / 640.0f * AsiHudScaleX())
#define SCREEN_SCALE_Y(a) ((a) * SCREEN_HEIGHT / 448.0f * AsiHudScaleY())

// The game's object pools: a slot's flag byte is its id in the low 7 bits and "free" in the top one; a handle is slot << 8 | flags.
template<class T, class U = T> struct CPool {
	U *m_entries; uint8 *m_flags; int32 m_size; int32 m_allocPtr;
	int GetSize() const { return m_size; }
	bool GetIsFree(int i) const { return (m_flags[i] & 0x80) != 0; }
	T *GetSlot(int i) { return GetIsFree(i) ? nil : (T *)&m_entries[i]; }
	T *GetAt(int handle) { int i = handle >> 8; return i >= 0 && i < m_size && m_flags[i] == (handle & 0xFF) ? (T *)&m_entries[i] : nil; }
	int GetJustIndex_NoFreeAssert(T *e) { return (int)((U *)e - m_entries); }
	int GetJustIndex(T *e) { return GetJustIndex_NoFreeAssert(e); }
	int GetIndex(T *e) { int i = GetJustIndex_NoFreeAssert(e); return i << 8 | m_flags[i]; }
	int GetNoOfUsedSpaces() const { int n = 0; for(int i = 0; i < m_size; i++) n += !GetIsFree(i); return n; }
	int GetNoOfFreeSpaces() const { return m_size - GetNoOfUsedSpaces(); }
};
struct CObject;
struct CCutsceneHead;
struct CPed;
struct CPlayerPed;
struct CVehicle;
struct CAutomobile;
struct cAudioScriptObject;
struct CBuilding;
struct CDummy;
struct CDummyPed;
struct CEntryInfoNode;
struct CPtrNode;
struct CTreadable;
// each pool's entry type and its biggest class, as the exe sizes its slots
typedef CPool<CObject, CCutsceneHead> CObjectPool;
typedef CPool<CPed, CPlayerPed> CPedPool;
typedef CPool<CVehicle, CAutomobile> CVehiclePool;
typedef CPool<cAudioScriptObject> CAudioScriptObjectPool;
typedef CPool<CBuilding> CBuildingPool;
typedef CPool<CDummy, CDummyPed> CDummyPool;
typedef CPool<CEntryInfoNode> CEntryInfoNodePool;
typedef CPool<CPtrNode> CCPtrNodePool;
typedef CPool<CTreadable> CTreadablePool;

// NUMBIGMESSAGES: CMessages::BIGMessages[6] (plugin-sdk CMessages.h; CMessages::Init 0x529310 clears 6). MAX_PARTICLEOBJECTS: the exe's
// particle-object pool, CParticleObject::Initialise (0x4BC440)
// links 100 entries of 0x88 bytes.
// rpCLUMP: RenderWare's object type for a clump (plugin-sdk rw/rpworld.h). METERS_PER_SECOND_TO_GAME_SPEED: one game speed unit is a
// distance per timestep of 20 ms (1/50 s).
#define NUMBIGMESSAGES 6
#define MAX_PARTICLEOBJECTS (100)
#define rpCLUMP 2
// CPed::m_pWeaponModel: the original's CPed has no weapon atomic (VC's), only the in-hand weapon's model id, -1 with none
// (CPed::AddWeaponModel sets it, RemoveWeaponModel puts -1 back: re3 Ped.cpp). The shared files test VC's pointer for nil.
struct AsiWepModel {
	int32_t id;
	explicit operator bool() const { return id >= 0; }
};

// What the original game does not have and the shared files name. The values say what the original does.
// Island loading: the original keeps one island's collision in memory (LOW). Keeping every island's (MEDIUM) is not built yet.
// Entities live in the exe's pools: `new` is the exe's own allocator for the class (found before each constructor call in the 1.0 code:
// CPed 0x4C5220, CVehicle 0x551120, CObject 0x4BAE70), and `delete` is the object's own deleting destructor (vtable entry 0), which
// runs the exe's destructor and gives the pool slot back. The destructor these headers declare is empty, so nothing runs twice. A full
// pool gives nil: `noexcept` keeps the callers' nil checks (and skips the constructor).
#define ASI_POOLED(newAt) \
	static void *operator new(size_t n) noexcept { return AsiFn<void *(__cdecl *)(size_t)>(newAt)(n); } \
	static void operator delete(void *p) { (**(void (__thiscall ***)(void *, int))p)(p, 1); }
#define ASI_MEMBERS_CPed ASI_POOLED(FN_CPed_operator_new)
#define ASI_MEMBERS_CVehicle ASI_POOLED(FN_CVehicle_operator_new)
#define ASI_MEMBERS_CObject ASI_POOLED(FN_CObject_operator_new)
#define ASI_MEMBERS_CCamera static inline bool bFreeCam = false;	// co-op's FREE_CAM: the original has no free camera
// co-op's GTA_PS2_STUFF controller cheats (missing.cpp): the PC original reads keyboard cheats only
#define ASI_MEMBERS_CPad void AddToCheatString(char c);
#define ASI_MEMBERS_CMenuManager enum { ISLAND_LOADING_LOW, ISLAND_LOADING_MEDIUM, ISLAND_LOADING_HIGH }; \
	static inline int8 m_PrefsIslandLoading = ISLAND_LOADING_LOW;
#define ISLAND_LOADING_IS(p) if(CMenuManager::m_PrefsIslandLoading == CMenuManager::ISLAND_LOADING_##p)
#define ISLAND_LOADING_ISNT(p) if(CMenuManager::m_PrefsIslandLoading != CMenuManager::ISLAND_LOADING_##p)
inline void *IsClumpSkinned(void *) { return nil; }	// no skinned models
// the exe's pool: the audio manager frees a played one-shot object there (one from the DLL's heap corrupted it, VC's sounds)
#define ASI_MEMBERS_cAudioScriptObject static void *operator new(size_t n) { return ((void *(__cdecl *)(int))FN_cAudioScriptObject_operator_new)(n); } \
	static void operator delete(void *p) { ((void (__cdecl *)(void *))FN_cAudioScriptObject_operator_delete)(p); }
