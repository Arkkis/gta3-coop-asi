// inline.h -- the engine functions the original exe has no copy of (its compiler put them in line at every use), written
// for this tree from the data layout. Own code. Included at the end of engine.h.
#pragma once
#include <stdlib.h>
#include <cmath>
#include <cstdlib>

#include "engine_inline.h"
#include "calls.h"
// the C library's, under the name the shared files use: this game's only
inline void mysrand(unsigned int seed) { std::srand(seed); }
// the exe's constructor clears m_attachment and m_hasRwMatrix; our own body, so a static CMatrix (coop_standin.cpp's playerStack)
// calls no exe code while the DLL loads: in the crash watcher's rundll32 nothing is mapped there and Windows failed the load
inline CMatrix::CMatrix(void)
{
	AsiAt<void *>(this, 0x40) = nil;
	AsiAt<bool>(this, 0x44) = false;
}
inline CMatrix Invert(const CMatrix &m)	// of a rotation and a translation: the transpose, and the position turned back
{
	CMatrix r;
	memset((void *)&r, 0, sizeof(r));
	r.GetRight() = CVector(m.GetRight().x, m.GetForward().x, m.GetUp().x);
	r.GetForward() = CVector(m.GetRight().y, m.GetForward().y, m.GetUp().y);
	r.GetUp() = CVector(m.GetRight().z, m.GetForward().z, m.GetUp().z);
	r.GetPosition() = Multiply3x3(m.GetPosition(), m) * -1.0f;
	return r;
}

// ---- CPlaceable, CEntity, CPhysical
inline CMatrix &CPlaceable::GetMatrix(void) { return m_matrix; }
inline CVector &CPlaceable::GetRight(void) { return m_matrix.GetRight(); }
inline CVector &CPlaceable::GetForward(void) { return m_matrix.GetForward(); }
inline CVector &CPlaceable::GetUp(void) { return m_matrix.GetUp(); }
inline void
CPlaceable::SetOrientation(float x, float y, float z)
{
	CVector pos = m_matrix.GetPosition();
	m_matrix.SetRotate(x, y, z);
	m_matrix.GetPosition() = pos;
}
inline int16 CEntity::GetModelIndex(void) const { return m_modelIndex; }
inline uint8 CEntity::GetStatus(void) const { return m_status; }
// in line in the exe: CCamera::m_bUseMouse3rdPerson (the garage case left out)
inline bool
CCam::Using3rdPersonMouseCam(void)
{
	return *(bool *)ADDR_CCamera_m_bUseMouse3rdPerson && Mode == MODE_FOLLOWPED;
}
inline void CEntity::SetStatus(uint8 s) { m_status = s; }
inline bool CEntity::GetIsStatic(void) const { return bIsStatic; }
inline void CEntity::SetIsStatic(bool s) { bIsStatic = s; }
inline bool CEntity::IsBuilding(void) { return m_type == 1; }
inline bool CEntity::IsVehicle(void) { return m_type == 2; }
inline bool CEntity::IsPed(void) { return m_type == 3; }
inline bool CEntity::IsObject(void) { return m_type == 4; }
inline bool CEntity::IsDummy(void) { return m_type == 5; }
inline RpClump *CEntity::GetClump(void) { return (RpClump *)m_rwObject; }
inline CColModel *CBaseModelInfo::GetColModel(void) { return m_colModel; }
inline void
CBaseModelInfo::SetColModel(CColModel *col, bool owns)
{
	m_colModel = col;
	m_bOwnsColModel = owns;
}
inline char *CBaseModelInfo::GetModelName(void) { return m_name; }
inline void CBaseModelInfo::SetModelName(const char *name) { strcpy(m_name, name); }
inline uint8 CBaseModelInfo::GetModelType(void) const { return m_type; }
inline uint16 CBaseModelInfo::GetNumRefs(void) const { return m_refCount; }
inline RwObject *
CBaseModelInfo::GetRwObject(void)
{
	return (this->*AsiFn<RwObject *(CBaseModelInfo::*)(void)>((uintptr_t)AsiAt<void **>(this, 0)[5]))();
}
inline CBaseModelInfo *AsiModelInfo(int id) { return (*(CBaseModelInfo *(*)[1])ADDR_CModelInfo_ms_modelInfoPtrs)[id]; }
inline CColModel *CEntity::GetColModel(void) { return AsiModelInfo(m_modelIndex)->GetColModel(); }
inline bool IsPedModel(int16 id) { return AsiModelInfo(id)->GetModelType() == 6; }
inline const CVector &CPhysical::GetMoveSpeed(void) { return m_vecMoveSpeed; }
inline void CPhysical::SetMoveSpeed(float x, float y, float z) { m_vecMoveSpeed = CVector(x, y, z); }
inline void CPhysical::SetTurnSpeed(float x, float y, float z) { m_vecTurnSpeed = CVector(x, y, z); }
inline CVector CPhysical::GetSpeed(void) { return m_vecMoveSpeed + m_vecMoveFriction; }
inline void CPhysical::SetDamagedPieceRecord(uint16 piece, float impulse, CEntity *entity, CVector dir)
{
	m_nDamagePieceType = piece;
	m_fDamageImpulse = impulse;
	m_pDamageEntity = entity;
	entity->RegisterReference(&m_pDamageEntity);
	m_vecDamageNormal = dir;
}

// ---- CPed, CVehicle
inline PedState CPed::GetPedState(void) { return m_nPedState; }
inline void CPed::SetPedState(PedState s) { m_nPedState = s; }
inline bool CPed::DyingOrDead(void) { return m_nPedState == 48 || m_nPedState == 49; }
inline bool CPed::EnteringCar(void) { return m_nPedState == 52 || m_nPedState == 50; }
inline bool CPed::OnGround(void) { return m_nPedState == 36 || m_nPedState == 48 || m_nPedState == 49; }
inline bool CPed::InVehicle(void) { return bInVehicle && m_pMyVehicle; }
inline CWeapon &CPed::GetWeapon(uint8 n) { return m_weapons[n]; }
inline CWeapon *CPed::GetWeapon(void) { return &m_weapons[m_currentWeapon]; }
// the seat anim is freed with the model
inline void
CPed::DeleteRwObject(void)
{
	m_pVehicleAnim = nil;
	(this->*AsiFn<void (CEntity::*)(void)>(FN_CEntity_DeleteRwObject))();
}
inline bool CVehicle::IsCar(void) { return m_vehType == 0; }
inline bool CVehicle::IsBoat(void) { return m_vehType == 1; }
inline bool CVehicle::IsTrain(void) { return m_vehType == 2; }
inline bool CVehicle::IsHeli(void) { return m_vehType == 3; }
inline bool CVehicle::IsPlane(void) { return m_vehType == 4; }
inline bool CVehicle::IsBike(void) { return m_vehType == 5; }
// taxi, cabbie, borgnine
inline bool
CVehicle::IsTaxi(void)
{
	return m_modelIndex == 110 || m_modelIndex == 128 || m_modelIndex == 148;
}
inline CVehicleModelInfo *CVehicle::GetModelInfo(void) { return (CVehicleModelInfo *)AsiModelInfo(m_modelIndex); }
inline const CVector &CVehicleModelInfo::GetFrontSeatPosn(void) { return m_positions[m_vehicleType == 1 ? 0 : 2]; }

// ---- small classes
inline CVector &CPathNode::GetPosition(void) { return pos; }
inline float CPathNode::GetX(void) { return pos.x; }
inline float CPathNode::GetY(void) { return pos.y; }
inline float CPathNode::GetZ(void) { return pos.z; }
inline uint16 CPathFind::ConnectedNode(int id) { return m_connections[id]; }
inline float CGarage::GetGarageCenterX(void) { return (m_fX1 + m_fX2) / 2; }
inline float CGarage::GetGarageCenterY(void) { return (m_fY1 + m_fY2) / 2; }
inline bool CGarage::IsUsed(void) { return m_eGarageType != 0; }
inline int32 CWanted::GetWantedLevel(void) { return m_nWantedLevel; }
inline bool CWanted::IsIgnored(void) { return m_bIgnoredByCops || m_bIgnoredByEveryone; }
inline bool CAnimBlendAssociation::IsRunning(void) { return (flags & 1) != 0; }
inline bool CAnimBlendAssociation::IsRepeating(void) { return (flags & 2) != 0; }
inline void CAnimBlendAssociation::SetRun(void) { flags |= 1; }
inline CRunningScript *CRunningScript::GetNext(void) const { return next; }
inline void CRunningScript::AddScriptToList(CRunningScript **list)	// next at 0, previous at 4
{
	next = *list;
	AsiAt<CRunningScript *>(this, 4) = nil;
	if(*list) AsiAt<CRunningScript *>(*list, 4) = this;
	*list = this;
}
inline void CRunningScript::RemoveScriptFromList(CRunningScript **list)
{
	CRunningScript *prev = AsiAt<CRunningScript *>(this, 4);
	if(prev) prev->next = next; else *list = next;
	if(next) AsiAt<CRunningScript *>(next, 4) = prev;
}
// the exe's CFont::SetColor takes a CRGBA*, the generated thunk pushed the value (the exe read it as an address: host crash in the HUD)
inline void CFont::SetColor(CRGBA col) { AsiFn<void (__cdecl *)(CRGBA *)>(FN_CFont_SetColor)(&col); }
inline bool CPad::GetFJustDown(int n) { return NewKeyState.F[n] && !OldKeyState.F[n]; }
inline bool CPad::ArePlayerControlsDisabled(void) { return DisablePlayerControls != 0; }
inline void CPad::SetDisablePlayerControls(uint8 who) { DisablePlayerControls |= who; }
inline void CPad::SetEnablePlayerControls(uint8 who) { DisablePlayerControls &= ~who; }
inline bool CPad::IsPlayerControlsDisabledBy(uint8 who) { return DisablePlayerControls & who; }

// ---- statics
inline uint8 CClock::GetHours(void) { return ms_nGameClockHours; }
inline uint8 CClock::GetMinutes(void) { return ms_nGameClockMinutes; }
inline int16 CClock::GetSeconds(void) { return ms_nGameClockSeconds; }
inline const uint32 &CTimer::GetFrameCounter(void) { return m_FrameCounter; }
// plugin-sdk types the global int: a plain return would bind a temporary
inline const uint32 &
CTimer::GetTimeInMilliseconds(void)
{
	return reinterpret_cast<const uint32 &>(m_snTimeInMilliseconds);
}
inline const float &CTimer::GetTimeScale(void) { return ms_fTimeScale; }
inline const float &CTimer::GetTimeStep(void) { return ms_fTimeStep; }
inline void CTimer::SetTimeScale(float s) { ms_fTimeScale = s; }
inline int32 CTimeCycle::GetSkyTopRed(void) { return m_nCurrentSkyTopRed; }
inline int32 CTimeCycle::GetSkyTopGreen(void) { return m_nCurrentSkyTopGreen; }
inline int32 CTimeCycle::GetSkyTopBlue(void) { return m_nCurrentSkyTopBlue; }
inline bool CCutsceneMgr::HasLoaded(void) { return ms_loaded; }
inline bool CCutsceneMgr::IsRunning(void) { return ms_running; }
inline bool CCutsceneMgr::IsCutsceneProcessing(void) { return ms_cutsceneProcessing; }
inline void CCutsceneMgr::StartCutsceneProcessing(void) { ms_cutsceneProcessing = true; }
inline void CCutsceneMgr::StopCutsceneProcessing(void) { ms_cutsceneProcessing = false; }
inline int32 CCutsceneMgr::GetNumCutsceneObjs(void) { return ms_numCutsceneObjs; }
inline void CCutsceneMgr::SetCutsceneOffset(const CVector &v) { ms_cutsceneOffset = v; }
inline char *CCutsceneMgr::GetCutsceneName(void) { return (char *)ADDR_CCutsceneMgr_ms_cutsceneName; }
inline CCutsceneObject *
CCutsceneMgr::GetCutsceneObject(int i)
{
	return (*(CCutsceneObject *(*)[1])ADDR_CCutsceneMgr_ms_pCutsceneObjects)[i];
}
inline CPtrList &CWorld::GetBigBuildingList(eLevelName level) { return (*(CPtrList (*)[1])ADDR_CWorld_ms_bigBuildingsList)[level]; }
// 100 x 100 sectors of 40 m, the map centred
inline int
CWorld::GetSectorIndexX(float x)
{
	return (int)(x / 40.0f + 50.0f);
}
inline int CWorld::GetSectorIndexY(float y) { return (int)(y / 40.0f + 50.0f); }
inline const char *CFileMgr::GetDirName(void) { return (const char *)ADDR_CFileMgr_ms_dirName; }
inline char *CFileMgr::GetRootDirName(void) { return (char *)ADDR_CFileMgr_ms_rootDirName; }
inline uint32 CPedType::GetFlag(int type) { return (*(CPedType *(*)[1])ADDR_CPedType_ms_apPedType)[type]->m_flag; }
inline int32 *CTheScripts::GetPointerToScriptVariable(int off) { return (int32 *)(ADDR_CTheScripts_ScriptSpace + off); }
// the script starts with a jump over its variables
inline int32
CTheScripts::GetSizeOfVariableSpace(void)
{
	return *(int32 *)(ADDR_CTheScripts_ScriptSpace + 3);
}
inline int16
CTheScripts::Read2BytesFromScript(uint32 *ip)
{
	int16 v = *(int16 *)(ADDR_CTheScripts_ScriptSpace + *ip);
	*ip += 2;
	return v;
}
inline CAnimBlendAssocGroup *
CAnimManager::GetAssocGroup(int i)
{
	return *(CAnimBlendAssocGroup **)ADDR_CAnimManager_ms_aAnimAssocGroups + i;
}
inline CAnimBlendAssociation *
CAnimManager::GetAnimAssociation(AssocGroupId g, AnimationId a)
{
	return AsiFn<CAnimBlendAssociation *(__cdecl *)(int, int)>(FN_CAnimManager_GetAnimAssociation)(g, a);
}
inline CPedPool *CPools::GetPedPool(void) { return ms_pPedPool; }
inline CDummyPool *CPools::GetDummyPool(void) { return ms_pDummyPool; }
inline CTreadablePool *CPools::GetTreadablePool(void) { return ms_pTreadablePool; }
inline CCPtrNodePool *CPools::GetPtrNodePool(void) { return ms_pPtrNodePool; }
inline CEntryInfoNodePool *CPools::GetEntryInfoNodePool(void) { return ms_pEntryInfoNodePool; }
inline CAudioScriptObjectPool *CPools::GetAudioScriptObjectPool(void) { return ms_pAudioScriptObjectPool; }
inline int CTxdStore::GetNumFreeSlots(void) { return ms_pTxdPool->GetNoOfFreeSpaces(); }
inline uint16 CGeneral::GetRandomNumber(void) { return rand() & 0xFFFF; }
inline float
CGeneral::GetRandomNumberInRange(float low, float high)
{
	return low + (high - low) * (rand() / (RAND_MAX + 1.0f));
}
inline int32
CGeneral::GetRandomNumberInRange(int32 low, int32 high)
{
	return low + (int32)((high - low) * (rand() / (RAND_MAX + 1.0f)));
}
inline bool CGeneral::faststrcmp(const char *a, const char *b) { return strcmp(a, b) != 0; }	// true: they differ
inline bool CGeneral::faststricmp(const char *a, const char *b) { return _stricmp(a, b) != 0; }

// ---- RenderWare 3.3 objects: the fields its header macros read
inline uint8 RwObjectGetType(const RwObject *o) { return AsiAt<uint8>(o, 0); }
inline RwFrame *RpClumpGetFrame(const RpClump *c) { return AsiAt<RwFrame *>(c, 4); }
inline RwFrame *RpAtomicGetFrame(const RpAtomic *a) { return AsiAt<RwFrame *>(a, 4); }
inline uint32 RpAtomicGetFlags(const RpAtomic *a) { return AsiAt<uint8>(a, 2); }
inline RpGeometry *RpAtomicGetGeometry(const RpAtomic *a) { return AsiAt<RpGeometry *>(a, 0x18); }
inline RwMatrix *RwFrameGetMatrix(RwFrame *f) { return &AsiAt<RwMatrix>(f, 0x10); }
inline RwRaster *RwCameraGetRaster(const RwCamera *c) { return AsiAt<RwRaster *>(c, 0x60); }
inline const RwV2d *RwCameraGetViewWindow(const RwCamera *c) { return &AsiAt<RwV2d>(c, 0x68); }
inline int32 RwRasterGetWidth(const RwRaster *r) { return AsiAt<int32>(r, 0xC); }
inline int32 RwRasterGetHeight(const RwRaster *r) { return AsiAt<int32>(r, 0x10); }
// f is one of the frames under r (RwFrame: child 0x98, next 0x9C)
inline bool AsiFrameUnder(RwFrame *r, RwFrame *f, int depth = 0)
{
	for(; r && depth < 64; r = AsiAt<RwFrame *>(r, 0x9C))
		if(r == f || AsiFrameUnder(AsiAt<RwFrame *>(r, 0x98), f, depth + 1)) return true;
	return false;
}
inline void CPed::TransformToNode(CVector &pos, int node)	// a point of a body part's frame into the world
{
	RwFrame *f = m_pFrames[node] ? AsiAt<RwFrame *>(m_pFrames[node], 0x10) : nil;
	RpClump *clump = m_rwObject && RwObjectGetType(m_rwObject) == 2 ? (RpClump *)m_rwObject : nil;	// rpCLUMP
	if(!f || !clump || !AsiFrameUnder(RpClumpGetFrame(clump), f)){
		// a skinned ped (III_Anim.asi): the slot holds a bone's keyframe, not a frame. The hand's place is estimated from the ped's
		// own matrix: right hand, held forward at the shoulder (only shots' visual start uses it)
		CVector p = pos + CVector(0.2f, 0.45f, 0.5f);
		pos = GetMatrix() * p;
		return;
	}
	RwMatrix *m = RwFrameGetLTM(f);
	CVector p = pos;
	pos.x = p.x * m->right.x + p.y * m->up.x + p.z * m->at.x + m->pos.x;
	pos.y = p.x * m->right.y + p.y * m->up.y + p.z * m->at.y + m->pos.y;
	pos.z = p.x * m->right.z + p.y * m->up.z + p.z * m->at.z + m->pos.z;
}
inline CBaseModelInfo *CModelInfo::GetModelInfo(int id) { return AsiModelInfo(id); }
inline void CPhysical::ApplyMoveForce(const CVector &j) { ApplyMoveForce(j.x, j.y, j.z); }
// the exe's functions of these names take other arguments (three floats, a hidden result pointer): own bodies
inline void CPlaceable::SetPosition(const CVector &pos) { m_matrix.GetPosition() = pos; }
inline void
CMatrix::Translate(const CVector &trans)
{
	CVector &p = GetPosition();
	p.x += trans.x;
	p.y += trans.y;
	p.z += trans.z;
}
inline const CVector &
CPlayerInfo::GetPos(void)
{
	static CVector r;
	(this->*AsiFn<CVector *(CPlayerInfo::*)(CVector *)>(FN_CPlayerInfo_GetPos))(&r);
	return r;
}
// the exe has only the member of this name; the status word holds four bits a panel
inline int32
CDamageManager::GetPanelStatus(uint32 panelstatus, int32 panel)
{
	return (panelstatus >> (panel * 4)) & 0xF;
}
// The original's peds are several atomics (not one skinned atomic), and a clone lists them in the
// other order than its source: "first" here is the atomic with the lowest geometry address, the same one in a model's clump and in every
// clone of it (the shared code compares an avatar's first geometry with its model's to see an outfit change; by list order it re-dressed
// the avatar every frame).
inline RpAtomic *
AsiLowestAtomic(RpAtomic *a, void *data)
{
	RpAtomic **best = (RpAtomic **)data;
	if(!*best || RpAtomicGetGeometry(a) < RpAtomicGetGeometry(*best)) *best = a;
	return a;
}
inline RpAtomic *
GetFirstAtomic(RpClump *clump)
{
	RpAtomic *best = nil;
	RpClumpForAllAtomics(clump, AsiLowestAtomic, &best);
	return best;
}
// not in the tables: found by the idle list it takes from
inline CRunningScript *
CTheScripts::StartNewScript(uint32 ip)
{
	return ((CRunningScript *(__cdecl *)(uint32))FN_CTheScripts_StartNewScript)(ip);
}
// the loading record of a model (or STREAM_OFFSET_TXD + a texture dictionary): the table is where the exe's own code looks for it. A limit
// adjuster allocates a larger one and rewrites those operands; what stays at the old address never loads anything
inline CStreamingInfo &
CStreaming::Info(int32 id)
{
	uintptr_t loadStates = *(uintptr_t *)SITE_CStreaming_HasModelLoaded_loadState_operand;
	return ((CStreamingInfo *)(loadStates - offsetof(CStreamingInfo, m_loadState)))[id];
}
// the CAR_DOOR_FLAG_ values
inline uint8
GetCarDoorFlag(int32 node)
{
	return node == CAR_DOOR_LF ? 1 : node == CAR_DOOR_LR ? 2 : node == CAR_DOOR_RF ? 4 : node == CAR_DOOR_RR ? 8 : 0;
}
// MI_GLASS1..8: int16s 4 bytes apart in the exe (it compares words)
inline bool
IsGlass(int16 id)
{
	for(int i = 0; i < 8; i++) if(id == *(int16 *)(ADDR_MI_GLASS1_ids + 4 * i)) return true;
	return false;
}
inline void
CPed::SetWeaponLockOnTarget(CEntity *target)
{
	m_pPointGunAt = target;
	if(target) target->RegisterReference(&m_pPointGunAt);
}

// Fields of the 1.0 exe's classes the generated engine.h does not carry: one accessor per field, named for it (offsets: the exe's layout,
// the field names from the comments they replaced).
inline void *&PedVehicleAnim(void *ped) { return AsiAt<void *>(ped, 0x1D8); }	// CPed::m_pVehicleAnim (the seat anim, freed with the clump)
inline CPed **PedNearPeds(void *ped) { return (CPed **)((char *)ped + 0x4F4); }	// CPed::m_nearPeds
inline int16 &PedNumNearPeds(void *ped) { return *(int16 *)((char *)ped + 0x51C); }	// CPed::m_numNearPeds
inline bool &MenuWantToRestart(void *menu) { return AsiAt<bool>(menu, 0x114); }	// CMenuManager::m_bWantToRestart (WinMain tests it at 0x582F46)
inline bool &MenuWantToLoad(void *menu) { return AsiAt<bool>(menu, 0x454); }	// CMenuManager::m_bWantToLoad (WinMain tests it at 0x582F8F)
inline bool MenuActiveFlag(void *menu) { return *((uint8 *)menu + 0x111); }	// CMenuManager::m_bMenuActive
inline int32 &MenuCurrScreen(void *menu) { return *(int32 *)((char *)menu + 0x548); }	// CMenuManager::m_nCurrScreen
inline int32 &MenuPrevScreen(void *menu) { return *(int32 *)((char *)menu + 0x554); }	// CMenuManager::m_nPrevScreen
inline int32 &MenuCurrOption(void *menu) { return *(int32 *)((char *)menu + 0x54C); }	// CMenuManager::m_nCurrOption
inline bool &MenuRenderGameInMenu(void *menu) { return AsiAt<bool>(menu, 0x452); }	// CMenuManager::m_bRenderGameInMenu
inline float &MouseStateY(void *mouse) { return AsiAt<float>(mouse, 0xC); }	// CMouseControllerState::y, after x
inline bool &CamLookingLeft(void *cam) { return AsiAt<bool>(cam, 8); }	// CCam::m_bLookingLeft
inline bool &CamLookingRight(void *cam) { return AsiAt<bool>(cam, 9); }	// CCam::m_bLookingRight
inline CVector &CamSourcePos(void *cam) { return AsiAt<CVector>(cam, 0x14C); }	// CCam::m_vecSource
inline float &WeaponInfoRange(void *info) { return AsiAt<float>(info, 4); }	// CWeaponInfo::m_fRange
inline uintptr_t &EntityVtable(void *entity) { return AsiAt<uintptr_t>(entity, 0); }	// CEntity: the vtable, which tells its class
inline uint8 &EntityTypeAndStatus(void *entity) { return AsiAt<uint8>(entity, 0x50); }	// CEntity::m_type (the low 3 bits) and m_status (the high 5)
inline uint32 &EntityFlagWord(void *entity, int i) { return AsiAt<uint32>(entity, 0x50 + 4*i); }	// CEntity: m_type, m_status and the flag bits, as two words
inline uint8 &PedStayFlags(void *ped) { return AsiAt<uint8>(ped, 0x158); }	// CPed: the flag byte of bKindaStayInSamePlace
inline bool PedFleesAfterExit(void *ped) { return (AsiAt<uint8>(ped, 0x158) & 0x80) != 0; }	// CPed::bFleeAfterExitingCar
inline void PedFleesAfterExitSet(void *ped, bool on)
{
	uint8 &f = AsiAt<uint8>(ped, 0x158);
	f = on ? f | 0x80 : f & ~0x80;
}
// getting out it leaves the door open: that flag, or the one of a ped off to fight who jacked it (both read by CPed::PedAnimStepOutCarCB)
inline bool PedLeavesDoorOpen(void *ped) { return PedFleesAfterExit(ped) || (AsiAt<uint8>(ped, 0x15A) & 0x40) != 0; }
inline uint32 &ObjectEndOfLifeTime(void *object) { return AsiAt<uint32>(object, 0x184); }	// CObject::m_nEndOfLifeTime
inline RwFrame *&CutsceneHeadNode(void *head) { return AsiAt<RwFrame *>(head, 0x198); }	// CCutsceneHead::m_pHeadNode
inline char *&VehicleHandling(void *veh) { return AsiAt<char *>(veh, 0x128); }	// CVehicle::m_pHandlingData
inline uint8 &VehicleCurrentGear(void *veh) { return AsiAt<uint8>(veh, 0x204); }	// CVehicle::m_nCurrentGear
inline void *HandlingTransmission(void *handling) { return &AsiAt<char>(handling, 0x34); }	// tHandlingData::m_transmissionData
inline uint8 &TransmissionNumGears(void *transmission) { return AsiAt<uint8>(transmission, 0x4A); }	// cTransmission::m_nNumberOfGears
inline uint8 *AutomobileWheelsOnGround(void *car) { return &AsiAt<uint8>(car, 0x590); }	// CAutomobile::m_nWheelsOnGround, then the drive wheels, now and before
inline float &HeliSearchLightX(void *heli) { return AsiAt<float>(heli, 0x2AC); }	// CHeli::m_fSearchLightX
inline float &HeliSearchLightY(void *heli) { return AsiAt<float>(heli, 0x2B0); }	// CHeli::m_fSearchLightY
inline float &HeliSearchLightIntensity(void *heli) { return AsiAt<float>(heli, 0x2C4); }	// CHeli::m_fSearchLightIntensity
inline uint32 &PlaneFrameWhenHit(void *plane) { return AsiAt<uint32>(plane, 0x294); }	// CPlane::m_nFrameWhenHit
inline uint8 &PlaneHasBeenHit(void *plane) { return AsiAt<uint8>(plane, 0x298); }	// CPlane::m_bHasBeenHit
inline uint8 &AutoPilotCurrentLane(void *autoPilot) { return AsiAt<uint8>(autoPilot, 0x2B); }	// CAutoPilot::m_nCurrentLane
inline uint8 &AutoPilotNextLane(void *autoPilot) { return AsiAt<uint8>(autoPilot, 0x2C); }	// CAutoPilot::m_nNextLane (plugin-sdk: m_nCurrentPathDirection)
inline uint8 &WantedMaxCops(void *wanted) { return AsiAt<uint8>(wanted, 0x11); }	// CWanted::m_nMaxCopsInPursuit
inline uint8 &WantedMaxCopCars(void *wanted) { return AsiAt<uint8>(wanted, 0x12); }	// CWanted::m_nMaxCopCarsInPursuit
inline CVehicle *&AudioParamsVehicle(void *params) { return AsiAt<CVehicle *>(params, 8); }	// cVehicleParams::m_pVehicle
inline int32 &AudioScriptStatusIndex(void *object) { return AsiAt<int32>(object, 0x10); }	// cAudioScriptObject::m_nStatusIndex, below 0 an error
inline CVector &ShotInfoStartPos(void *shot) { return AsiAt<CVector>(shot, 4); }	// CShotInfo::m_vecStartPos
inline float &ShotInfoRadius(void *shot) { return AsiAt<float>(shot, 0x1C); }	// CShotInfo::m_fRadius
inline CEntity *&ShotInfoSource(void *shot) { return AsiAt<CEntity *>(shot, 0x20); }	// CShotInfo::m_pSourceEntity
inline uint8 &ShotInfoInUse(void *shot) { return AsiAt<uint8>(shot, 0x28); }	// CShotInfo::m_bExist
inline wchar *&PhoneMessage(void *phone, int i) { return AsiAt<wchar *>(phone, 0xC + 4*i); }	// CPhone::m_pMessages[i]
inline uint32 &PhoneStartTimer(void *phone) { return AsiAt<uint32>(phone, 0x24); }	// CPhone::m_nStartTimer
inline int32 &ScriptTimer(void *script, int i) { return AsiAt<int32>(script, 0x70 + 4*i); }	// CRunningScript::m_anTimers[i]
inline int32 &PoolSize(void *pool) { return AsiAt<int32>(pool, 8); }	// CPool::m_size, after m_entries and m_flags
inline int32 &AnimAssocNumNodes(void *assoc) { return AsiAt<int32>(assoc, 0xC); }	// CAnimBlendAssociation::m_nNumBlendNodes
inline uintptr_t &AnimAssocHierarchyAddr(void *assoc) { return AsiAt<uintptr_t>(assoc, 0x14); }	// hierarchy as a number, for a range check
inline void *&AnimAssocNodes(void *assoc) { return AsiAt<void *>(assoc, 0x10); }	// CAnimBlendAssociation::nodes
inline RwFrame *&RwFrameChild(void *frame) { return AsiAt<RwFrame *>(frame, 0x98); }	// RwFrame::child
inline RwFrame *&RwFrameNext(void *frame) { return AsiAt<RwFrame *>(frame, 0x9C); }	// RwFrame::next
inline RwMatrix *RwFrameStoredLTM(void *frame) { return &AsiAt<RwMatrix>(frame, 0x50); }	// RwFrame::ltm as it stands: RwFrameGetLTM works it out first
inline int32 &HAnimNumNodes(void *hier) { return AsiAt<int32>(hier, 4); }	// RpHAnimHierarchy::numNodes
inline uint8 *&HAnimNodeInfo(void *hier) { return AsiAt<uint8 *>(hier, 0x30); }	// RpHAnimHierarchy::pNodeInfo, a bone each
inline int32 &HAnimNodeId(void *nodeInfo, int i) { return AsiAt<int32>(nodeInfo, 16*i); }	// RpHAnimNodeInfo::nodeID of bone i
inline int32 &HAnimKeyFrameSize(void *hier) { return AsiAt<int32>(hier, 0x3C); }	// RpHAnimHierarchy::currentKeyFrameSize
inline uint8 *HAnimKeyFrames(void *hier) { return &AsiAt<uint8>(hier, 0x5C); }	// RpHAnimHierarchy: the frames of now, behind its fields
inline int &RwEngineStatus(void) { return AsiAt<int>(*(void **)ADDR_RwEngineInstance, 0x14C); }	// RwGlobals::engineStatus
