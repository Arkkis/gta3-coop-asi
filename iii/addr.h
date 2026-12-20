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
// Values are 1.0's; a per-build pick (`A3`) is for when 1.1 and Steam become targets.
#pragma once
#include <stdint.h>

// Functions
constexpr uintptr_t FN_GetModelFromName = 0x4010D0;
constexpr uintptr_t FN_CAnimManager_GetAnimAssociation = 0x4035E0;
constexpr uintptr_t FN_CCutsceneMgr_CreateCutsceneObject = 0x404BE0;
constexpr uintptr_t FN_CCutsceneMgr_SetCutsceneAnim = 0x404D20;
constexpr uintptr_t FN_CStreaming_LoadScene = 0x40A6D0;
constexpr uintptr_t FN_CStreaming_RequestSpecialModel = 0x40A890;	// hooked at its entry by SpecialHook
constexpr uintptr_t FN_CCollision_LoadCollisionWhenINeedIt = 0x40B5B0;
constexpr uintptr_t FN_CCarCtrl_GenerateOneRandomCar = 0x4165F0;
constexpr uintptr_t FN_CCarCtrl_PossiblyRemoveVehicle = 0x418430;
constexpr uintptr_t FN_CCarCtrl_SlowCarDownForPedsSectorList = 0x419300;
constexpr uintptr_t FN_CCarCtrl_PickNextNodeToChaseCar = 0x41C480;
constexpr uintptr_t FN_CDarkel_RegisterKillByPlayer = 0x420F60;
constexpr uintptr_t FN_CGarages_TriggerMessage = 0x426B20;
constexpr uintptr_t FN_CGarage_StoreAndRemoveCarsForThisHideOut = 0x427840;
constexpr uintptr_t FN_CGarages_GivePlayerDetonator = 0x427BD0;
constexpr uintptr_t FN_CPacManPickups_Update = 0x432800;
constexpr uintptr_t FN_CPacManPickups_QueryPowerPillsCarriedByPlayer = 0x4333F0;
constexpr uintptr_t FN_CPacManPickups_ResetPowerPillsCarriedByPlayer = 0x433410;
constexpr uintptr_t FN_CPed_CreateDeadPedMoney = 0x433490;
constexpr uintptr_t FN_CPed_CreateDeadPedWeaponPickups = 0x433660;
constexpr uintptr_t FN_CRemote_GivePlayerRemoteControlledCar = 0x435C30;
constexpr uintptr_t FN_CRemote_TakeRemoteControlledCarFromPlayer = 0x435DA0;
constexpr uintptr_t FN_CRoadBlocks_GenerateRoadBlocks = 0x436FA0;
constexpr uintptr_t FN_CMissionCleanup_Process = 0x437C10;
constexpr uintptr_t FN_CRunningScript_CollectParameters = 0x4382E0;
constexpr uintptr_t FN_CRunningScript_StoreParameters = 0x4385A0;
constexpr uintptr_t FN_CRunningScript_Init = 0x4386C0;
constexpr uintptr_t FN_CTheScripts_StartNewScript = 0x439000;
constexpr uintptr_t FN_CRunningScript_Process = 0x439440;
constexpr uintptr_t FN_CRunningScript_ProcessOneCommand = 0x439500;
constexpr uintptr_t FN_CTheScripts_AddScriptSphere = 0x44FB30;	// cdecl (id, x, y, z, radius); 16 slots
constexpr uintptr_t FN_CTheScripts_RemoveScriptSphere = 0x44FBA0;
constexpr uintptr_t FN_CTheScripts_AddToInvisibilitySwapArray = 0x44FC90;
constexpr uintptr_t FN_CRunningScript_UpdateCompareFlag = 0x44FD90;
constexpr uintptr_t FN_CTrafficLights_LightForCars1 = 0x455760;
constexpr uintptr_t FN_CTrafficLights_LightForCars2 = 0x455790;
constexpr uintptr_t FN_CTrafficLights_LightForPeds = 0x4557D0;
constexpr uintptr_t FN_CCamera_GetGameCamPosition = 0x46BA10;
constexpr uintptr_t FN_CEntity_DeleteRwObject = 0x473F90;
constexpr uintptr_t FN_CEntity_GetIsOnScreen = 0x474CC0;
constexpr uintptr_t FN_CEventList_ReportCrimeForEvent = 0x476070;
constexpr uintptr_t FN_CFileLoader_LoadCollisionFromDatFile = 0x476520;
constexpr uintptr_t FN_CFireManager_StartFire_entity = 0x479590;	// StartFire(CEntity *target, CEntity *source, float, uint8)
constexpr uintptr_t FN_CMenuManager_DoSettingsBeforeStartingAGame = 0x48AB40;
constexpr uintptr_t FN_TankCheat = 0x490EE0;
constexpr uintptr_t FN_ChangePlayerCheat = 0x4910B0;
constexpr uintptr_t FN_MoneyCheat = 0x491430;
constexpr uintptr_t FN_CPad_AddToPCCheatString = 0x492450;
constexpr uintptr_t FN_CPad_CarGunJustDown = 0x4934F0;
constexpr uintptr_t FN_CPad_GetExitVehicle = 0x4935F0;
constexpr uintptr_t FN_CPad_ExitVehicleJustDown = 0x493650;
constexpr uintptr_t FN_CPad_ChangeStationJustDown = 0x493870;
constexpr uintptr_t FN_CPlayerInfo_GetPos = 0x4A0FE0;
constexpr uintptr_t FN_FindPlayerPed = 0x4A1150;
constexpr uintptr_t FN_CRadar_ShowRadarTrace = 0x4A5870;
constexpr uintptr_t FN_CWanted_RegisterCrime_Immediately = 0x4ADA10;
constexpr uintptr_t FN_CWanted_SetWantedLevelNoDrop = 0x4ADAC0;
constexpr uintptr_t FN_CWanted_AreSwatRequired = 0x4ADBA0;
constexpr uintptr_t FN_CWanted_AreFbiRequired = 0x4ADBC0;
constexpr uintptr_t FN_CWanted_AreArmyRequired = 0x4ADBE0;
constexpr uintptr_t FN_unnamed_4B6710 = 0x4B6710;	// the zone test GET_RANDOM_CHAR_IN_ZONE calls (pos*, zone)
constexpr uintptr_t FN_CTheZones_GetLevelFromPosition = 0x4B6910;
constexpr uintptr_t FN_CObject_operator_new = 0x4BAE70;	// the pool allocator of CObject, found before its constructor call
constexpr uintptr_t FN_CObject_CanBeDeleted = 0x4BB010;
constexpr uintptr_t FN_CObject_ObjectDamage = 0x4BB240;
constexpr uintptr_t FN_CCopPed_SetArrestPlayer = 0x4C2B00;
constexpr uintptr_t FN_CPed_operator_new = 0x4C5220;	// the pool allocator of CPed, found before its constructor call
constexpr uintptr_t FN_CPed_OurPedCanSeeThisOne = 0x4C5700;
constexpr uintptr_t FN_CPed_SetMoveAnim = 0x4C5A40;
constexpr uintptr_t FN_CPed_RestartNonPartialAnims = 0x4C5D80;
constexpr uintptr_t FN_CPed_ScanForThreats = 0x4C5FE0;
constexpr uintptr_t FN_CPed_MoveHeadToLook = 0x4C65B0;
constexpr uintptr_t FN_CPed_PedSetOutCarCB = 0x4CE8F0;
constexpr uintptr_t FN_CPed_PedSetInCarCB = 0x4CF220;
constexpr uintptr_t FN_CPed_AddWeaponModel = 0x4CF8F0;
constexpr uintptr_t FN_CPed_SetEvasiveStep = 0x4D30C0;
constexpr uintptr_t FN_CPed_SetEvasiveDive = 0x4D33A0;
constexpr uintptr_t FN_CPed_IsPlayer = 0x4D48E0;
constexpr uintptr_t FN_unnamed_4D83E0 = 0x4D83E0;	// hooked at its entry by SetObjHook
constexpr uintptr_t FN_CPed_ReactToPointGun = 0x4DD980;
constexpr uintptr_t FN_CPed_PedAnimAlignCB = 0x4DE130;
constexpr uintptr_t FN_CPed_PedAnimDoorCloseCB = 0x4DF1B0;
constexpr uintptr_t FN_CPed_PedAnimStepOutCarCB = 0x4DF5C0;
constexpr uintptr_t FN_CPed_BeingDraggedFromCar = 0x4E07D0;
constexpr uintptr_t FN_CPed_QuitEnteringCar = 0x4E0E00;
constexpr uintptr_t FN_CPed_SetExitCar = 0x4E1010;
constexpr uintptr_t FN_CPed_GetNearestPassengerDoor = 0x4E1F30;
constexpr uintptr_t FN_CPed_RegisterThreatWithGangPeds = 0x4E3870;
constexpr uintptr_t FN_CPed_FightStrike = 0x4E8EC0;
constexpr uintptr_t FN_CPed_InflictDamage = 0x4EA420;
constexpr uintptr_t FN_CPed_KillPedWithCar = 0x4EC430;
constexpr uintptr_t FN_CPedIK_PointGunInDirection = 0x4ED9B0;
constexpr uintptr_t FN_CPlayerPed_GetPlayerInfoForThisPlayerPed = 0x4F36C0;
constexpr uintptr_t FN_CPopulation_ConvertToRealObject = 0x4F4470;
constexpr uintptr_t FN_CPopulation_ConvertToDummyObject = 0x4F45A0;
constexpr uintptr_t FN_CPopulation_TestRoomForDummyObject = 0x4F4690;
constexpr uintptr_t FN_CPopulation_AddToPopulation = 0x4F4A00;
constexpr uintptr_t FN_CFont_SetColor = 0x501BD0;
constexpr uintptr_t FN_CGlass_WindowRespondsToCollision = 0x503F10;
constexpr uintptr_t FN_CGlass_WindowRespondsToSoftCollision = 0x504630;
constexpr uintptr_t FN_CGlass_WasGlassHitByBullet = 0x504670;
constexpr uintptr_t FN_CGlass_WindowRespondsToExplosion = 0x504790;
constexpr uintptr_t FN_CHud_SetHelpMessage = 0x5051E0;
constexpr uintptr_t FN_CModelInfo_RemoveColModelsFromOtherLevels = 0x50BBC0;
constexpr uintptr_t FN_CShadows_RenderIndicatorShadow = 0x517810;
constexpr uintptr_t FN_C3dMarkers_PlaceMarker = 0x51B480;
constexpr uintptr_t FN_CAutomobile_FireTruckControl = 0x522590;
constexpr uintptr_t FN_CWeather_Update = 0x522C10;
constexpr uintptr_t FN_CMessages_Display = 0x529800;
constexpr uintptr_t FN_CMessages_AddMessage = 0x529900;
constexpr uintptr_t FN_CMessages_AddMessageJumpQ = 0x529A10;
constexpr uintptr_t FN_CMessages_AddMessageSoon = 0x529AF0;
constexpr uintptr_t FN_CMessages_AddBigMessage = 0x529EB0;
constexpr uintptr_t FN_CMessages_AddBigMessageQ = 0x529F60;
constexpr uintptr_t FN_CMessages_AddMessageWithNumber = 0x52A850;
constexpr uintptr_t FN_CMessages_AddMessageJumpQWithNumber = 0x52A9A0;
constexpr uintptr_t FN_CMessages_AddMessageSoonWithNumber = 0x52AAC0;
constexpr uintptr_t FN_CMessages_AddBigMessageWithNumber = 0x52AD10;
constexpr uintptr_t FN_CMessages_AddBigMessageWithNumberQ = 0x52AE00;
constexpr uintptr_t FN_CMessages_AddMessageWithString = 0x52AF30;
constexpr uintptr_t FN_CMessages_AddMessageJumpQWithString = 0x52B050;
constexpr uintptr_t FN_CText_Get = 0x52C5A0;
constexpr uintptr_t FN_CAutomobile_ProcessControl = 0x531470;
constexpr uintptr_t FN_CAutomobile_BlowUpCar = 0x53BC60;
constexpr uintptr_t FN_CAutomobile_TankControl = 0x53D530;
constexpr uintptr_t FN_CBoat_BlowUpCar = 0x541CB0;
constexpr uintptr_t FN_CCranes_RegisterCarForMilitaryCrane = 0x544B80;
constexpr uintptr_t FN_CHeli_ProcessControl = 0x547CC0;
constexpr uintptr_t FN_CPlane_UpdatePlanes = 0x54BEC0;
constexpr uintptr_t FN_CPlane_CreateDropOffCesna = 0x54E160;
constexpr uintptr_t FN_CTrain_UpdateTrains = 0x54F3A0;
constexpr uintptr_t FN_CVehicle_dtor = 0x551040;
constexpr uintptr_t FN_CVehicle_operator_new = 0x551120;	// the pool allocator of CVehicle, found before its constructor call
constexpr uintptr_t FN_CVehicle_InflictDamage = 0x551950;
constexpr uintptr_t FN_CVehicle_FlyingControl = 0x552BB0;
constexpr uintptr_t FN_CExplosion_AddExplosion = 0x5591C0;
constexpr uintptr_t FN_CShotInfo_Update = 0x55BFF0;
constexpr uintptr_t FN_CWeapon_Fire = 0x55C380;
constexpr uintptr_t FN_CWeapon_FireFromCar = 0x55C940;
constexpr uintptr_t FN_CWeapon_FireMelee = 0x55CA20;
constexpr uintptr_t FN_CWeapon_FireInstantHit = 0x55D2E0;
constexpr uintptr_t FN_CWeapon_DoBulletImpact = 0x55F950;
constexpr uintptr_t FN_CWeapon_FireProjectile = 0x561900;
constexpr uintptr_t FN_CWeapon_FireSniper = 0x561FE0;
constexpr uintptr_t FN_CVehicle_DoFixedMachineGuns = 0x564300;
constexpr uintptr_t FN_CWeapon_ProcessLineOfSight = 0x564C00;
constexpr uintptr_t FN_unnamed_567D80 = 0x567D80;	// a __thiscall member of the object at ADDR_unnamed_7341E0 (station, position, 0)
constexpr uintptr_t FN_unnamed_5680E0 = 0x5680E0;	// a __thiscall member of the object at ADDR_unnamed_7341E0
// unnamed function, called by cMusicManager::ServiceAmbience and cMusicManager::PlayFrontEndTrack and cMusicManager::ServiceAnnouncement
constexpr uintptr_t FN_unnamed_568130 = 0x568130;
constexpr uintptr_t FN_unnamed_5681D0 = 0x5681D0;	// a __thiscall member of the object at ADDR_unnamed_7341E0
// unnamed function, called by cMusicManager::ServiceFrontEndMode and cMusicManager::ServiceAmbience and cMusicManager::ServiceAnnouncement
constexpr uintptr_t FN_unnamed_568290 = 0x568290;
constexpr uintptr_t FN_cAudioManager_PlayerJustLeftCar = 0x56AD20;	// AudioManager.PlayerJustLeftCar
constexpr uintptr_t FN_unnamed_56C200 = 0x56C200;	// hooked at its entry by HornHook
constexpr uintptr_t FN_cAudioManager_CreateEntity = 0x57A310;	// 5: a script object
constexpr uintptr_t FN_cAudioManager_SetEntityStatus = 0x57A4C0;
constexpr uintptr_t FN_cAudioManager_PlayOneShot = 0x57A500;
constexpr uintptr_t FN_cAudioScriptObject_ctor = 0x57C3C0;
constexpr uintptr_t FN_cAudioScriptObject_operator_new = 0x57C3E0;	// the exe's pool allocator
constexpr uintptr_t FN_cAudioScriptObject_operator_delete = 0x57C410;	// the exe's pool
constexpr uintptr_t FN_PlayOneShotScriptObject = 0x57C5F0;
constexpr uintptr_t FN_cDMAudio_ReportCrime = 0x57CAD0;
constexpr uintptr_t FN_cDMAudio_CreateOneShotScriptObject = 0x57CB60;
constexpr uintptr_t FN_cMusicManager_GetTrackStartPos = 0x57E450;
constexpr uintptr_t FN_cMusicManager_UsesPoliceRadio = 0x57E6A0;
constexpr uintptr_t FN_C_PcSave_SaveSlot = 0x591EC0;
constexpr uintptr_t FN_unnamed_593170 = 0x593170;	// hooked at its entry by ReplayUpdateHook
constexpr uintptr_t FN_RwEngineGetNumVideoModes = 0x5A0ED0;	// plugin-sdk RenderWare.cpp

// Globals and data
constexpr uintptr_t ADDR_image_base = 0x400000;	// the 1.0 exe image base
constexpr uintptr_t ADDR_text_begin = 0x401000;	// the .text section starts here in the 1.0 exe
constexpr uintptr_t ADDR_entry_point_10 = 0x5C1E70;	// the entry point of the 1.0 exe, as plugin-sdk's GetGameVersion reads it
constexpr uintptr_t ADDR_entry_point_11 = 0x5C2130;	// the entry point of the 1.1 exe
constexpr uintptr_t ADDR_entry_point_steam = 0x5C6FD0;	// the entry point of the Steam exe
constexpr uintptr_t ADDR_text_end = 0x5E3238;	// the .text section ends here in the 1.0 exe
constexpr uintptr_t ADDR_maxCarsHere_orig = 0x5EC8B8;	// the global the operand of maxCarsHere_pointer pointed at
constexpr uintptr_t ADDR_closeCarLimit_orig = 0x5ED620;	// the global the operand of closeCarLimit_pointer pointed at
constexpr uintptr_t ADDR_closePedLimit_orig = 0x5ED624;	// the global the operand of closePedLimit_pointer pointed at
// the crash log counts a stack word in [text_begin, this) as a return address (the end of the code plus the first data)
constexpr uintptr_t ADDR_text_scan_end = 0x5F0000;
constexpr uintptr_t ADDR_CCamera_m_bUseMouse3rdPerson = 0x5F03D8;
constexpr uintptr_t ADDR_CFileMgr_ms_rootDirName = 0x5F18F8;
constexpr uintptr_t ADDR_MI_GLASS1_ids = 0x5F5ADC;	// MI_GLASS1..8: int16s 4 bytes apart in the exe (it compares words)
constexpr uintptr_t ADDR_CTimer_m_snTimeInMillisecondsPauseMode = 0x5F7614;
constexpr uintptr_t ADDR_CDummyObject_vtable = 0x5F7CEC;	// the vtable a live CDummyObject carries
constexpr uintptr_t ADDR_CPopulation_MaxNumberOfPedsInUse = 0x5FA574;
constexpr uintptr_t ADDR_CPlane_TestRocketCollision_reach = 0x602070;	// data, used by CPlane::TestRocketCollision (the squared reach it compares with)
constexpr uintptr_t ADDR_ForegroundApp = 0x60F000;	// the focus flag WinMain's loop tests at 0x582A50
constexpr uintptr_t ADDR_aScreens = 0x611930;
constexpr uintptr_t ADDR_PhoneEnableControlsTimer = 0x6283A8;
constexpr uintptr_t ADDR_pPhoneDisplayingMessages = 0x6283B0;
constexpr uintptr_t ADDR_CesnaMissionStatus = 0x64CFE8;
constexpr uintptr_t ADDR_gaShotInfo = 0x64F0D0;
constexpr uintptr_t ADDR_psSelectDevice_modeIndex = 0x6510CC;	// the mode index psSelectDevice (0x581D80) stores and reads back
constexpr uintptr_t ADDR_ScriptParams = 0x6ED460;
constexpr uintptr_t ADDR_CWorld_ms_bigBuildingsList = 0x6FAB60;
constexpr uintptr_t ADDR_TheCamera_plus34 = 0x6FAD2C;	// TheCamera+0x34, used by CStreaming::Update
constexpr uintptr_t ADDR_TheCamera_plus5E = 0x6FAD56;	// TheCamera+0x5E: m_bLookingAtPlayer
constexpr uintptr_t ADDR_CCutsceneMgr_ms_cutsceneAssociations = 0x709C58;
constexpr uintptr_t ADDR_CCutsceneMgr_ms_cutsceneName = 0x70D9D0;
constexpr uintptr_t ADDR_CAnimManager_ms_aAnimations = 0x70F430;	// 250 CAnimBlendHierarchy of 0x28 bytes (plugin-sdk CAnimManager.h)
constexpr uintptr_t ADDR_CFileMgr_ms_dirName = 0x713CA8;
constexpr uintptr_t ADDR_CTheScripts_ScriptSphereArray = 0x727D60;	// 24-byte entries
constexpr uintptr_t ADDR_CGarages_aGarages = 0x72BCD0;
constexpr uintptr_t ADDR_CHud_m_Message = 0x72E318;
constexpr uintptr_t ADDR_gPhoneInfo = 0x732A20;
constexpr uintptr_t ADDR_CRoadBlocks_InOrOut = 0x733810;
constexpr uintptr_t ADDR_unnamed_7341E0 = 0x7341E0;	// data, used by cAudioCollisionManager::AddCollisionToRequestedQueue
constexpr uintptr_t ADDR_CTheScripts_ScriptSpace = 0x74B248;
constexpr uintptr_t ADDR_copsHere_orig = 0x885AFC;	// the global the operand at SITE_copsHere_pointer pointed at
constexpr uintptr_t ADDR_lawCarsHere_orig = 0x8F1B38;	// the global the operands of SITE_lawCarsHere_pointer_* pointed at
constexpr uintptr_t ADDR_RsGlobal_quit = 0x8F4378;	// RsGlobal (0x8F4360)+0x18: WinMain leaves its loop when set
constexpr uintptr_t ADDR_gGameState = 0x8F5838;	// gGameState
constexpr uintptr_t ADDR_FrontEndMenuManager = 0x8F59D8;	// FrontEndMenuManager
constexpr uintptr_t ADDR_b_FoundRecentSavedGameWantToLoad = 0x95CDA8;	// CGame::InitialiseWhenRestarting loads the menu's slot when set

// Places inside functions
constexpr uintptr_t SITE_AnimModelStub_call = 0x4011A8;	// the call AnimModelStub replaces
constexpr uintptr_t SITE_GetAnimHook_jump = 0x401300;	// the jump GetAnimHook replaces
constexpr uintptr_t SITE_FreeNodes_call = 0x4016F4;	// the call FreeNodes replaces
constexpr uintptr_t SITE_HoldLastFrameStub_jump = 0x402240;	// the jump HoldLastFrameStub replaces
constexpr uintptr_t SITE_CollectStub_call = 0x40250B;	// the call CollectStub replaces
constexpr uintptr_t SITE_SkipHook_call = 0x405131;	// the call SkipHook replaces
constexpr uintptr_t SITE_SkinsHook_call = 0x406A13;	// the call SkinsHook replaces
constexpr uintptr_t SITE_SwatNeed_call = 0x40AEBB;	// the call SwatNeed replaces
constexpr uintptr_t SITE_CopModelDeletable_call_40AEF3 = 0x40AEF3;	// the call CopModelDeletable replaces
constexpr uintptr_t SITE_FbiNeed_call = 0x40AF04;	// the call FbiNeed replaces
constexpr uintptr_t SITE_CopModelDeletable_call_40AF37 = 0x40AF37;	// the call CopModelDeletable replaces
constexpr uintptr_t SITE_ArmyNeed_call = 0x40AF48;	// the call ArmyNeed replaces
constexpr uintptr_t SITE_CopModelDeletable_call_40AF97 = 0x40AF97;	// the call CopModelDeletable replaces
constexpr uintptr_t SITE_HelisNeeded_call_40AFA8 = 0x40AFA8;	// the call HelisNeeded replaces
constexpr uintptr_t SITE_SpawnTestStub_call = 0x4165FA;	// the call SpawnTestStub replaces
constexpr uintptr_t SITE_maxCarsHere_pointer = 0x416735;	// the operand that points at the global maxCarsHere replaces
constexpr uintptr_t SITE_lawCarsHere_pointer_41676D = 0x41676D;	// the operand that points at the global lawCarsHere replaces
constexpr uintptr_t SITE_CloseHook_call = 0x416BC9;	// the call CloseHook replaces
constexpr uintptr_t SITE_SpawnViewStub_call = 0x417BE4;	// the call SpawnViewStub replaces
constexpr uintptr_t SITE_PoliceCarStub_call = 0x417D26;	// the call PoliceCarStub replaces
constexpr uintptr_t SITE_RoadCentreStub_call = 0x418390;	// the call RoadCentreStub replaces
constexpr uintptr_t SITE_ManCops_call = 0x4183EC;	// the call ManCops replaces
constexpr uintptr_t SITE_RoadTailStub_call = 0x418402;	// the call RoadTailStub replaces
constexpr uintptr_t SITE_RemoveCentre_call = 0x4184B8;	// the call RemoveCentre replaces
constexpr uintptr_t SITE_OnScreenEither_call_418504 = 0x418504;	// the call OnScreenEither replaces
constexpr uintptr_t SITE_OnScreenEither_call_4185D9 = 0x4185D9;	// the call OnScreenEither replaces
constexpr uintptr_t SITE_OnScreenEither_call_41865C = 0x41865C;	// the call OnScreenEither replaces
constexpr uintptr_t SITE_KeptNearPlayer_call_418759 = 0x418759;	// the call KeptNearPlayer replaces
constexpr uintptr_t SITE_ChaseZStub_call = 0x41C639;	// the call ChaseZStub replaces
constexpr uintptr_t SITE_GarageUpd_call = 0x421E9F;	// the call GarageUpd replaces
constexpr uintptr_t SITE_GarageFix_call = 0x422787;	// the call GarageFix replaces
constexpr uintptr_t SITE_DetonatorHook_call = 0x422E68;	// the call DetonatorHook replaces
constexpr uintptr_t SITE_GarageCamStub_call = 0x423A83;	// the call GarageCamStub replaces
constexpr uintptr_t SITE_closeCarLimit_pointer = 0x42C94A;	// the operand that points at the global closeCarLimit replaces
constexpr uintptr_t SITE_closePedLimit_pointer = 0x42C967;	// the operand that points at the global closePedLimit replaces
constexpr uintptr_t SITE_PickupHook0_call = 0x43042F;	// the call PickupHook0 replaces
constexpr uintptr_t SITE_PickupHook1_call = 0x43047F;	// the call PickupHook1 replaces
constexpr uintptr_t SITE_MineStub_call = 0x4309D1;	// the call MineStub replaces
constexpr uintptr_t SITE_RoadCarAdd_call = 0x4375BE;	// the call RoadCarAdd replaces
constexpr uintptr_t SITE_RoadTarget_call = 0x4377F0;	// the call RoadTarget replaces
constexpr uintptr_t SITE_CTheScripts_Init_ScriptsArray_operand = 0x438809;	// CTheScripts::Init: mov ebx, ScriptsArray (the operand is the array's address)
constexpr uintptr_t SITE_CTheScripts_Init_ScriptsArray_size_operand = 0x43882A;	// CTheScripts::Init: add ebx, sizeof (the operand is the array size)
constexpr uintptr_t SITE_CrossStub_call = 0x4394B5;	// the call CrossStub replaces
constexpr uintptr_t SITE_StoreCarHook_call = 0x43D8D3;	// the call StoreCarHook replaces
constexpr uintptr_t SITE_PadHook_call = 0x43DB17;	// the call PadHook replaces
constexpr uintptr_t SITE_SoundAtHook_call = 0x440C0B;	// the call SoundAtHook replaces
constexpr uintptr_t SITE_PassengerSeatStub_call = 0x441B17;	// the call PassengerSeatStub replaces
constexpr uintptr_t SITE_FareZoneStub_call = 0x4469D1;	// the call FareZoneStub replaces
constexpr uintptr_t SITE_DeadStub_call = 0x452A7A;	// the call DeadStub replaces
constexpr uintptr_t SITE_ClearCanDelete_call_454248 = 0x454248;	// the call ClearCanDelete replaces
constexpr uintptr_t SITE_CrimeStub_call = 0x475DD6;	// the call CrimeStub replaces
constexpr uintptr_t SITE_UserPauseHook_call = 0x488880;	// the call UserPauseHook replaces
constexpr uintptr_t SITE_StatsInitFirstThenCoop_call = 0x48C2A8;	// the call StatsInitFirstThenCoop replaces
constexpr uintptr_t SITE_StatsInitThenCoop_call = 0x48C5A3;	// the call StatsInitThenCoop replaces
constexpr uintptr_t SITE_RestartFirst_call = 0x48C6B2;	// the call RestartFirst replaces
constexpr uintptr_t SITE_ShutDownWorld_call = 0x48C42D;	// call to CWorld::ShutDown in CGame::ShutDown (0x48C3A0)+0x8D
constexpr uintptr_t SITE_CGame_Process_UpdatePads_call = 0x48C850;	// CGame::Process: call CPad::UpdatePads (its first instruction)
constexpr uintptr_t SITE_MenuProcessHook_call = 0x48C8A4;	// the call MenuProcessHook replaces
constexpr uintptr_t SITE_CGame_Process_Scripts_call = 0x48C8F5;	// call to CTheScripts::Process in CGame::Process
constexpr uintptr_t SITE_CGame_Process_Collision_call = 0x48C8FA;	// call to CCollision::Update in CGame::Process
constexpr uintptr_t SITE_CGame_Process_Helis_call = 0x48C909;	// call to CHeli::UpdateHelis in CGame::Process
constexpr uintptr_t SITE_CGame_Process_Population_call = 0x48C93B;	// a call in CGame::Process (the population)
constexpr uintptr_t SITE_CGame_Process_CarGens_call = 0x48C94E;	// call to CTheCarGenerators::Process in CGame::Process
constexpr uintptr_t SITE_CGame_Process_Cranes_call = 0x48C95C;	// call to CCranes::UpdateCranes in CGame::Process
constexpr uintptr_t SITE_CGame_Process_WorldProcess_call = 0x48C97A;	// CGame::Process: call CWorld::Process
constexpr uintptr_t SITE_PhonesHook_call = 0x48C9EB;	// the call PhonesHook replaces
constexpr uintptr_t SITE_CGame_Process_RandomCars_call = 0x48C9F9;	// a call in CGame::Process (the random cars)
constexpr uintptr_t SITE_CGame_Process_RoadBlocks_call = 0x48C9FE;	// a call in CGame::Process (the road blocks)
constexpr uintptr_t SITE_CGame_Process_RemoveDistantCars_call = 0x48CA03;	// call to CCarCtrl::RemoveDistantCars in CGame::Process (0x48C850)+0x1B3
constexpr uintptr_t SITE_DrawFontsHook_call = 0x48E443;	// the call DrawFontsHook replaces
constexpr uintptr_t SITE_TimerBeat_call_48E483 = 0x48E483;	// the call TimerBeat replaces
constexpr uintptr_t SITE_Idle_GameProcess_call = 0x48E49B;	// Idle: call CGame::Process
constexpr uintptr_t SITE_TimerBeat_call_48E703 = 0x48E703;	// the call TimerBeat replaces
constexpr uintptr_t SITE_MainMenuProcessHook_call = 0x48E721;	// the call MainMenuProcessHook replaces
constexpr uintptr_t SITE_EventHandler_FrontendIdle_call = 0x48E90F;	// the app's event handler: call FrontendIdle
constexpr uintptr_t SITE_CheatCoors_call = 0x490F49;	// the call CheatCoors replaces
constexpr uintptr_t SITE_BlowUpStub_call = 0x49108F;	// the call BlowUpStub replaces
constexpr uintptr_t SITE_ListContactStub_call = 0x49B705;	// the call ListContactStub replaces
constexpr uintptr_t SITE_SimpleContactStub_call = 0x49E8A2;	// the call SimpleContactStub replaces
constexpr uintptr_t SITE_ExitJustDownHook_call = 0x49FEED;	// the call ExitJustDownHook replaces
constexpr uintptr_t SITE_ExitHeldHook_call = 0x49FF00;	// the call ExitHeldHook replaces
constexpr uintptr_t SITE_SeekBoatHook_call = 0x4A0339;	// the call SeekBoatHook replaces
constexpr uintptr_t SITE_EnterHook_call = 0x4A05A4;	// the call EnterHook replaces
constexpr uintptr_t SITE_BoatDriverStub_call = 0x4A05B4;	// the call BoatDriverStub replaces
constexpr uintptr_t SITE_CarSearchStub_call = 0x4A0D10;	// the call CarSearchStub replaces
constexpr uintptr_t SITE_ReportCrimeStub_call = 0x4AE3EE;	// the call ReportCrimeStub replaces
constexpr uintptr_t SITE_AiStepStub_call_4B1B95 = 0x4B1B95;	// the call AiStepStub replaces
constexpr uintptr_t SITE_AiStepStub_call_4B1BE0 = 0x4B1BE0;	// the call AiStepStub replaces
constexpr uintptr_t SITE_ClearCanDelete_call_4B51DC = 0x4B51DC;	// the call ClearCanDelete replaces
constexpr uintptr_t SITE_CopGone_call = 0x4C13E9;	// the call CopGone replaces
constexpr uintptr_t SITE_CopCarDriverHook_call = 0x4C2540;	// the call CopCarDriverHook replaces
constexpr uintptr_t SITE_SeekTargetStub_call = 0x4C2CA3;	// the call SeekTargetStub replaces
constexpr uintptr_t SITE_DieHook_call = 0x4C8E28;	// the call DieHook replaces
constexpr uintptr_t SITE_WalkRoundStub_call = 0x4C946A;	// the call WalkRoundStub replaces
constexpr uintptr_t SITE_DriverLeansHook_call_4CB22A = 0x4CB22A;	// the call DriverLeansHook replaces
constexpr uintptr_t SITE_DiveDriverStub_call = 0x4D3680;	// the call DiveDriverStub replaces
constexpr uintptr_t SITE_SeatFullStub_call = 0x4D40A1;	// the call SeatFullStub replaces
constexpr uintptr_t SITE_BlockedStub_call = 0x4D445C;	// the call BlockedStub replaces
constexpr uintptr_t SITE_AbandonedStub_call = 0x4D45B3;	// the call AbandonedStub replaces
constexpr uintptr_t SITE_FromLeaderHook_call = 0x4D9522;	// the call FromLeaderHook replaces
constexpr uintptr_t SITE_DriverTypeStub_call = 0x4D9E14;	// the call DriverTypeStub replaces
constexpr uintptr_t SITE_LeavingStub_call_4DE85B = 0x4DE85B;	// the call LeavingStub replaces
constexpr uintptr_t SITE_LeavingStub_call_4DE901 = 0x4DE901;	// the call LeavingStub replaces
constexpr uintptr_t SITE_ScriptJackStub_call = 0x4E033D;	// the call ScriptJackStub replaces
constexpr uintptr_t SITE_GettingInStub_call = 0x4E09C2;	// the call GettingInStub replaces
constexpr uintptr_t SITE_GettingOutStub_call = 0x4E09CD;	// the call GettingOutStub replaces
constexpr uintptr_t SITE_FindZStub_call = 0x4E4FE5;	// the call FindZStub replaces
constexpr uintptr_t SITE_AdrOffEbx_call = 0x4EFC54;	// the call AdrOffEbx replaces
constexpr uintptr_t SITE_DriverDoorStatus_call = 0x4EFF22;	// the call DriverDoorStatus replaces
constexpr uintptr_t SITE_AdrOffEbp_call = 0x4F11A7;	// the call AdrOffEbp replaces
constexpr uintptr_t SITE_AdrOnEbp_call = 0x4F11ED;	// the call AdrOnEbp replaces
constexpr uintptr_t SITE_AdrOffEcx_call = 0x4F374C;	// the call AdrOffEcx replaces
constexpr uintptr_t SITE_ManagePop_call = 0x4F39B0;	// the call ManagePop replaces
constexpr uintptr_t SITE_ManageCentre_call = 0x4F3BBE;	// the call ManageCentre replaces
constexpr uintptr_t SITE_ManageNearStub_call = 0x4F3F27;	// the call ManageNearStub replaces
constexpr uintptr_t SITE_PedMultStub_call_4F3F5D = 0x4F3F5D;	// the call PedMultStub replaces
constexpr uintptr_t SITE_PedMultStub_call_4F3F8F = 0x4F3F8F;	// the call PedMultStub replaces
constexpr uintptr_t SITE_PedMultStub_call_4F3FAE = 0x4F3FAE;	// the call PedMultStub replaces
constexpr uintptr_t SITE_OnScreenEither_call_4F3FC9 = 0x4F3FC9;	// the call OnScreenEither replaces
constexpr uintptr_t SITE_OnScreenEither_call_4F4351 = 0x4F4351;	// the call OnScreenEither replaces
constexpr uintptr_t SITE_copsHere_pointer = 0x4F4A96;	// the operand that points at the global copsHere replaces
constexpr uintptr_t SITE_lawCarsHere_pointer_4F4AB3 = 0x4F4AB3;	// the operand that points at the global lawCarsHere replaces
constexpr uintptr_t SITE_TimerStub_call = 0x5077F2;	// the call TimerStub replaces
constexpr uintptr_t SITE_DrawBlipsHook_call = 0x508499;	// the call DrawBlipsHook replaces
constexpr uintptr_t SITE_Draw3dHook_call = 0x5084C4;	// the call Draw3dHook replaces
constexpr uintptr_t SITE_GunCar_call_52259A = 0x52259A;	// the call GunCar replaces
constexpr uintptr_t SITE_GunPad_call_5225A9 = 0x5225A9;	// the call GunPad replaces
constexpr uintptr_t SITE_FireSpray_call = 0x5225B1;	// the call FireSpray replaces
constexpr uintptr_t SITE_GunPad_call_5225CA = 0x5225CA;	// the call GunPad replaces
constexpr uintptr_t SITE_GunPad_call_522606 = 0x522606;	// the call GunPad replaces
constexpr uintptr_t SITE_DriveByHook_call = 0x531A5D;	// the call DriveByHook replaces
constexpr uintptr_t SITE_SteerZeroStub_call = 0x531B98;	// the call SteerZeroStub replaces
constexpr uintptr_t SITE_CarGunStub_call = 0x533384;	// the call CarGunStub replaces
constexpr uintptr_t SITE_BlowUpPed_call = 0x5333B6;	// the call BlowUpPed replaces
constexpr uintptr_t SITE_FireStub_call = 0x534787;	// the call FireStub replaces
constexpr uintptr_t SITE_ScanDangerHook_call = 0x534B14;	// the call ScanDangerHook replaces
constexpr uintptr_t SITE_DriverLeansHook_call_53BDD8 = 0x53BDD8;	// the call DriverLeansHook replaces
constexpr uintptr_t SITE_DriverLeansHook_call_53BE3B = 0x53BE3B;	// the call DriverLeansHook replaces
constexpr uintptr_t SITE_BlowUpExplosion_call = 0x53BF2A;	// the call BlowUpExplosion replaces
constexpr uintptr_t SITE_GunCar_call_53D5E5 = 0x53D5E5;	// the call GunCar replaces
constexpr uintptr_t SITE_GunPad_call_53D620 = 0x53D620;	// the call GunPad replaces
constexpr uintptr_t SITE_GunPad_call_53D6E5 = 0x53D6E5;	// the call GunPad replaces
constexpr uintptr_t SITE_TankShot_call = 0x53D6ED;	// the call TankShot replaces
constexpr uintptr_t SITE_GunCulprit_call_53D952 = 0x53D952;	// the call GunCulprit replaces
constexpr uintptr_t SITE_GunCar_call_53D958 = 0x53D958;	// the call GunCar replaces
constexpr uintptr_t SITE_GunCulprit_call_53DA34 = 0x53DA34;	// the call GunCulprit replaces
constexpr uintptr_t SITE_BoatInputs_call = 0x53F305;	// the call BoatInputs replaces
constexpr uintptr_t SITE_BoatGuns_call = 0x53F319;	// the call BoatGuns replaces
constexpr uintptr_t SITE_BoatParkStub_call = 0x53F40A;	// the call BoatParkStub replaces
constexpr uintptr_t SITE_BoatBurnStub_call = 0x53F65C;	// the call BoatBurnStub replaces
constexpr uintptr_t SITE_HeliRound_call = 0x549569;	// the call HeliRound replaces
constexpr uintptr_t SITE_HelisNeeded_call_549A18 = 0x549A18;	// the call HelisNeeded replaces
constexpr uintptr_t SITE_HeliCrime_call = 0x54A134;	// the call HeliCrime replaces
constexpr uintptr_t SITE_HeliKeepCoors_call = 0x54A3FC;	// the call HeliKeepCoors replaces
constexpr uintptr_t SITE_HeliCoors_call_54A6B9 = 0x54A6B9;	// the call HeliCoors replaces
constexpr uintptr_t SITE_HeliCoors_call_54A75C = 0x54A75C;	// the call HeliCoors replaces
constexpr uintptr_t SITE_CPlane_TestRocketCollision_plusA0 = 0x54DF30;	// in CPlane::TestRocketCollision (0x54DE90)+0xA0
constexpr uintptr_t SITE_CPlane_TestRocketCollision_plusA2 = 0x54DF32;	// in CPlane::TestRocketCollision (0x54DE90)+0xA2
constexpr uintptr_t SITE_FlyPad_call = 0x552EDE;	// the call FlyPad replaces
constexpr uintptr_t SITE_TriggerExplHook_call_559FD3 = 0x559FD3;	// the call TriggerExplHook replaces
constexpr uintptr_t SITE_TriggerExplHook_call_55A185 = 0x55A185;	// the call TriggerExplHook replaces
constexpr uintptr_t SITE_HeliBulletHook_call_55D93F = 0x55D93F;	// the call HeliBulletHook replaces
constexpr uintptr_t SITE_HeliBulletHook_call_55DB0F = 0x55DB0F;	// the call HeliBulletHook replaces
constexpr uintptr_t SITE_ShotObjectStub_call = 0x56047A;	// the call ShotObjectStub replaces
constexpr uintptr_t SITE_HeliBulletHook_call_56233D = 0x56233D;	// the call HeliBulletHook replaces
constexpr uintptr_t SITE_BoatSoundStub_call = 0x564619;	// the call BoatSoundStub replaces
constexpr uintptr_t SITE_AudioDoneHook_call = 0x57CE0C;	// the call AudioDoneHook replaces
constexpr uintptr_t SITE_ModeInfoHook_call = 0x581ECB;	// the call ModeInfoHook replaces
constexpr uintptr_t SITE_GuestLoadStub_call = 0x582F3D;	// WinMain's loop test: cmp RsGlobal.quit, 0 (7 bytes), before the restart and load checks
constexpr uintptr_t SITE_TriggerHook_call = 0x593210;	// the call TriggerHook replaces

// the ones a naked stub names in its inline asm: enumerators (the assembler takes no constexpr variable)
enum : uintptr_t {
	SITE_CAnimBlendAssocGroup_CreateAssociations_plusC7 = 0x4011F7,	// in CAnimBlendAssocGroup::CreateAssociations (0x401130)+0xC7
	FN_CAnimBlendNode_CalcDeltas = 0x401E70,
	FN_CAnimBlendAssociation_UpdateBlend = 0x4032B0,
	SITE_CTheScripts_IsPlayerOnAMission_plusE7 = 0x4394F7,	// in CTheScripts::IsPlayerOnAMission (0x439410)+0xE7
	FN_CCamera_SetCameraDirectlyBehindForFollowPed_CamOnAString = 0x46FC60,
	SITE_CEventList_RegisterEvent_plus1A0 = 0x475DF0,	// in CEventList::RegisterEvent (0x475C50)+0x1A0
	SITE_CPhysical_ProcessCollisionSectorList_plus2278 = 0x49D898,	// in CPhysical::ProcessCollisionSectorList (0x49B620)+0x2278
	SITE_CPhysical_ProcessCollisionSectorList_SimpleCar_plusF80 = 0x49F710,	// in CPhysical::ProcessCollisionSectorList_SimpleCar (0x49E790)+0xF80
	SITE_CPlayerInfo_Process_plus8AC = 0x4A05DC,	// in CPlayerInfo::Process (0x49FD30)+0x8AC
	FN_FindPlayerCentreOfWorld = 0x4A1170,
	SITE_CPed_ProcessControl_plusB68 = 0x4C9478,	// in CPed::ProcessControl (0x4C8910)+0xB68
	SITE_unnamed_4D43A0_plus27E = 0x4D461E,	// in 0x4D43A0+0x27E (an unnamed function a table points to)
	FN_CPed_SetCarJack = 0x4E0220,
	SITE_CPed_SetCarJack_plus127 = 0x4E0347,	// in CPed::SetCarJack (0x4E0220)+0x127
	FN_CPedPlacement_FindZCoorForPed = 0x4EE340,
	SITE_unnamed_5319F0_plus2DCA = 0x5347BA,	// in 0x5319F0+0x2DCA (an unnamed function a table points to)
	SITE_CWeapon_DoBulletImpact_plusBAC = 0x5604FC,	// in CWeapon::DoBulletImpact (0x55F950)+0xBAC
	ADDR_GenerateOneRandomCar_flag = 0x62356C,	// data, used by CCarCtrl::GenerateOneRandomCar (cmp byte ptr [..], 0 at 0x4165FA)
	ADDR_CTheScripts_ScriptParams_plusC = 0x6ED46C,	// CTheScripts::ScriptParams+0xC, used by ProcessCommands300To399
	ADDR_TheCamera = 0x6FACF8,
};

// the `jne` that tests a pool's allocation pointer after the wrap in each CPool::New of the exe (ped, vehicle, object, dummy, ...: patched to `jl`)
constexpr uintptr_t SITES_CPool_New_wrap_tests[] = {
	0x40598F, 0x405AEF, 0x473BCF, 0x475AFF, 0x4A3E8F, 0x4BC02F, 0x4D80DF, 0x527AEF,
	0x554CFF, 0x57C6AF };

// je +2 over the "level not in memory" case (CCivilianPed, CCopPed, CEmergencyPed, CPed, CAutomobile, CBoat)
constexpr uintptr_t SITES_level_je[] = {
	0x4BFFFD, 0x4C141E, 0x4C2F2B, 0x4C8931, 0x5314EC, 0x53EF36 };

// je rel32 over the "level not in memory" case (the population's two)
constexpr uintptr_t SITES_level_je_rel32[] = {
	0x4F5CE2, 0x4F5EE7 };

// the six GetGameCamPosition calls of CCrane::Update (each branch of the two Abs tests)
constexpr uintptr_t SITES_CCrane_Update_GetGameCamPosition_calls[] = {
	0x543AFF, 0x543B30, 0x543B55, 0x543B93, 0x543BC6, 0x543BF3 };

// slot 6 (DeleteRwObject) of the vtables the constructors of CCivilianPed, CCopPed, CEmergencyPed, CPed and CPlayerPed store
constexpr uintptr_t SITES_ped_DeleteRwObject_vtable_slots[] = {
	0x5F81B4, 0x5F82BC, 0x5F838C, 0x5F8C44, 0x5FA518 };

