// addr.h -- GTA III 1.0 exe: every address the plugin's code names, as a constant (own code, from the address tables
// iii/addr/*.tsv and the exe; the generated engine.h carries the functions that have a thunk).
//
// THE NAMING SCHEME (the Vice City plugin's vc/addr.h has the same):
//   FN_<Class>_<Function>    the entry of an exe function (`::` becomes `_`; a function the tables do not name: FN_unnamed_<address>)
//   ADDR_<Class>_<member>    an exe global: .data/.bss/.rdata, a static member, a table, a flag (ADDR_<name> for a free variable)
//   SITE_<Function>_<what>   a place inside a function: the call, instruction or branch a hook or patch sits on
//   SITES_<Function>_<what>  an array of such places
// Where no table names the place: FN_unnamed_<hex>, SITE_unnamed_<fn hex>_plus<offset>, SITE_<hook>_call (the call that hook replaces;
// _<hex> when one hook has several), SITE_<variable>_pointer (the operand a patch::Pointer redirects to that variable) and
// ADDR_<variable>_orig (the global it pointed at). An overload set shares one table name, so each overload is named by hand.
// All are `constexpr uintptr_t`, sorted by address inside each group; the comment that stood behind a literal is on its
// definition. A name carries the exe's address, nothing else: a cast to a function or data type stays at the use. A hook
// site used once, inside its `patch::` call, with a trailing comment naming the function and instruction, keeps its literal.
// Values are 1.0's; `EXE_AT` (addr/exe.h) makes each this build's: 1.0's own, or the 1.1 exe's from addr/exe11.h.
#pragma once
#include <stdint.h>
#include "addr/exe.h"

// Functions
constexpr uintptr_t FN_GetModelFromName = EXE_AT(0x4010D0);
constexpr uintptr_t FN_CAnimManager_GetAnimAssociation = EXE_AT(0x4035E0);
constexpr uintptr_t FN_CCutsceneMgr_CreateCutsceneObject = EXE_AT(0x404BE0);
constexpr uintptr_t FN_CCutsceneMgr_SetCutsceneAnim = EXE_AT(0x404D20);
constexpr uintptr_t FN_CdStreamSync = EXE_AT(0x406010);
constexpr uintptr_t FN_CdStreamThread = EXE_AT(0x406140);
constexpr uintptr_t FN_CStreaming_LoadScene = EXE_AT(0x40A6D0);
constexpr uintptr_t FN_CStreaming_RequestSpecialModel = EXE_AT(0x40A890);	// hooked at its entry by SpecialHook
constexpr uintptr_t FN_CCollision_LoadCollisionWhenINeedIt = EXE_AT(0x40B5B0);
constexpr uintptr_t FN_CCarCtrl_GenerateOneRandomCar = EXE_AT(0x4165F0);
constexpr uintptr_t FN_CCarCtrl_PossiblyRemoveVehicle = EXE_AT(0x418430);
constexpr uintptr_t FN_CCarCtrl_SlowCarDownForPedsSectorList = EXE_AT(0x419300);
constexpr uintptr_t FN_CCarCtrl_PickNextNodeToChaseCar = EXE_AT(0x41C480);
constexpr uintptr_t FN_CDarkel_RegisterKillByPlayer = EXE_AT(0x420F60);
constexpr uintptr_t FN_CGarages_TriggerMessage = EXE_AT(0x426B20);
constexpr uintptr_t FN_CGarage_StoreAndRemoveCarsForThisHideOut = EXE_AT(0x427840);
constexpr uintptr_t FN_CGarages_GivePlayerDetonator = EXE_AT(0x427BD0);
constexpr uintptr_t FN_CPacManPickups_Update = EXE_AT(0x432800);
constexpr uintptr_t FN_CPacManPickups_QueryPowerPillsCarriedByPlayer = EXE_AT(0x4333F0);
constexpr uintptr_t FN_CPacManPickups_ResetPowerPillsCarriedByPlayer = EXE_AT(0x433410);
constexpr uintptr_t FN_CPed_CreateDeadPedMoney = EXE_AT(0x433490);
constexpr uintptr_t FN_CPed_CreateDeadPedWeaponPickups = EXE_AT(0x433660);
constexpr uintptr_t FN_CRemote_GivePlayerRemoteControlledCar = EXE_AT(0x435C30);
constexpr uintptr_t FN_CRemote_TakeRemoteControlledCarFromPlayer = EXE_AT(0x435DA0);
constexpr uintptr_t FN_CRoadBlocks_GenerateRoadBlocks = EXE_AT(0x436FA0);
constexpr uintptr_t FN_CMissionCleanup_Process = EXE_AT(0x437C10);
constexpr uintptr_t FN_CRunningScript_CollectParameters = EXE_AT(0x4382E0);
constexpr uintptr_t FN_CRunningScript_StoreParameters = EXE_AT(0x4385A0);
constexpr uintptr_t FN_CRunningScript_Init = EXE_AT(0x4386C0);
constexpr uintptr_t FN_CTheScripts_StartNewScript = EXE_AT(0x439000);
constexpr uintptr_t FN_CRunningScript_Process = EXE_AT(0x439440);
constexpr uintptr_t FN_CRunningScript_ProcessOneCommand = EXE_AT(0x439500);
constexpr uintptr_t FN_CTheScripts_AddScriptSphere = EXE_AT(0x44FB30);	// cdecl (id, x, y, z, radius); 16 slots
constexpr uintptr_t FN_CTheScripts_RemoveScriptSphere = EXE_AT(0x44FBA0);
constexpr uintptr_t FN_CTheScripts_AddToInvisibilitySwapArray = EXE_AT(0x44FC90);
constexpr uintptr_t FN_CRunningScript_UpdateCompareFlag = EXE_AT(0x44FD90);
constexpr uintptr_t FN_CTrafficLights_LightForCars1 = EXE_AT(0x455760);
constexpr uintptr_t FN_CTrafficLights_LightForCars2 = EXE_AT(0x455790);
constexpr uintptr_t FN_CTrafficLights_LightForPeds = EXE_AT(0x4557D0);
constexpr uintptr_t FN_CCamera_GetGameCamPosition = EXE_AT(0x46BA10);
constexpr uintptr_t FN_CEntity_DeleteRwObject = EXE_AT(0x473F90);
constexpr uintptr_t FN_CEntity_GetIsOnScreen = EXE_AT(0x474CC0);
constexpr uintptr_t FN_CEventList_ReportCrimeForEvent = EXE_AT(0x476070);
constexpr uintptr_t FN_CFileLoader_LoadCollisionFromDatFile = EXE_AT(0x476520);
constexpr uintptr_t FN_CFireManager_StartFire_entity = EXE_AT(0x479590);	// StartFire(CEntity *target, CEntity *source, float, uint8)
constexpr uintptr_t FN_CMenuManager_DoSettingsBeforeStartingAGame = EXE_AT(0x48AB40);
constexpr uintptr_t FN_TankCheat = EXE_AT(0x490EE0);
constexpr uintptr_t FN_ChangePlayerCheat = EXE_AT(0x4910B0);
constexpr uintptr_t FN_MoneyCheat = EXE_AT(0x491430);
constexpr uintptr_t FN_CPad_AddToPCCheatString = EXE_AT(0x492450);
constexpr uintptr_t FN_CPad_CarGunJustDown = EXE_AT(0x4934F0);
constexpr uintptr_t FN_CPad_GetExitVehicle = EXE_AT(0x4935F0);
constexpr uintptr_t FN_CPad_ExitVehicleJustDown = EXE_AT(0x493650);
constexpr uintptr_t FN_CPad_ChangeStationJustDown = EXE_AT(0x493870);
constexpr uintptr_t FN_CPlayerInfo_GetPos = EXE_AT(0x4A0FE0);
constexpr uintptr_t FN_FindPlayerPed = EXE_AT(0x4A1150);
constexpr uintptr_t FN_CRadar_ShowRadarTrace = EXE_AT(0x4A5870);
constexpr uintptr_t FN_CWanted_RegisterCrime_Immediately = EXE_AT(0x4ADA10);
constexpr uintptr_t FN_CWanted_SetWantedLevelNoDrop = EXE_AT(0x4ADAC0);
constexpr uintptr_t FN_CWanted_AreSwatRequired = EXE_AT(0x4ADBA0);
constexpr uintptr_t FN_CWanted_AreFbiRequired = EXE_AT(0x4ADBC0);
constexpr uintptr_t FN_CWanted_AreArmyRequired = EXE_AT(0x4ADBE0);
constexpr uintptr_t FN_unnamed_4B6710 = EXE_AT(0x4B6710);	// the zone test GET_RANDOM_CHAR_IN_ZONE calls (pos*, zone)
constexpr uintptr_t FN_CTheZones_GetLevelFromPosition = EXE_AT(0x4B6910);
constexpr uintptr_t FN_CObject_CObject = EXE_AT(0x4BACE0);	// (int, bool)
constexpr uintptr_t FN_CObject_operator_new = EXE_AT(0x4BAE70);	// the pool allocator of CObject, found before its constructor call
constexpr uintptr_t FN_CObject_CanBeDeleted = EXE_AT(0x4BB010);
constexpr uintptr_t FN_CObject_ObjectDamage = EXE_AT(0x4BB240);
constexpr uintptr_t FN_CCopPed_SetArrestPlayer = EXE_AT(0x4C2B00);
constexpr uintptr_t FN_CPed_operator_new = EXE_AT(0x4C5220);	// the pool allocator of CPed, found before its constructor call
constexpr uintptr_t FN_CPed_OurPedCanSeeThisOne = EXE_AT(0x4C5700);
constexpr uintptr_t FN_CPed_SetMoveAnim = EXE_AT(0x4C5A40);
constexpr uintptr_t FN_CPed_RestartNonPartialAnims = EXE_AT(0x4C5D80);
constexpr uintptr_t FN_CPed_ScanForThreats = EXE_AT(0x4C5FE0);
constexpr uintptr_t FN_CPed_MoveHeadToLook = EXE_AT(0x4C65B0);
constexpr uintptr_t FN_CPed_PedSetOutCarCB = EXE_AT(0x4CE8F0);
constexpr uintptr_t FN_CPed_PedSetInCarCB = EXE_AT(0x4CF220);
constexpr uintptr_t FN_CPed_AddWeaponModel = EXE_AT(0x4CF8F0);
constexpr uintptr_t FN_CPed_SetInTheAir = EXE_AT(0x4D0CA0);
constexpr uintptr_t FN_CPed_SetLanding = EXE_AT(0x4D0E40);
constexpr uintptr_t FN_CPed_SetEvasiveStep = EXE_AT(0x4D30C0);
constexpr uintptr_t FN_CPed_SetEvasiveDive = EXE_AT(0x4D33A0);
constexpr uintptr_t FN_CPed_IsPlayer = EXE_AT(0x4D48E0);
constexpr uintptr_t FN_unnamed_4D83E0 = EXE_AT(0x4D83E0);	// hooked at its entry by SetObjHook
constexpr uintptr_t FN_CPed_ReactToPointGun = EXE_AT(0x4DD980);
constexpr uintptr_t FN_CPed_PedAnimAlignCB = EXE_AT(0x4DE130);
constexpr uintptr_t FN_CPed_PedAnimDoorCloseCB = EXE_AT(0x4DF1B0);
constexpr uintptr_t FN_CPed_PedAnimStepOutCarCB = EXE_AT(0x4DF5C0);
constexpr uintptr_t FN_CPed_BeingDraggedFromCar = EXE_AT(0x4E07D0);
constexpr uintptr_t FN_CPed_QuitEnteringCar = EXE_AT(0x4E0E00);
constexpr uintptr_t FN_CPed_SetExitCar = EXE_AT(0x4E1010);
constexpr uintptr_t FN_CPed_GetNearestPassengerDoor = EXE_AT(0x4E1F30);
constexpr uintptr_t FN_CPed_RegisterThreatWithGangPeds = EXE_AT(0x4E3870);
constexpr uintptr_t FN_CPed_FightStrike = EXE_AT(0x4E8EC0);
constexpr uintptr_t FN_CPed_InflictDamage = EXE_AT(0x4EA420);
constexpr uintptr_t FN_CPed_CollideWithPed = EXE_AT(0x4EB9A0);
constexpr uintptr_t FN_CPed_KillPedWithCar = EXE_AT(0x4EC430);
constexpr uintptr_t FN_CPedIK_PointGunInDirection = EXE_AT(0x4ED9B0);
constexpr uintptr_t FN_CPlayerPed_GetPlayerInfoForThisPlayerPed = EXE_AT(0x4F36C0);
constexpr uintptr_t FN_CPopulation_ConvertToRealObject = EXE_AT(0x4F4470);
constexpr uintptr_t FN_CPopulation_ConvertToDummyObject = EXE_AT(0x4F45A0);
constexpr uintptr_t FN_CPopulation_TestRoomForDummyObject = EXE_AT(0x4F4690);
constexpr uintptr_t FN_CPopulation_AddToPopulation = EXE_AT(0x4F4A00);
constexpr uintptr_t FN_CFont_SetColor = EXE_AT(0x501BD0);
constexpr uintptr_t FN_CFont_SetDropShadowPosition = EXE_AT(0x501E70);
constexpr uintptr_t FN_CGlass_WindowRespondsToCollision = EXE_AT(0x503F10);
constexpr uintptr_t FN_CGlass_WindowRespondsToSoftCollision = EXE_AT(0x504630);
constexpr uintptr_t FN_CGlass_WasGlassHitByBullet = EXE_AT(0x504670);
constexpr uintptr_t FN_CGlass_WindowRespondsToExplosion = EXE_AT(0x504790);
constexpr uintptr_t FN_CHud_SetHelpMessage = EXE_AT(0x5051E0);
constexpr uintptr_t FN_CModelInfo_RemoveColModelsFromOtherLevels = EXE_AT(0x50BBC0);
constexpr uintptr_t FN_CShadows_RenderIndicatorShadow = EXE_AT(0x517810);
constexpr uintptr_t FN_C3dMarkers_PlaceMarker = EXE_AT(0x51B480);
constexpr uintptr_t FN_CSprite_CalcScreenCoors = EXE_AT(0x51C3A0);	// 1.1 0x51C5D0, Steam 0x51C560
constexpr uintptr_t FN_CSprite2d_Draw_rect_rgba = EXE_AT(0x51ED50);	// 1.1 0x51EF80, Steam 0x51EF10
constexpr uintptr_t FN_CAutomobile_FireTruckControl = EXE_AT(0x522590);
constexpr uintptr_t FN_CWeather_Update = EXE_AT(0x522C10);
constexpr uintptr_t FN_CMessages_Display = EXE_AT(0x529800);
constexpr uintptr_t FN_CMessages_AddMessage = EXE_AT(0x529900);
constexpr uintptr_t FN_CMessages_AddMessageJumpQ = EXE_AT(0x529A10);
constexpr uintptr_t FN_CMessages_AddMessageSoon = EXE_AT(0x529AF0);
constexpr uintptr_t FN_CMessages_AddBigMessage = EXE_AT(0x529EB0);
constexpr uintptr_t FN_CMessages_AddBigMessageQ = EXE_AT(0x529F60);
constexpr uintptr_t FN_CMessages_AddMessageWithNumber = EXE_AT(0x52A850);
constexpr uintptr_t FN_CMessages_AddMessageJumpQWithNumber = EXE_AT(0x52A9A0);
constexpr uintptr_t FN_CMessages_AddMessageSoonWithNumber = EXE_AT(0x52AAC0);
constexpr uintptr_t FN_CMessages_AddBigMessageWithNumber = EXE_AT(0x52AD10);
constexpr uintptr_t FN_CMessages_AddBigMessageWithNumberQ = EXE_AT(0x52AE00);
constexpr uintptr_t FN_CMessages_AddMessageWithString = EXE_AT(0x52AF30);
constexpr uintptr_t FN_CMessages_AddMessageJumpQWithString = EXE_AT(0x52B050);
constexpr uintptr_t FN_CText_Get = EXE_AT(0x52C5A0);
constexpr uintptr_t FN_CAutomobile_ProcessControl = EXE_AT(0x531470);
constexpr uintptr_t FN_CAutomobile_BlowUpCar = EXE_AT(0x53BC60);
constexpr uintptr_t FN_CAutomobile_TankControl = EXE_AT(0x53D530);
constexpr uintptr_t FN_CBoat_BlowUpCar = EXE_AT(0x541CB0);
constexpr uintptr_t FN_CCranes_RegisterCarForMilitaryCrane = EXE_AT(0x544B80);
constexpr uintptr_t FN_CHeli_PreRenderAlways = EXE_AT(0x5477F0);
constexpr uintptr_t FN_CHeli_ProcessControl = EXE_AT(0x547CC0);
constexpr uintptr_t FN_CPlane_UpdatePlanes = EXE_AT(0x54BEC0);
constexpr uintptr_t FN_CPlane_CreateDropOffCesna = EXE_AT(0x54E160);
constexpr uintptr_t FN_CTrain_UpdateTrains = EXE_AT(0x54F3A0);
constexpr uintptr_t FN_CVehicle_dtor = EXE_AT(0x551040);
constexpr uintptr_t FN_CVehicle_operator_new = EXE_AT(0x551120);	// the pool allocator of CVehicle, found before its constructor call
constexpr uintptr_t FN_CVehicle_InflictDamage = EXE_AT(0x551950);
constexpr uintptr_t FN_CVehicle_FlyingControl = EXE_AT(0x552BB0);
constexpr uintptr_t FN_CExplosion_AddExplosion = EXE_AT(0x5591C0);
constexpr uintptr_t FN_CShotInfo_Update = EXE_AT(0x55BFF0);
constexpr uintptr_t FN_CWeapon_Fire = EXE_AT(0x55C380);
constexpr uintptr_t FN_CWeapon_FireFromCar = EXE_AT(0x55C940);
constexpr uintptr_t FN_CWeapon_FireMelee = EXE_AT(0x55CA20);
constexpr uintptr_t FN_CWeapon_FireInstantHit = EXE_AT(0x55D2E0);
constexpr uintptr_t FN_CWeapon_DoBulletImpact = EXE_AT(0x55F950);
constexpr uintptr_t FN_CWeapon_FireProjectile = EXE_AT(0x561900);
constexpr uintptr_t FN_CWeapon_FireSniper = EXE_AT(0x561FE0);
constexpr uintptr_t FN_CVehicle_DoFixedMachineGuns = EXE_AT(0x564300);
constexpr uintptr_t FN_CWeapon_ProcessLineOfSight = EXE_AT(0x564C00);
constexpr uintptr_t FN_cSampleManager_ReleaseDigitalHandle = EXE_AT(0x5664B0);
constexpr uintptr_t FN_cSampleManager_ReacquireDigitalHandle = EXE_AT(0x5664F0);
constexpr uintptr_t FN_unnamed_567D80 = EXE_AT(0x567D80);	// a __thiscall member of the object at ADDR_unnamed_7341E0 (station, position, 0)
constexpr uintptr_t FN_unnamed_5680E0 = EXE_AT(0x5680E0);	// a __thiscall member of the object at ADDR_unnamed_7341E0
// unnamed function, called by cMusicManager::ServiceAmbience and cMusicManager::PlayFrontEndTrack and cMusicManager::ServiceAnnouncement
constexpr uintptr_t FN_unnamed_568130 = EXE_AT(0x568130);
constexpr uintptr_t FN_unnamed_5681D0 = EXE_AT(0x5681D0);	// a __thiscall member of the object at ADDR_unnamed_7341E0
// unnamed function, called by cMusicManager::ServiceFrontEndMode and cMusicManager::ServiceAmbience and cMusicManager::ServiceAnnouncement
constexpr uintptr_t FN_unnamed_568290 = EXE_AT(0x568290);
constexpr uintptr_t FN_cAudioManager_PlayerJustLeftCar = EXE_AT(0x56AD20);	// AudioManager.PlayerJustLeftCar
constexpr uintptr_t FN_unnamed_56C200 = EXE_AT(0x56C200);	// hooked at its entry by HornHook
constexpr uintptr_t FN_cAudioManager_CreateEntity = EXE_AT(0x57A310);	// 5: a script object
constexpr uintptr_t FN_cAudioManager_SetEntityStatus = EXE_AT(0x57A4C0);
constexpr uintptr_t FN_cAudioManager_PlayOneShot = EXE_AT(0x57A500);
constexpr uintptr_t FN_cDMAudio_PlayFrontEndSound = EXE_AT(0x57CC20);
constexpr uintptr_t FN_CPickup_Update = EXE_AT(0x430860);
constexpr uintptr_t FN_CPickups_FindColourIndexForWeaponMI = EXE_AT(0x431510);	// CPickup::Update's next: its end
constexpr uintptr_t FN_CPickups_GivePlayerGoodiesWithPickUpMI = EXE_AT(0x4339F0);
constexpr uintptr_t FN_CPickups_PassTime = EXE_AT(0x433B60);
constexpr uintptr_t SITE_BlowSoundHook_call_4E6F81 = EXE_AT(0x4E6F81);
constexpr uintptr_t SITE_BlowSoundHook_call_4E8EA8 = EXE_AT(0x4E8EA8);
constexpr uintptr_t FN_cAudioScriptObject_ctor = EXE_AT(0x57C3C0);
constexpr uintptr_t FN_cAudioScriptObject_operator_new = EXE_AT(0x57C3E0);	// the exe's pool allocator
constexpr uintptr_t FN_cAudioScriptObject_operator_delete = EXE_AT(0x57C410);	// the exe's pool
constexpr uintptr_t FN_PlayOneShotScriptObject = EXE_AT(0x57C5F0);
constexpr uintptr_t FN_cDMAudio_ReportCrime = EXE_AT(0x57CAD0);
constexpr uintptr_t FN_cDMAudio_CreateOneShotScriptObject = EXE_AT(0x57CB60);
constexpr uintptr_t FN_cMusicManager_GetTrackStartPos = EXE_AT(0x57E450);
constexpr uintptr_t FN_cMusicManager_UsesPoliceRadio = EXE_AT(0x57E6A0);
constexpr uintptr_t FN_psCameraBeginUpdate = EXE_AT(0x580C70);
constexpr uintptr_t FN_C_PcSave_SaveSlot = EXE_AT(0x591EC0);
constexpr uintptr_t FN_unnamed_593170 = EXE_AT(0x593170);	// hooked at its entry by ReplayUpdateHook
constexpr uintptr_t FN_RwEngineGetNumVideoModes = EXE_AT(0x5A0ED0);	// plugin-sdk RenderWare.cpp
constexpr uintptr_t FN_RwRenderStateSet = EXE_AT(0x5A43C0);	// RwRenderStateSet
// (atomic): CCutsceneHead's PlayAnimation, ProcessControl and Render take the face's from it
constexpr uintptr_t FN_RpSkinAtomicGetHAnimHierarchy = EXE_AT(0x5B1070);

// Globals and data
constexpr uintptr_t ADDR_image_base = 0x400000;	// the 1.0 exe image base
constexpr uintptr_t ADDR_text_begin = 0x401000;	// the .text section starts here in the 1.0 exe
constexpr uintptr_t ADDR_entry_point_10 = 0x5C1E70;	// the entry point of the 1.0 exe, as plugin-sdk's GetGameVersion reads it
constexpr uintptr_t ADDR_entry_point_11 = 0x5C2130;	// the entry point of the 1.1 exe
constexpr uintptr_t ADDR_entry_point_steam = 0x5C6FD0;	// the entry point of the Steam exe
constexpr uintptr_t ADDR_text_end = EXE_PICK(0x5E3238, 0x5E34E0);	// the .text section ends here
constexpr uintptr_t ADDR_maxCarsHere_orig = EXE_AT(0x5EC8B8);	// the global the operand of maxCarsHere_pointer pointed at
constexpr uintptr_t ADDR_closeCarLimit_orig = EXE_AT(0x5ED620);	// the global the operand of closeCarLimit_pointer pointed at
constexpr uintptr_t ADDR_closePedLimit_orig = EXE_AT(0x5ED624);	// the global the operand of closePedLimit_pointer pointed at
// the crash log counts a stack word in [text_begin, this) as a return address (the end of the code plus the first data)
constexpr uintptr_t ADDR_text_scan_end = 0x5F0000;
constexpr uintptr_t ADDR_CCamera_m_bUseMouse3rdPerson = EXE_AT(0x5F03D8);
constexpr uintptr_t ADDR_CFileMgr_ms_rootDirName = EXE_AT(0x5F18F8);
constexpr uintptr_t ADDR_MI_GLASS1_ids = EXE_AT(0x5F5ADC);	// MI_GLASS1..8: int16s 4 bytes apart in the exe (it compares words)
constexpr uintptr_t ADDR_CTimer_m_snTimeInMillisecondsPauseMode = EXE_AT(0x5F7614);
constexpr uintptr_t ADDR_CCutsceneHead_vtable = EXE_AT(0x5F7C08);	// stored by CCutsceneHead's constructor (0x4BA5E0)
constexpr uintptr_t ADDR_CDummyObject_vtable = EXE_AT(0x5F7CEC);	// the vtable a live CDummyObject carries
constexpr uintptr_t ADDR_CPopulation_MaxNumberOfPedsInUse = EXE_AT(0x5FA574);
// data, used by CPlane::TestRocketCollision (the squared reach it compares with)
constexpr uintptr_t ADDR_CPlane_TestRocketCollision_reach = EXE_AT(0x602070);
constexpr uintptr_t ADDR_ForegroundApp = EXE_AT(0x60F000);	// the focus flag WinMain's loop tests at 0x582A50
constexpr uintptr_t ADDR_aScreens = EXE_AT(0x611930);
constexpr uintptr_t ADDR_gpReadInfo = EXE_AT(0x6212A4);	// the read channels; nil until the game starts its reader thread
constexpr uintptr_t ADDR_PhoneEnableControlsTimer = EXE_AT(0x6283A8);
constexpr uintptr_t ADDR_pPhoneDisplayingMessages = EXE_AT(0x6283B0);
constexpr uintptr_t ADDR_CesnaMissionStatus = EXE_AT(0x64CFE8);
constexpr uintptr_t ADDR_gaShotInfo = EXE_AT(0x64F0D0);
constexpr uintptr_t ADDR_psSelectDevice_modeIndex = EXE_AT(0x6510CC);	// the mode index psSelectDevice (0x581D80) stores and reads back
constexpr uintptr_t ADDR_ScriptParams = EXE_AT(0x6ED460);
constexpr uintptr_t ADDR_CWorld_ms_bigBuildingsList = EXE_AT(0x6FAB60);
constexpr uintptr_t ADDR_TheCamera_plus34 = EXE_AT(0x6FAD2C);	// TheCamera+0x34, used by CStreaming::Update
constexpr uintptr_t ADDR_TheCamera_plus5E = EXE_AT(0x6FAD56);	// TheCamera+0x5E: m_bLookingAtPlayer
constexpr uintptr_t ADDR_CCutsceneMgr_ms_cutsceneAssociations = EXE_AT(0x709C58);
constexpr uintptr_t ADDR_CCutsceneMgr_ms_cutsceneName = EXE_AT(0x70D9D0);
constexpr uintptr_t ADDR_CAnimManager_ms_aAnimations = EXE_AT(0x70F430);	// 250 CAnimBlendHierarchy of 0x28 bytes (plugin-sdk CAnimManager.h)
constexpr uintptr_t ADDR_CFileMgr_ms_dirName = EXE_AT(0x713CA8);
constexpr uintptr_t FN_CWorld_ClearExcitingStuffFromArea = EXE_AT(0x4B4E70);
constexpr uintptr_t FN_COnscreenTimerEntry_Process = EXE_AT(0x429160);
constexpr uintptr_t FN_CDarkel_Update = EXE_AT(0x420660);
constexpr uintptr_t FN_CAutomobile_BurstTyre = EXE_AT(0x53C0E0);
constexpr uintptr_t FN_CStreaming_StreamZoneModels = EXE_AT(0x40AA30);
constexpr uintptr_t FN_CStreaming_StreamVehiclesAndPeds = EXE_AT(0x40AE60);
constexpr uintptr_t FN_CStreaming_SetModelIsDeletable = EXE_AT(0x40A790);
constexpr uintptr_t FN_CStreaming_SetModelTxdIsDeletable = EXE_AT(0x40A800);
constexpr uintptr_t SITE_ClockHook_call = EXE_AT(0x48C8EB);	// CGame::Process's call to CClock::Update
constexpr uintptr_t SITE_RespawnPassTime_call_4215B8 = EXE_AT(0x4215B8);	// CGameLogic::Update's calls to PassTime: wasted
constexpr uintptr_t SITE_RespawnPassTime_call_4217D5 = EXE_AT(0x4217D5);	// busted
constexpr uintptr_t SITE_GuestZonePass_call = EXE_AT(0x407793);	// CStreaming::Update's call to LoadRequestedModels, after its zone models
constexpr uintptr_t ADDR_modelInfoPages_begin = 0x83D000;	// the pages that hold CModelInfo::ms_modelInfoPtrs (test only: made read-only)
constexpr uintptr_t ADDR_CModelInfo_ms_modelInfoPtrs = EXE_AT(0x83D408);
constexpr uintptr_t ADDR_modelInfoPages_end = 0x842000;	// behind the last of them
constexpr uintptr_t ADDR_CCutsceneMgr_ms_pCutsceneObjects = EXE_AT(0x862170);
constexpr uintptr_t ADDR_CUserDisplay_OnscnTimer_m_bProcessed = EXE_AT(0x8622AC);	// CUserDisplay::OnscnTimer+0x74
constexpr uintptr_t ADDR_CPad_NewMouseControllerState = EXE_AT(0x8809F0);	// buttons, then x and y at +8
constexpr uintptr_t ADDR_CStats_PedsKilledOfThisType = EXE_AT(0x880DBC);
constexpr uintptr_t ADDR_CPools_ms_pObjectPool = EXE_AT(0x880E28);
constexpr uintptr_t ADDR_CTheScripts_BuildingSwapArray = EXE_AT(0x880E30);
constexpr uintptr_t ADDR_AudioManager = EXE_AT(0x880FC0);
constexpr uintptr_t ADDR_CPad_KeyBoardCheatString = EXE_AT(0x885B90);
constexpr uintptr_t ADDR_pDropOffCesna = EXE_AT(0x8E2A38);
constexpr uintptr_t ADDR_CTheScripts_pActiveScripts = EXE_AT(0x8E2BF4);
constexpr uintptr_t ADDR_CCarCtrl_NumMissionCars = EXE_AT(0x8F1B54);
constexpr uintptr_t ADDR_CStats_PeopleKilledByPlayer = EXE_AT(0x8F1B7C);
constexpr uintptr_t ADDR_CPools_ms_pTreadablePool = EXE_AT(0x8F2568);
constexpr uintptr_t ADDR_CStreaming_ms_currentPedGrp = EXE_AT(0x8F2BBC);
constexpr uintptr_t ADDR_CPools_ms_pBuildingPool = EXE_AT(0x8F2C04);
constexpr uintptr_t ADDR_CPools_ms_pDummyPool = EXE_AT(0x8F2C18);
constexpr uintptr_t ADDR_CTimer_ms_fTimeScale = EXE_AT(0x8F2C20);
constexpr uintptr_t ADDR_CPools_ms_pPedPool = EXE_AT(0x8F2C60);
constexpr uintptr_t ADDR_CStats_KillsSinceLastCheckpoint = EXE_AT(0x8F2C8C);
constexpr uintptr_t ADDR_CAnimManager_ms_aAnimAssocGroups = EXE_AT(0x8F583C);
constexpr uintptr_t ADDR_pDrugRunCesna = EXE_AT(0x8F5F80);
constexpr uintptr_t ADDR_CCranes_CarsCollectedMilitaryCrane = EXE_AT(0x8F6248);
constexpr uintptr_t ADDR_CCollision_ms_collisionInMemory = EXE_AT(0x8F6250);
constexpr uintptr_t ADDR_CStats_HeadsPopped = EXE_AT(0x8F647C);
constexpr uintptr_t ADDR_CWorld_Players_m_nTimeTankShotGun = EXE_AT(0x9413E0);	// CWorld::Players+0xF0: the first player's CPlayerInfo::m_nTimeTankShotGun
constexpr uintptr_t ADDR_CPools_ms_pEntryInfoNodePool = EXE_AT(0x941448);
constexpr uintptr_t ADDR_CGame_currLevel = EXE_AT(0x941514);
constexpr uintptr_t ADDR_TheText = EXE_AT(0x941520);
constexpr uintptr_t ADDR_CPedType_ms_apPedType = EXE_AT(0x941594);
constexpr uintptr_t ADDR_CModelInfo_ms_pedModelStore = EXE_AT(0x941600);	// 1.1 0x9417B8, Steam 0x9518F8
constexpr uintptr_t ADDR_CPools_ms_pPtrNodePool = EXE_AT(0x943044);
constexpr uintptr_t ADDR_CPools_ms_pVehiclePool = EXE_AT(0x9430DC);
constexpr uintptr_t ADDR_CCarCtrl_NumRandomCars = EXE_AT(0x943118);
constexpr uintptr_t ADDR_CPopulation_ms_nTotalPeds = EXE_AT(0x95CB50);
constexpr uintptr_t ADDR_CHud_Sprites = EXE_AT(0x95CB9C);
constexpr uintptr_t ADDR_CStreaming_ms_loadedGangs = EXE_AT(0x95CC60);
constexpr uintptr_t ADDR_CStreaming_ms_loadedGangCars = EXE_AT(0x95CC2E);
constexpr uintptr_t ADDR_CStreaming_ms_numModelsRequested = EXE_AT(0x8E2C10);
constexpr uintptr_t ADDR_CollectGameState = EXE_AT(0x95CC7A);
constexpr uintptr_t ADDR_CMenuManager_m_bShutDownFrontEndRequested = EXE_AT(0x95CD6A);
constexpr uintptr_t ADDR_CStreaming_ms_disableStreaming = EXE_AT(0x95CD6E);
constexpr uintptr_t ADDR_CStreaming_Update_cutsceneProcessing = EXE_AT(0x95CCF5);	// CStreaming::Update's other tests before its zone models
constexpr uintptr_t ADDR_CPacManPickups_bPMActive = EXE_AT(0x95CD6F);
constexpr uintptr_t ADDR_CTheCarGenerators_ProcessCounter = EXE_AT(0x95CDAF);
constexpr uintptr_t ADDR_CStreaming_Update_playingIntro = EXE_AT(0x95CDC2);
constexpr uintptr_t ADDR_CStreaming_Update_replay = EXE_AT(0x95CD86);
constexpr uintptr_t ADDR_CPopulation_ms_pPedGroups = EXE_AT(0x6E9248);	// 8 models each, -1 ends
constexpr uintptr_t ADDR_CGangs_Gang_vehicle = EXE_AT(0x6EDF78);	// the first gang's car model, 0x10 apart
constexpr uintptr_t ADDR_CTheScripts_StoreVehicleIndex = EXE_AT(0x8F5F3C);
constexpr uintptr_t ADDR_CTheScripts_StoreVehicleWasRandom = EXE_AT(0x95CDBC);
constexpr uintptr_t ADDR_CTheScripts_ScriptSphereArray = EXE_AT(0x727D60);	// 24-byte entries
constexpr uintptr_t ADDR_CGarages_aGarages = EXE_AT(0x72BCD0);
constexpr uintptr_t ADDR_CHud_m_Message = EXE_AT(0x72E318);
constexpr uintptr_t ADDR_gPhoneInfo = EXE_AT(0x732A20);
constexpr uintptr_t ADDR_CRoadBlocks_InOrOut = EXE_AT(0x733810);
constexpr uintptr_t ADDR_unnamed_7341E0 = EXE_AT(0x7341E0);	// data, used by cAudioCollisionManager::AddCollisionToRequestedQueue
constexpr uintptr_t ADDR_CTheScripts_ScriptSpace = EXE_AT(0x74B248);
constexpr uintptr_t ADDR_copsHere_orig = EXE_AT(0x885AFC);	// the global the operand at SITE_copsHere_pointer pointed at
constexpr uintptr_t ADDR_lawCarsHere_orig = EXE_AT(0x8F1B38);	// the global the operands of SITE_lawCarsHere_pointer_* pointed at
constexpr uintptr_t ADDR_RsGlobal_quit = EXE_AT(0x8F4378);	// RsGlobal (0x8F4360)+0x18: WinMain leaves its loop when set
constexpr uintptr_t ADDR_gGameState = EXE_AT(0x8F5838);	// gGameState
constexpr uintptr_t ADDR_FrontEndMenuManager = EXE_AT(0x8F59D8);	// FrontEndMenuManager
constexpr uintptr_t ADDR_b_FoundRecentSavedGameWantToLoad = EXE_AT(0x95CDA8);	// CGame::InitialiseWhenRestarting loads the menu's slot when set
constexpr uintptr_t ADDR_CTheCarGenerators_GenerateEvenIfPlayerIsCloseCounter = EXE_AT(0x95CDC6);

// Places inside functions
constexpr uintptr_t SITE_AnimModelStub_call = EXE_AT(0x4011A8);	// the call AnimModelStub replaces
constexpr uintptr_t SITE_GetAnimHook_jump = EXE_AT(0x401300);	// the jump GetAnimHook replaces
constexpr uintptr_t SITE_FreeNodes_call = EXE_AT(0x4016F4);	// the call FreeNodes replaces
constexpr uintptr_t SITE_HoldLastFrameStub_jump = EXE_AT(0x402240);	// the jump HoldLastFrameStub replaces
constexpr uintptr_t SITE_CollectStub_call = EXE_AT(0x40250B);	// the call CollectStub replaces
constexpr uintptr_t SITE_SkipHook_call = EXE_AT(0x405131);	// the call SkipHook replaces
constexpr uintptr_t SITE_ReadWaitStub_call = EXE_AT(0x406040);	// waits = 1; sleep, in CdStreamSync: the code ReadWaitStub replaces
constexpr uintptr_t SITE_ReadDoneStub_call = EXE_AT(0x406245);	// left = 0; if(waits), in CdStreamThread: the code ReadDoneStub replaces
constexpr uintptr_t SITE_SkinsHook_call = EXE_AT(0x406A13);	// the call SkinsHook replaces
constexpr uintptr_t SITE_SwatNeed_call = EXE_AT(0x40AEBB);	// the call SwatNeed replaces
constexpr uintptr_t SITE_CopModelDeletable_call_40AEF3 = EXE_AT(0x40AEF3);	// the call CopModelDeletable replaces
constexpr uintptr_t SITE_FbiNeed_call = EXE_AT(0x40AF04);	// the call FbiNeed replaces
constexpr uintptr_t SITE_CopModelDeletable_call_40AF37 = EXE_AT(0x40AF37);	// the call CopModelDeletable replaces
constexpr uintptr_t SITE_ArmyNeed_call = EXE_AT(0x40AF48);	// the call ArmyNeed replaces
constexpr uintptr_t SITE_CopModelDeletable_call_40AF97 = EXE_AT(0x40AF97);	// the call CopModelDeletable replaces
constexpr uintptr_t SITE_HelisNeeded_call_40AFA8 = EXE_AT(0x40AFA8);	// the call HelisNeeded replaces
constexpr uintptr_t SITE_WeaveDistance_ped = EXE_AT(0x41B33C);	// in CCarCtrl::WeaveForPed (0x41B2D0)+0x6C
constexpr uintptr_t SITE_WeaveDistance_object = EXE_AT(0x41B86A);	// in CCarCtrl::WeaveForObject (0x41B640)+0x22A
constexpr uintptr_t SITE_RestartToDummy_call = EXE_AT(0x4F444C);	// the call RestartToDummy replaces
constexpr uintptr_t SITE_SpawnTestStub_call = EXE_AT(0x4165FA);	// the call SpawnTestStub replaces
constexpr uintptr_t SITE_maxCarsHere_pointer = EXE_AT(0x416735);	// the operand that points at the global maxCarsHere replaces
constexpr uintptr_t SITE_lawCarsHere_pointer_41676D = EXE_AT(0x41676D);	// the operand that points at the global lawCarsHere replaces
constexpr uintptr_t SITE_CloseHook_call = EXE_AT(0x416BC9);	// the call CloseHook replaces
constexpr uintptr_t SITE_SpawnViewStub_call = EXE_AT(0x417BE4);	// the call SpawnViewStub replaces
constexpr uintptr_t SITE_PoliceCarStub_call = EXE_AT(0x417D26);	// the call PoliceCarStub replaces
constexpr uintptr_t SITE_RoadCentreStub_call = EXE_AT(0x418390);	// the call RoadCentreStub replaces
constexpr uintptr_t SITE_ManCops_call = EXE_AT(0x4183EC);	// the call ManCops replaces
constexpr uintptr_t SITE_RoadTailStub_call = EXE_AT(0x418402);	// the call RoadTailStub replaces
constexpr uintptr_t SITE_RemoveCentre_call = EXE_AT(0x4184B8);	// the call RemoveCentre replaces
constexpr uintptr_t SITE_OnScreenEither_call_418504 = EXE_AT(0x418504);	// the call OnScreenEither replaces
constexpr uintptr_t SITE_OnScreenEither_call_4185D9 = EXE_AT(0x4185D9);	// the call OnScreenEither replaces
constexpr uintptr_t SITE_OnScreenEither_call_41865C = EXE_AT(0x41865C);	// the call OnScreenEither replaces
constexpr uintptr_t SITE_KeptNearPlayer_call_418759 = EXE_AT(0x418759);	// the call KeptNearPlayer replaces
constexpr uintptr_t SITE_ChaseZStub_call = EXE_AT(0x41C639);	// the call ChaseZStub replaces
constexpr uintptr_t SITE_GarageUpd_call = EXE_AT(0x421E9F);	// the call GarageUpd replaces
constexpr uintptr_t SITE_GarageFix_call = EXE_AT(0x422787);	// the call GarageFix replaces
constexpr uintptr_t SITE_DetonatorHook_call = EXE_AT(0x422E68);	// the call DetonatorHook replaces
constexpr uintptr_t SITE_GarageCamStub_call = EXE_AT(0x423A83);	// the call GarageCamStub replaces
constexpr uintptr_t SITE_closeCarLimit_pointer = EXE_AT(0x42C94A);	// the operand that points at the global closeCarLimit replaces
constexpr uintptr_t SITE_closePedLimit_pointer = EXE_AT(0x42C967);	// the operand that points at the global closePedLimit replaces
constexpr uintptr_t SITE_PickupHook0_call = EXE_AT(0x43042F);	// the call PickupHook0 replaces
constexpr uintptr_t SITE_PickupHook1_call = EXE_AT(0x43047F);	// the call PickupHook1 replaces
constexpr uintptr_t SITE_MineStub_call = EXE_AT(0x4309D1);	// the call MineStub replaces
constexpr uintptr_t SITE_RoadCarAdd_call = EXE_AT(0x4375BE);	// the call RoadCarAdd replaces
constexpr uintptr_t SITE_RoadTarget_call = EXE_AT(0x4377F0);	// the call RoadTarget replaces
// CTheScripts::Init: mov ebx, ScriptsArray (the operand is the array's address)
constexpr uintptr_t SITE_CTheScripts_Init_ScriptsArray_operand = EXE_AT(0x438809);
constexpr uintptr_t SITE_CTheScripts_Init_ScriptsArray_size_operand = EXE_AT(0x43882A);	// CTheScripts::Init: add ebx, sizeof (the operand is the array size)
constexpr uintptr_t SITE_CrossStub_call = EXE_AT(0x4394B5);	// the call CrossStub replaces
constexpr uintptr_t SITE_StoreCarHook_call = EXE_AT(0x43D8D3);	// the call StoreCarHook replaces
constexpr uintptr_t SITE_PadHook_call = EXE_AT(0x43DB17);	// the call PadHook replaces
constexpr uintptr_t SITE_SoundAtHook_call = EXE_AT(0x440C0B);	// the call SoundAtHook replaces
constexpr uintptr_t SITE_modelFile_open = EXE_AT(0x476768);	// call to RwStreamOpen in CFileLoader::LoadAtomicFile (a MODELFILE line)
constexpr uintptr_t SITE_clumpFile_open = EXE_AT(0x47682B);	// call to RwStreamOpen in CFileLoader::LoadClumpFile (a HIERFILE line)
constexpr uintptr_t SITE_markerFile_open = EXE_AT(0x4767DA);	// call to RwStreamOpen in CFileLoader::LoadAtomicFile2Return (the marker models)
constexpr uintptr_t SITE_PassengerSeatStub_call = EXE_AT(0x441B17);	// the call PassengerSeatStub replaces
constexpr uintptr_t SITE_FareZoneStub_call = EXE_AT(0x4469D1);	// the call FareZoneStub replaces
constexpr uintptr_t SITE_DeadStub_call = EXE_AT(0x452A7A);	// the call DeadStub replaces
constexpr uintptr_t SITE_ClearCanDelete_call_454248 = EXE_AT(0x454248);	// the call ClearCanDelete replaces
constexpr uintptr_t SITE_CrimeStub_call = EXE_AT(0x475DD6);	// the call CrimeStub replaces
constexpr uintptr_t SITE_UserPauseHook_call = EXE_AT(0x488880);	// the call UserPauseHook replaces
constexpr uintptr_t SITE_StatsInitFirstThenCoop_call = EXE_AT(0x48C2A8);	// the call StatsInitFirstThenCoop replaces
constexpr uintptr_t SITE_StatsInitThenCoop_call = EXE_AT(0x48C5A3);	// the call StatsInitThenCoop replaces
constexpr uintptr_t SITE_RestartFirst_call = EXE_AT(0x48C6B2);	// the call RestartFirst replaces
constexpr uintptr_t SITE_ShutDownWorld_call = EXE_AT(0x48C42D);	// call to CWorld::ShutDown in CGame::ShutDown (0x48C3A0)+0x8D
constexpr uintptr_t SITE_CGame_Process_UpdatePads_call = EXE_AT(0x48C850);	// CGame::Process: call CPad::UpdatePads (its first instruction)
constexpr uintptr_t SITE_MenuProcessHook_call = EXE_AT(0x48C8A4);	// the call MenuProcessHook replaces
constexpr uintptr_t SITE_CGame_Process_Scripts_call = EXE_AT(0x48C8F5);	// call to CTheScripts::Process in CGame::Process
constexpr uintptr_t SITE_CGame_Process_Collision_call = EXE_AT(0x48C8FA);	// call to CCollision::Update in CGame::Process
constexpr uintptr_t IMM_HeliGlare_y = EXE_AT(0x547914), IMM_HeliGlare_z = EXE_AT(0x54791D);	// the 7.0f and 0.0f of the glare's offset in CHeli::PreRenderAlways
constexpr uintptr_t SITE_HelisDraw_call = EXE_AT(0x4A78A0);	// call to CHeli::SpecialHeliPreRender in CRenderer::ConstructRenderList
constexpr uintptr_t SITE_CGame_Process_Helis_call = EXE_AT(0x48C909);	// call to CHeli::UpdateHelis in CGame::Process
constexpr uintptr_t SITE_CGame_Process_Population_call = EXE_AT(0x48C93B);	// a call in CGame::Process (the population)
constexpr uintptr_t SITE_CGame_Process_CarGens_call = EXE_AT(0x48C94E);	// call to CTheCarGenerators::Process in CGame::Process
constexpr uintptr_t SITE_CGame_Process_Cranes_call = EXE_AT(0x48C95C);	// call to CCranes::UpdateCranes in CGame::Process
constexpr uintptr_t SITE_CGame_Process_WorldProcess_call = EXE_AT(0x48C97A);	// CGame::Process: call CWorld::Process
constexpr uintptr_t SITE_PhonesHook_call = EXE_AT(0x48C9EB);	// the call PhonesHook replaces
constexpr uintptr_t SITE_CGame_Process_RandomCars_call = EXE_AT(0x48C9F9);	// a call in CGame::Process (the random cars)
constexpr uintptr_t SITE_CGame_Process_RoadBlocks_call = EXE_AT(0x48C9FE);	// a call in CGame::Process (the road blocks)
constexpr uintptr_t SITE_CGame_Process_RemoveDistantCars_call = EXE_AT(0x48CA03);	// call to CCarCtrl::RemoveDistantCars in CGame::Process (0x48C850)+0x1B3
constexpr uintptr_t SITE_DrawFontsHook_call = EXE_AT(0x48E443);	// the call DrawFontsHook replaces
constexpr uintptr_t SITE_TimerBeat_call_48E483 = EXE_AT(0x48E483);	// the call TimerBeat replaces
constexpr uintptr_t SITE_Idle_GameProcess_call = EXE_AT(0x48E49B);	// Idle: call CGame::Process
constexpr uintptr_t SITE_TimerBeat_call_48E703 = EXE_AT(0x48E703);	// the call TimerBeat replaces
constexpr uintptr_t SITE_MainMenuProcessHook_call = EXE_AT(0x48E721);	// the call MainMenuProcessHook replaces
constexpr uintptr_t SITES_MenuPictureHook_calls[] = {	// the menu's DrawFrontEnd: the page's picture (new page, fading in, faded in)
	EXE_AT(0x47A812), EXE_AT(0x47A891), EXE_AT(0x47A904) };
constexpr uintptr_t SITE_MenuLastPictureHook_call = EXE_AT(0x47A695);	// the same: the last page's picture under a page that fades in
constexpr uintptr_t SITE_MenuBlackHook_call = EXE_AT(0x47A6EC);	// the same: black under a page that fades in
constexpr uintptr_t SITE_MenuPageStartHook_call = EXE_AT(0x47B42F);	// the call MenuPageStartHook replaces
constexpr uintptr_t SITE_EventHandler_FrontendIdle_call = EXE_AT(0x48E90F);	// the app's event handler: call FrontendIdle
constexpr uintptr_t SITE_CheatCoors_call = EXE_AT(0x490F49);	// the call CheatCoors replaces
constexpr uintptr_t SITE_BlowUpStub_call = EXE_AT(0x49108F);	// the call BlowUpStub replaces
constexpr uintptr_t SITE_ListContactStub_call = EXE_AT(0x49B705);	// the call ListContactStub replaces
constexpr uintptr_t SITE_SimpleContactStub_call = EXE_AT(0x49E8A2);	// the call SimpleContactStub replaces
constexpr uintptr_t SITE_ExitJustDownHook_call = EXE_AT(0x49FEED);	// the call ExitJustDownHook replaces
constexpr uintptr_t SITE_ExitHeldHook_call = EXE_AT(0x49FF00);	// the call ExitHeldHook replaces
constexpr uintptr_t SITE_SeekBoatHook_call = EXE_AT(0x4A0339);	// the call SeekBoatHook replaces
constexpr uintptr_t SITE_EnterHook_call = EXE_AT(0x4A05A4);	// the call EnterHook replaces
constexpr uintptr_t SITE_BoatDriverStub_call = EXE_AT(0x4A05B4);	// the call BoatDriverStub replaces
constexpr uintptr_t SITE_CarSearchStub_call = EXE_AT(0x4A0D10);	// the call CarSearchStub replaces
constexpr uintptr_t SITE_ReportCrimeStub_call = EXE_AT(0x4AE3EE);	// the call ReportCrimeStub replaces
constexpr uintptr_t SITE_AiStepStub_call_4B1B95 = EXE_AT(0x4B1B95);	// the call AiStepStub replaces
constexpr uintptr_t SITE_AiStepStub_call_4B1BE0 = EXE_AT(0x4B1BE0);	// the call AiStepStub replaces
constexpr uintptr_t SITE_ClearCanDelete_call_4B51DC = EXE_AT(0x4B51DC);	// the call ClearCanDelete replaces
constexpr uintptr_t SITE_CopGone_call = EXE_AT(0x4C13E9);	// the call CopGone replaces
constexpr uintptr_t SITE_CopCarDriverHook_call = EXE_AT(0x4C2540);	// the call CopCarDriverHook replaces
constexpr uintptr_t SITE_SeekTargetStub_call = EXE_AT(0x4C2CA3);	// the call SeekTargetStub replaces
constexpr uintptr_t SITE_LegTurnHook_call_4C78A7 = EXE_AT(0x4C78A7);	// the call LegTurnHook replaces
constexpr uintptr_t SITE_LegTurnHook_call_4C78C2 = EXE_AT(0x4C78C2);	// the call LegTurnHook replaces
constexpr uintptr_t SITE_WaterPush_call = EXE_AT(0x521C8B);	// the call WaterPush replaces
// the ground under a ped or wheel, and text with a background (fixes.cpp)
constexpr uintptr_t FN_CCollision_IsStoredPolyStillValidVerticalLine = EXE_AT(0x4105A0);
constexpr uintptr_t FN_CCollision_ProcessVerticalLine = EXE_AT(0x410120);
constexpr uintptr_t FN_CFont_PrintString = EXE_AT(0x500F50);
constexpr uintptr_t FN_CFont_GetStringWidth = EXE_AT(0x5018A0);
constexpr uintptr_t FN_CFont_GetNumberLines = EXE_AT(0x501260);
constexpr uintptr_t FN_CFont_GetTextRect = EXE_AT(0x5013B0);
constexpr uintptr_t ADDR_CFont_centre = EXE_AT(0x8F3195);	// bool, CFont::Details
constexpr uintptr_t ADDR_CFont_rightJustify = EXE_AT(0x8F3196);	// bool
constexpr uintptr_t ADDR_CFont_wrapX = EXE_AT(0x8F31A4);	// float: the right edge of a line
constexpr uintptr_t ADDR_CFont_centreSize = EXE_AT(0x8F31A8);	// float: the width of a centred one
// the video mode change and the radio's MP3 station (fixes.cpp)
constexpr uintptr_t FN_RwEngineGetVideoModeInfo = EXE_AT(0x5A0F00);
constexpr uintptr_t FN_RwEngineTerm = EXE_AT(0x5A1290);
constexpr uintptr_t FN_RwCameraClear = EXE_AT(0x5A51E0);
constexpr uintptr_t ADDR_RwEngineInstance = EXE_AT(0x661228);	// the engine's globals; its state at +0x14C
constexpr uintptr_t ADDR_FrontEndMenuManager_videoMode = EXE_AT(0x8F59D8);	// the mode shown
constexpr uintptr_t ADDR_FrontEndMenuManager_videoModeWanted = EXE_AT(0x8F59DC);	// the one saved in the settings
constexpr uintptr_t FN_psSelectScreenVM = EXE_AT(0x581630);	// (mode): the menu's video mode change
constexpr uintptr_t SITE_VideoModeSafeHook_call = EXE_AT(0x581FA1);	// in the video mode change (0x581F90): the engine is still up
constexpr uintptr_t SITE_VideoModeStartHook_call = EXE_AT(0x581FCF);	// the call VideoModeStartHook replaces: the engine started again in the new mode
constexpr uintptr_t SITE_VideoModeFailedHook_call = EXE_AT(0x581697);	// the call VideoModeFailedHook replaces: MessageBoxW, no video mode could be set
constexpr uintptr_t ADDR_mp3List = EXE_AT(0x8E2C7C);	// the first MP3 file found, nil with none
constexpr uintptr_t SITE_Mp3ListStub_call = EXE_AT(0x567F00);	// in cSampleManager::StartStreamedFile (0x567D80): the instruction Mp3ListStub replaces
// the menu pictures with the display gone (fixes.cpp)
constexpr uintptr_t FN_CMenuManager_LoadAllTextures = EXE_AT(0x47A230);
constexpr uintptr_t FN_CMenuManager_UnloadTextures = EXE_AT(0x47A440);
constexpr uintptr_t FN_RwStreamOpen = EXE_AT(0x5A3FE0);
constexpr uintptr_t FN_RwStreamSkip = EXE_AT(0x5A3DF0);
constexpr uintptr_t ADDR_D3DDevice = EXE_AT(0x662EF0);	// IDirect3DDevice8 *, RenderWare's
constexpr uintptr_t SITE_CMenuManager_Process_LoadAllTextures = EXE_AT(0x485183);	// each frame the menu is up
constexpr uintptr_t SITE_unnamed_5816A0_LoadAllTextures = EXE_AT(0x5816A5);	// the start into the main menu
constexpr uintptr_t SITE_D3D8NativeTextureRead_pixels = EXE_AT(0x5BDD46);	// the RwStreamRead into the locked raster
constexpr uintptr_t SITE_StartStreamedFile_noMp3 = EXE_AT(0x567E3A);	// in the same: no MP3 to play, the first station instead
// the other player's vehicle motor (sync.cpp)
constexpr uintptr_t FN_cTransmission_CalculateGearForSimpleCar = EXE_AT(0x550A00);
constexpr uintptr_t SITE_VehEngineHook_call = EXE_AT(0x569C7A);	// cAudioManager::ProcessVehicle: call ProcessVehicleEngine
constexpr uintptr_t SITE_PlayerEngineHook_call = EXE_AT(0x56A6C9);	// ProcessVehicleEngine: call ProcessPlayersVehicleEngine
constexpr uintptr_t SITE_AudioPlayerVehicle_call_56AE1D = EXE_AT(0x56AE1D);	// the plane's motor: call FindPlayerVehicle
constexpr uintptr_t SITE_AudioPlayerVehicle_call_56DFB6 = EXE_AT(0x56DFB6);	// the boat's motor: call FindPlayerVehicle
constexpr uintptr_t SITE_AudioPlayerVehicle_call_56E202 = EXE_AT(0x56E202);
constexpr uintptr_t ADDR_CReplay_Mode = EXE_AT(0x95CD5B);	// uint8: 1 = playback
// mouse smoothing (core/src/mouse.cpp)
constexpr uintptr_t FN_CPad_UpdateMouse = EXE_AT(0x491CA0);	// thiscall
constexpr uintptr_t SITE_MouseFine_call = EXE_AT(0x49272F);	// CPad::UpdatePads: call CPad::UpdateMouse
constexpr uintptr_t SITE_MouseReadSmooth_call = EXE_AT(0x491CD6);	// CPad::UpdateMouse: call _InputGetMouseState
constexpr uintptr_t ADDR_CPad_PCTempMouseControllerState_x = EXE_AT(0x6F1E68);	// float x, y: what UpdateMouse made of the read
constexpr uintptr_t ADDR_CPad_NewMouseControllerState_x = EXE_AT(0x8809F8);	// float x, y: copied from the temp at UpdateMouse's end
constexpr uintptr_t ADDR_MousePointerStateHelper = EXE_AT(0x95CC8C);	// bool invert x, bool invert y (UpdateMouse: only while the menu is shut)
constexpr uintptr_t ADDR_FrontEndMenuManager_m_bMenuActive = EXE_AT(0x8F5AE9);	// bool
// HOST's save slots (ui.cpp)
constexpr uintptr_t FN_C_PcSave_PopulateSlotInfo = EXE_AT(0x592090);	// thiscall
constexpr uintptr_t ADDR_PcSaveHelper = EXE_AT(0x8E2C60);
constexpr uintptr_t SITE_DieHook_call = EXE_AT(0x4C8E28);	// the call DieHook replaces
constexpr uintptr_t SITE_WalkRoundStub_call = EXE_AT(0x4C946A);	// the call WalkRoundStub replaces
constexpr uintptr_t SITE_DriverLeansHook_call_4CB22A = EXE_AT(0x4CB22A);	// the call DriverLeansHook replaces
constexpr uintptr_t SITE_DiveDriverStub_call = EXE_AT(0x4D3680);	// the call DiveDriverStub replaces
constexpr uintptr_t SITE_SeatFullStub_call = EXE_AT(0x4D40A1);	// the call SeatFullStub replaces
constexpr uintptr_t SITE_BlockedStub_call = EXE_AT(0x4D445C);	// the call BlockedStub replaces
constexpr uintptr_t SITE_AbandonedStub_call = EXE_AT(0x4D45B3);	// the call AbandonedStub replaces
constexpr uintptr_t SITE_FromLeaderHook_call = EXE_AT(0x4D9522);	// the call FromLeaderHook replaces
constexpr uintptr_t SITE_DriverTypeStub_call = EXE_AT(0x4D9E14);	// the call DriverTypeStub replaces
constexpr uintptr_t SITE_LeavingStub_call_4DE85B = EXE_AT(0x4DE85B);	// the call LeavingStub replaces
constexpr uintptr_t SITE_LeavingStub_call_4DE901 = EXE_AT(0x4DE901);	// the call LeavingStub replaces
constexpr uintptr_t SITE_ScriptJackStub_call = EXE_AT(0x4E033D);	// the call ScriptJackStub replaces
constexpr uintptr_t SITE_GettingInStub_call = EXE_AT(0x4E09C2);	// the call GettingInStub replaces
constexpr uintptr_t SITE_GettingOutStub_call = EXE_AT(0x4E09CD);	// the call GettingOutStub replaces
constexpr uintptr_t SITE_FindZStub_call = EXE_AT(0x4E4FE5);	// the call FindZStub replaces
constexpr uintptr_t SITE_AdrOffEbx_call = EXE_AT(0x4EFC54);	// the call AdrOffEbx replaces
constexpr uintptr_t SITE_DriverDoorStatus_call = EXE_AT(0x4EFF22);	// the call DriverDoorStatus replaces
constexpr uintptr_t SITE_AdrOffEbp_call = EXE_AT(0x4F11A7);	// the call AdrOffEbp replaces
constexpr uintptr_t SITE_AdrOnEbp_call = EXE_AT(0x4F11ED);	// the call AdrOnEbp replaces
constexpr uintptr_t SITE_AdrOffEcx_call = EXE_AT(0x4F374C);	// the call AdrOffEcx replaces
constexpr uintptr_t SITE_ManagePop_call = EXE_AT(0x4F39B0);	// the call ManagePop replaces
constexpr uintptr_t SITE_ManageCentre_call = EXE_AT(0x4F3BBE);	// the call ManageCentre replaces
constexpr uintptr_t SITE_ManageNearStub_call = EXE_AT(0x4F3F27);	// the call ManageNearStub replaces
constexpr uintptr_t SITE_PedMultStub_call_4F3F5D = EXE_AT(0x4F3F5D);	// the call PedMultStub replaces
constexpr uintptr_t SITE_PedMultStub_call_4F3F8F = EXE_AT(0x4F3F8F);	// the call PedMultStub replaces
constexpr uintptr_t SITE_PedMultStub_call_4F3FAE = EXE_AT(0x4F3FAE);	// the call PedMultStub replaces
constexpr uintptr_t SITE_OnScreenEither_call_4F3FC9 = EXE_AT(0x4F3FC9);	// the call OnScreenEither replaces
constexpr uintptr_t SITE_OnScreenEither_call_4F4351 = EXE_AT(0x4F4351);	// the call OnScreenEither replaces
constexpr uintptr_t SITE_copsHere_pointer = EXE_AT(0x4F4A96);	// the operand that points at the global copsHere replaces
constexpr uintptr_t SITE_lawCarsHere_pointer_4F4AB3 = EXE_AT(0x4F4AB3);	// the operand that points at the global lawCarsHere replaces
constexpr uintptr_t SITE_TimerStub_call = EXE_AT(0x5077F2);	// the call TimerStub replaces
constexpr uintptr_t SITE_DrawBlipsHook_call = EXE_AT(0x508499);	// the call DrawBlipsHook replaces
constexpr uintptr_t SITE_Draw3dHook_call = EXE_AT(0x5084C4);	// the call Draw3dHook replaces
constexpr uintptr_t SITE_GunCar_call_52259A = EXE_AT(0x52259A);	// the call GunCar replaces
constexpr uintptr_t SITE_GunPad_call_5225A9 = EXE_AT(0x5225A9);	// the call GunPad replaces
constexpr uintptr_t SITE_FireSpray_call = EXE_AT(0x5225B1);	// the call FireSpray replaces
constexpr uintptr_t SITE_GunPad_call_5225CA = EXE_AT(0x5225CA);	// the call GunPad replaces
constexpr uintptr_t SITE_GunPad_call_522606 = EXE_AT(0x522606);	// the call GunPad replaces
constexpr uintptr_t SITE_DriveByHook_call = EXE_AT(0x531A5D);	// the call DriveByHook replaces
constexpr uintptr_t SITE_SteerZeroStub_call = EXE_AT(0x531B98);	// the call SteerZeroStub replaces
constexpr uintptr_t SITE_CarGunStub_call = EXE_AT(0x533384);	// the call CarGunStub replaces
constexpr uintptr_t SITE_BlowUpPed_call = EXE_AT(0x5333B6);	// the call BlowUpPed replaces
constexpr uintptr_t SITE_FireStub_call = EXE_AT(0x534787);	// the call FireStub replaces
constexpr uintptr_t SITE_ScanDangerHook_call = EXE_AT(0x534B14);	// the call ScanDangerHook replaces
constexpr uintptr_t SITE_DriverLeansHook_call_53BDD8 = EXE_AT(0x53BDD8);	// the call DriverLeansHook replaces
constexpr uintptr_t SITE_DriverLeansHook_call_53BE3B = EXE_AT(0x53BE3B);	// the call DriverLeansHook replaces
constexpr uintptr_t SITE_BlowUpExplosion_call = EXE_AT(0x53BF2A);	// the call BlowUpExplosion replaces
constexpr uintptr_t SITE_GunCar_call_53D5E5 = EXE_AT(0x53D5E5);	// the call GunCar replaces
constexpr uintptr_t SITE_GunPad_call_53D620 = EXE_AT(0x53D620);	// the call GunPad replaces
constexpr uintptr_t SITE_GunPad_call_53D6E5 = EXE_AT(0x53D6E5);	// the call GunPad replaces
constexpr uintptr_t SITE_TankShot_call = EXE_AT(0x53D6ED);	// the call TankShot replaces
constexpr uintptr_t SITE_GunCulprit_call_53D952 = EXE_AT(0x53D952);	// the call GunCulprit replaces
constexpr uintptr_t SITE_GunCar_call_53D958 = EXE_AT(0x53D958);	// the call GunCar replaces
constexpr uintptr_t SITE_GunCulprit_call_53DA34 = EXE_AT(0x53DA34);	// the call GunCulprit replaces
constexpr uintptr_t SITE_BoatInputs_call = EXE_AT(0x53F305);	// the call BoatInputs replaces
constexpr uintptr_t SITE_BoatGuns_call = EXE_AT(0x53F319);	// the call BoatGuns replaces
constexpr uintptr_t SITE_BoatParkStub_call = EXE_AT(0x53F40A);	// the call BoatParkStub replaces
constexpr uintptr_t SITE_BoatBurnStub_call = EXE_AT(0x53F65C);	// the call BoatBurnStub replaces
constexpr uintptr_t SITE_HeliRound_call = EXE_AT(0x549569);	// the call HeliRound replaces
constexpr uintptr_t SITE_HelisNeeded_call_549A18 = EXE_AT(0x549A18);	// the call HelisNeeded replaces
constexpr uintptr_t SITE_HeliCrime_call = EXE_AT(0x54A134);	// the call HeliCrime replaces
constexpr uintptr_t SITE_HeliKeepCoors_call = EXE_AT(0x54A3FC);	// the call HeliKeepCoors replaces
constexpr uintptr_t SITE_CStreaming_HasModelLoaded_loadState_operand = EXE_AT(0x54A5FD);	// cmp ms_aInfoForModel[..].m_loadState, 1: the address in it
constexpr uintptr_t SITE_HeliCoors_call_54A6B9 = EXE_AT(0x54A6B9);	// the call HeliCoors replaces
constexpr uintptr_t SITE_HeliCoors_call_54A75C = EXE_AT(0x54A75C);	// the call HeliCoors replaces
constexpr uintptr_t SITE_CPlane_TestRocketCollision_plusA0 = EXE_AT(0x54DF30);	// in CPlane::TestRocketCollision (0x54DE90)+0xA0
constexpr uintptr_t SITE_CPlane_TestRocketCollision_plusA2 = EXE_AT(0x54DF32);	// in CPlane::TestRocketCollision (0x54DE90)+0xA2
constexpr uintptr_t SITE_FlyPad_call = EXE_AT(0x552EDE);	// the call FlyPad replaces
constexpr uintptr_t SITE_TriggerExplHook_call_559FD3 = EXE_AT(0x559FD3);	// the call TriggerExplHook replaces
constexpr uintptr_t SITE_TriggerExplHook_call_55A185 = EXE_AT(0x55A185);	// the call TriggerExplHook replaces
constexpr uintptr_t SITE_HeliBulletHook_call_55D93F = EXE_AT(0x55D93F);	// the call HeliBulletHook replaces
constexpr uintptr_t SITE_HeliBulletHook_call_55DB0F = EXE_AT(0x55DB0F);	// the call HeliBulletHook replaces
constexpr uintptr_t SITE_ShotObjectStub_call = EXE_AT(0x56047A);	// the call ShotObjectStub replaces
constexpr uintptr_t SITE_HeliBulletHook_call_56233D = EXE_AT(0x56233D);	// the call HeliBulletHook replaces
constexpr uintptr_t SITE_BoatSoundStub_call = EXE_AT(0x564619);	// the call BoatSoundStub replaces
constexpr uintptr_t SITE_AudioDoneHook_call = EXE_AT(0x57CE0C);	// the call AudioDoneHook replaces
constexpr uintptr_t SITE_ModeInfoHook_call = EXE_AT(0x581ECB);	// the call ModeInfoHook replaces
constexpr uintptr_t SITE_GuestLoadStub_call = EXE_AT(0x582F3D);	// WinMain's loop test: cmp RsGlobal.quit, 0 (7 bytes), before the restart and load checks
constexpr uintptr_t SITE_TriggerHook_call = EXE_AT(0x593210);	// the call TriggerHook replaces

// the ones a naked stub names in its inline asm: enumerators (the assembler takes no constexpr variable)
enum : uintptr_t {
	SITE_CAnimBlendAssocGroup_CreateAssociations_plusC7 = EXE_AT(0x4011F7),	// in CAnimBlendAssocGroup::CreateAssociations (0x401130)+0xC7
	FN_CAnimBlendNode_CalcDeltas = EXE_AT(0x401E70),
	FN_CAnimBlendAssociation_UpdateBlend = EXE_AT(0x4032B0),
	SITE_CTheScripts_IsPlayerOnAMission_plusE7 = EXE_AT(0x4394F7),	// in CTheScripts::IsPlayerOnAMission (0x439410)+0xE7
	FN_CCamera_SetCameraDirectlyBehindForFollowPed_CamOnAString = EXE_AT(0x46FC60),
	SITE_CEventList_RegisterEvent_plus1A0 = EXE_AT(0x475DF0),	// in CEventList::RegisterEvent (0x475C50)+0x1A0
	SITE_CPhysical_ProcessCollisionSectorList_plus2278 = EXE_AT(0x49D898),	// in CPhysical::ProcessCollisionSectorList (0x49B620)+0x2278
	SITE_CPhysical_ProcessCollisionSectorList_SimpleCar_plusF80 = EXE_AT(0x49F710),	// in CPhysical::ProcessCollisionSectorList_SimpleCar (0x49E790)+0xF80
	SITE_CPlayerInfo_Process_plus8AC = EXE_AT(0x4A05DC),	// in CPlayerInfo::Process (0x49FD30)+0x8AC
	FN_FindPlayerCentreOfWorld = EXE_AT(0x4A1170),
	SITE_CPed_ProcessControl_plusB68 = EXE_AT(0x4C9478),	// in CPed::ProcessControl (0x4C8910)+0xB68
	SITE_unnamed_4D43A0_plus27E = EXE_AT(0x4D461E),	// in 0x4D43A0+0x27E (an unnamed function a table points to)
	FN_CPed_SetCarJack = EXE_AT(0x4E0220),
	SITE_CPed_SetCarJack_plus127 = EXE_AT(0x4E0347),	// in CPed::SetCarJack (0x4E0220)+0x127
	FN_CPedPlacement_FindZCoorForPed = EXE_AT(0x4EE340),
	SITE_unnamed_5319F0_plus2DCA = EXE_AT(0x5347BA),	// in 0x5319F0+0x2DCA (an unnamed function a table points to)
	SITE_CWeapon_DoBulletImpact_plusBAC = EXE_AT(0x5604FC),	// in CWeapon::DoBulletImpact (0x55F950)+0xBAC
	ADDR_GenerateOneRandomCar_flag = EXE_AT(0x62356C),	// data, used by CCarCtrl::GenerateOneRandomCar (cmp byte ptr [..], 0 at 0x4165FA)
	ADDR_CTheScripts_ScriptParams_plusC = EXE_AT(0x6ED46C),	// CTheScripts::ScriptParams+0xC, used by ProcessCommands300To399
	ADDR_TheCamera = EXE_AT(0x6FACF8),
	ADDR_CTimer_m_snTimeInMilliseconds = EXE_AT(0x885B48),
	ADDR_CCarCtrl_LastTimeLawEnforcerCreated = EXE_AT(0x8F5FF0),
	ADDR_CWorld_PlayerInFocus = EXE_AT(0x95CD61),
};

// the `jne` that tests a pool's allocation pointer after the wrap in each CPool::New of the exe (ped, vehicle, object, dummy, ...: patched to `jl`)
constexpr uintptr_t SITES_CPool_New_wrap_tests[] = {
	EXE_AT(0x40598F), EXE_AT(0x405AEF), EXE_AT(0x473BCF), EXE_AT(0x475AFF), EXE_AT(0x4A3E8F), EXE_AT(0x4BC02F), EXE_AT(0x4D80DF), EXE_AT(0x527AEF),
	EXE_AT(0x554CFF), EXE_AT(0x57C6AF) };

// je +2 over the "level not in memory" case (CCivilianPed, CCopPed, CEmergencyPed, CPed, CAutomobile, CBoat)
constexpr uintptr_t SITES_level_je[] = {
	EXE_AT(0x4BFFFD), EXE_AT(0x4C141E), EXE_AT(0x4C2F2B), EXE_AT(0x4C8931), EXE_AT(0x5314EC), EXE_AT(0x53EF36) };

// je rel32 over the "level not in memory" case (the population's two)
constexpr uintptr_t SITES_level_je_rel32[] = {
	EXE_AT(0x4F5CE2), EXE_AT(0x4F5EE7) };

// the six GetGameCamPosition calls of CCrane::Update (each branch of the two Abs tests)
constexpr uintptr_t SITES_CCrane_Update_GetGameCamPosition_calls[] = {
	EXE_AT(0x543AFF), EXE_AT(0x543B30), EXE_AT(0x543B55), EXE_AT(0x543B93), EXE_AT(0x543BC6), EXE_AT(0x543BF3) };

// slot 6 (DeleteRwObject) of the vtables the constructors of CCivilianPed, CCopPed, CEmergencyPed, CPed and CPlayerPed store
constexpr uintptr_t SITES_ped_DeleteRwObject_vtable_slots[] = {
	EXE_AT(0x5F81B4), EXE_AT(0x5F82BC), EXE_AT(0x5F838C), EXE_AT(0x5F8C44), EXE_AT(0x5FA518) };

