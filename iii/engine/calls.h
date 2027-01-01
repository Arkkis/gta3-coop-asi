// calls.h -- GTA III: the exe's own functions called straight at their addresses, one inline wrapper each, named after the function
// (addr.h's FN_ name without the C and the underscores). A thunk of engine.h goes through patch::Redirect, so past a hook of ours at the
// function's callers; the ones here do not, but for the last group. Own code. Included by inline.h.
#pragma once
namespace exe {
inline bool PadChangeStationJustDown(CPad *pad) { return ((bool (__thiscall *)(CPad *))FN_CPad_ChangeStationJustDown)(pad); }
inline bool PadExitVehicleJustDown(CPad *pad) { return ((bool (__thiscall *)(CPad *))FN_CPad_ExitVehicleJustDown)(pad); }
inline bool PadGetExitVehicle(CPad *pad) { return ((bool (__thiscall *)(CPad *))FN_CPad_GetExitVehicle)(pad); }
inline bool ObjectCanBeDeleted(CObject *object) { return ((bool (__thiscall *)(CObject *))FN_CObject_CanBeDeleted)(object); }
inline bool PopulationTestRoomForDummyObject(CObject *object) { return ((bool (__cdecl *)(CObject *))FN_CPopulation_TestRoomForDummyObject)(object); }
inline void PopulationConvertToDummyObject(CObject *object) { ((void (__cdecl *)(CObject *))FN_CPopulation_ConvertToDummyObject)(object); }
inline void PopulationConvertToRealObject(CDummy *dummy) { ((void (__cdecl *)(CDummy *))FN_CPopulation_ConvertToRealObject)(dummy); }
inline void RunningScriptProcess(void *script) { ((void (__thiscall *)(void *))FN_CRunningScript_Process)(script); }
inline void RunningScriptCollectParameters(CRunningScript *script, uint32 *ip, int16 count)
{
	((void (__thiscall *)(CRunningScript *, uint32 *, int16))FN_CRunningScript_CollectParameters)(script, ip, count);
}
inline void RunningScriptStoreParameters(CRunningScript *script, uint32 *ip, int16 count)
{
	((void (__thiscall *)(CRunningScript *, uint32 *, int16))FN_CRunningScript_StoreParameters)(script, ip, count);
}
inline int32 TheZonesGetLevelFromPosition(const CVector &pos) { return ((int32 (__cdecl *)(const CVector &))FN_CTheZones_GetLevelFromPosition)(pos); }
inline void CollisionLoadCollisionWhenINeedIt(bool forceChange) { ((void (__cdecl *)(bool))FN_CCollision_LoadCollisionWhenINeedIt)(forceChange); }
inline void EntityDeleteRwObject(CPed *entity) { ((void (__thiscall *)(CPed *))FN_CEntity_DeleteRwObject)(entity); }
inline void PedQuitEnteringCar(void *ped) { ((void (__thiscall *)(void *))FN_CPed_QuitEnteringCar)(ped); }
inline void PedAddWeaponModel(CPed *ped, int model) { ((void (__thiscall *)(CPed *, int))FN_CPed_AddWeaponModel)(ped, model); }
inline void PedRestartNonPartialAnims(CPed *ped) { ((void (__thiscall *)(CPed *))FN_CPed_RestartNonPartialAnims)(ped); }
inline bool PedOurPedCanSeeThisOne(CPed *ped, CEntity *target)
{
	return ((bool (__thiscall *)(CPed *, CEntity *))FN_CPed_OurPedCanSeeThisOne)(ped, target);
}
inline void PedPedSetOutCarCB(CAnimBlendAssociation *assoc, void *ped)
{
	((void (__cdecl *)(CAnimBlendAssociation *, void *))FN_CPed_PedSetOutCarCB)(assoc, ped);
}
inline void VehicleDoFixedMachineGuns(CVehicle *veh) { ((void (__thiscall *)(CVehicle *))FN_CVehicle_DoFixedMachineGuns)(veh); }
inline void HeliPreRenderAlways(CVehicle *heli) { ((void (__thiscall *)(CVehicle *))FN_CHeli_PreRenderAlways)(heli); }
inline int RwEngineGetNumVideoModes(void) { return ((int (__cdecl *)(void))FN_RwEngineGetNumVideoModes)(); }
inline int *RwEngineGetVideoModeInfo(int *info, int mode) { return ((int *(__cdecl *)(int *, int))FN_RwEngineGetVideoModeInfo)(info, mode); }
inline void MenuManagerLoadAllTextures(void *menu) { ((void (__thiscall *)(void *))FN_CMenuManager_LoadAllTextures)(menu); }
inline void MenuManagerUnloadTextures(void *menu) { ((void (__thiscall *)(void *))FN_CMenuManager_UnloadTextures)(menu); }
inline void *RwStreamSkip(void *stream, int size) { return ((void *(__cdecl *)(void *, int))FN_RwStreamSkip)(stream, size); }
inline int RwEngineTerm(void) { return ((int (__cdecl *)(void))FN_RwEngineTerm)(); }
inline void RwRenderStateSet(int state, int value) { ((void (__cdecl *)(int, int))FN_RwRenderStateSet)(state, value); }
inline uint8 *RpSkinAtomicGetHAnimHierarchy(RpAtomic *atomic) { return ((uint8 *(__cdecl *)(RpAtomic *))FN_RpSkinAtomicGetHAnimHierarchy)(atomic); }
inline CVector *FindPlayerCentreOfWorld(int player) { return ((CVector *(__cdecl *)(int))FN_FindPlayerCentreOfWorld)(player); }
inline int AudioManagerCreateEntity(void *audio, int type, void *object)
{
	return ((int (__thiscall *)(void *, int, void *))FN_cAudioManager_CreateEntity)(audio, type, object);
}
inline void AudioManagerSetEntityStatus(void *audio, int entity, int status)
{
	((void (__thiscall *)(void *, int, int))FN_cAudioManager_SetEntityStatus)(audio, entity, status);
}
inline void AudioManagerPlayOneShot(void *audio, int entity, int sound, float volume)
{
	((void (__thiscall *)(void *, int, int, float))FN_cAudioManager_PlayOneShot)(audio, entity, sound, volume);
}
inline void AudioManagerPlayerJustLeftCar(void *audio) { ((void (__thiscall *)(void *))FN_cAudioManager_PlayerJustLeftCar)(audio); }
inline void AudioScriptObjectCtor(void *object) { ((void (__thiscall *)(void *))FN_cAudioScriptObject_ctor)(object); }
inline void C3dMarkersPlaceMarker(uint32 id, uint16 type, CVector &pos, float size, uint8 r, uint8 g, uint8 b, uint8 a,
		uint16 pulsePeriod, float pulseFraction, int16 rotateRate)
{
	((void (__cdecl *)(uint32, uint16, CVector &, float, uint8, uint8, uint8, uint8, uint16, float, int16))FN_C3dMarkers_PlaceMarker)(id,
		type, pos, size, r, g, b, a, pulsePeriod, pulseFraction, rotateRate);
}
inline int32 TheScriptsAddScriptSphere(int32 id, float x, float y, float z, float radius)
{
	return ((int32 (__cdecl *)(int32, float, float, float, float))FN_CTheScripts_AddScriptSphere)(id, x, y, z, radius);
}
inline void TheScriptsRemoveScriptSphere(int32 index) { ((void (__cdecl *)(int32))FN_CTheScripts_RemoveScriptSphere)(index); }
inline void TheScriptsAddToInvisibilitySwapArray(CEntity *entity, bool remove)
{
	((void (__cdecl *)(CEntity *, bool))FN_CTheScripts_AddToInvisibilitySwapArray)(entity, remove);
}
inline CBaseModelInfo *GetModelFromName(const char *name) { return ((CBaseModelInfo *(__cdecl *)(const char *))FN_GetModelFromName)(name); }
// the zone test GetLevelFromPosition, FindZoneForPoint and GET_RANDOM_CHAR_IN_ZONE call
inline bool PointInZone(void *pos, void *zone)
{
	return ((bool (__cdecl *)(void *, void *))FN_unnamed_4B6710)(pos, zone);
}
inline void StreamingStreamZoneModels(const CVector &pos) { ((void (__cdecl *)(const CVector &))FN_CStreaming_StreamZoneModels)(pos); }
inline void StreamingSetModelIsDeletable(int32 model) { ((void (__cdecl *)(int32))FN_CStreaming_SetModelIsDeletable)(model); }
inline void StreamingSetModelTxdIsDeletable(int32 model) { ((void (__cdecl *)(int32))FN_CStreaming_SetModelTxdIsDeletable)(model); }
inline void StreamingStreamVehiclesAndPeds(void) { ((void (__cdecl *)(void))FN_CStreaming_StreamVehiclesAndPeds)(); }
inline void TransmissionCalculateGearForSimpleCar(void *transmission, float speed, uint8 *gear)
{
	((void (__thiscall *)(void *, float, uint8 *))FN_cTransmission_CalculateGearForSimpleCar)(transmission, speed, gear);
}
inline bool MusicManagerUsesPoliceRadio(cMusicManager *music, CVehicle *veh)
{
	return ((bool (__thiscall *)(cMusicManager *, CVehicle *))FN_cMusicManager_UsesPoliceRadio)(music, veh);
}
inline uint32 MusicManagerGetTrackStartPos(cMusicManager *music, uint8 station)
{
	return ((uint32 (__thiscall *)(cMusicManager *, uint8))FN_cMusicManager_GetTrackStartPos)(music, station);
}
inline bool StreamIsPlaying(void *sampleMgr, uint8 stream) { return ((bool (__thiscall *)(void *, uint8))FN_unnamed_568290)(sampleMgr, stream); }
// ms
inline int32 StreamPosition(void *sampleMgr, uint8 stream)
{
	return ((int32 (__thiscall *)(void *, uint8))FN_unnamed_568130)(sampleMgr, stream);
}
inline void StreamStop(void *sampleMgr, uint8 stream) { ((void (__thiscall *)(void *, uint8))FN_unnamed_5680E0)(sampleMgr, stream); }
// pos: ms into the file
inline void StreamStart(void *sampleMgr, uint8 station, uint32 pos, uint8 stream)
{
	((void (__thiscall *)(void *, uint8, uint32, uint8))FN_unnamed_567D80)(sampleMgr, station, pos, stream);
}
inline void StreamSetVolumeAndPan(void *sampleMgr, uint8 volume, uint8 pan, uint8 effect, uint8 stream)
{
	((void (__thiscall *)(void *, uint8, uint8, uint8, uint8))FN_unnamed_5681D0)(sampleMgr, volume, pan, effect, stream);
}
inline void CPcSavePopulateSlotInfo(void *saves) { ((void (__thiscall *)(void *))FN_C_PcSave_PopulateSlotInfo)(saves); }
inline CVector *PlayerInfoGetPos(void *player, CVector *out)
{
	return ((CVector *(__thiscall *)(void *, CVector *))FN_CPlayerInfo_GetPos)(player, out);
}
inline void PlaneCreateDropOffCesna(void) { ((void (__cdecl *)(void))FN_CPlane_CreateDropOffCesna)(); }
inline void HudSetHelpMessage(wchar *text, bool quick) { ((void (__cdecl *)(wchar *, bool))FN_CHud_SetHelpMessage)(text, quick); }
inline wchar *TextGet(void *text, const char *key) { return ((wchar *(__thiscall *)(void *, const char *))FN_CText_Get)(text, key); }
inline CVector *CameraGetGameCamPosition(void *camera) { return ((CVector *(__thiscall *)(void *))FN_CCamera_GetGameCamPosition)(camera); }inline void *AudioScriptObjectNew(int size) { return ((void *(__cdecl *)(int))FN_cAudioScriptObject_operator_new)(size); }
inline void AudioScriptObjectDelete(void *object) { ((void (__cdecl *)(void *))FN_cAudioScriptObject_operator_delete)(object); }

// ---- through patch::Redirect, as the exe's callers reach them (our hooks at the callers included)
// Where the caller must look the address up before it works out the arguments, there is a ...Fn that gives the function itself.
inline void RunningScriptUpdateCompareFlag(CRunningScript *script, bool flag)
{
	(script->*AsiFn<void (CRunningScript::*)(bool)>(FN_CRunningScript_UpdateCompareFlag))(flag);
}
inline void RunningScriptInit(CRunningScript *script)
{
	((void (__thiscall *)(CRunningScript *))AsiFn<uintptr_t>(FN_CRunningScript_Init))(script);
}
inline bool PadCarGunJustDown(CPad *pad) { return (pad->*AsiFn<bool (CPad::*)(void)>(FN_CPad_CarGunJustDown))(); }
inline auto WeaponFireInstantHitFn(void) { return AsiFn<bool (CWeapon::*)(CEntity *shooter, CVector *from)>(FN_CWeapon_FireInstantHit); }
inline auto EventListReportCrimeForEventFn(void)
{
	return AsiFn<void (__cdecl *)(int type, intptr entity, bool copsDontCare)>(FN_CEventList_ReportCrimeForEvent);
}
inline void DMAudioReportCrime(void *audio, int crime, CVector *pos)
{
	((void (__thiscall *)(void *, int, CVector *))AsiFn<uintptr_t>(FN_cDMAudio_ReportCrime))(audio, crime, pos);
}
inline void SpriteDraw(void *sprite, const CRect &rect, const CRGBA &colour)
{
	AsiFn<void (__thiscall *)(void *, const CRect &, const CRGBA &)>(FN_CSprite2d_Draw_rect_rgba)(sprite, rect, colour);
}
inline void FontSetDropShadowPosition(int16 pos) { AsiFn<void (__cdecl *)(int16)>(FN_CFont_SetDropShadowPosition)(pos); }
inline bool SpriteCalcScreenCoors(const RwV3d &in, RwV3d *out, float *w, float *h, bool farClip)
{
	return AsiFn<bool (__cdecl *)(const RwV3d &, RwV3d *, float *, float *, bool)>(FN_CSprite_CalcScreenCoors)(in, out, w, h, farClip);
}
} // namespace exe
