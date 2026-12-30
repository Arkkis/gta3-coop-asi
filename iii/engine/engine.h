// Written by tools/asi-headers.py from plugin-sdk (zlib licence, https://github.com/DK22Pac/plugin-sdk; altered: only what the
// shared co-op files use, their names beside plugin-sdk's) and iii/engine/engine.tsv (our own rows, checked against the exe).
// Do not edit. Laid out and addressed as the original gta3.exe.
//
// This is an altered version of plugin-sdk's game headers. plugin-sdk's licence:
// Copyright (c) 2013-2014 Dmitry K. <>
// Copyright (c) 2013-2014 fastman92 <>
// Copyright (c) 2014 LINK/2012 <dma_2012@hotmail.com>
//
// This software is provided 'as-is', without any express or implied
// warranty. In no event will the authors be held liable for any damages
// arising from the use of this software.
//
// Permission is granted to anyone to use this software for any purpose,
// including commercial applications, and to alter it and redistribute it
// freely, subject to the following restrictions:
//
//    1. The origin of this software must not be misrepresented; you must not
//    claim that you wrote the original software. If you use this software
//    in a product, an acknowledgment in the product documentation would be
//    appreciated but is not required.
//
//    2. Altered source versions must be plainly marked as such, and must not be
//    misrepresented as being the original software.
//
//    3. This notice may not be removed or altered from any source
//    distribution.
#pragma once
#include "base.h"

struct AnimBlendFrameData;
struct C3dMarker;
struct C3dMarkers;
struct CAccident;
struct CAnimBlendAssocGroup;
struct CAnimBlendAssociation;
struct CAnimBlendHierarchy;
struct CAnimBlendSequence;
struct CAnimManager;
struct CAutoPilot;
struct CAutomobile;
struct CBaseModelInfo;
struct CBoat;
struct CBox;
struct CBridge;
struct CBuilding;
struct CBulletTraces;
struct CCam;
struct CCamera;
struct CCarAI;
struct CCarCtrl;
struct CCivilianPed;
struct CClock;
struct CClumpModelInfo;
struct CColBox;
struct CColModel;
struct CColPoint;
struct CColSphere;
struct CCollision;
struct CControllerState;
struct CCopPed;
struct CCoronas;
struct CCrane;
struct CCranes;
struct CCredits;
struct CCrimeBeingQd;
struct CCutsceneHead;
struct CCutsceneMgr;
struct CCutsceneObject;
struct CDamageManager;
struct CDarkel;
struct CDirectory;
struct CDoor;
struct CDraw;
struct CDummy;
struct CDummyPed;
struct CEmergencyPed;
struct CEntity;
struct CEntryInfoList;
struct CEntryInfoNode;
struct CEventList;
struct CExplosion;
struct CFileMgr;
struct CFire;
struct CFireManager;
struct CFont;
struct CGame;
struct CGameLogic;
struct CGarage;
struct CGarages;
struct CGeneral;
struct CGlass;
struct CHeli;
struct CHud;
struct CKeyboardState;
struct CMatrix;
struct CMenuManager;
struct CMessages;
struct CMissionCleanup;
struct CModelInfo;
struct CMouseControllerState;
struct CObject;
struct COnscreenTimer;
struct COnscreenTimerEntry;
struct CPacManPickups;
struct CPad;
struct CPager;
struct CParticle;
struct CParticleObject;
struct CPathFind;
struct CPathNode;
struct CPed;
struct CPedIK;
struct CPedModelInfo;
struct CPedStats;
struct CPedType;
struct CPhone;
struct CPhoneInfo;
struct CPhysical;
struct CPickup;
struct CPickups;
struct CPlaceable;
struct CPlane;
struct CPlayerInfo;
struct CPlayerPed;
struct CPointLights;
struct CPools;
struct CPopulation;
struct CProjectile;
struct CProjectileInfo;
struct CPtrList;
struct CPtrNode;
struct CRadar;
struct CReference;
struct CReferences;
struct CRemote;
struct CRenderer;
struct CRestart;
struct CRubbish;
struct CRunningScript;
struct CShadows;
struct CShotInfo;
struct CSpecialParticleStuff;
struct CSphere;
struct CSprite2d;
struct CStats;
struct CStoredCollPoly;
struct CStreaming;
struct CStreamingInfo;
struct CText;
struct CTheScripts;
struct CTheZones;
struct CTimeCycle;
struct CTimer;
struct CTrafficLights;
struct CTrain;
struct CTrainDoor;
struct CTreadable;
struct CTxdStore;
struct CUserDisplay;
struct CVehicle;
struct CVehicleModelInfo;
struct CVisibilityPlugins;
struct CWanted;
struct CWaterCannon;
struct CWaterCannons;
struct CWaterLevel;
struct CWeapon;
struct CWeaponInfo;
struct CWeather;
struct CWorld;
struct CZone;
struct C_PcSave;
struct CoopScriptState;
struct GlobalScene;
struct RpAtomic;
struct RpClump;
struct RsGlobalType;
struct RwCamera;
struct RwFrame;
struct RwObject;
struct TxdDef;
struct cAudioCollision;
struct cAudioCollisionManager;
struct cAudioManager;
struct cAudioScriptObject;
struct cDMAudio;
struct cMusicManager;
struct intro_script_rectangle;
struct intro_text_line;
struct sRadarTrace;
struct script_sphere_struct;
struct tAudioEntity;
struct tBigMessage;
struct tBuildingSwap;
struct tMessage;
struct tSound;

enum { ASSOC_RUNNING = 1, ASSOC_REPEAT = 2, ASSOC_DELETEFADEDOUT = 4, ASSOC_FADEOUTWHENDONE = 8, ASSOC_PARTIAL = 16, ASSOC_MOVEMENT = 32, ASSOC_BLOCK = 1024, ASSOC_FRONTAL = 2048 };
enum { NUM_CHANNELS_GENERIC = 27 };
enum { KILLFRENZY_ONGOING = 1, KILLFRENZY_PASSED = 2 };
enum { COUNTER_DISPLAY_NUMBER = 0 };
enum { PATH_CAR = 0, PATH_PED = 1 };
enum { NUM_LOCAL_VARS = 16 };
enum { SIZE_MISSION_SCRIPT = 32768, SIZE_MAIN_SCRIPT = 131072 };
enum { MAX_NUM_INTRO_TEXT_LINES = 2, MAX_NUM_INTRO_RECTANGLES = 16, MAX_NUM_SCRIPT_SPHERES = 16, MAX_NUM_SCRIPT_SRPITES = 16, MAX_NUM_INVISIBILITY_SETTINGS = 20, MAX_NUM_BUILDING_SWAPS = 25 };
enum { SCRIPT_TEXT_MAX_LENGTH = 500 };
enum { COMMAND_GOTO_IF_FALSE = 77, COMMAND_TERMINATE_THIS_SCRIPT = 78, COMMAND_CREATE_PLAYER = 83, COMMAND_IS_PLAYER_IN_AREA_2D = 86, COMMAND_IS_PLAYER_IN_AREA_3D = 87, COMMAND_PRINT_NOW = 188, COMMAND_STORE_CAR_PLAYER_IS_IN = 218, COMMAND_IS_PLAYER_IN_CAR = 220, COMMAND_IS_PLAYER_IN_MODEL = 222, COMMAND_IS_PLAYER_IN_ANY_CAR = 224, COMMAND_LOCATE_PLAYER_IN_CAR_3D = 247, COMMAND_LOCATE_PLAYER_IN_CAR_CHAR_3D = 253, COMMAND_SET_CAR_DENSITY_MULTIPLIER = 491, COMMAND_STORE_CAR_PLAYER_IS_IN_NO_SAVE = 961 };
enum { FADE_0 = 0, FADE_OUT = 0, FADE_IN = 1, FADE_2 = 2 };
enum { MOTION_BLUR_NONE = 0, MOTION_BLUR_SECURITY_CAM = 3, MOTION_BLUR_CUT_SCENE = 4, MOTION_BLUR_INTRO = 5, MOTION_BLUR_INTRO2 = 6, MOTION_BLUR_INTRO3 = 8, MOTION_BLUR_INTRO4 = 9 };
enum { JUMP_CUT = 2 };
enum { CAMCONTROL_SCRIPT = 1 };
enum { PLAYERCONTROL_ENABLED = 0, PLAYERCONTROL_CAMERA = 1, PLAYERCONTROL_GARAGE = 4, PLAYERCONTROL_UNK8 = 8, PLAYERCONTROL_UNK10 = 16, PLAYERCONTROL_PLAYERINFO = 32, PLAYERCONTROL_CUTSCENE = 128 };
enum { RADAR_TRACE_RED = 0 };
enum { STREAM_OFFSET_TXD = 5500, MAX_CDIMAGES = 8 };
enum { MI_PLAYER = 0, MI_COP = 1, MI_SWAT = 2, MI_FBI = 3, MI_ARMY = 4, MI_MEDIC = 5, MI_FIREMAN = 6, MI_MALE01 = 7, MI_SPECIAL01 = 26, MI_PROSTITUTE = 39, MI_PROSTITUTE2 = 40, MI_FIRETRUCK = 97, MI_FBICAR = 107, MI_TAXI = 110, MI_POLICE = 116, MI_ENFORCER = 117, MI_RHINO = 122, MI_BARRACKS = 123, MI_CHOPPER = 125, MI_CABBIE = 128, MI_STALLION = 129, MI_RCBANDIT = 131, MI_DEADDODO = 141, MI_SPEEDER = 142, MI_REEFER = 143, MI_ESCAPE = 147, MI_BORGNINE = 148, MI_GRENADE = 170, MI_MOLOTOV = 174, MI_MISSILE = 179 };
enum { GAME_OBJECT = 1, MISSION_OBJECT = 2 };
enum { RANDOM_CHAR = 1, MISSION_CHAR = 2 };
enum { STAT_ONE_HIT_KNOCKDOWN = 32 };
enum { PED_FLAG_PLAYER1 = 1 };
enum { FONT_BANK = 0, FONT_HEADING = 2 };
enum { MARKERTYPE_ARROW = 1, MARKERTYPE_CYLINDER = 4 };
enum { WEATHER_SUNNY = 0, WEATHER_FOGGY = 3 };
enum { HELI_RANDOM0 = 0, HELI_RANDOM1 = 1, NUM_HELIS = 4 };
enum { RANDOM_VEHICLE = 1, MISSION_VEHICLE = 2 };
enum AnimationId : int { ANIM_MAN_WALK_CIVI = 0, ANIM_STD_WALK = 0, ANIM_MAN_RUN_CIVI = 1, ANIM_STD_RUN = 1, ANIM_MAN_SPRINT_PANIC = 2, ANIM_STD_RUNFAST = 2, ANIM_MAN_IDLE_STANCE = 3, ANIM_STD_IDLE = 3, ANIM_MAN_IDLE_TIRED = 9, ANIM_STD_IDLE_TIRED = 9, ANIM_MAN_KO_SHOT_FRONT = 13, ANIM_STD_KO_FRONT = 13, ANIM_MAN_KO_SKID_FRONT = 25, ANIM_STD_HIGHIMPACT_FRONT = 25, ANIM_MAN_KO_SPIN_L = 28, ANIM_STD_HIGHIMPACT_RIGHT = 28, ANIM_MAN_SHOT_PARTIAL = 29, ANIM_STD_HITBYGUN_FRONT = 29, ANIM_MAN_FLOOR_HIT = 37, ANIM_STD_HIT_FLOOR = 37, ANIM_MAN_FLOOR_HIT_F = 43, ANIM_STD_HIT_FLOOR_FRONT = 43, ANIM_MAN_FIGHTIDLE = 66, ANIM_STD_FIGHT_IDLE = 66, ANIM_MAN_FIGHTPPUNCH = 77, ANIM_STD_PARTIAL_PUNCH = 77, ANIM_MAN_CAR_ALIGN_LHS = 84, ANIM_STD_CAR_ALIGN_DOOR_LHS = 84, ANIM_MAN_CAR_LSHUFFLE_RHS = 110, ANIM_STD_CAR_SHUFFLE_LO_RHS = 110, ANIM_MAN_CAR_SIT = 111, ANIM_STD_CAR_SIT = 111, ANIM_MAN_CAR_LSIT = 112, ANIM_STD_CAR_SIT_LO = 112, ANIM_MAN_CAR_SITP = 113, ANIM_STD_CAR_SIT_P = 113, ANIM_MAN_CAR_SITPLO = 114, ANIM_STD_CAR_SIT_P_LO = 114, ANIM_MAN_DRIVE_L = 115, ANIM_STD_CAR_DRIVE_LEFT = 115, ANIM_MAN_DRIVE_R = 116, ANIM_STD_CAR_DRIVE_RIGHT = 116, ANIM_MAN_DRIVEBY_L = 119, ANIM_STD_CAR_DRIVEBY_LEFT = 119, ANIM_MAN_DRIVEBY_R = 120, ANIM_STD_CAR_DRIVEBY_RIGHT = 120, ANIM_MAN_CAR_LB = 121, ANIM_STD_CAR_LOOKBEHIND = 121, ANIM_MAN_DRIVE_BOAT = 122, ANIM_STD_BOAT_DRIVE = 122, ANIM_MAN_VAN_OPENL = 136, ANIM_STD_VAN_OPEN_DOOR_REAR_LHS = 136, ANIM_MAN_VAN_GETOUT = 143, ANIM_STD_VAN_GET_OUT_REAR_RHS = 143, ANIM_MAN_FALL_FALL = 151, ANIM_STD_FALL = 151, ANIM_MAN_FALL_COLLAPSE = 154, ANIM_STD_FALL_COLLAPSE = 154, ANIM_MAN_HIT_WALL = 42, ANIM_STD_HIT_WALL = 42, ANIM_MAN_PUNCHR = 45, ANIM_STD_PUNCH = 45, ANIM_MAN_XPRESSSCRATCH = 157, ANIM_STD_XPRESS_SCRATCH = 157, ANIM_MAN_ROADCROSS = 158, ANIM_STD_ROADCROSS = 158, ANIM_MAN_TURN_180 = 159, ANIM_STD_TURN_180 = 159, ANIM_MAN_ARRESTGUN = 160, ANIM_STD_ARREST = 160, ANIM_MAN_DROWN = 161, ANIM_STD_DROWN = 161, ANIM_STD_NUM = 173 };
enum AssocGroupId : int { ANIM_GROUP_MAN = 0, ASSOCGRP_STD = 0, ANIM_GROUP_PLAYER = 1, ASSOCGRP_PLAYER = 1, NUM_ANIM_GROUPS = 25, NUM_ANIM_ASSOC_GROUPS = 25 };
enum AudioEntityHandle : int { AEHANDLE_NONE = -5 };
enum Config : int { NUM_WATERCANNONS = 3, NUM_CRANES = 8, NUM3DMARKERS = 32, NUMRADARBLIPS = 32, NUM_GARAGES = 32, NUM_PROJECTILES = 32, NUM_FIRES = 40, NUMPHONES = 50, NUM_AUDIOENTITIES = 200, NUMPICKUPS = 336, MODELINFOSIZE = 5500 };
enum EmergencyPedState : unsigned int { EMERGENCY_PED_READY = 0 };
enum FightMoveHitLevel : unsigned char { HITLEVEL_MEDIUM = 3, HITLEVEL_HIGH = 4 };
enum ModelInfoType : unsigned char { MODEL_INFO_SIMPLE = 1, MITYPE_SIMPLE = 1, MODEL_INFO_VEHICLE = 5, MITYPE_VEHICLE = 5, MODEL_INFO_PED = 6, MITYPE_PED = 6 };
enum PedNode : int { PED_MID = 1, PED_HANDR = 6, PED_UPPERLEGL = 7, PED_UPPERLEGR = 8, PED_NODE_MAX = 12 };
enum PedState : unsigned int { PEDSTATE_NONE = 0, PED_NONE = 0, PEDSTATE_IDLE = 1, PED_IDLE = 1, PEDSTATE_LOOK_ENTITY = 2, PED_LOOK_ENTITY = 2, PEDSTATE_LOOK_HEADING = 3, PED_LOOK_HEADING = 3, PEDSTATE_WANDER_PATH = 5, PED_WANDER_PATH = 5, PEDSTATE_SEEK_POSITION = 6, PED_SEEK_POS = 6, PEDSTATE_SEEK_ENTITY = 7, PED_SEEK_ENTITY = 7, PEDSTATE_FLEE_POSITION = 8, PED_FLEE_POS = 8, PEDSTATE_FLEE_ENTITY = 9, PED_FLEE_ENTITY = 9, PEDSTATE_SNIPER_MODE = 12, PED_SNIPER_MODE = 12, PEDSTATE_CHAT = 20, PED_CHAT = 20, PEDSTATE_SEEK_CAR = 24, PED_SEEK_CAR = 24, PEDSTATE_SOLICIT = 28, PED_SOLICIT = 28, PEDSTATE_INVESTIGATE = 30, PED_INVESTIGATE = 30, PEDSTATE_FALL = 36, PED_FALL = 36, PEDSTATE_ENTER_TRAIN = 41, PED_ENTER_TRAIN = 41, PEDSTATE_EXIT_TRAIN = 42, PED_EXIT_TRAIN = 42, PEDSTATE_ARREST_PLAYER = 43, PED_ARREST_PLAYER = 43, PEDSTATE_DRIVING = 44, PED_DRIVING = 44, PEDSTATE_OPEN_DOOR = 47, PED_OPEN_DOOR = 47, PEDSTATE_DIE = 48, PED_DIE = 48, PEDSTATE_DEAD = 49, PED_DEAD = 49, PEDSTATE_CARJACK = 50, PED_CARJACK = 50, PEDSTATE_DRAG_FROM_CAR = 51, PED_DRAG_FROM_CAR = 51, PEDSTATE_ENTER_CAR = 52, PED_ENTER_CAR = 52, PEDSTATE_STEAL_CAR = 53, PED_STEAL_CAR = 53, PEDSTATE_EXIT_CAR = 54, PED_EXIT_CAR = 54, PEDSTATE_ARRESTED = 56, PED_ARRESTED = 56 };
enum PhoneState : unsigned int { PHONE_STATE_9 = 9 };
enum StreamFlags : int { STREAMFLAGS_DONT_REMOVE = 1, GAME_REQUIRED = 2, STREAMFLAGS_SCRIPTOWNED = 2, MISSION_REQUIRED = 4, STREAMFLAGS_DEPENDENCY = 4, KEEP_IN_MEMORY = 8, STREAMFLAGS_PRIORITY = 8 };
enum eAudioType : unsigned int { AUDIOTYPE_PHYSICAL = 0 };
enum eBlipDisplay : unsigned short { BLIP_DISPLAY_NEITHER = 0, BLIP_DISPLAY_BLIP_ONLY = 2, BLIP_DISPLAY_BOTH = 3 };
enum eBlipType : unsigned int { BLIP_NONE = 0, BLIP_CAR = 1, BLIP_CHAR = 2, BLIP_OBJECT = 3, BLIP_COORD = 4 };
enum eBoatPositions : int { BOAT_POS_FRONTSEAT = 0 };
enum eBombType : int { BOMB_TIMED_NOT_ACTIVATED = 1, CARBOMB_TIMED = 1, BOMB_IGNITION = 2, CARBOMB_ONIGNITION = 2, BOMB_STICKY = 3, CARBOMB_REMOTE = 3, BOMB_TIMED_ACTIVATED = 4, CARBOMB_TIMEDACTIVE = 4 };
enum eCarDrivingStyle : char { DRIVINGSTYLE_STOP_FOR_CARS = 0, DRIVINGSTYLE_AVOID_CARS = 2 };
enum eCarLock : unsigned int { CARLOCK_UNLOCKED = 1, CARLOCK_LOCKED = 2 };
enum eCarMission : unsigned char { MISSION_NONE = 0, MISSION_CRUISE = 1, MISSION_RAMPLAYER_FARAWAY = 2, MISSION_BLOCKPLAYER_HANDBRAKESTOP = 6, MISSION_GOTOCOORDS = 8, MISSION_GOTOCOORDS_STRAIGHT = 9, MISSION_GOTOCOORDS_ACCURATE = 12 };
enum eCarNodes : int { CAR_BUMP_FRONT = 7, CAR_BUMP_REAR = 8, CAR_WING_RF = 9, CAR_WING_RR = 10, CAR_DOOR_RF = 11, CAR_DOOR_RR = 12, CAR_WING_LF = 13, CAR_WING_LR = 14, CAR_DOOR_LF = 15, CAR_DOOR_LR = 16, CAR_BONNET = 17, CAR_BOOT = 18, CAR_WINDSCREEN = 19 };
enum eCarPositions : int { CAR_POS_FRONTSEAT = 2, CAR_POS_BACKSEAT = 3 };
enum eCarTempAction : char { TEMPACT_NONE = 0 };
enum eCopType : unsigned int { COP_TYPE_COP = 0, COP_STREET = 0, COP_TYPE_FBI = 1, COP_FBI = 1, COP_TYPE_SWAT = 2, COP_SWAT = 2, COP_TYPE_ARMY = 3, COP_ARMY = 3 };
enum eCrimeType : unsigned int { CRIME_NONE = 0, CRIME_HIT_COP = 3, NUM_CRIME_TYPES = 17 };
enum eDoorStatus : unsigned char { DAMSTATE_OPENED_DAMAGED = 2, DOOR_STATUS_SWINGING = 2, DAMSTATE_NOTPRESENT = 3, DOOR_STATUS_MISSING = 3 };
enum eDoors : unsigned char { DOOR_BONNET = 0, DOOR_BOOT = 1, DOOR_FRONT_LEFT = 2, DOOR_FRONT_RIGHT = 3, DOOR_REAR_LEFT = 4, DOOR_REAR_RIGHT = 5 };
enum eEntityStatus : int { STATUS_PLAYER = 0, STATUS_SIMPLE = 2, STATUS_PHYSICS = 3, STATUS_ABANDONED = 4, STATUS_WRECKED = 5, STATUS_TRAIN_NOT_MOVING = 7, STATUS_PLAYER_REMOTE = 10, STATUS_PLAYER_DISABLED = 11 };
enum eEntityType : int { ENTITY_TYPE_BUILDING = 1, ENTITY_TYPE_VEHICLE = 2, ENTITY_TYPE_PED = 3, ENTITY_TYPE_OBJECT = 4, ENTITY_TYPE_DUMMY = 5 };
enum eEventEntity : unsigned int { EVENT_ENTITY_PED = 1 };
enum eEventType : unsigned int { EVENT_ASSAULT = 1, EVENT_ASSAULT_POLICE = 3, EVENT_STEAL_CAR = 8, EVENT_HIT_AND_RUN = 9, EVENT_HIT_AND_RUN_COP = 10, EVENT_SHOOT_PED = 11, EVENT_SHOOT_COP = 12, EVENT_EXPLOSION = 13 };
enum eExplosionType : int { EXPLOSION_GRENADE = 0, EXPLOSION_MOLOTOV = 1, EXPLOSION_ROCKET = 2, EXPLOSION_WEAK_ROCKET = 3, EXPLOSION_CAR = 3, EXPLOSION_OBJECT = 9, EXPLOSION_HELI_BOMB = 9 };
enum eGameState : int { GS_PLAYING_GAME = 9 };
enum eGarageState : unsigned char { GARAGE_STATE_CLOSED = 0, GS_FULLYCLOSED = 0, GARAGE_STATE_OPEN = 1, GS_OPENED = 1, GARAGE_STATE_CLOSING = 2, GS_CLOSING = 2, GARAGE_STATE_OPENING = 3, GS_OPENING = 3, GARAGE_STATE_WAITING_PLAYER_TO_EXIT = 4, GS_OPENEDCONTAINSCAR = 4 };
enum eGarageType : unsigned char { GARAGE_NONE = 0, GARAGE_TYPE_STAUNTON_BOMSHOP = 2, GARAGE_BOMBSHOP1 = 2, GARAGE_TYPE_PORTLAND_BOMBSHOP = 3, GARAGE_BOMBSHOP2 = 3, GARAGE_TYPE_SHORESIDE_BOMBSHOP = 4, GARAGE_BOMBSHOP3 = 4, GARAGE_TYPE_PAYNSPRAY = 5, GARAGE_RESPRAY = 5, GARAGE_TYPE_CRUSHER = 13, GARAGE_CRUSHER = 13, GARAGE_TYPE_SALVATORES = 21, GARAGE_MISSION_KEEPCAR_REMAINCLOSED = 21 };
enum eLevelName : unsigned int { GENERIC = 0, LEVEL_GENERIC = 0, NUM_LEVELS = 4 };
enum eLightStatus : unsigned int { LIGHT_STATUS_BROKEN = 1 };
enum eLights : int { LIGHT_FRONT_LEFT = 0, VEHLIGHT_FRONT_LEFT = 0 };
enum eMenuScreen : int { MENUPAGE_CHOOSE_LOAD_SLOT = 8, MENUPAGE_NEW_GAME_RELOAD = 10, MENUPAGE_LOAD_SLOT_CONFIRM = 11, MENUPAGE_LOADING_IN_PROGRESS = 14, MENUPAGE_PAUSE_MENU = 52 };
enum eMoveState : int { PEDMOVE_NONE = 0, PEDMOVE_STILL = 1, PEDMOVE_WALK = 2, PEDMOVE_RUN = 3, PEDMOVE_SPRINT = 4 };
enum eMusicMode : int { MUSICMODE_FRONTEND = 0, MUSICMODE_GAME = 1, MUSICMODE_CUTSCENE = 2 };
enum eObjective : unsigned int { OBJECTIVE_NONE = 0, OBJECTIVE_WAIT_ON_FOOT = 1, OBJECTIVE_KILL_CHAR_ON_FOOT = 7, OBJECTIVE_KILL_CHAR_ANY_MEANS = 8, OBJECTIVE_FLEE_CHAR_ON_FOOT_TILL_SAFE = 9, OBJECTIVE_FLEE_CHAR_ON_FOOT_ALWAYS = 10, OBJECTIVE_GOTO_CHAR_ON_FOOT = 11, OBJECTIVE_FOLLOW_CHAR_IN_FORMATION = 12, OBJECTIVE_LEAVE_CAR = 13, OBJECTIVE_ENTER_CAR_AS_PASSENGER = 14, OBJECTIVE_ENTER_CAR_AS_DRIVER = 15, OBJECTIVE_DESTROY_CAR = 19, OBJECTIVE_GOTO_AREA_ON_FOOT = 21, OBJECTIVE_GUARD_ATTACK = 25, OBJECTIVE_SET_LEADER = 26, OBJECTIVE_SOLICIT_VEHICLE = 28, OBJECTIVE_BUY_ICE_CREAM = 31, OBJECTIVE_MUG_CHAR = 33, OBJECTIVE_FLEE_CAR = 34 };
enum ePanelStatus : unsigned int { PANEL_STATUS_SMASHED1 = 1, PANEL_STATUS_SMASHED2 = 2 };
enum ePanels : int { WING_FRONT_RIGHT = 1, VEHPANEL_FRONT_RIGHT = 1, BUMP_FRONT = 5, VEHBUMPER_FRONT = 5 };
enum eParticleObjectState : int { POBJECTSTATE_FREE = 3 };
enum eParticleObjectType : int { POBJECT_WALL_STEAM_SLOWMOTION = 3, POBJECT_DARK_SMOKE = 4, POBJECT_FIRE_HYDRANT = 5, POBJECT_SMALL_FIRE = 9, POBJECT_BIG_FIRE = 10, POBJECT_DRY_ICE = 11, POBJECT_DRY_ICE_SLOWMOTION = 12, POBJECT_SMOKE_TRAIL = 14, POBJECT_CATALINAS_SHOTGUNFLASH = 19 };
enum ePedPieceTypes : unsigned int { PEDPIECE_TORSO = 0, PEDPIECE_HEAD = 6 };
enum ePedStats : unsigned int {  };
enum ePedType : unsigned int { PEDTYPE_PLAYER2 = 1, PEDTYPE_CIVMALE = 4, PEDTYPE_CIVFEMALE = 5, PEDTYPE_COP = 6, PEDTYPE_GANG6 = 12, PEDTYPE_EMERGENCY = 16, PEDTYPE_FIREMAN = 17, PEDTYPE_CRIMINAL = 18, PEDTYPE_PROSTITUTE = 20, PEDTYPE_UNUSED2 = 23, NUM_PEDTYPES = 23 };
enum ePickupType : unsigned char { PICKUP_NONE = 0, PICKUP_IN_SHOP = 1, PICKUP_ON_STREET = 2, PICKUP_ONCE = 3, PICKUP_ONCE_TIMEOUT = 4, PICKUP_COLLECTABLE1 = 5, PICKUP_IN_SHOP_OUT_OF_STOCK = 6, PICKUP_FLOATINGPACKAGE_FLOATING = 13, PICKUP_ON_STREET_SLOW = 14 };
enum eRadarSprite : unsigned short { RADAR_SPRITE_NONE = 0, RADAR_SPRITE_COUNT = 21 };
enum eRadioStation : int { POLICE_RADIO = 10, NUM_RADIOS = 10, RADIO_OFF = 11 };
enum eScriptSounds : int { SCRIPT_SOUND_EVIDENCE_PICKUP = 82, SCRIPT_SOUND_UNLOAD_GOLD = 83, SCRIPT_SOUND_PART_MISSION_COMPLETE = 94, SCRIPT_SOUND_RACE_START_3 = 97, SCRIPT_SOUND_RACE_START_2 = 98, SCRIPT_SOUND_RACE_START_1 = 99, SCRIPT_SOUND_RACE_START_GO = 100 };
enum eSfxSample : int { NO_SAMPLE = 3033 };
enum eSound : int { SOUND_WEAPON_SHOT_FIRED = 47, SOUND_RAMPAGE_FAILED = 91, SOUND_EVIDENCE_PICKUP = 94, SOUND_UNLOAD_GOLD = 95, SOUND_PED_DEATH = 97, SOUND_PED_DAMAGE = 98, SOUND_RACE_START_3 = 139, SOUND_RACE_START_2 = 140, SOUND_RACE_START_1 = 141, SOUND_RACE_START_GO = 142, SOUND_PART_MISSION_COMPLETE = 148, SOUND_TOTAL_SOUNDS = 166, SOUND_NO_SOUND = 167 };
enum eStreamedSounds : int { STREAMED_SOUND_ANNOUNCE_COMMERCIAL_OPEN = 13, STREAMED_SOUND_ANNOUNCE_SUBURBAN_OPEN = 14, STREAMED_SOUND_MISSION_COMPLETED = 93, STREAMED_SOUND_GAME_COMPLETED = 94 };
enum eVehicleType : unsigned int { VEHICLE_AUTOMOBILE = 0, VEHICLE_TYPE_CAR = 0, VEHICLE_BOAT = 1, VEHICLE_TYPE_BOAT = 1, VEHICLE_TRAIN = 2, VEHICLE_TYPE_TRAIN = 2, VEHICLE_HELI = 3, VEHICLE_TYPE_HELI = 3, VEHICLE_PLANE = 4, VEHICLE_TYPE_PLANE = 4, VEHICLE_BIKE = 5, VEHICLE_TYPE_BIKE = 5 };
enum eWaitState : unsigned int { WAITSTATE_FALSE = 0, WAITSTATE_FINISH_FLEE = 20 };
enum eWastedBustedState : int { WBSTATE_PLAYING = 0 };
enum eWeaponFire : unsigned int { WEAPON_FIRE_MELEE = 0, WEAPON_FIRE_INSTANT_HIT = 1, WEAPON_FIRE_PROJECTILE = 2 };
enum eWeaponState : unsigned int { WEAPONSTATE_READY = 0, WEAPONSTATE_FIRING = 1 };
enum eWeaponType : unsigned int { WEAPONTYPE_UNARMED = 0, WEAPONTYPE_BASEBALLBAT = 1, WEAPONTYPE_COLT45 = 2, WEAPONTYPE_UZI = 3, WEAPONTYPE_AK47 = 5, WEAPONTYPE_M16 = 6, WEAPONTYPE_SNIPERRIFLE = 7, WEAPONTYPE_ROCKETLAUNCHER = 8, WEAPONTYPE_FLAMETHROWER = 9, WEAPONTYPE_MOLOTOV = 10, WEAPONTYPE_GRENADE = 11, WEAPONTYPE_DETONATOR = 12, WEAPONTYPE_HELICANNON = 13, WEAPONTYPE_TOTAL_INVENTORY_WEAPONS = 13, WEAPONTYPE_LAST_WEAPONTYPE = 14, WEAPONTYPE_TOTALWEAPONS = 14, WEAPONTYPE_RAMMEDBYCAR = 16, WEAPONTYPE_RUNOVERBYCAR = 17, WEAPONTYPE_EXPLOSION = 18, WEAPONTYPE_DROWNING = 20, WEAPONTYPE_FALL = 21, WEAPONTYPE_UNIDENTIFIED = 22 };
enum eZoneType : unsigned int { ZONE_DEFAULT = 0 };
enum tParticleType : int { MAX_PARTICLES = 68 };
enum eBridgeState : unsigned int {};
typedef AnimationId emanAnimGroup;
typedef AssocGroupId eAnimGroup;
typedef EmergencyPedState eEmergencyPedState;
typedef FightMoveHitLevel eFightMoveHitLevel;
typedef PedState ePedState;
typedef PhoneState ePhoneState;
typedef StreamFlags eStreamingFlags;
typedef eBombType eBombState;
typedef eCarLock eDoorLock;
typedef eRadioStation eRadioStations;

struct AnimBlendFrameData {
	union {
		char _size[0x14];
		struct { char _p1[0x10]; RwFrame *frame; };
		struct { char _p2[0x10]; RwFrame *m_pFrame; };
	};
	AnimBlendFrameData() {}
};

struct CMatrix {
	union {
		char _size[0x48];
		struct { float rx; };
		struct { char _p2[0x10]; float fx; };
		struct { char _p3[0x20]; float ux; };
		struct { char _p4[0x30]; float px; };
	};
	CMatrix();
	auto GetForward() -> CVector &;
	auto GetForward() const -> const CVector &;
	auto GetPosition() -> CVector &;
	auto GetPosition() const -> const CVector &;
	auto GetRight() -> CVector &;
	auto GetRight() const -> const CVector &;
	auto GetUp() -> CVector &;
	auto GetUp() const -> const CVector &;
	auto SetRotate(float, float, float) -> void;
	auto SetRotateZ(float) -> void;
	auto SetRotateZOnly(float) -> void;
	auto SetUnity() -> void;
	auto Translate(const CVector &) -> void;
	auto UpdateRW() -> void;
	CMatrix(const CMatrix &o) { memcpy((void *)this, &o, 0x40); memset((char *)this + 0x40, 0, 8); }
	CMatrix &operator=(const CMatrix &o) { memcpy((void *)this, &o, 0x40); return *this; }
};

struct C3dMarker {
	union {
		char _size[0x78];
		struct { CMatrix m_Matrix; };
		struct { CMatrix m_mMat; };
		struct { char _p3[0x48]; RpAtomic *m_pAtomic; };
		struct { char _p4[0x50]; unsigned short m_nType; };
		struct { char _p5[0x52]; bool m_bIsUsed; };
		struct { char _p6[0x54]; unsigned int m_nIdentifier; };
	};
	C3dMarker() {}
};

struct C3dMarkers {
	union {
		char _size[0x1];
	};
	static unsigned int &NumActiveMarkers;
	static C3dMarker (&m_aMarkerArray)[32];
	static auto PlaceMarkerSet(unsigned int, unsigned short, CVector &, float, unsigned char, unsigned char, unsigned char, unsigned char, unsigned short, float, short) -> void;
	C3dMarkers() {}
};

struct CAnimBlendAssocGroup {
	union {
		char _size[0x8];
		struct { CAnimBlendAssociation *assocList; };
		struct { CAnimBlendAssociation *m_pAssociations; };
		struct { char _p3[0x4]; int32 numAssociations; };
		struct { char _p4[0x4]; int32 m_nNumAssociations; };
	};
	auto GetAnimation(unsigned int) -> CAnimBlendAssociation *;
	CAnimBlendAssocGroup() {}
};

struct CAnimBlendAssociation {
	enum { CB_NONE = 0 };
	union {
		char _size[0x40];
		void **vtbl;
		struct { char _p2[0x14]; CAnimBlendHierarchy *hierarchy; };
		struct { char _p3[0x14]; CAnimBlendHierarchy *m_pAnimBlendHierarchy; };
		struct { char _p4[0x18]; float blendAmount; };
		struct { char _p5[0x18]; float m_fBlendAmount; };
		struct { char _p6[0x1C]; float blendDelta; };
		struct { char _p7[0x1C]; float m_fBlendDelta; };
		struct { char _p8[0x20]; float currentTime; };
		struct { char _p9[0x20]; float m_fCurrentTime; };
		struct { char _p10[0x24]; float speed; };
		struct { char _p11[0x24]; float m_fSpeed; };
		struct { char _p12[0x2C]; int animId; };
		struct { char _p13[0x2C]; int m_nAnimID; };
		struct { char _p14[0x30]; int flags; };
		struct { char _p15[0x30]; int m_nFlags; };
		struct { char _p16[0x34]; int callbackType; };
		struct { char _p17[0x34]; int m_nCallbackType; };
		struct { char _p18[0x38]; void (*callback)(CAnimBlendAssociation *, void *); };
		struct { char _p19[0x38]; void (*m_pCallbackFunc)(CAnimBlendAssociation *, void *); };
	};
	auto IsRepeating() -> bool;
	auto IsRunning() -> bool;
	auto SetCurrentTime(float) -> void;
	auto SetRun() -> void;
	CAnimBlendAssociation() {}
};

struct CAnimBlendHierarchy {
	union {
		char _size[0x28];
		struct { char name[24]; };
		struct { char szName[24]; };
		struct { char _p3[0x20]; float totalLength; };
		struct { char _p4[0x20]; float m_fTotalLength; };
		struct { char _p5[0x18]; CAnimBlendSequence * sequences; };
		struct { char _p6[0x18]; CAnimBlendSequence * m_pAnimBlendSequence; };
		struct { char _p7[0x1C]; int16 numSequences; };
		struct { char _p8[0x1C]; int16 m_nNumSequences; };
		struct { char _p9[0x1E]; int16 compressed; };
		struct { char _p10[0x1E]; int16 m_nCompressed; };
	};
	CAnimBlendHierarchy() {}
};

struct CAnimBlendSequence {
	union {
		char _size[0x2C];
		struct { char _p1[0x4]; int32 type; };
		struct { char _p2[0x20]; int32 numFrames; };
		struct { char _p3[0x24]; void * keyFrames; };
		struct { char _p4[0x28]; void * keyFramesCompressed; };
	};
	CAnimBlendSequence() {}
};

struct CAnimManager {
	union {
		char _size[0x1];
	};
	static auto AddAnimation(RpClump *, int, int) -> CAnimBlendAssociation *;
	static auto BlendAnimation(RpClump *, int, int, float) -> CAnimBlendAssociation *;
	static auto GetAnimAssociation(AssocGroupId, AnimationId) -> CAnimBlendAssociation *;
	static auto GetAssocGroup(int) -> CAnimBlendAssocGroup *;
	CAnimManager() {}
};

struct CAutoPilot {
	union {
		char _size[0x70];
		struct { int32 m_nCurrentRouteNode; };
		struct { int32 m_currentAddress; };
		struct { char _p3[0x4]; int32 m_nNextRouteNode; };
		struct { char _p4[0x4]; int32 m_startingRouteNode; };
		struct { char _p5[0x8]; int32 m_nPrevRouteNode; };
		struct { char _p6[0x8]; int32 m_PreviousRouteNode; };
		struct { char _p7[0x2D]; uint8 m_nDrivingStyle; };
		struct { char _p8[0x2E]; uint8 m_nCarMission; };
		struct { char _p9[0x2F]; uint8 m_nTempAction; };
		struct { char _p10[0x2F]; uint8 m_nAnimationId; };
		struct { char _p11[0x34]; float m_fMaxTrafficSpeed; };
		struct { char _p12[0x38]; unsigned char m_nCruiseSpeed; };
		struct { char _p13[0x39]; unsigned char m_bSlowedDownBecauseOfCars : 1; };
		struct { char _p14[0x3C]; CVector m_vecDestinationCoors; };
	};
	CAutoPilot() {}
};

struct CPlaceable {
	union {
		char _size[0x4C];
		void **vtbl;
		struct { char _p2[0x4]; CMatrix m_matrix; };
	};
	auto GetForward() -> CVector &;
	auto GetMatrix() -> CMatrix &;
	auto GetPosition() -> CVector &;
	auto GetRight() -> CVector &;
	auto GetUp() -> CVector &;
	auto SetHeading(float) -> void;
	auto SetOrientation(float, float, float) -> void;
	auto SetPosition(const CVector &) -> void;
	CPlaceable() {}
};

struct CEntity : CPlaceable {
	union {
		char _size[0x18];
		struct { RwObject * m_rwObject; };
		struct { char _p2[0x4]; unsigned char m_type : 3; };
		struct { char _p3[0x4]; unsigned char m_nType : 3; };
		struct { char _p4[0x4]; unsigned char : 3; unsigned char m_status : 5; };
		struct { char _p5[0x4]; unsigned char : 3; unsigned char m_nStatus : 5; };
		struct { char _p6[0x5]; unsigned char bUsesCollision : 1; };
		struct { char _p7[0x5]; unsigned char : 2; unsigned char bIsStatic : 1; };
		struct { char _p8[0x6]; unsigned char : 1; unsigned char bExplosionProof : 1; };
		struct { char _p9[0x6]; unsigned char : 2; unsigned char bIsVisible : 1; };
		struct { char _p10[0x6]; unsigned char : 4; unsigned char bRenderScorched : 1; };
		struct { char _p11[0x6]; unsigned char : 5; unsigned char bHasBlip : 1; };
		struct { char _p12[0x6]; unsigned char : 7; unsigned char bRenderDamaged : 1; };
		struct { char _p13[0x7]; unsigned char bBulletProof : 1; };
		struct { char _p14[0x7]; unsigned char : 1; unsigned char bFireProof : 1; };
		struct { char _p15[0x7]; unsigned char : 2; unsigned char bCollisionProof : 1; };
		struct { char _p16[0x7]; unsigned char : 3; unsigned char bMeleeProof : 1; };
		struct { char _p17[0x7]; unsigned char : 4; unsigned char bOnlyDamagedByPlayer : 1; };
		struct { char _p18[0x8]; unsigned char bRemoveFromWorld : 1; };
		struct { char _p19[0x8]; unsigned char : 5; unsigned char bDrawLast : 1; };
		struct { char _p20[0x10]; short m_modelIndex; };
		struct { char _p21[0x10]; short m_nModelIndex; };
		struct { char _p22[0x14]; CReference *m_pFirstReference; };
		struct { char _p23[0x14]; CReference *m_pFirstRef; };
	};
	auto GetBoundCentre() -> CVector;
	auto GetBoundRadius() -> float;
	auto GetBoundRect() -> CRect;
	auto GetClump() -> RpClump *;
	auto GetColModel() -> CColModel *;
	auto GetDistanceFromCentreOfMassToBaseOfModel() -> float;
	auto GetIsOnScreen() -> bool;
	auto GetIsStatic() const -> bool;
	auto GetIsTouching(const CVector &, float) -> bool;
	auto GetModelIndex() const -> int16;
	auto GetStatus() const -> uint8;
	auto IsBuilding() -> bool;
	auto IsDummy() -> bool;
	auto IsObject() -> bool;
	auto IsPed() -> bool;
	auto IsVehicle() -> bool;
	auto RegisterReference(CEntity **) -> void;
	auto SetIsStatic(bool) -> void;
	auto SetStatus(uint8) -> void;
	auto Teleport(CVector) -> void;
	auto UpdateRwFrame() -> void;
	CEntity() {}
};

struct CEntryInfoList {
	union {
		char _size[0x4];
		struct { CEntryInfoNode *first; };
		struct { CEntryInfoNode *m_pLastEntry; };
	};
	CEntryInfoList() {}
};

struct CPhysical : CEntity {
	union {
		char _size[0xC4];
		struct { int m_audioEntityId; };
		struct { int m_nAudioEntityId; };
		struct { char _p3[0x14]; CVector m_vecMoveSpeed; };
		struct { char _p4[0x20]; CVector m_vecTurnSpeed; };
		struct { char _p5[0x2C]; CVector m_vecMoveFriction; };
		struct { char _p6[0x2C]; CVector m_vecFrictionMoveForce; };
		struct { char _p7[0x38]; CVector m_vecTurnFriction; };
		struct { char _p8[0x38]; CVector m_vecFrictionTurnForce; };
		struct { char _p9[0x5C]; float m_fMass; };
		struct { char _p10[0x80]; CEntryInfoList m_entryInfoList; };
		struct { char _p11[0x84]; CPtrNode *m_movingListNode; };
		struct { char _p12[0x84]; CPtrNode *m_pMovingListNode; };
		struct { char _p13[0x8A]; unsigned char m_nCollisionRecords; };
		struct { char _p14[0x8A]; unsigned char m_nNumCollisionRecords; };
		struct { char _p15[0x8C]; CEntity *m_aCollisionRecords[6]; };
		struct { char _p16[0x8C]; CEntity *m_apCollisionRecords[6]; };
		struct { char _p17[0xA4]; float m_fDistanceTravelled; };
		struct { char _p18[0xA8]; float m_fDamageImpulse; };
		struct { char _p19[0xAC]; CEntity *m_pDamageEntity; };
		struct { char _p20[0xB0]; CVector m_vecDamageNormal; };
		struct { char _p21[0xBC]; short m_nDamagePieceType; };
		struct { char _p22[0xBE]; unsigned char bIsHeavy : 1; };
		struct { char _p23[0xBE]; unsigned char : 1; unsigned char bAffectedByGravity : 1; };
		struct { char _p24[0xBE]; unsigned char : 2; unsigned char bInfiniteMass : 1; };
		struct { char _p25[0xBE]; unsigned char : 3; unsigned char bIsInWater : 1; };
	};
	auto AddToMovingList() -> void;
	auto ApplyMoveForce(const CVector &) -> void;
	auto ApplyMoveForce(float, float, float) -> void;
	auto GetHasCollidedWith(CEntity *) -> bool;
	auto GetMoveSpeed() -> const CVector &;
	auto GetSpeed() -> CVector;
	auto GetSpeed(const CVector &) -> CVector;
	auto RemoveFromMovingList() -> void;
	auto SetDamagedPieceRecord(uint16, float, CEntity *, CVector) -> void;
	auto SetMoveSpeed(float, float, float) -> void;
	auto SetTurnSpeed(float, float, float) -> void;
	CPhysical() {}
};

struct CVehicle : CPhysical {
	ASI_MEMBERS_CVehicle
	union {
		char _size[0x160];
		struct { char _p1[0x4]; CAutoPilot AutoPilot; };
		struct { char _p2[0x4]; CAutoPilot m_autoPilot; };
		struct { char _p3[0x74]; unsigned char m_currentColour1; };
		struct { char _p4[0x74]; unsigned char m_nPrimaryColor; };
		struct { char _p5[0x75]; unsigned char m_currentColour2; };
		struct { char _p6[0x75]; unsigned char m_nSecondaryColor; };
		struct { char _p7[0x76]; char m_aExtras[2]; };
		struct { char _p8[0x76]; char m_anExtras[2]; };
		struct { char _p9[0x78]; short m_nAlarmState; };
		struct { char _p10[0x7C]; CPed *pDriver; };
		struct { char _p11[0x7C]; CPed *m_pDriver; };
		struct { char _p12[0x80]; CPed *pPassengers[8]; };
		struct { char _p13[0x80]; CPed *m_apPassengers[8]; };
		struct { char _p14[0xA0]; unsigned char m_nNumPassengers; };
		struct { char _p15[0xA1]; char m_nNumGettingIn; };
		struct { char _p16[0xA2]; char m_nGettingInFlags; };
		struct { char _p17[0xA3]; char m_nGettingOutFlags; };
		struct { char _p18[0xA4]; unsigned char m_nNumMaxPassengers; };
		struct { char _p19[0xA4]; unsigned char m_nMaxPassengers; };
		struct { char _p20[0xBC]; CFire *m_pCarFire; };
		struct { char _p21[0xC0]; float m_fSteerAngle; };
		struct { char _p22[0xC4]; float m_fGasPedal; };
		struct { char _p23[0xC8]; float m_fBrakePedal; };
		struct { char _p24[0xCC]; unsigned char VehicleCreatedBy; };
		struct { char _p25[0xCC]; unsigned char m_nCreatedBy; };
		struct { char _p26[0xCD]; unsigned char bIsLawEnforcer : 1; };
		struct { char _p27[0xCD]; unsigned char : 3; unsigned char bIsLocked : 1; };
		struct { char _p28[0xCD]; unsigned char : 4; unsigned char bEngineOn : 1; };
		struct { char _p29[0xCD]; unsigned char : 5; unsigned char bIsHandbrakeOn : 1; };
		struct { char _p30[0xCD]; unsigned char : 6; unsigned char bLightsOn : 1; };
		struct { char _p31[0xCE]; unsigned char : 3; unsigned char bLowVehicle : 1; };
		struct { char _p32[0xCF]; unsigned char bTakeLessDamage : 1; };
		struct { char _p33[0xCF]; unsigned char : 1; unsigned char bIsDamaged : 1; };
		struct { char _p34[0xCF]; unsigned char : 2; unsigned char bHasBeenOwnedByPlayer : 1; };
		struct { char _p35[0xCF]; unsigned char : 3; unsigned char bFadeOut : 1; };
		struct { char _p36[0xCF]; unsigned char : 6; unsigned char bCanBeDamaged : 1; };
		struct { char _p37[0xD3]; int8 m_nPacManPickupsCarried; };
		struct { char _p38[0xD8]; float m_fHealth; };
		struct { char _p39[0xE8]; unsigned int m_nTimeOfDeath; };
		struct { char _p40[0xF0]; CEntity *m_pBlowUpEntity; };
		struct { char _p41[0xFC]; eCarLock m_nDoorLock; };
		struct { char _p42[0xFC]; eCarLock m_eDoorLock; };
		struct { char _p43[0x101]; unsigned char m_nRadioStation; };
		struct { char _p44[0x104]; unsigned char m_nCarHornTimer; };
		struct { char _p45[0x106]; bool m_bSirenOrAlarm; };
		struct { char _p46[0x15C]; eVehicleType m_vehType; };
		struct { char _p47[0x15C]; eVehicleType m_nVehicleClass; };
	};
	static bool &bAllDodosCheat;
	static bool &bCheat3;
	static bool &bWheelsOnlyCheat;
	auto AddPassenger(CPed *) -> bool;
	auto AddPassenger(CPed *, unsigned char) -> bool;
	auto BlowUpCar(CEntity *) -> void;
	auto BurstTyre(unsigned char) -> void;
	auto CanBeDeleted() -> bool;
	auto CanPedExitCar() -> bool;
	auto ChangeLawEnforcerState(unsigned char) -> void;
	auto GetDriverAnim() -> AnimationId;
	auto GetModelInfo() -> CVehicleModelInfo *;
	auto InflictDamage(CEntity *, eWeaponType, float) -> void;
	auto IsBike() -> bool;
	auto IsBoat() -> bool;
	auto IsCar() -> bool;
	auto IsHeli() -> bool;
	auto IsPlane() -> bool;
	auto IsRoomForPedToLeaveCar(unsigned int, CVector *) -> bool;
	auto IsTaxi() -> bool;
	auto IsTrain() -> bool;
	auto IsVehicleNormal() -> bool;
	auto RemoveDriver() -> void;
	auto RemovePassenger(CPed *) -> void;
	CVehicle() {}
};

struct CDamageManager {
	union {
		char _size[0x1C];
		struct { char _p1[0x4]; unsigned char m_engineStatus; };
		struct { char _p2[0x4]; unsigned char m_nEngineStatus; };
		struct { char _p3[0x5]; unsigned char m_wheelStatus[4]; };
		struct { char _p4[0x5]; unsigned char m_anWheelStatus[4]; };
		struct { char _p5[0x9]; unsigned char m_doorStatus[6]; };
		struct { char _p6[0x9]; unsigned char m_anDoorStatus[6]; };
		struct { char _p7[0x10]; unsigned int m_lightStatus; };
		struct { char _p8[0x10]; unsigned int m_nLightStatus; };
		struct { char _p9[0x14]; unsigned int m_panelStatus; };
		struct { char _p10[0x14]; unsigned int m_nPanelStatus; };
	};
	auto GetDoorStatus(int) -> int;
	auto GetLightStatus(eLights) -> int;
	auto GetPanelStatus(int) -> int;
	static auto GetPanelStatus(uint32, int32) -> int32;
	auto SetDoorStatus(int, unsigned int) -> void;
	auto SetLightStatus(eLights, unsigned int) -> void;
	auto SetPanelStatus(int, unsigned int) -> void;
	CDamageManager() {}
};

struct CDoor {
	union {
		char _size[0x24];
	};
	auto GetAngleOpenRatio() -> float;
	CDoor() {}
};

struct CAutomobile : CVehicle {
	union {
		char _size[0x320];
		struct { CDamageManager Damage; };
		struct { CDamageManager m_carDamage; };
		struct { char _p3[0x1C]; CDoor Doors[6]; };
		struct { char _p4[0x1C]; CDoor m_aDoors[6]; };
		struct { char _p5[0xF4]; RwFrame *m_aCarNodes[20]; };
		struct { char _p6[0x251]; unsigned char m_bombType : 3; };
		struct { char _p7[0x251]; unsigned char : 3; unsigned char bTaxiLight : 1; };
		struct { char _p8[0x251]; unsigned char : 5; unsigned char bFixedColour : 1; };
		struct { char _p9[0x251]; unsigned char : 7; unsigned char bWaterTight : 1; };
		struct { char _p10[0x252]; unsigned char bNotDamagedUpsideDown : 1; };
		struct { char _p11[0x252]; unsigned char : 1; unsigned char bMoreResistantToDamage : 1; };
		struct { char _p12[0x254]; CEntity *m_pBombRigger; };
		struct { char _p13[0x2A8]; float m_fFireBlowUpTimer; };
		struct { char _p14[0x2EC]; CEntity *m_pSetOnFireEntity; };
		struct { char _p15[0x2F8]; float m_fCarGunLR; };
		struct { char _p16[0x2FC]; float m_fCarGunUD; };
	};
	auto BlowUpCar(CEntity *) -> void;
	CAutomobile(int32, uint8);
	auto Fix() -> void;
	auto IsDoorFullyOpen(eDoors) -> bool;
	auto IsDoorMissing(eDoors) -> bool;
	auto IsDoorReady(eDoors) -> bool;
	auto OpenDoor(int, eDoors, float) -> void;
	auto ResetSuspension() -> void;
	auto SetBumperDamage(int, ePanels, bool) -> void;
	auto SetDoorDamage(int, eDoors, bool) -> void;
	auto SetPanelDamage(int, ePanels, bool) -> void;
	CAutomobile() {}
};

struct CBaseModelInfo {
	union {
		char _size[0x30];
		void **vtbl;
		struct { char _p2[0x4]; char m_name[24]; };
		struct { char _p3[0x4]; char m_szName[24]; };
		struct { char _p4[0x1C]; CColModel *m_colModel; };
		struct { char _p5[0x1C]; CColModel *m_pColModel; };
		struct { char _p6[0x26]; unsigned short m_refCount; };
		struct { char _p7[0x26]; unsigned short m_nRefCount; };
		struct { char _p8[0x2A]; uint8 m_type; };
		struct { char _p9[0x2A]; uint8 m_nType; };
		struct { char _p10[0x2C]; bool m_bOwnsColModel; };
		struct { char _p11[0x2C]; bool m_bDoWeOwnTheColModel; };
	};
	auto GetColModel() -> CColModel *;
	auto GetModelName() -> char *;
	auto GetModelType() const -> uint8;
	auto GetNumRefs() const -> uint16;
	auto GetRwObject() -> RwObject *;
	auto SetColModel(CColModel *, bool = false) -> void;
	auto SetModelName(const char *) -> void;
	CBaseModelInfo() {}
};

struct CBoat : CVehicle {
	union {
		char _size[0x1FC];
		struct { char _p1[0x39]; bool m_bIsAnchored; };
	};
	auto BlowUpCar(CEntity *) -> void;
	CBoat(int, uint8);
	CBoat() {}
};

struct CBridge {
	union {
		char _size[0x1];
	};
	static float &OldLift;
	static eBridgeState &State;
	static unsigned int &TimeOfBridgeBecomingOperational;
	CBridge() {}
};

struct CBuilding : CEntity {
	auto ReplaceWithNewModel(int) -> void;
	CBuilding() {}
};

struct CBulletTraces {
	union {
		char _size[0x1];
	};
	static auto AddTrace(CVector *, CVector *) -> void;
	CBulletTraces() {}
};

struct CCam {
	enum { MODE_FOLLOW_PED = 4, MODE_FOLLOWPED = 4, MODE_FLYBY = 17, MODE_CAM_ON_A_STRING = 18 };
	union {
		char _size[0x1A4];
		struct { char _p1[0xC]; short Mode; };
		struct { char _p2[0xC]; short m_nCamMode; };
		struct { char _p3[0xA8]; float Alpha; };
		struct { char _p4[0xA8]; float m_fVerticalAngle; };
		struct { char _p5[0xB0]; float FOV; };
		struct { char _p6[0xB0]; float m_fFOV; };
		struct { char _p7[0xB8]; float Beta; };
		struct { char _p8[0xB8]; float m_fHorizontalAngle; };
		struct { char _p9[0x140]; CVector Front; };
		struct { char _p10[0x140]; CVector m_vecFront; };
	};
	auto Using3rdPersonMouseCam() -> bool;
	CCam() {}
};

struct CCamera : CPlaceable {
	ASI_MEMBERS_CCamera
	union {
		char _size[0xE98C];
		struct { char _p1[0x2]; bool m_bCamDirectlyBehind; };
		struct { char _p2[0x7]; bool m_bFirstPersonBeingUsed; };
		struct { char _p3[0xD]; bool m_bIgnoreFadingStuffForMusic; };
		struct { char _p4[0x12]; bool m_bLookingAtPlayer; };
		struct { char _p5[0x24]; bool m_WideScreenOn; };
		struct { char _p6[0x24]; bool m_bWideScreenOn; };
		struct { char _p7[0x2A]; unsigned char ActiveCam; };
		struct { char _p8[0x2A]; unsigned char m_nActiveCam; };
		struct { char _p9[0x30]; unsigned int m_uiFirstPersonCamLastInputTime; };
		struct { char _p10[0x30]; unsigned int m_nFirstPersonCamLastInputTime; };
		struct { char _p11[0x5C]; int m_BlurType; };
		struct { char _p12[0x5C]; int m_nBlurType; };
		struct { char _p13[0x84]; float CamFrontXNorm; };
		struct { char _p14[0x84]; float m_fCamFrontXNorm; };
		struct { char _p15[0x88]; float CamFrontYNorm; };
		struct { char _p16[0x88]; float m_fCamFrontYNorm; };
		struct { char _p17[0xA4]; float GenerationDistMultiplier; };
		struct { char _p18[0xA4]; float m_fGenerationDistMultiplier; };
		struct { char _p19[0x158]; CCam Cams[3]; };
		struct { char _p20[0x158]; CCam m_asCams[3]; };
		struct { char _p21[0x644]; CGarage *pToGarageWeAreIn; };
		struct { char _p22[0x644]; CGarage *m_pToGarageWeAreIn; };
		struct { char _p23[0x648]; CGarage *pToGarageWeAreInForHackAvoidFirstPerson; };
		struct { char _p24[0x648]; CGarage *m_pToGarageWeAreInForHackAvoidFirstPerson; };
		struct { char _p25[0x75C]; float m_arrPathArray[3200]; };
		struct { char _p26[0x75C]; float m_aPathSplines[3200]; };
		struct { char _p27[0xE85C]; CMatrix m_cameraMatrix; };
		struct { char _p28[0xE85C]; CMatrix m_CameraMatrix; };
		struct { char _p29[0xE8A7]; bool m_bFading; };
		struct { char _p30[0xE8A8]; bool m_bMusicFading; };
		struct { char _p31[0xE94C]; float m_fFLOATingFade; };
		struct { char _p32[0xE950]; float m_fFLOATingFadeMusic; };
		struct { char _p33[0xE954]; float m_fTimeToFadeOut; };
		struct { char _p34[0xE974]; short m_iFadingDirection; };
		struct { char _p35[0xE974]; short m_nFadingDirection; };
	};
	static bool &m_bUseMouse3rdPerson;
	auto Fade(float, short) -> void;
	auto GetScreenFadeStatus() -> int;
	auto IsSphereVisible(const CVector &, float) -> bool;
	auto IsSphereVisible(const CVector &, float, const CMatrix *) -> bool;
	auto Restore() -> void;
	auto RestoreWithJumpCut() -> void;
	auto SetCamPositionForFixedMode(const CVector &, const CVector &) -> void;
	auto SetCameraDirectlyBehindForFollowPed_CamOnAString() -> void;
	auto SetCameraDirectlyInFrontForFollowPed_CamOnAString() -> void;
	auto SetFadeColour(unsigned char, unsigned char, unsigned char) -> void;
	auto SetMotionBlur(int, int, int, int, int) -> void;
	auto SetNearClipScript(float) -> void;
	auto SetParametersForScriptInterpolation(float, float, unsigned int) -> void;
	auto SetWideScreenOff() -> void;
	auto SetWideScreenOn() -> void;
	auto SetZoomValueCamStringScript(short) -> void;
	auto SetZoomValueFollowPedScript(short) -> void;
	auto TakeControl(CEntity *, short, short, int) -> void;
	auto TakeControlNoEntity(const CVector &, short, int) -> void;
	CCamera() {}
};

struct CCarAI {
	union {
		char _size[0x1];
	};
	static auto AddPoliceCarOccupants(CVehicle *) -> void;
	CCarAI() {}
};

struct CCarCtrl {
	union {
		char _size[0x1];
	};
	static float &CarDensityMultiplier;
	static unsigned int &LastTimeLawEnforcerCreated;
	static int &NumLawEnforcerCars;
	static int &NumParkedCars;
	static int &NumRandomCars;
	static auto JoinCarWithRoadSystem(CVehicle *) -> void;
	static auto RegisterVehicleOfInterest(CVehicle *) -> void;
	static auto SwitchVehicleToRealPhysics(CVehicle *) -> void;
	CCarCtrl() {}
};

struct CPedIK {
	enum { GUN_POINTED_SUCCESSFULLY = 1, AIMS_WITH_ARM = 4 };
	union {
		char _size[0x28];
		struct { char _p1[0x24]; int32 m_flags; };
	};
	auto GetComponentPosition(RwV3d &, unsigned int) -> void;
	auto RotateTorso(AnimBlendFrameData *, const float *, bool) -> void;
	CPedIK() {}
};

struct CWeapon {
	union {
		char _size[0x18];
		struct { eWeaponType m_eWeaponType; };
		struct { char _p2[0x4]; eWeaponState m_eWeaponState; };
		struct { char _p3[0x8]; int m_nAmmoInClip; };
		struct { char _p4[0xC]; int m_nAmmoTotal; };
	};
	auto Fire(CEntity *, CVector *) -> bool;
	auto IsTypeMelee() -> bool;
	CWeapon() {}
};

struct CPed : CPhysical {
	ASI_MEMBERS_CPed
	union {
		char _size[0x414];
		struct { char _p1[0x2C]; unsigned char bIsStanding : 1; };
		struct { char _p2[0x2C]; unsigned char : 4; unsigned char bIsLooking : 1; };
		struct { char _p3[0x2C]; unsigned char : 5; unsigned char bKeepTryingToLook : 1; };
		struct { char _p4[0x2C]; unsigned char : 7; unsigned char bIsAimingGun : 1; };
		struct { char _p5[0x2D]; unsigned char : 3; unsigned char bIsInTheAir : 1; };
		struct { char _p6[0x2D]; unsigned char : 4; unsigned char bIsLanding : 1; };
		struct { char _p7[0x2D]; unsigned char : 7; unsigned char bVehEnterDoorIsBlocked : 1; };
		struct { char _p8[0x2E]; unsigned char bCanPedEnterSeekedCar : 1; };
		struct { char _p9[0x2E]; unsigned char : 1; unsigned char bRespondsToThreats : 1; };
		struct { char _p10[0x2E]; unsigned char : 3; unsigned char bChangedSeat : 1; };
		struct { char _p11[0x2E]; unsigned char : 5; unsigned char bBodyPartJustCameOff : 1; };
		struct { char _p12[0x2E]; unsigned char : 6; unsigned char bIsShooting : 1; };
		struct { char _p13[0x2F]; unsigned char : 2; unsigned char bPedIsBleeding : 1; };
		struct { char _p14[0x2F]; unsigned char : 6; unsigned char bObjectiveCompleted : 1; };
		struct { char _p15[0x2F]; unsigned char : 7; unsigned char bScriptObjectiveCompleted : 1; };
		struct { char _p16[0x30]; unsigned char bKindaStayInSamePlace : 1; };
		struct { char _p17[0x31]; unsigned char : 2; unsigned char bDontDragMeOutCar : 1; };
		struct { char _p18[0x31]; unsigned char : 4; unsigned char bWillBeQuickJacked : 1; };
		struct { char _p19[0x32]; unsigned char : 7; unsigned char bFadeOut : 1; };
		struct { char _p20[0x33]; unsigned char : 7; unsigned char bChrisCriminal : 1; };
		struct { char _p21[0x38]; unsigned char CharCreatedBy; };
		struct { char _p22[0x38]; unsigned char m_nCharCreatedBy; };
		struct { char _p23[0x3C]; eObjective m_objective; };
		struct { char _p24[0x3C]; eObjective m_eObjective; };
		struct { char _p25[0x40]; eObjective m_prevObjective; };
		struct { char _p26[0x40]; eObjective m_ePrevObjective; };
		struct { char _p27[0x44]; CPed *m_pedInObjective; };
		struct { char _p28[0x44]; CPed *m_pPedInObjective; };
		struct { char _p29[0x48]; CVehicle *m_carInObjective; };
		struct { char _p30[0x48]; CVehicle *m_pCarInObjective; };
		struct { char _p31[0x4C]; CVector m_nextRoutePointPos; };
		struct { char _p32[0x4C]; CVector m_vecNextRoutePointPos; };
		struct { char _p33[0x58]; CPed *m_leader; };
		struct { char _p34[0x58]; CPed *m_pGangLeader; };
		struct { char _p35[0x60]; unsigned int m_fearFlags; };
		struct { char _p36[0x60]; unsigned int m_nFearFlags; };
		struct { char _p37[0x68]; CVector2D m_eventOrThreat; };
		struct { char _p38[0x68]; CVector2D m_vec2dEventOrThreat; };
		struct { char _p39[0x70]; unsigned int m_eventType; };
		struct { char _p40[0x70]; unsigned int m_nEventType; };
		struct { char _p41[0x78]; float m_fAngleToEvent; };
		struct { char _p42[0x7C]; AnimBlendFrameData *m_pFrames[12]; };
		struct { char _p43[0x7C]; AnimBlendFrameData *m_apFrames[12]; };
		struct { char _p44[0xAC]; AssocGroupId m_animGroup; };
		struct { char _p45[0xAC]; AssocGroupId m_nAnimGroupId; };
		struct { char _p46[0xB0]; CAnimBlendAssociation *m_pVehicleAnim; };
		struct { char _p47[0xC8]; CPedIK m_pedIK; };
		struct { char _p48[0xC8]; CPedIK m_PedIK; };
		struct { char _p49[0xFC]; PedState m_nPedState; };
		struct { char _p50[0xFC]; PedState m_ePedState; };
		struct { char _p51[0x100]; PedState m_nLastPedState; };
		struct { char _p52[0x100]; PedState m_eLastPedState; };
		struct { char _p53[0x104]; eMoveState m_nMoveState; };
		struct { char _p54[0x104]; eMoveState m_eMoveState; };
		struct { char _p55[0x108]; int m_nStoredMoveState; };
		struct { char _p56[0x110]; eWaitState m_nWaitState; };
		struct { char _p57[0x110]; eWaitState m_eWaitState; };
		struct { char _p58[0x114]; unsigned int m_nWaitTimer; };
		struct { char _p59[0x18C]; char m_nPathDir; };
		struct { char _p60[0x198]; float m_fHealth; };
		struct { char _p61[0x19C]; float m_fArmour; };
		struct { char _p62[0x1B4]; float m_fRotationCur; };
		struct { char _p63[0x3A0]; unsigned int m_nGetUpTimer; };
		struct { char _p64[0x1B8]; float m_fRotationDest; };
		struct { char _p65[0x1C0]; unsigned short m_vehDoor; };
		struct { char _p66[0x1C0]; unsigned short m_nVehicleDoor; };
		struct { char _p67[0x1C4]; CPhysical *m_pCurrentPhysSurface; };
		struct { char _p68[0x1D4]; CEntity *m_pCurSurface; };
		struct { char _p69[0x1D8]; CVector m_vecSeekPos; };
		struct { char _p70[0x1E4]; CEntity *m_pSeekTarget; };
		struct { char _p71[0x1E8]; CVehicle *m_pMyVehicle; };
		struct { char _p72[0x1E8]; CVehicle *m_pVehicle; };
		struct { char _p73[0x1EC]; bool bInVehicle; };
		struct { char _p74[0x1EC]; bool m_bInVehicle; };
		struct { char _p75[0x1F0]; float m_distanceToCountSeekDone; };
		struct { char _p76[0x1F0]; float m_fDistanceToCountSeekDone; };
		struct { char _p77[0x204]; uint32 m_nPedType; };
		struct { char _p78[0x204]; uint32 m_ePedType; };
		struct { char _p79[0x208]; CPedStats *m_pedStats; };
		struct { char _p80[0x208]; CPedStats *m_pPedStats; };
		struct { char _p81[0x214]; CEntity *m_fleeFrom; };
		struct { char _p82[0x214]; CEntity *m_pFleeFrom; };
		struct { char _p83[0x218]; unsigned int m_fleeTimer; };
		struct { char _p84[0x218]; unsigned int m_nFleeTimer; };
		struct { char _p85[0x224]; CEntity *m_pCollidingEntity; };
		struct { char _p86[0x234]; CWeapon m_weapons[13]; };
		struct { char _p87[0x234]; CWeapon m_aWeapons[13]; };
		struct { char _p88[0x370]; unsigned char m_currentWeapon; };
		struct { char _p89[0x370]; unsigned char m_nCurrentWeapon; };
		struct { char _p90[0x374]; CEntity *m_pPointGunAt; };
		struct { char _p91[0x38C]; CFire *m_pFire; };
		struct { char _p92[0x390]; CEntity *m_pLookTarget; };
		struct { char _p93[0x394]; float m_fLookDirection; };
		struct { char _p94[0x3A8]; unsigned int m_chatTimer; };
		struct { char _p95[0x3A8]; unsigned int m_nChatTimer; };
		struct { char _p96[0x3AC]; unsigned int m_attackTimer; };
		struct { char _p97[0x3AC]; unsigned int m_nAttackTimer; };
		struct { char _p98[0x3B4]; unsigned int m_carJackTimer; };
		struct { char _p99[0x3B4]; unsigned int m_nCarJackTimer; };
		struct { char _p100[0x3B8]; unsigned int m_objectiveTimer; };
		struct { char _p101[0x3B8]; unsigned int m_nObjectiveTimer; };
		struct { char _p102[0x3CA]; char m_bodyPartBleeding; };
		struct { char _p103[0x3CA]; char m_nBodyPartBleeding; };
		struct { char _p104[0x3F6]; char m_lastWepDam; };
		struct { char _p105[0x3F6]; char m_nLastWepDam; };
		struct { char _p106[0x398]; AsiWepModel m_pWeaponModel; };
		struct { char _p107[0x398]; AsiWepModel m_nWepModelID; };
		struct { char _p108[0x400]; unsigned short m_lastQueuedSound; };
		struct { char _p109[0x400]; unsigned short m_nLastQueuedSound; };
		struct { char _p110[0x402]; unsigned short m_queuedSound; };
		struct { char _p111[0x402]; unsigned short m_nQueuedSound; };
	};
	static bool &bNastyLimbsCheat;
	auto ClearAimFlag() -> void;
	auto ClearAttack() -> void;
	auto ClearAttackByRemovingAnim() -> void;
	auto ClearFlee() -> void;
	auto ClearLookFlag() -> void;
	auto ClearObjective() -> void;
	auto ClearWeapons() -> void;
	auto DeleteRwObject() -> void;
	auto DyingOrDead() -> bool;
	auto EnteringCar() -> bool;
	auto GetLocalDirection(const CVector2D &) -> int;
	auto GetNearestTrainPedPosition(CVehicle *, CVector &) -> void;
	auto GetPedState() -> PedState;
	static auto GetPositionToOpenCarDoor(CVehicle *, unsigned int) -> CVector;
	auto GetWeapon() -> CWeapon *;
	auto GetWeapon(uint8) -> CWeapon &;
	auto GetWeaponSlot(eWeaponType) -> int;
	auto GiveWeapon(eWeaponType, unsigned int) -> unsigned int;
	auto GrantAmmo(eWeaponType, unsigned int) -> void;
	auto InVehicle() -> bool;
	auto InflictDamage(CEntity *, eWeaponType, float, ePedPieceTypes, unsigned char) -> bool;
	auto IsPedInControl() -> bool;
	auto IsPlayer() -> bool;
	auto KillPedWithCar(CVehicle *, float) -> void;
	auto OnGround() -> bool;
	auto ReactToAttack(CEntity *) -> void;
	auto ReactToPointGun(CEntity *) -> void;
	auto RemoveBodyPart(int, char) -> void;
	auto RemoveInCarAnims() -> void;
	auto RestorePreviousState() -> void;
	auto Say(unsigned short) -> void;
	auto SetAimFlag(float) -> void;
	auto SetAmmo(eWeaponType, unsigned int) -> void;
	auto SetBeingDraggedFromCar(CVehicle *, unsigned int, bool) -> void;
	auto SetCarJack(CVehicle *) -> void;
	auto SetChat(CEntity *, unsigned int) -> void;
	auto SetCurrentWeapon(int) -> void;
	auto SetDead() -> void;
	auto SetDie(int, float, float) -> void;
	auto SetDuck(unsigned int) -> void;
	auto SetEnterTrain(CVehicle *, unsigned int) -> void;
	auto SetEvasiveDive(CPhysical *, unsigned char) -> void;
	auto SetExitCar(CVehicle *, unsigned int) -> void;
	auto SetExitTrain(CVehicle *) -> void;
	auto SetFall(int, int, unsigned char) -> void;
	auto SetFlee(const CVector2D &, int) -> void;
	auto SetFlee(CEntity *, int) -> void;
	auto SetIdle() -> void;
	auto SetInvestigateEvent(eEventType, CVector2D, float, unsigned short, float) -> void;
	auto SetLeader(CEntity *) -> void;
	auto SetLookFlag(CEntity *, bool) -> void;
	auto SetLookFlag(float, bool) -> void;
	auto SetLookTimer(unsigned int) -> void;
	auto SetModelIndex(unsigned int) -> void;
	auto SetMoveAnim() -> void;
	auto SetMoveState(eMoveState) -> void;
	auto SetObjective(eObjective) -> void;
	auto SetObjective(eObjective, CVector) -> void;
	auto SetObjective(eObjective, void *) -> void;
	auto SetPedPositionInCar() -> void;
	auto SetPedPositionInTrain() -> void;
	auto SetPedState(PedState) -> void;
	auto SetWaitState(eWaitState, void *) -> void;
	auto SetWanderPath(char) -> bool;
	auto SetWeaponLockOnTarget(CEntity *) -> void;
	auto StartFightDefend(unsigned char, unsigned char, unsigned char) -> void;
	auto StopNonPartialAnims() -> void;
	auto Teleport(CVector) -> void;
	auto TransformToNode(CVector &, int32) -> void;
	auto WarpPedIntoCar(CVehicle *) -> void;
	CPed() {}
};

struct CCivilianPed : CPed {
	CCivilianPed(ePedType, uint32);
	CCivilianPed() {}
};

struct CClock {
	union {
		char _size[0x1];
	};
	static unsigned char &ms_nGameClockHours;
	static unsigned char &ms_nGameClockMinutes;
	static unsigned short &ms_nGameClockSeconds;
	static auto GetHours() -> uint8;
	static auto GetMinutes() -> uint8;
	static auto GetSeconds() -> int16;
	static auto SetGameClock(unsigned char, unsigned char) -> void;
	CClock() {}
};

struct CClumpModelInfo : CBaseModelInfo {
	union {
		char _size[0x4];
	};
	CClumpModelInfo() {}
};

struct CBox {
	union {
		char _size[0x18];
		struct { CVector min; };
		struct { CVector m_vecMin; };
		struct { char _p3[0xC]; CVector max; };
		struct { char _p4[0xC]; CVector m_vecMax; };
	};
	CBox() {}
};

struct CColBox : CBox {
	union {
		char _size[0x4];
	};
	CColBox() {}
};

struct CSphere {
	union {
		char _size[0x10];
		struct { char _p1[0xC]; float radius; };
		struct { char _p2[0xC]; float m_fRadius; };
	};
	CSphere() {}
};

struct CColSphere : CSphere {
	union {
		char _size[0x4];
	};
	CColSphere() {}
};

struct CColModel {
	union {
		char _size[0x58];
		struct { CColSphere boundingSphere; };
		struct { CColSphere m_boundSphere; };
		struct { char _p3[0x14]; CColBox boundingBox; };
		struct { char _p4[0x14]; CColBox m_boundBox; };
	};
	CColModel() {}
};

struct CColPoint {
	union {
		char _size[0x28];
		struct { CVector point; };
		struct { CVector m_vecPoint; };
	};
	CColPoint();
};

struct CCollision {
	union {
		char _size[0x1];
	};
	static eLevelName &ms_collisionInMemory;
	static auto SortOutCollisionAfterLoad() -> void;
	CCollision() {}
};

struct CControllerState {
	union {
		char _size[0x2A];
		struct { short LeftStickX; };
		struct { char _p2[0x2]; short LeftStickY; };
		struct { char _p3[0x4]; short RightStickX; };
		struct { char _p4[0x8]; short LeftShoulder1; };
		struct { char _p5[0xA]; short LeftShoulder2; };
		struct { char _p6[0xC]; short RightShoulder1; };
		struct { char _p7[0xE]; short RightShoulder2; };
		struct { char _p8[0x14]; short DPadLeft; };
		struct { char _p9[0x16]; short DPadRight; };
		struct { char _p10[0x1C]; short Square; };
		struct { char _p11[0x1C]; short ButtonSquare; };
		struct { char _p12[0x1E]; short Triangle; };
		struct { char _p13[0x1E]; short ButtonTriangle; };
		struct { char _p14[0x20]; short Cross; };
		struct { char _p15[0x20]; short ButtonCross; };
		struct { char _p16[0x22]; short Circle; };
		struct { char _p17[0x22]; short ButtonCircle; };
		struct { char _p18[0x24]; short LeftShock; };
		struct { char _p19[0x24]; short ShockButtonL; };
		struct { char _p20[0x26]; short RightShock; };
		struct { char _p21[0x26]; short ShockButtonR; };
	};
	auto Clear() -> void;
	CControllerState() {}
};

struct CCopPed : CPed {
	union {
		char _size[0x1C];
		struct { char _p1[0x8]; bool m_bIsInPursuit; };
		struct { char _p2[0x9]; bool m_bIsDisabledCop; };
		struct { char _p3[0xD]; bool m_bZoneDisabled; };
	};
	CCopPed(eCopType);
	auto ClearPursuit() -> void;
	auto SetArrestPlayer(CPed *) -> void;
	CCopPed() {}
};

struct CCoronas {
	union {
		char _size[0x1];
	};
	static auto RegisterCorona(unsigned int, unsigned char, unsigned char, unsigned char, unsigned char, const CVector &, float, float, unsigned char, unsigned char, unsigned char, unsigned char, unsigned char, float) -> void;
	CCoronas() {}
};

struct CCrane {
	union {
		char _size[0x80];
		struct { CBuilding *m_pCraneEntity; };
		struct { char _p2[0x4]; CObject *m_pHook; };
		struct { char _p3[0x44]; float m_fHookAngle; };
		struct { char _p4[0x48]; float m_fHookOffset; };
		struct { char _p5[0x4C]; float m_fHookHeight; };
		struct { char _p6[0x5C]; CVector m_vecHookCurPos; };
		struct { char _p7[0x70]; CVehicle *m_pVehiclePickedUp; };
		struct { char _p8[0x79]; unsigned char m_nCraneState; };
		struct { char _p9[0x7B]; bool m_bIsCrusher; };
	};
	auto CalcHookCoordinates(float *, float *, float *) -> void;
	auto SetHookMatrix() -> void;
	CCrane() {}
};

struct CCranes {
	union {
		char _size[0x1];
	};
	static unsigned int &CarsCollectedMilitaryCrane;
	static int &NumCranes;
	static CCrane (&aCranes)[8];
	CCranes() {}
};

struct CCredits {
	union {
		char _size[0x1];
	};
	static auto Start() -> void;
	static auto Stop() -> void;
	CCredits() {}
};

struct CCrimeBeingQd {
	union {
		char _size[0x1C];
		struct { eCrimeType m_nType; };
		struct { eCrimeType m_nCrimeType; };
	};
	CCrimeBeingQd() {}
};

struct CObject : CPhysical {
	ASI_MEMBERS_CObject
	union {
		char _size[0x70];
		struct { CMatrix m_objectMatrix; };
		struct { CMatrix m_mObjectCoords; };
		struct { char _p3[0x48]; float m_fUprootLimit; };
		struct { char _p4[0x4C]; char ObjectCreatedBy; };
		struct { char _p5[0x4C]; char m_nObjectCreatedBy; };
		struct { char _p6[0x4D]; unsigned char bIsPickup : 1; };
		struct { char _p7[0x4D]; unsigned char : 3; unsigned char bGlassCracked : 1; };
		struct { char _p8[0x4D]; unsigned char : 4; unsigned char bGlassBroken : 1; };
		struct { char _p9[0x4D]; unsigned char : 5; unsigned char bHasBeenDamaged : 1; };
		struct { char _p10[0x54]; unsigned char m_nCollisionDamageEffect; };
	};
	static short &nBodyCastHealth;
	CObject(int32, bool);
	auto ObjectDamage(float) -> void;
	CObject() {}
};

struct CCutsceneObject : CObject {
	CCutsceneObject() {}
};

struct CCutsceneHead : CCutsceneObject {
	union {
		char _size[0x4];
	};
	CCutsceneHead() {}
};

struct CCutsceneMgr {
	union {
		char _size[0x1];
	};
	static unsigned int &ms_cutsceneLoadStatus;
	static char (&ms_cutsceneName)[8];
	static CVector &ms_cutsceneOffset;
	static bool &ms_cutsceneProcessing;
	static bool &ms_loaded;
	static unsigned int &ms_numCutsceneObjs;
	static CCutsceneObject *(&ms_pCutsceneObjects)[50];
	static bool &ms_running;
	static auto AddCutsceneHead(CObject *, int) -> CCutsceneHead *;
	static auto CreateCutsceneObject(int) -> CCutsceneObject *;
	static auto DeleteCutsceneData() -> void;
	static auto FinishCutscene() -> void;
	static auto ForceStop() -> void;
	static auto GetCutsceneName() -> char *;
	static auto GetCutsceneObject(int) -> CCutsceneObject *;
	static auto GetCutsceneTimeInMilleseconds() -> int;
	static auto GetNumCutsceneObjs() -> int;
	static auto HasLoaded() -> bool;
	static auto IsCutsceneProcessing() -> bool;
	static auto IsRunning() -> bool;
	static auto LoadCutsceneData(const char *) -> void;
	static auto SetCutsceneAnim(const char *, CObject *) -> void;
	static auto SetCutsceneOffset(const CVector &) -> void;
	static auto SetHeadAnim(const char *, CObject *) -> void;
	static auto StartCutsceneProcessing() -> void;
	static auto StopCutsceneProcessing() -> void;
	CCutsceneMgr() {}
};

struct CDarkel {
	union {
		char _size[0x1];
	};
	static int &KillsNeeded;
	static int &ModelToKill;
	static int &ModelToKill2;
	static int &ModelToKill3;
	static int &ModelToKill4;
	static unsigned short &Status;
	static int &TimeLimit;
	static unsigned int &TimeOfFrenzyStart;
	static eWeaponType &WeaponType;
	static bool &bNeedHeadShot;
	static bool &bProperKillFrenzy;
	static bool &bStandardSoundAndMessages;
	static auto FrenzyOnGoing() -> bool;
	static auto ResetOnPlayerDeath() -> void;
	static auto StartFrenzy(eWeaponType, int, unsigned short, int, wchar *, int, int, int, bool, bool) -> void;
	CDarkel() {}
};

struct CDirectory {
	struct DirectoryInfo {
		union {
			char _size[0x20];
			struct { unsigned int offset; };
			struct { unsigned int m_nOffset; };
			struct { char _p3[0x4]; unsigned int size; };
			struct { char _p4[0x4]; unsigned int m_nSize; };
			struct { char _p5[0x8]; char name[24]; };
			struct { char _p6[0x8]; char m_szName[24]; };
		};
		DirectoryInfo() {}
	};
	union {
		char _size[0xC];
		struct { char _p1[0x4]; int maxEntries; };
		struct { char _p2[0x4]; int m_nCapacity; };
		struct { char _p3[0x8]; int numEntries; };
		struct { char _p4[0x8]; int m_nNumEntries; };
	};
	auto AddItem(const CDirectory::DirectoryInfo &) -> void;
	auto FindItem(const char *, unsigned int &, unsigned int &) -> bool;
	CDirectory() {}
};

struct CDraw {
	union {
		char _size[0x1];
	};
	static unsigned char &FadeBlue;
	static unsigned char &FadeGreen;
	static unsigned char &FadeRed;
	static unsigned char &FadeValue;
	CDraw() {}
};

struct CDummy : CEntity {
	union {
		char _size[0x4];
	};
	CDummy() {}
};

struct CDummyPed : CDummy {
	union {
		char _size[0x8];
	};
	CDummyPed() {}
};

struct CEmergencyPed : CPed {
	union {
		char _size[0x18];
		struct { char _p1[0x4]; EmergencyPedState m_nEmergencyPedState; };
		struct { char _p2[0x8]; CAccident *m_pAttendedAccident; };
		struct { char _p3[0xC]; CFire *m_pAttendedFire; };
	};
	CEmergencyPed(uint32);
	CEmergencyPed() {}
};

struct CEntryInfoNode {
	union {
		char _size[0x14];
	};
	CEntryInfoNode() {}
};

struct CEventList {
	union {
		char _size[0x1];
	};
	static auto RegisterEvent(eEventType, eEventEntity, CEntity *, CPed *, int) -> void;
	static auto ReportCrimeForEvent(eEventType, int, bool) -> void;
	CEventList() {}
};

struct CExplosion {
	union {
		char _size[0x3C];
	};
	static auto AddExplosion(CEntity *, CEntity *, eExplosionType, const CVector &, unsigned int) -> bool;
	CExplosion() {}
};

struct CFileMgr {
	union {
		char _size[0x1];
	};
	static char (&ms_dirName)[128];
	static char (&ms_rootDirName)[128];
	static auto ChangeDir(const char *) -> void;
	static auto CloseFile(int) -> int;
	static auto GetDirName() -> const char *;
	static auto GetRootDirName() -> char *;
	static auto OpenFile(const char *, const char *) -> int;
	static auto Read(int, const char *, int) -> int;
	static auto Seek(int, int, int) -> bool;
	static auto SetDir(const char *) -> void;
	CFileMgr() {}
};

struct CFire {
	union {
		char _size[0x30];
		struct { bool m_bIsOngoing; };
		struct { char _p2[0x4]; CVector m_vecPos; };
		struct { char _p3[0x4]; CVector m_vecPosition; };
		struct { char _p4[0x10]; CEntity *m_pEntity; };
		struct { char _p5[0x14]; CEntity *m_pSource; };
		struct { char _p6[0x18]; unsigned int m_nExtinguishTime; };
		struct { char _p7[0x2C]; float m_fStrength; };
	};
	auto Extinguish() -> void;
	CFire() {}
};

struct CFireManager {
	union {
		char _size[0x784];
		struct { char _p1[0x4]; CFire m_aFires[40]; };
	};
	auto SetScriptFireAudio(short, bool) -> void;
	auto StartFire(CVector, float, unsigned char) -> void;
	auto StartFire(CEntity *, CEntity *, float, bool) -> CFire *;
	CFireManager() {}
};

struct CFont {
	union {
		char _size[0x1];
	};
	static auto GetStringWidth(wchar *, bool) -> float;
	static auto PrintString(float, float, wchar *) -> void;
	static auto SetBackgroundOff() -> void;
	static auto SetCentreOff() -> void;
	static auto SetCentreOn() -> void;
	static auto SetCentreSize(float) -> void;
	static auto SetColor(CRGBA) -> void;
	static auto SetFontStyle(short) -> void;
	static auto SetJustifyOff() -> void;
	static auto SetPropOn() -> void;
	static auto SetRightJustifyOff() -> void;
	static auto SetScale(float, float) -> void;
	CFont() {}
};

struct CGame {
	union {
		char _size[0x1];
	};
	static eLevelName &currLevel;
	static bool &nastyGame;
	static bool &noProstitutes;
	static bool &playingIntro;
	CGame() {}
};

struct CGameLogic {
	union {
		char _size[0x1];
	};
	static auto RestorePlayerStuffDuringResurrection(CPlayerPed *, CVector, float) -> void;
	CGameLogic() {}
};

struct CGarage {
	union {
		char _size[0x8C];
		struct { uint8 m_eGarageType; };
		struct { uint8 m_nType; };
		struct { char _p3[0x1]; uint8 m_eGarageState; };
		struct { char _p4[0x1]; uint8 m_nState; };
		struct { char _p5[0x8]; int32 m_nTargetModelIndex; };
		struct { char _p6[0x8]; int32 m_nVehicleModelIndex; };
		struct { char _p7[0xC]; CObject *m_pDoor1; };
		struct { char _p8[0xC]; CObject *m_pDoorOne; };
		struct { char _p9[0x19]; bool m_bRotatedDoor; };
		struct { char _p10[0x19]; bool m_bDoorSwingOpen; };
		struct { char _p11[0x1A]; bool m_bCameraFollowsPlayer; };
		struct { char _p12[0x1C]; float m_fX1; };
		struct { char _p13[0x1C]; float m_fLeftCoord; };
		struct { char _p14[0x20]; float m_fX2; };
		struct { char _p15[0x20]; float m_fRightCoord; };
		struct { char _p16[0x24]; float m_fY1; };
		struct { char _p17[0x24]; float m_fFrontCoord; };
		struct { char _p18[0x28]; float m_fY2; };
		struct { char _p19[0x28]; float m_fBackCoord; };
		struct { char _p20[0x2C]; float m_fZ1; };
		struct { char _p21[0x2C]; float m_fUpCoord; };
		struct { char _p22[0x30]; float m_fZ2; };
		struct { char _p23[0x30]; float m_fDownCoord; };
		struct { char _p24[0x34]; float m_fDoorPos; };
		struct { char _p25[0x34]; float m_fDoorCurrentAngle; };
		struct { char _p26[0x38]; float m_fDoorHeight; };
		struct { char _p27[0x38]; float m_fDoorOpenAngle; };
		struct { char _p28[0x4C]; float m_fDoor1Z; };
		struct { char _p29[0x4C]; float m_fDoorOnePosnZ; };
		struct { char _p30[0x5C]; CVehicle *m_pTarget; };
		struct { char _p31[0x5C]; CVehicle *m_pTargetCar; };
	};
	auto GetGarageCenterX() -> float;
	auto GetGarageCenterY() -> float;
	auto IsAnyOtherCarTouchingGarage(CVehicle *) -> bool;
	auto IsEntityEntirelyInside3D(CEntity *, float) -> bool;
	auto IsEntityEntirelyOutside(CEntity *, float) -> bool;
	auto IsUsed() -> bool;
	auto UpdateCamera() -> void;
	auto UpdateCrusherAngle() -> void;
	auto UpdateDoorsHeight() -> void;
	CGarage() {}
};

struct CGarages {
	union {
		char _size[0x1];
	};
	static unsigned int &NumGarages;
	static CGarage (&aGarages)[32];
	static bool &bCamShouldBeOutisde;
	static auto AddOne(CVector, CVector, unsigned char, unsigned int) -> int;
	static auto ChangeGarageType(short, unsigned char, unsigned int) -> void;
	static auto GivePlayerDetonator() -> void;
	static auto SetTargetCarForMissonGarage(int16, CVehicle *) -> void;
	static auto TriggerMessage(char *, short, unsigned short, short) -> void;
	CGarages() {}
};

struct CGeneral {
	union {
		char _size[0x1];
	};
	static auto GetATanOfXY(float, float) -> float;
	static auto GetRadianAngleBetweenPoints(float, float, float, float) -> float;
	static auto GetRandomNumber() -> uint16;
	static auto GetRandomNumberInRange(int, int) -> int;
	static auto GetRandomNumberInRange(float, float) -> float;
	static auto LimitRadianAngle(float) -> float;
	static auto faststrcmp(const char *, const char *) -> bool;
	static auto faststricmp(const char *, const char *) -> bool;
	CGeneral() {}
};

struct CGlass {
	union {
		char _size[0x1];
	};
	static auto WasGlassHitByBullet(CEntity *, CVector) -> void;
	static auto WindowRespondsToCollision(CEntity *, float, CVector, CVector, bool) -> void;
	CGlass() {}
};

struct CHeli : CVehicle {
	union {
		char _size[0xB4];
		struct { char _p1[0x20]; char m_heliStatus; };
		struct { char _p2[0x20]; char m_nHeliStatus; };
		struct { char _p3[0x80]; unsigned int m_nBulletDamage; };
	};
	static CHeli *(&pHelis)[4];
	CHeli(int32, uint8);
	static auto TestBulletCollision(CVector *, CVector *, CVector *, int) -> bool;
	static auto TestRocketCollision(CVector *) -> bool;
	CHeli() {}
};

struct CHud {
	union {
		char _size[0x1];
	};
	static wchar (&m_BigMessage)[6][128];
	static uint8 &m_HelpFor;
	static wchar (&m_HelpMessage)[256];
	static bool &m_HelpMessageQuick;
	static wchar (&m_HelpMessageRaw)[256];
	static uint32 &m_HelpSeq;
	static int16 &m_ItemToFlash;
	static auto SetHelpMessage(wchar *, bool) -> void;
	CHud() {}
};

struct CKeyboardState {
	union {
		char _size[0x270];
		struct { short F[12]; };
		struct { short FKeys[12]; };
		struct { char _p3[0x18]; short VK_KEYS[256]; };
		struct { char _p4[0x18]; short standardKeys[256]; };
		struct { char _p5[0x218]; short ESC; };
		struct { char _p6[0x218]; short esc; };
		struct { char _p7[0x22A]; short LEFT; };
		struct { char _p8[0x22A]; short left; };
		struct { char _p9[0x22C]; short RIGHT; };
		struct { char _p10[0x22C]; short right; };
		struct { char _p11[0x23C]; short ENTER; };
		struct { char _p12[0x23C]; short enter; };
		struct { char _p13[0x254]; short BACKSP; };
		struct { char _p14[0x254]; short back; };
		struct { char _p15[0x25A]; short EXTENTER; };
		struct { char _p16[0x25A]; short extenter; };
		struct { char _p17[0x25C]; short LSHIFT; };
		struct { char _p18[0x25C]; short lshift; };
		struct { char _p19[0x25E]; short RSHIFT; };
		struct { char _p20[0x25E]; short rshift; };
		struct { char _p21[0x262]; short LCTRL; };
		struct { char _p22[0x262]; short lctrl; };
		struct { char _p23[0x264]; short RCTRL; };
		struct { char _p24[0x264]; short rctrl; };
	};
	CKeyboardState() {}
};

struct CMenuManager {
	enum {  };
	ASI_MEMBERS_CMenuManager
	union {
		char _size[0x564];
		struct { char _p1[0x111]; bool m_bMenuActive; };
		struct { char _p2[0x548]; int m_nCurrScreen; };
		struct { char _p3[0x548]; int m_nCurrentMenuPage; };
		struct { char _p4[0x54C]; int m_nCurrOption; };
		struct { char _p5[0x54C]; int m_nCurrentMenuEntry; };
		struct { char _p6[0x55C]; int m_nCurrSaveSlot; };
		struct { char _p7[0x55C]; int m_nCurrentSaveSlot; };
	};
	static int8 &m_PrefsFrameLimiter;
	static float &m_PrefsLOD;
	static int8 &m_PrefsUseWideScreen;
	auto DoSettingsBeforeStartingAGame() -> void;
	static auto RequestFrontEndStartUp() -> void;
	CMenuManager() {}
};

struct CMessages {
	union {
		char _size[0x1];
	};
	static tBigMessage (&BIGMessages)[6];
	static tMessage (&BriefMessages)[8];
	static auto AddBigMessage(wchar *, uint32, uint16) -> void;
	static auto AddBigMessageWithNumber(wchar *, uint32, uint16, int32, int32, int32, int32, int32, int32) -> void;
	static auto AddMessage(wchar *, uint32, uint16) -> void;
	static auto AddMessageJumpQ(wchar *, uint32, uint16) -> void;
	static auto AddMessageWithNumber(wchar *, uint32, uint16, int32, int32, int32, int32, int32, int32) -> void;
	static auto AddMessageWithString(wchar *, uint32, uint16, wchar *) -> void;
	static auto ClearSmallMessagesOnly() -> void;
	static auto ClearThisBigPrint(wchar *) -> void;
	static auto WideStringCopy(wchar *, const wchar *, unsigned short) -> int;
	CMessages() {}
};

struct CMissionCleanup {
	union {
		char _size[0x194];
	};
	auto Init() -> void;
	auto Process() -> void;
	CMissionCleanup(const CMissionCleanup &o) { memcpy((void *)this, &o, sizeof(*this)); }
	CMissionCleanup &operator=(const CMissionCleanup &o) { memcpy((void *)this, &o, sizeof(*this)); return *this; }
	CMissionCleanup() {}
};

struct CModelInfo {
	union {
		char _size[0x1];
	};
	static CBaseModelInfo *(&ms_modelInfoPtrs)[5500];
	static auto AddPedModel(int) -> CPedModelInfo *;
	static auto GetModelInfo(const char *, int *) -> CBaseModelInfo *;
	static auto GetModelInfo(int) -> CBaseModelInfo *;
	static auto IsBoatModel(int) -> bool;
	CModelInfo() {}
};

struct CMouseControllerState {
	union {
		char _size[0x10];
		struct { bool LMB; };
		struct { bool lmb; };
		struct { char _p3[0x3]; bool WHEELUP; };
		struct { char _p4[0x3]; bool wheelUp; };
		struct { char _p5[0x4]; bool WHEELDN; };
		struct { char _p6[0x4]; bool wheelDown; };
		struct { char _p7[0x8]; float x; };
	};
	CMouseControllerState() {}
};

struct COnscreenTimerEntry {
	union {
		char _size[0x74];
		struct { unsigned int m_nTimerOffset; };
		struct { char _p2[0x4]; unsigned int m_nCounterOffset; };
		struct { char _p3[0x8]; char m_aTimerText[10]; };
		struct { char _p4[0x8]; char m_szTimerTextKey[10]; };
		struct { char _p5[0x12]; char m_aCounterText[10]; };
		struct { char _p6[0x12]; char m_szCounterTextKey[10]; };
		struct { char _p7[0x1C]; unsigned short m_nType; };
	};
	COnscreenTimerEntry() {}
};

struct COnscreenTimer {
	union {
		char _size[0x78];
		struct { COnscreenTimerEntry m_sEntries[1]; };
		struct { char _p2[0x75]; bool m_bDisabled; };
	};
	auto AddClock(unsigned int, char *) -> void;
	auto AddCounter(unsigned int, unsigned short, char *) -> void;
	auto Init() -> void;
	auto Process() -> void;
	COnscreenTimer(const COnscreenTimer &o) { memcpy((void *)this, &o, sizeof(*this)); }
	COnscreenTimer &operator=(const COnscreenTimer &o) { memcpy((void *)this, &o, sizeof(*this)); return *this; }
	COnscreenTimer() {}
};

struct CPacManPickups {
	union {
		char _size[0x1];
	};
	static auto GenerateOnePMPickUp(CVector) -> void;
	static auto QueryPowerPillsEatenInRace() -> int;
	static auto ResetPowerPillsEatenInRace() -> void;
	CPacManPickups() {}
};

struct CPad {
	ASI_MEMBERS_CPad
	union {
		char _size[0xFC];
		struct { CControllerState NewState; };
		struct { char _p2[0x2A]; CControllerState OldState; };
		struct { char _p3[0xD4]; short Mode; };
		struct { char _p4[0xD9]; bool bHornHistory[5]; };
		struct { char _p5[0xDE]; unsigned char iCurrHornHistory; };
		struct { char _p6[0xDF]; unsigned char DisablePlayerControls; };
		struct { char _p7[0xE0]; char bApplyBrakes; };
	};
	static CKeyboardState &NewKeyState;
	static CMouseControllerState &NewMouseControllerState;
	static CKeyboardState &OldKeyState;
	auto AddToPCCheatString(char) -> void;
	auto ArePlayerControlsDisabled() -> bool;
	static auto CoopReplayCheat(const char *, bool) -> void;
	auto GetAccelerate() -> short;
	auto GetBrake() -> short;
	auto GetCarGunFired() -> bool;
	auto GetCarGunLeftRight() -> short;
	auto GetCarGunUpDown() -> short;
	auto GetExitVehicle() -> bool;
	auto GetFJustDown(int32) -> bool;
	auto GetHorn() -> bool;
	static auto GetPad(int) -> CPad *;
	auto GetTarget() -> bool;
	auto IsPlayerControlsDisabledBy(uint8) -> bool;
	auto SetDisablePlayerControls(uint8) -> void;
	auto SetEnablePlayerControls(uint8) -> void;
	auto StartShake(short, unsigned char) -> void;
	CPad() {}
};

struct CPager {
	union {
		char _size[0x164];
	};
	auto AddMessage(wchar *, uint16, uint16, uint16) -> void;
	auto AddMessageWithNumber(wchar *, int32, int32, int32, int32, int32, int32, uint16, uint16, uint16) -> void;
	CPager() {}
};

struct CParticle {
	union {
		char _size[0x68];
	};
	static auto AddParticle(tParticleType, const CVector &, const CVector &, CEntity *, float, int, int, int, int) -> CParticle *;
	CParticle() {}
};

struct CParticleObject : CPlaceable {
	union {
		char _size[0x3C];
		struct { char _p1[0xC]; unsigned int m_nRemoveTimer; };
		struct { char _p2[0x10]; eParticleObjectType m_Type; };
		struct { char _p3[0x10]; eParticleObjectType m_eType; };
		struct { char _p4[0x1C]; unsigned short m_nState; };
		struct { char _p5[0x20]; CVector m_vecTarget; };
		struct { char _p6[0x30]; float m_fSize; };
		struct { char _p7[0x34]; CRGBA m_Color; };
		struct { char _p8[0x34]; CRGBA m_color; };
		struct { char _p9[0x38]; unsigned char m_bRemove; };
	};
	static auto AddObject(unsigned short, const CVector &, const CVector &, float, unsigned int, const RwRGBA &, unsigned char) -> CParticleObject *;
	static auto AddObject(unsigned short, const CVector &, unsigned char) -> CParticleObject *;
	auto RemoveObject() -> void;
	CParticleObject() {}
};

struct CPathNode {
	union {
		char _size[0x20];
		struct { CVector pos; };
		struct { CVector m_vecPos; };
		struct { char _p3[0x18]; short firstLink; };
		struct { char _p4[0x18]; short m_nFirstLink; };
		struct { char _p5[0x1A]; unsigned char numLinks; };
		struct { char _p6[0x1A]; unsigned char m_nNumLinks; };
	};
	auto GetPosition() -> CVector &;
	auto GetX() -> float;
	auto GetY() -> float;
	auto GetZ() -> float;
	CPathNode() {}
};

struct CPathFind {
	union {
		char _size[0x49BF4];
		struct { CPathNode m_pathNodes[4930]; };
		struct { CPathNode m_aPathNodes[4930]; };
		struct { char _p3[0x3434A]; short m_connections[10260]; };
		struct { char _p4[0x3434A]; short m_anConnections[10260]; };
		struct { char _p5[0x45BD8]; int m_numPathNodes; };
		struct { char _p6[0x45BD8]; int m_nNumPathNodes; };
		struct { char _p7[0x45BDC]; int m_numCarPathNodes; };
		struct { char _p8[0x45BDC]; int m_nNumCarPathNodes; };
	};
	auto ConnectedNode(int) -> uint16;
	auto FindNodeClosestToCoors(CVector, uint8, float, bool = false, bool = false) -> int32;
	auto FindNodeOrientationForCarPlacement(unsigned int) -> float;
	CPathFind() {}
};

struct CPedModelInfo : CClumpModelInfo {
	union {
		char _size[0x14];
		struct { unsigned int m_animGroup; };
		struct { unsigned int m_nAnimGroupId; };
		struct { char _p3[0x4]; ePedType m_pedType; };
		struct { char _p4[0x4]; ePedType m_nPedType; };
		struct { char _p5[0x8]; ePedStats m_pedStatType; };
		struct { char _p6[0x8]; ePedStats m_nPedStatType; };
		struct { char _p7[0xC]; unsigned int m_carsCanDrive; };
		struct { char _p8[0xC]; unsigned int m_nCarsCanDriveMask; };
	};
	CPedModelInfo() {}
};

struct CPedStats {
	union {
		char _size[0x34];
		struct { char _p1[0x30]; int16 m_flags; };
	};
	CPedStats() {}
};

struct CPedType {
	union {
		char _size[0x20];
		struct { uint32 m_flag; };
		struct { uint32 m_Type; };
	};
	static CPedType *(&ms_apPedType)[23];
	static auto GetFlag(int) -> uint32;
	CPedType() {}
};

struct CPhone {
	union {
		char _size[0x34];
		struct { CVector m_vecPos; };
		struct { char _p2[0x28]; CBuilding *m_pEntity; };
		struct { char _p3[0x2C]; PhoneState m_nState; };
		struct { char _p4[0x30]; bool m_visibleToCam; };
		struct { char _p5[0x30]; bool m_bVisibleToCam; };
	};
	CPhone(const CPhone &o) { memcpy((void *)this, &o, sizeof(*this)); }
	CPhone &operator=(const CPhone &o) { memcpy((void *)this, &o, sizeof(*this)); return *this; }
	CPhone() {}
};

struct CPhoneInfo {
	union {
		char _size[0xA30];
		struct { int m_nMax; };
		struct { char _p2[0x4]; int m_nScriptPhonesMax; };
		struct { char _p3[0x8]; CPhone m_aPhones[50]; };
	};
	static bool &bDisplayingPhoneMessage;
	static bool &bPickingUpPhone;
	auto GrabPhone(float, float) -> int;
	auto SetPhoneMessage_Repeatedly(int, wchar *, wchar *, wchar *, wchar *, wchar *, wchar *) -> void;
	CPhoneInfo() {}
};

struct CPickup {
	union {
		char _size[0x1C];
		struct { unsigned char m_eType; };
		struct { unsigned char m_nPickupType; };
		struct { char _p3[0x1]; bool m_bRemoved; };
		struct { char _p4[0x2]; unsigned short m_nQuantity; };
		struct { char _p5[0x4]; CObject *m_pObject; };
		struct { char _p6[0x8]; unsigned int m_nTimer; };
		struct { char _p7[0xC]; int16 m_eModelIndex; };
		struct { char _p8[0xC]; int16 m_nModelIndex; };
		struct { char _p9[0xE]; unsigned short m_nIndex; };
		struct { char _p10[0xE]; unsigned short m_nReferenceIndex; };
		struct { char _p11[0x10]; CVector m_vecPos; };
	};
	CPickup() {}
};

struct CPickups {
	union {
		char _size[0x1];
	};
	static CPickup (&aPickUps)[336];
	static auto AddToCollectedPickupsArray(int) -> void;
	static auto GenerateNewOne(CVector, unsigned int, unsigned char, unsigned int) -> int;
	static auto GivePlayerGoodiesWithPickUpMI(unsigned short, int) -> bool;
	static auto ModelForWeapon(eWeaponType) -> int;
	static auto RemovePickUp(int) -> void;
	static auto WeaponForModel(int) -> eWeaponType;
	CPickups() {}
};

struct CPlane : CVehicle {
	union {
		char _size[0x14];
		struct { char _p1[0x12]; bool m_bIsDropOffCesna; };
	};
	static auto CoopApply(const int32 *) -> void;
	static auto CoopState(int32 *) -> void;
	static auto CreateIncomingCesna() -> void;
	static auto FindDrugPlaneCoordinates() -> CVector;
	static auto TestRocketCollision(CVector *) -> bool;
	CPlane() {}
};

struct CPlayerInfo {
	union {
		char _size[0x13C];
		struct { CPlayerPed *m_pPed; };
		struct { char _p2[0x4]; CVehicle *m_pRemoteVehicle; };
		struct { char _p3[0xAC]; int m_nMoney; };
		struct { char _p4[0xB0]; int m_nVisibleMoney; };
		struct { char _p5[0xB0]; int m_nDisplayMoney; };
		struct { char _p6[0xB4]; int m_nCollectedPackages; };
		struct { char _p7[0xB4]; int m_nCollectablesCollected; };
		struct { char _p8[0xB8]; int m_nTotalPackages; };
		struct { char _p9[0xB8]; int m_nCollectablesTotal; };
		struct { char _p10[0xD8]; int8 m_WBState; };
		struct { char _p11[0xD8]; int8 m_nPlayerState; };
		struct { char _p12[0xE0]; bool m_bInRemoteMode; };
		struct { char _p13[0xE0]; bool m_bFadeAfterRemoteVehicleExplosion; };
		struct { char _p14[0x114]; bool m_bInfiniteSprint; };
		struct { char _p15[0x116]; bool m_bGetOutOfJailFree; };
		struct { char _p16[0x117]; bool m_bGetOutOfHospitalFree; };
	};
	auto BlowUpRCBuggy() -> void;
	auto GetPos() -> const CVector &;
	auto MakePlayerSafe(bool) -> void;
	auto PlayerFailedCriticalMission() -> void;
	CPlayerInfo() {}
};

struct CPlayerPed : CPed {
	union {
		char _size[0xB4];
		struct { CWanted *m_pWanted; };
		struct { char _p2[0x4]; CCopPed *m_pArrestingCop; };
		struct { char _p3[0x8]; float m_fMoveSpeed; };
		struct { char _p4[0x18]; int8 m_nSelectedWepSlot; };
		struct { char _p5[0x20]; unsigned int m_nHitAnimDelayTimer; };
		struct { char _p6[0x24]; float m_fAttackButtonCounter; };
		struct { char _p7[0x28]; bool m_bHaveTargetSelected; };
		struct { char _p8[0x40]; bool m_bAdrenalineActive; };
		struct { char _p9[0x44]; unsigned int m_nAdrenalineTime; };
		struct { char _p10[0x48]; bool m_bCanBeDamaged; };
		struct { char _p11[0xB0]; float m_fFPSMoveHeading; };
	};
	CPlayerPed();
	auto ClearAdrenaline() -> void;
	auto MakeChangesForNewWeapon(char) -> void;
	auto SetWantedLevel(int) -> void;
	auto SetWantedLevelNoDrop(int) -> void;
};

struct CPointLights {
	union {
		char _size[0x1];
	};
	static auto AddLight(unsigned char, CVector, CVector, float, float, float, float, unsigned char, bool) -> void;
	CPointLights() {}
};

struct CPools {
	union {
		char _size[0x1];
	};
	static CPool<cAudioScriptObject> *&ms_pAudioScriptObjectPool;
	static CDummyPool *&ms_pDummyPool;
	static CPool<CEntryInfoNode> *&ms_pEntryInfoNodePool;
	static CPool<CPed, CPlayerPed> *&ms_pPedPool;
	static CPool<CPtrNode> *&ms_pPtrNodePool;
	static CPool<CTreadable> *&ms_pTreadablePool;
	static auto GetAudioScriptObjectPool() -> CAudioScriptObjectPool *;
	static auto GetBuildingPool() -> CPool<CBuilding> *;
	static auto GetDummyPool() -> CDummyPool *;
	static auto GetEntryInfoNodePool() -> CEntryInfoNodePool *;
	static auto GetObject(int) -> CObject *;
	static auto GetObjectPool() -> CObjectPool *;
	static auto GetObjectRef(CObject *) -> int;
	static auto GetPed(int) -> CPed *;
	static auto GetPedPool() -> CPedPool *;
	static auto GetPedRef(CPed *) -> int;
	static auto GetPtrNodePool() -> CCPtrNodePool *;
	static auto GetTreadablePool() -> CTreadablePool *;
	static auto GetVehicle(int) -> CVehicle *;
	static auto GetVehiclePool() -> CPool<CVehicle, CAutomobile> *;
	static auto GetVehicleRef(CVehicle *) -> int;
	CPools() {}
};

struct CPopulation {
	union {
		char _size[0x1];
	};
	static unsigned int &ms_nNumCop;
	static unsigned int &ms_nTotalMissionPeds;
	static auto AddPed(ePedType, unsigned int, const CVector &) -> CPed *;
	static auto RemovePed(CPed *) -> void;
	CPopulation() {}
};

struct CProjectile : CObject {
	CProjectile() {}
};

struct CProjectileInfo {
	union {
		char _size[0x1C];
		struct { eWeaponType m_eWeaponType; };
		struct { eWeaponType m_nWeaponType; };
		struct { char _p3[0x4]; CEntity *m_pSource; };
		struct { char _p4[0x4]; CEntity *m_pCreator; };
		struct { char _p5[0xC]; bool m_bInUse; };
		struct { char _p6[0xC]; bool m_bActive; };
	};
	static CProjectile *(&ms_apProjectile)[32];
	static auto AddProjectile(CEntity *, eWeaponType, CVector, float) -> bool;
	static auto GetProjectileInfo(int) -> CProjectileInfo *;
	static auto IsProjectileInRange(float, float, float, float, float, float, bool) -> bool;
	CProjectileInfo() {}
};

struct CPtrList {
	union {
		char _size[0x4];
	};
	CPtrList() {}
};

struct CPtrNode {
	union {
		char _size[0xC];
	};
	CPtrNode() {}
};

struct CRadar {
	union {
		char _size[0x1];
	};
	static CSprite2d &CentreSprite;
	static sRadarTrace (&ms_RadarTrace)[32];
	static auto ChangeBlipBrightness(int, int) -> void;
	static auto ChangeBlipColour(int, unsigned int) -> void;
	static auto ChangeBlipScale(int, int) -> void;
	static auto ClearBlip(int) -> void;
	static auto GetActualBlipArrayIndex(int) -> int;
	static auto LimitRadarPoint(CVector2D &) -> float;
	static auto SetCoordBlip(eBlipType, CVector, unsigned int, eBlipDisplay) -> int;
	static auto SetEntityBlip(eBlipType, int32, int32, eBlipDisplay) -> int32;
	static auto TransformRadarPointToScreenSpace(CVector2D &, const CVector2D &) -> void;
	static auto TransformRealWorldPointToRadarSpace(CVector2D &, const CVector2D &) -> void;
	CRadar() {}
};

struct CReference {
	union {
		char _size[0x8];
		struct { CReference *next; };
		struct { CReference *m_pNext; };
		struct { char _p3[0x4]; CEntity **pentity; };
		struct { char _p4[0x4]; CEntity **m_ppEntity; };
	};
	CReference() {}
};

struct CReferences {
	union {
		char _size[0x1];
	};
	static CReference *&pEmptyList;
	CReferences() {}
};

struct CRemote {
	union {
		char _size[0x1];
	};
	static auto GivePlayerRemoteControlledCar(float, float, float, float, unsigned short) -> void;
	static auto MakeRemoteCar(float, float, float, float, uint16) -> CAutomobile *;
	static auto PutPlayerInRemoteCar(CAutomobile *) -> void;
	static auto TakeRemoteControlledCarFromPlayer() -> void;
	CRemote() {}
};

struct CRenderer {
	union {
		char _size[0x1];
	};
	static float &ms_lodDistScale;
	CRenderer() {}
};

struct CRestart {
	union {
		char _size[0x1];
	};
	static float (&HospitalRestartHeadings)[8];
	static CVector (&HospitalRestartPoints)[8];
	static unsigned short &NumberOfHospitalRestarts;
	static unsigned short &NumberOfPoliceRestarts;
	static unsigned char &OverrideHospitalLevel;
	static unsigned char &OverridePoliceStationLevel;
	static float (&PoliceRestartHeadings)[8];
	static CVector (&PoliceRestartPoints)[8];
	static auto CancelOverrideRestart() -> void;
	static auto OverrideNextRestart(const CVector &, float) -> void;
	CRestart() {}
};

struct CRubbish {
	union {
		char _size[0x1];
	};
	static auto SetVisibility(bool) -> void;
	CRubbish() {}
};

struct CRunningScript {
	CoopScriptState &Asi_m_coop() const;
	union {
		char _size[0x88];
		struct { CRunningScript *next; };
		struct { CRunningScript *m_pNext; };
		struct { char _p3[0x8]; char m_abScriptName[8]; };
		struct { char _p4[0x8]; char m_szName[8]; };
		struct { char _p5[0x10]; unsigned int m_nIp; };
		struct { char _p6[0x30]; int32 m_anLocalVariables[18]; };
		struct { char _p7[0x78]; bool m_bCondResult; };
		struct { char _p8[0x79]; bool m_bIsMissionScript; };
		struct { char _p9[0x79]; bool m_bUseMissionCleanup; };
		struct { char _p10[0x7C]; uint32 m_nWakeTime; };
		struct { char _p11[0x80]; unsigned short m_nAndOrState; };
		struct { char _p12[0x80]; unsigned short m_nLogicalOp; };
		struct { char _p13[0x82]; bool m_bNotFlag; };
		struct { char _p14[0x85]; bool m_bMissionFlag; };
		struct { char _p15[0x85]; bool m_bIsMission; };
	};
	auto AddScriptToList(CRunningScript **) -> void;
	CRunningScript();
	auto CollectParameters(unsigned int *, short) -> void;
	auto GetNext() const -> CRunningScript *;
	auto ProcessOneCommand() -> char;
	auto ProcessOneCommandInner() -> int8;
	auto RemoveScriptFromList(CRunningScript **) -> void;
};

struct CShadows {
	union {
		char _size[0x1];
	};
	static auto StoreShadowToBeRendered(unsigned char, CVector *, float, float, float, float, short, unsigned char, unsigned char, unsigned char) -> void;
	CShadows() {}
};

struct CShotInfo {
	union {
		char _size[0x2C];
	};
	static auto AddShot(CEntity *, eWeaponType, CVector, CVector) -> bool;
	CShotInfo() {}
};

struct CSpecialParticleStuff {
	union {
		char _size[0x1];
	};
	static auto UpdateBoatFoamAnimation(CMatrix *) -> void;
	CSpecialParticleStuff() {}
};

struct CSprite2d {
	union {
		char _size[0x4];
	};
	auto Delete() -> void;
	auto Draw(float, float, float, float, float, float, float, float, const CRGBA &) -> void;
	static auto Draw2DPolygon(float, float, float, float, float, float, float, float, const CRGBA &) -> void;
	static auto DrawRect(const CRect &, const CRGBA &) -> void;
	auto SetTexture(char *) -> void;
	CSprite2d() {}
};

struct CStats {
	enum { TOTAL_FASTEST_TIMES = 16, TOTAL_HIGHEST_SCORES = 16 };
	union {
		char _size[0x1];
	};
	static int &BestStuntJump;
	static int32 &BestTimeBombDefusal;
	static int &CommercialPassed;
	static int &CriminalsCaught;
	static int &DaysPassed;
	static int &ElBurroTime;
	static int (&FastestTimes)[16];
	static int &FiresExtinguished;
	static int &HeadsPopped;
	static int &HighestLevelAmbulanceMission;
	static int (&HighestScores)[16];
	static int &IndustrialPassed;
	static char (&LastMissionPassedName)[8];
	static int &LivesSavedWithAmbulance;
	static int &LongestFlightInDodo;
	static float &MaximumJumpDistance;
	static int &MaximumJumpFlips;
	static float &MaximumJumpHeight;
	static int &MaximumJumpSpins;
	static int &MissionsGiven;
	static int &MissionsPassed;
	static int &MoneyMadeWithTaxi;
	static int &NumberKillFrenziesPassed;
	static int &NumberOfUniqueJumpsFound;
	static int &PassengersDroppedOffWithTaxi;
	static int (&PedsKilledOfThisType)[23];
	static int &PeopleKilledByPlayer;
	static float &ProgressMade;
	static int &Record4x4Mayhem;
	static int &Record4x4One;
	static int &Record4x4Three;
	static int &Record4x4Two;
	static int &SuburbanPassed;
	static int &TimeTakenDefuseMission;
	static int &TotalNumberKillFrenzies;
	static int &TotalNumberMissions;
	static int &TotalNumberOfUniqueJumps;
	static float &TotalProgressInGame;
	static auto LoadStats(unsigned char *, unsigned int) -> void;
	static auto SaveStats(unsigned char *, unsigned int *) -> void;
	CStats() {}
};

struct CStoredCollPoly {
	union {
		char _size[0x28];
	};
	CStoredCollPoly() {}
};

struct CStreaming {
	union {
		char _size[0x1];
	};
	static unsigned int &ms_memoryAvailable;
	static unsigned int &ms_memoryUsed;
	static CDirectory *&ms_pExtraObjectsDir;
	static unsigned int &ms_streamingBufferSize;
	static auto HasModelLoaded(int32) -> bool;
	static auto Info(int32) -> CStreamingInfo &;
	static auto LoadAllRequestedModels(bool) -> void;
	static auto LoadScene(const CVector &) -> void;
	static auto RemoveUnusedBigBuildings(eLevelName) -> void;
	static auto RemoveUnusedBuildings(eLevelName) -> void;
	static auto RequestIslands(eLevelName) -> void;
	static auto RequestModel(int, int) -> void;
	static auto RequestSpecialChar(int, const char *, int) -> void;
	static auto RequestSpecialModel(int, const char *, int) -> void;
	static auto SetMissionDoesntRequireSpecialChar(int) -> void;
	CStreaming() {}
};

struct CStreamingInfo {
	union {
		char _size[0x14];
		struct { char _p1[0xC]; unsigned int cdPosn; };
		struct { char _p2[0xC]; unsigned int m_nCdPosn; };
		struct { char _p3[0x10]; unsigned int cdSize; };
		struct { char _p4[0x10]; unsigned int m_nCdSize; };
		struct { char _p5[0x8]; unsigned char m_loadState; };
		struct { char _p6[0x8]; unsigned char m_nLoadState; };
	};
	auto GetCdPosnAndSize(unsigned int &, unsigned int &) -> bool;
	auto SetCdPosnAndSize(unsigned int, unsigned int) -> void;
	CStreamingInfo() {}
};

struct CText {
	union {
		char _size[0x14];
	};
	auto Get(const char *) -> wchar *;
	CText() {}
};

struct tBuildingSwap {
	union {
		char _size[0xC];
		struct { CBuilding * m_pBuilding; };
		struct { char _p2[0x4]; int32 m_nNewModel; };
		struct { char _p3[0x8]; int32 m_nOldModel; };
	};
	tBuildingSwap() {}
};

struct script_sphere_struct {
	union {
		char _size[0x18];
		struct { bool m_bInUse; };
		struct { char _p2[0x8]; CVector m_vecCenter; };
		struct { char _p3[0x14]; float m_fRadius; };
	};
	script_sphere_struct() {}
};

struct CTheScripts {
	union {
		char _size[0x1];
	};
	static tBuildingSwap (&BuildingSwapArray)[25];
	static unsigned char &FailCurrentMission;
	static intro_script_rectangle (&IntroRectangles)[16];
	static intro_text_line (&IntroTextLines)[2];
	static CEntity * (&InvisibilitySettingArray)[20];
	static CMissionCleanup &MissionCleanUp;
	static int32 (&MultiScriptArray)[120];
	static unsigned short &NumberOfIntroRectanglesThisFrame;
	static unsigned int &OnAMissionFlag;
	static unsigned char (&ScriptSpace)[163840];
	static script_sphere_struct (&ScriptSphereArray)[16];
	static CSprite2d (&ScriptSprites)[16];
	static bool &bAlreadyRunningAMissionScript;
	static CRunningScript *&pActiveScripts;
	static CRunningScript *&pIdleScripts;
	static auto AddScriptSphere(int32, CVector, float) -> int32;
	static auto AddToBuildingSwapArray(CBuilding *, int32, int32) -> void;
	static auto AddToInvisibilitySwapArray(CEntity *, bool) -> void;
	static auto ClearSpaceForMissionEntity(const CVector &, CEntity *) -> void;
	static auto DrawScriptSpheres() -> void;
	static auto GetPointerToScriptVariable(int32) -> int32 *;
	static auto GetSizeOfVariableSpace() -> int32;
	static auto HighlightImportantArea(uint32, float, float, float, float, float) -> void;
	static auto IsPlayerOnAMission() -> bool;
	static auto IsPlayerStopped(CPlayerInfo *) -> bool;
	static auto Read2BytesFromScript(uint32 *) -> int16;
	static auto Read4BytesFromScript(uint32 *) -> int32;
	static auto RemoveScriptSphere(int32) -> void;
	static auto StartNewScript(uint32) -> CRunningScript *;
	CTheScripts() {}
};

struct CTheZones {
	union {
		char _size[0x1];
	};
	static eLevelName &m_CurrLevel;
	static auto FindSmallestZonePositionType(const CVector *, eZoneType) -> CZone *;
	static auto FindZoneForPoint(const CVector &) -> eLevelName;
	static auto GetLevelFromPosition(const CVector *) -> eLevelName;
	CTheZones() {}
};

struct CTimeCycle {
	union {
		char _size[0x1];
	};
	static int &m_nCurrentSkyTopBlue;
	static int &m_nCurrentSkyTopGreen;
	static int &m_nCurrentSkyTopRed;
	static auto GetSkyTopBlue() -> int32;
	static auto GetSkyTopGreen() -> int32;
	static auto GetSkyTopRed() -> int32;
	CTimeCycle() {}
};

struct CTimer {
	union {
		char _size[0x1];
	};
	static unsigned int &m_FrameCounter;
	static int &m_snTimeInMilliseconds;
	static float &ms_fTimeScale;
	static float &ms_fTimeStep;
	static auto GetFrameCounter() -> const uint32 &;
	static auto GetTimeInMilliseconds() -> const uint32 &;
	static auto GetTimeScale() -> const float &;
	static auto GetTimeStep() -> const float &;
	static auto Resume() -> void;
	static auto SetTimeScale(float) -> void;
	static auto Stop() -> void;
	static auto Suspend() -> void;
	static auto StartUserPause() -> void;
	static auto EndUserPause() -> void;
	static auto Update() -> void;
	CTimer() {}
};

struct CTrafficLights {
	union {
		char _size[0x1];
	};
	static auto LightForCars1() -> unsigned char;
	static auto LightForCars2() -> unsigned char;
	static auto LightForPeds() -> unsigned char;
	CTrafficLights() {}
};

struct CTrainDoor {
	union {
		char _size[0x18];
	};
	auto IsFullyOpen() -> bool;
	CTrainDoor() {}
};

struct CTrain : CVehicle {
	union {
		char _size[0x5C];
		struct { char _p1[0x20]; CTrainDoor Doors[2]; };
		struct { char _p2[0x20]; CTrainDoor m_aTrainDoors[2]; };
	};
	static CVector (&aStationCoors)[3];
	auto AddPassenger(CPed *) -> void;
	CTrain() {}
};

struct CTreadable : CBuilding {
	union {
		char _size[0x30];
	};
	CTreadable() {}
};

struct CTxdStore {
	union {
		char _size[0x1];
	};
	static CPool<TxdDef> *&ms_pTxdPool;
	static auto AddRef(int) -> void;
	static auto AddTxdSlot(const char *) -> int;
	static auto FindTxdSlot(const char *) -> int;
	static auto GetNumFreeSlots() -> int32;
	static auto LoadTxd(int, const char *) -> bool;
	static auto PopCurrentTxd() -> void;
	static auto PushCurrentTxd() -> void;
	static auto RemoveTxd(int) -> void;
	static auto SetCurrentTxd(int) -> void;
	CTxdStore() {}
};

struct CUserDisplay {
	union {
		char _size[0x1];
	};
	static COnscreenTimer &OnscnTimer;
	static CPager &Pager;
	CUserDisplay() {}
};

struct CVehicleModelInfo : CClumpModelInfo {
	union {
		char _size[0x1C4];
		struct { char _p1[0x24]; int32 m_vehicleType; };
		struct { char _p2[0x24]; int32 m_nVehicleType; };
		struct { char _p3[0x30]; int32 m_numDoors; };
		struct { char _p4[0x30]; int32 m_nNumDoors; };
		struct { char _p5[0x40]; CVector m_positions[10]; };
		struct { char _p6[0x40]; CVector m_vecDummyPos[10]; };
	};
	auto GetFrontSeatPosn() -> const CVector &;
	static auto GetMaximumNumberOfPassengersFromNumberOfDoors(int) -> int;
	static auto SetComponentsToUse(int8, int8) -> void;
	CVehicleModelInfo() {}
};

struct CVisibilityPlugins {
	union {
		char _size[0x1];
	};
	static auto GetClumpAlpha(RpClump *) -> int;
	static auto SetClumpAlpha(RpClump *, int) -> void;
	CVisibilityPlugins() {}
};

struct CWanted {
	union {
		char _size[0x204];
		struct { int m_nChaos; };
		struct { int m_nChaosLevel; };
		struct { char _p3[0xC]; float m_fCrimeSensitivity; };
		struct { char _p4[0xC]; float m_fMultiplier; };
		struct { char _p5[0x10]; unsigned char m_CurrentCops; };
		struct { char _p6[0x10]; unsigned char m_nCopsInPursuit; };
		struct { char _p7[0x14]; int16 m_RoadblockDensity; };
		struct { char _p8[0x14]; int16 m_nChanceOnRoadBlock; };
		struct { char _p9[0x16]; uint8 m_bIgnoredByCops : 1; };
		struct { char _p10[0x16]; uint8 : 1; uint8 m_bIgnoredByEveryone : 1; };
		struct { char _p11[0x16]; uint8 : 2; uint8 m_bSwatRequired : 1; };
		struct { char _p12[0x16]; uint8 : 3; uint8 m_bFbiRequired : 1; };
		struct { char _p13[0x16]; uint8 : 4; uint8 m_bArmyRequired : 1; };
		struct { char _p14[0x18]; int m_nWantedLevel; };
		struct { char _p15[0x1C]; CCrimeBeingQd m_aCrimes[16]; };
		struct { char _p16[0x1C]; CCrimeBeingQd m_aCrimesBeingQd[16]; };
		struct { char _p17[0x1DC]; CCopPed *m_pCops[10]; };
		struct { char _p18[0x1DC]; CCopPed *m_apCopsInPursuit[10]; };
	};
	static int &MaximumWantedLevel;
	static int &nMaximumWantedLevel;
	auto GetWantedLevel() -> int32;
	auto IsIgnored() -> bool;
	auto NumOfHelisRequired() -> int;
	auto RegisterCrime_Immediately(eCrimeType, const CVector &, unsigned int, bool) -> void;
	auto Reset() -> void;
	static auto SetMaximumWantedLevel(int) -> void;
	auto Update() -> void;
	CWanted() {}
};

struct CWaterCannon {
	enum { NUM_SEGMENTPOINTS = 16 };
	union {
		char _size[0x19C];
		struct { int m_nId; };
		struct { char _p2[0x18C]; bool m_abUsed[16]; };
	};
	CWaterCannon() {}
};

struct CWaterCannons {
	union {
		char _size[0x1];
	};
	static CWaterCannon (&aCannons)[3];
	static auto UpdateOne(unsigned int, CVector *, CVector *) -> void;
	CWaterCannons() {}
};

struct CWaterLevel {
	union {
		char _size[0x1];
	};
	static auto GetWaterLevelNoWaves(float, float, float, float *) -> bool;
	CWaterLevel() {}
};

struct CWeaponInfo {
	union {
		char _size[0x54];
		struct { eWeaponFire m_eWeaponFire; };
		struct { char _p2[0x10]; int32 m_nAmountofAmmunition; };
		struct { char _p3[0x28]; CVector m_vecFireOffset; };
		struct { char _p4[0x34]; AnimationId m_AnimToPlay; };
		struct { char _p5[0x34]; AnimationId m_nAnimToPlay; };
		struct { char _p6[0x4C]; int m_nModelId; };
	};
	static auto GetWeaponInfo(eWeaponType) -> CWeaponInfo *;
	CWeaponInfo() {}
};

struct CWeather {
	union {
		char _size[0x1];
	};
	static float &CloudCoverage;
	static float &Foggyness;
	static float &InterpolationValue;
	static bool &LightningBurst;
	static unsigned int &LightningDuration;
	static bool &LightningFlash;
	static unsigned int &LightningFlashLastChange;
	static unsigned int &LightningStart;
	static short &NewWeatherType;
	static short &OldWeatherType;
	static float &Rain;
	static float &WetRoads;
	static unsigned int &WhenToPlayLightningSound;
	static float &Wind;
	static bool &bScriptsForceRain;
	static auto ForceWeatherNow(short) -> void;
	CWeather() {}
};

struct CWorld {
	union {
		char _size[0x1];
	};
	static unsigned char &PlayerInFocus;
	static CPlayerInfo (&Players)[1];
	static bool &bProcessCutsceneOnly;
	static CPtrList (&ms_bigBuildingsList)[4];
	static auto Add(CEntity *) -> void;
	static auto ClearCarsFromArea(float, float, float, float, float, float) -> void;
	static auto ClearExcitingStuffFromArea(const CVector &, float, unsigned char) -> void;
	static auto FindGroundZFor3DCoord(float, float, float, bool *) -> float;
	static auto FindGroundZForCoord(float, float) -> float;
	static auto FindMissionEntitiesIntersectingCube(const CVector &, const CVector &, short *, short, CEntity **, bool, bool, bool) -> void;
	static auto FindObjectsOfTypeInRange(unsigned int, const CVector &, float, bool, short *, short, CEntity **, bool, bool, bool, bool, bool) -> void;
	static auto FindObjectsOfTypeInRangeSectorList(unsigned int, CPtrList &, const CVector &, float, bool, short *, short, CEntity **) -> void;
	static auto GetBigBuildingList(eLevelName) -> CPtrList &;
	static auto GetIsLineOfSightClear(const CVector &, const CVector &, bool, bool, bool, bool, bool, bool, bool = false) -> bool;
	static auto GetSectorIndexX(float) -> int;
	static auto GetSectorIndexY(float) -> int;
	static auto GetSectorX(float) -> float;
	static auto GetSectorY(float) -> float;
	static auto ProcessLineOfSight(const CVector &, const CVector &, CColPoint &, CEntity *&, bool, bool, bool, bool, bool, bool, bool = false) -> bool;
	static auto ProcessVerticalLine(const CVector &, float, CColPoint &, CEntity *&, bool, bool, bool, bool, bool, bool, CStoredCollPoly *) -> bool;
	static auto Remove(CEntity *) -> void;
	static auto RemoveReferencesToDeletedObject(CEntity *) -> void;
	static auto StopAllLawEnforcersInTheirTracks() -> void;
	static auto TestSphereAgainstWorld(CVector, float, CEntity *, bool, bool, bool, bool, bool, bool) -> CEntity *;
	static auto UseDetonator(CEntity *) -> void;
	CWorld() {}
};

struct CZone {
	union {
		char _size[0x38];
		struct { char name[8]; };
		struct { char m_aName[8]; };
	};
	CZone() {}
};

struct C_PcSave {
	union {
		char _size[0x4];
		struct { int32 nErrorCode; };
	};
	auto PopulateSlotInfo() -> void;
	auto SaveSlot(int) -> bool;
	C_PcSave() {}
};

struct CoopScriptState {
	union {
		char _size[0x10];
		struct { uint8 player; };
		struct { char _p2[0x1]; uint8 car; };
		struct { char _p3[0x2]; bool stuntTurn; };
		struct { char _pg[0x3]; uint8 guestNo; };	// whose context it runs in (coop_multi.cpp), 0 the first guest
		struct { char _p4[0x4]; uint32 guestOnlyIp; };
		struct { char _p5[0x8]; uint32 guestOnlyFrame; };
		struct { char _p6[0xC]; bool guestLocate; };
		struct { char _p7[0xD]; bool sceneStart; };
	};
	CoopScriptState() {}
};

struct GlobalScene {
	union {
		char _size[0x8];
		struct { char _p1[0x4]; RwCamera *camera; };
		struct { char _p2[0x4]; RwCamera *m_pCamera; };
	};
	GlobalScene() {}
};

struct RsGlobalType {
	union {
		char _size[0x44];
		struct { char _p1[0x4]; RwInt32 width; };
		struct { char _p2[0x8]; RwInt32 height; };
		struct { char _p3[0xC]; RwInt32 maximumWidth; };
		struct { char _p4[0xC]; RwInt32 screenWidth; };
		struct { char _p5[0x10]; RwInt32 maximumHeight; };
		struct { char _p6[0x10]; RwInt32 screenHeight; };
		struct { char _p7[0x14]; RwInt32 maxFPS; };
	};
	RsGlobalType() {}
};

struct TxdDef {
	union {
		char _size[0x1C];
	};
	TxdDef() {}
};

struct cAudioCollision {
	union {
		char _size[0x28];
		struct { CEntity *m_pEntity1; };
		struct { char _p2[0x4]; CEntity *m_pEntity2; };
		struct { char _p3[0x10]; float m_fIntensity2; };
		struct { char _p4[0x14]; CVector m_vecPosition; };
	};
	cAudioCollision() {}
};

struct cAudioCollisionManager {
	union {
		char _size[0x354];
		struct { char _p1[0x190]; cAudioCollision m_asCollisions2[10]; };
	};
	cAudioCollisionManager() {}
};

struct tSound {
	union {
		char _size[0x5C];
		struct { int m_nEntityIndex; };
		struct { char _p2[0x8]; unsigned int m_nSampleIndex; };
		struct { char _p3[0x18]; uint8 m_nVolume; };
		struct { char _p4[0x20]; unsigned int m_nLoopCount; };
		struct { char _p5[0x3C]; CVector m_vecPos; };
	};
	tSound() {}
};

struct tAudioEntity {
	union {
		char _size[0x28];
		struct { eAudioType m_nType; };
		struct { char _p2[0x4]; void *m_pEntity; };
	};
	tAudioEntity() {}
};

struct cAudioManager {
	union {
		char _size[0x4B14];
		struct { char _p1[0x1414]; tSound m_asActiveSamples[27]; };
		struct { char _p2[0x1DC8]; tAudioEntity m_asAudioEntities[200]; };
		struct { char _p3[0x477C]; cAudioCollisionManager m_sCollisionManager; };
	};
	cAudioManager() {}
};

struct cAudioScriptObject {
	ASI_MEMBERS_cAudioScriptObject
	union {
		char _size[0x14];
		struct { short AudioId; };
		struct { short m_nAudioId; };
		struct { char _p3[0x4]; CVector Posn; };
		struct { char _p4[0x4]; CVector m_vecPosition; };
		struct { char _p5[0x10]; int AudioEntity; };
		struct { char _p6[0x10]; int m_nStatusIndex; };
	};
	cAudioScriptObject();
};

struct cDMAudio {
	union {
		char _size[0x1];
	};
	auto ChangeMusicMode(unsigned char) -> void;
	auto ClearMissionAudio() -> void;
	auto CreateLoopingScriptObject(cAudioScriptObject *) -> int;
	auto CreateOneShotScriptObject(cAudioScriptObject *) -> void;
	auto DestroyLoopingScriptObject(int) -> void;
	auto IsAudioInitialised() -> bool;
	auto PlayFrontEndSound(unsigned short, unsigned int) -> void;
	auto PlayFrontEndTrack(unsigned char, unsigned char) -> void;
	auto PlayLoadedMissionAudio() -> void;
	auto PlayOneShot(int, unsigned short, float) -> void;
	auto PlayPreloadedCutSceneMusic() -> void;
	auto PlayRadioAnnouncement(unsigned char) -> void;
	auto PlaySuspectLastSeen(float, float, float) -> void;
	auto PreloadCutSceneMusic(unsigned char) -> void;
	auto PreloadMissionAudio(char *) -> void;
	auto ReportCrime(eCrimeType, const CVector &) -> void;
	auto SetEffectsFadeVol(unsigned char) -> void;
	auto SetMissionAudioLocation(float, float, float) -> void;
	auto SetMusicFadeVol(unsigned char) -> void;
	auto SetRadioChannel(unsigned char, int) -> void;
	auto StopCutSceneMusic() -> void;
	cDMAudio() {}
};

struct cMusicManager {
	union {
		char _size[0x95C];
	};
	auto RadioPosNow(uint8) -> uint32;
	auto RetuneToCar() -> void;
	auto SyncRadioPosition(uint8, uint32) -> void;
	cMusicManager() {}
};

struct intro_script_rectangle {
	union {
		char _size[0x18];
		struct { bool m_bIsUsed; };
		struct { bool isUsed; };
		struct { char _p3[0x1]; bool m_bBeforeFade; };
		struct { char _p4[0x1]; bool drawBeforeFade; };
		struct { char _p5[0x2]; short m_nTextureId; };
		struct { char _p6[0x2]; short spriteIdx; };
		struct { char _p7[0x4]; CRect m_sRect; };
		struct { char _p8[0x4]; CRect rect; };
		struct { char _p9[0x14]; CRGBA m_sColor; };
		struct { char _p10[0x14]; CRGBA color; };
	};
	intro_script_rectangle() {}
};

struct intro_text_line {
	union {
		char _size[0x414];
		struct { float m_fScaleX; };
		struct { float letterWidth; };
		struct { char _p3[0x4]; float m_fScaleY; };
		struct { char _p4[0x4]; float letterHeight; };
		struct { char _p5[0x8]; CRGBA m_sColor; };
		struct { char _p6[0x8]; CRGBA color; };
		struct { char _p7[0xC]; bool m_bJustify; };
		struct { char _p8[0xC]; bool justify; };
		struct { char _p9[0xD]; bool m_bCentered; };
		struct { char _p10[0xD]; bool centered; };
		struct { char _p11[0xE]; bool m_bBackground; };
		struct { char _p12[0xE]; bool withBackground; };
		struct { char _p13[0xF]; bool m_bBackgroundOnly; };
		struct { char _p14[0xF]; bool backgroundOnly; };
		struct { char _p15[0x10]; float m_fWrapX; };
		struct { char _p16[0x10]; float wrapWidth; };
		struct { char _p17[0x14]; float m_fCenterSize; };
		struct { char _p18[0x14]; float centerWidth; };
		struct { char _p19[0x18]; CRGBA m_sBackgroundColor; };
		struct { char _p20[0x18]; CRGBA backgroundBoxColor; };
		struct { char _p21[0x1C]; bool m_bTextProportional; };
		struct { char _p22[0x1C]; bool proportional; };
		struct { char _p23[0x1D]; bool m_bTextBeforeFade; };
		struct { char _p24[0x1D]; bool drawBeforeFade; };
		struct { char _p25[0x1E]; bool m_bRightJustify; };
		struct { char _p26[0x1E]; bool rightJustify; };
		struct { char _p27[0x20]; int m_nFont; };
		struct { char _p28[0x20]; int font; };
		struct { char _p29[0x24]; float m_fAtX; };
		struct { char _p30[0x24]; float xPosition; };
		struct { char _p31[0x28]; float m_fAtY; };
		struct { char _p32[0x28]; float yPosition; };
		struct { char _p33[0x2C]; wchar m_Text[500]; };
		struct { char _p34[0x2C]; wchar text[500]; };
	};
	auto Reset() -> void;
	intro_text_line() {}
};

struct sRadarTrace {
	union {
		char _size[0x30];
		struct { unsigned int m_nColor; };
		struct { unsigned int m_nColour; };
		struct { char _p3[0x4]; unsigned int m_eBlipType; };
		struct { char _p4[0x4]; unsigned int m_nBlipType; };
		struct { char _p5[0x8]; int m_nEntityHandle; };
		struct { char _p6[0xC]; CVector2D m_vec2DPos; };
		struct { char _p7[0x14]; CVector m_vecPos; };
		struct { char _p8[0x20]; unsigned short m_BlipIndex; };
		struct { char _p9[0x20]; unsigned short m_nBlipIndex; };
		struct { char _p10[0x22]; bool m_bDim; };
		struct { char _p11[0x23]; bool m_bInUse; };
		struct { char _p12[0x24]; float m_Radius; };
		struct { char _p13[0x24]; float m_fSphereRadius; };
		struct { char _p14[0x28]; int16 m_wScale; };
		struct { char _p15[0x28]; int16 m_nBlipSize; };
		struct { char _p16[0x2A]; unsigned short m_eBlipDisplay; };
		struct { char _p17[0x2A]; unsigned short m_nBlipDisplay; };
		struct { char _p18[0x2C]; unsigned short m_eRadarSprite; };
		struct { char _p19[0x2C]; unsigned short m_nRadarSprite; };
	};
	sRadarTrace() {}
};

struct tMessage {
	uint8 &Asi_m_nCoopFor() const;
	union {
		char _size[0x2C];
		struct { wchar *m_pText; };
		struct { char _p2[0x4]; unsigned short m_nFlag; };
		struct { char _p3[0x8]; unsigned int m_nTime; };
		struct { char _p4[0xC]; unsigned int m_nStartTime; };
		struct { char _p5[0x10]; int m_nNumber[6]; };
		struct { char _p6[0x28]; wchar *m_pString; };
	};
	tMessage(const tMessage &o) { memcpy((void *)this, &o, sizeof(*this)); }
	tMessage &operator=(const tMessage &o) { memcpy((void *)this, &o, sizeof(*this)); return *this; }
	tMessage() {}
};

struct tBigMessage {
	union {
		char _size[0xB0];
		struct { tMessage m_Stack[4]; };
	};
	tBigMessage(const tBigMessage &o) { memcpy((void *)this, &o, sizeof(*this)); }
	tBigMessage &operator=(const tBigMessage &o) { memcpy((void *)this, &o, sizeof(*this)); return *this; }
	tBigMessage() {}
};

typedef GlobalScene CScene;
typedef intro_script_rectangle tScriptRectangle;
typedef intro_text_line tScriptText;
typedef sRadarTrace tRadarTrace;

static_assert(offsetof(AnimBlendFrameData, frame) == 0x10, "AnimBlendFrameData::frame");
static_assert(offsetof(AnimBlendFrameData, m_pFrame) == 0x10, "AnimBlendFrameData::m_pFrame");
static_assert(sizeof(AnimBlendFrameData) == 0x14, "AnimBlendFrameData");
static_assert(offsetof(CMatrix, rx) == 0x0, "CMatrix::rx");
static_assert(offsetof(CMatrix, fx) == 0x10, "CMatrix::fx");
static_assert(offsetof(CMatrix, ux) == 0x20, "CMatrix::ux");
static_assert(offsetof(CMatrix, px) == 0x30, "CMatrix::px");
static_assert(sizeof(CMatrix) == 0x48, "CMatrix");
static_assert(offsetof(C3dMarker, m_Matrix) == 0x0, "C3dMarker::m_Matrix");
static_assert(offsetof(C3dMarker, m_mMat) == 0x0, "C3dMarker::m_mMat");
static_assert(offsetof(C3dMarker, m_pAtomic) == 0x48, "C3dMarker::m_pAtomic");
static_assert(offsetof(C3dMarker, m_nType) == 0x50, "C3dMarker::m_nType");
static_assert(offsetof(C3dMarker, m_bIsUsed) == 0x52, "C3dMarker::m_bIsUsed");
static_assert(offsetof(C3dMarker, m_nIdentifier) == 0x54, "C3dMarker::m_nIdentifier");
static_assert(sizeof(C3dMarker) == 0x78, "C3dMarker");
static_assert(sizeof(C3dMarkers) == 0x1, "C3dMarkers");
static_assert(offsetof(CAnimBlendAssocGroup, assocList) == 0x0, "CAnimBlendAssocGroup::assocList");
static_assert(offsetof(CAnimBlendAssocGroup, m_pAssociations) == 0x0, "CAnimBlendAssocGroup::m_pAssociations");
static_assert(offsetof(CAnimBlendAssocGroup, numAssociations) == 0x4, "CAnimBlendAssocGroup::numAssociations");
static_assert(sizeof(((CAnimBlendAssocGroup *)0)->numAssociations) == 4, "CAnimBlendAssocGroup::numAssociations: plugin-sdk's size");
static_assert(offsetof(CAnimBlendAssocGroup, m_nNumAssociations) == 0x4, "CAnimBlendAssocGroup::m_nNumAssociations");
static_assert(sizeof(((CAnimBlendAssocGroup *)0)->m_nNumAssociations) == 4, "CAnimBlendAssocGroup::m_nNumAssociations: plugin-sdk's size");
static_assert(sizeof(CAnimBlendAssocGroup) == 0x8, "CAnimBlendAssocGroup");
static_assert(offsetof(CAnimBlendAssociation, hierarchy) == 0x14, "CAnimBlendAssociation::hierarchy");
static_assert(offsetof(CAnimBlendAssociation, m_pAnimBlendHierarchy) == 0x14, "CAnimBlendAssociation::m_pAnimBlendHierarchy");
static_assert(offsetof(CAnimBlendAssociation, blendAmount) == 0x18, "CAnimBlendAssociation::blendAmount");
static_assert(offsetof(CAnimBlendAssociation, m_fBlendAmount) == 0x18, "CAnimBlendAssociation::m_fBlendAmount");
static_assert(offsetof(CAnimBlendAssociation, blendDelta) == 0x1C, "CAnimBlendAssociation::blendDelta");
static_assert(offsetof(CAnimBlendAssociation, m_fBlendDelta) == 0x1C, "CAnimBlendAssociation::m_fBlendDelta");
static_assert(offsetof(CAnimBlendAssociation, currentTime) == 0x20, "CAnimBlendAssociation::currentTime");
static_assert(offsetof(CAnimBlendAssociation, m_fCurrentTime) == 0x20, "CAnimBlendAssociation::m_fCurrentTime");
static_assert(offsetof(CAnimBlendAssociation, speed) == 0x24, "CAnimBlendAssociation::speed");
static_assert(offsetof(CAnimBlendAssociation, m_fSpeed) == 0x24, "CAnimBlendAssociation::m_fSpeed");
static_assert(offsetof(CAnimBlendAssociation, animId) == 0x2C, "CAnimBlendAssociation::animId");
static_assert(offsetof(CAnimBlendAssociation, m_nAnimID) == 0x2C, "CAnimBlendAssociation::m_nAnimID");
static_assert(offsetof(CAnimBlendAssociation, flags) == 0x30, "CAnimBlendAssociation::flags");
static_assert(offsetof(CAnimBlendAssociation, m_nFlags) == 0x30, "CAnimBlendAssociation::m_nFlags");
static_assert(offsetof(CAnimBlendAssociation, callbackType) == 0x34, "CAnimBlendAssociation::callbackType");
static_assert(offsetof(CAnimBlendAssociation, m_nCallbackType) == 0x34, "CAnimBlendAssociation::m_nCallbackType");
static_assert(offsetof(CAnimBlendAssociation, callback) == 0x38, "CAnimBlendAssociation::callback");
static_assert(offsetof(CAnimBlendAssociation, m_pCallbackFunc) == 0x38, "CAnimBlendAssociation::m_pCallbackFunc");
static_assert(sizeof(CAnimBlendAssociation) == 0x40, "CAnimBlendAssociation");
static_assert(offsetof(CAnimBlendHierarchy, name) == 0x0, "CAnimBlendHierarchy::name");
static_assert(offsetof(CAnimBlendHierarchy, szName) == 0x0, "CAnimBlendHierarchy::szName");
static_assert(offsetof(CAnimBlendHierarchy, totalLength) == 0x20, "CAnimBlendHierarchy::totalLength");
static_assert(offsetof(CAnimBlendHierarchy, m_fTotalLength) == 0x20, "CAnimBlendHierarchy::m_fTotalLength");
static_assert(offsetof(CAnimBlendHierarchy, sequences) == 0x18, "CAnimBlendHierarchy::sequences");
static_assert(sizeof(((CAnimBlendHierarchy *)0)->sequences) == 4, "CAnimBlendHierarchy::sequences: plugin-sdk's size");
static_assert(offsetof(CAnimBlendHierarchy, m_pAnimBlendSequence) == 0x18, "CAnimBlendHierarchy::m_pAnimBlendSequence");
static_assert(sizeof(((CAnimBlendHierarchy *)0)->m_pAnimBlendSequence) == 4, "CAnimBlendHierarchy::m_pAnimBlendSequence: plugin-sdk's size");
static_assert(offsetof(CAnimBlendHierarchy, numSequences) == 0x1C, "CAnimBlendHierarchy::numSequences");
static_assert(sizeof(((CAnimBlendHierarchy *)0)->numSequences) == 2, "CAnimBlendHierarchy::numSequences: plugin-sdk's size");
static_assert(offsetof(CAnimBlendHierarchy, m_nNumSequences) == 0x1C, "CAnimBlendHierarchy::m_nNumSequences");
static_assert(sizeof(((CAnimBlendHierarchy *)0)->m_nNumSequences) == 2, "CAnimBlendHierarchy::m_nNumSequences: plugin-sdk's size");
static_assert(offsetof(CAnimBlendHierarchy, compressed) == 0x1E, "CAnimBlendHierarchy::compressed");
static_assert(sizeof(((CAnimBlendHierarchy *)0)->compressed) == 2, "CAnimBlendHierarchy::compressed: plugin-sdk's size");
static_assert(offsetof(CAnimBlendHierarchy, m_nCompressed) == 0x1E, "CAnimBlendHierarchy::m_nCompressed");
static_assert(sizeof(((CAnimBlendHierarchy *)0)->m_nCompressed) == 2, "CAnimBlendHierarchy::m_nCompressed: plugin-sdk's size");
static_assert(sizeof(CAnimBlendHierarchy) == 0x28, "CAnimBlendHierarchy");
static_assert(offsetof(CAnimBlendSequence, type) == 0x4, "CAnimBlendSequence::type");
static_assert(offsetof(CAnimBlendSequence, numFrames) == 0x20, "CAnimBlendSequence::numFrames");
static_assert(offsetof(CAnimBlendSequence, keyFrames) == 0x24, "CAnimBlendSequence::keyFrames");
static_assert(offsetof(CAnimBlendSequence, keyFramesCompressed) == 0x28, "CAnimBlendSequence::keyFramesCompressed");
static_assert(sizeof(CAnimBlendSequence) == 0x2C, "CAnimBlendSequence");
static_assert(sizeof(CAnimManager) == 0x1, "CAnimManager");
static_assert(offsetof(CAutoPilot, m_nCurrentRouteNode) == 0x0, "CAutoPilot::m_nCurrentRouteNode");
static_assert(sizeof(((CAutoPilot *)0)->m_nCurrentRouteNode) == 4, "CAutoPilot::m_nCurrentRouteNode: plugin-sdk's size");
static_assert(offsetof(CAutoPilot, m_currentAddress) == 0x0, "CAutoPilot::m_currentAddress");
static_assert(sizeof(((CAutoPilot *)0)->m_currentAddress) == 4, "CAutoPilot::m_currentAddress: plugin-sdk's size");
static_assert(offsetof(CAutoPilot, m_nNextRouteNode) == 0x4, "CAutoPilot::m_nNextRouteNode");
static_assert(sizeof(((CAutoPilot *)0)->m_nNextRouteNode) == 4, "CAutoPilot::m_nNextRouteNode: plugin-sdk's size");
static_assert(offsetof(CAutoPilot, m_startingRouteNode) == 0x4, "CAutoPilot::m_startingRouteNode");
static_assert(sizeof(((CAutoPilot *)0)->m_startingRouteNode) == 4, "CAutoPilot::m_startingRouteNode: plugin-sdk's size");
static_assert(offsetof(CAutoPilot, m_nPrevRouteNode) == 0x8, "CAutoPilot::m_nPrevRouteNode");
static_assert(sizeof(((CAutoPilot *)0)->m_nPrevRouteNode) == 4, "CAutoPilot::m_nPrevRouteNode: plugin-sdk's size");
static_assert(offsetof(CAutoPilot, m_PreviousRouteNode) == 0x8, "CAutoPilot::m_PreviousRouteNode");
static_assert(sizeof(((CAutoPilot *)0)->m_PreviousRouteNode) == 4, "CAutoPilot::m_PreviousRouteNode: plugin-sdk's size");
static_assert(offsetof(CAutoPilot, m_nDrivingStyle) == 0x2D, "CAutoPilot::m_nDrivingStyle");
static_assert(sizeof(((CAutoPilot *)0)->m_nDrivingStyle) == 1, "CAutoPilot::m_nDrivingStyle: plugin-sdk's size");
static_assert(offsetof(CAutoPilot, m_nCarMission) == 0x2E, "CAutoPilot::m_nCarMission");
static_assert(sizeof(((CAutoPilot *)0)->m_nCarMission) == 1, "CAutoPilot::m_nCarMission: plugin-sdk's size");
static_assert(offsetof(CAutoPilot, m_nTempAction) == 0x2F, "CAutoPilot::m_nTempAction");
static_assert(sizeof(((CAutoPilot *)0)->m_nTempAction) == 1, "CAutoPilot::m_nTempAction: plugin-sdk's size");
static_assert(offsetof(CAutoPilot, m_nAnimationId) == 0x2F, "CAutoPilot::m_nAnimationId");
static_assert(sizeof(((CAutoPilot *)0)->m_nAnimationId) == 1, "CAutoPilot::m_nAnimationId: plugin-sdk's size");
static_assert(offsetof(CAutoPilot, m_fMaxTrafficSpeed) == 0x34, "CAutoPilot::m_fMaxTrafficSpeed");
static_assert(offsetof(CAutoPilot, m_nCruiseSpeed) == 0x38, "CAutoPilot::m_nCruiseSpeed");
static_assert(offsetof(CAutoPilot, m_vecDestinationCoors) == 0x3C, "CAutoPilot::m_vecDestinationCoors");
static_assert(sizeof(CAutoPilot) == 0x70, "CAutoPilot");
static_assert(offsetof(CPlaceable, m_matrix) == 0x4, "CPlaceable::m_matrix");
static_assert(sizeof(CPlaceable) == 0x4C, "CPlaceable");
static_assert(offsetof(CEntity, m_rwObject) == 0x4C, "CEntity::m_rwObject");
static_assert(offsetof(CEntity, m_modelIndex) == 0x5C, "CEntity::m_modelIndex");
static_assert(offsetof(CEntity, m_nModelIndex) == 0x5C, "CEntity::m_nModelIndex");
static_assert(offsetof(CEntity, m_pFirstReference) == 0x60, "CEntity::m_pFirstReference");
static_assert(offsetof(CEntity, m_pFirstRef) == 0x60, "CEntity::m_pFirstRef");
static_assert(sizeof(CEntity) == 0x64, "CEntity");
static_assert(offsetof(CPhysical, m_audioEntityId) == 0x64, "CPhysical::m_audioEntityId");
static_assert(offsetof(CPhysical, m_nAudioEntityId) == 0x64, "CPhysical::m_nAudioEntityId");
static_assert(offsetof(CPhysical, m_vecMoveSpeed) == 0x78, "CPhysical::m_vecMoveSpeed");
static_assert(offsetof(CPhysical, m_vecTurnSpeed) == 0x84, "CPhysical::m_vecTurnSpeed");
static_assert(offsetof(CPhysical, m_vecMoveFriction) == 0x90, "CPhysical::m_vecMoveFriction");
static_assert(offsetof(CPhysical, m_vecFrictionMoveForce) == 0x90, "CPhysical::m_vecFrictionMoveForce");
static_assert(offsetof(CPhysical, m_vecTurnFriction) == 0x9C, "CPhysical::m_vecTurnFriction");
static_assert(offsetof(CPhysical, m_vecFrictionTurnForce) == 0x9C, "CPhysical::m_vecFrictionTurnForce");
static_assert(offsetof(CPhysical, m_fMass) == 0xC0, "CPhysical::m_fMass");
static_assert(offsetof(CEntryInfoList, first) == 0x0, "CEntryInfoList::first");
static_assert(offsetof(CEntryInfoList, m_pLastEntry) == 0x0, "CEntryInfoList::m_pLastEntry");
static_assert(sizeof(CEntryInfoList) == 0x4, "CEntryInfoList");
static_assert(offsetof(CPhysical, m_entryInfoList) == 0xE4, "CPhysical::m_entryInfoList");
static_assert(offsetof(CPhysical, m_movingListNode) == 0xE8, "CPhysical::m_movingListNode");
static_assert(offsetof(CPhysical, m_pMovingListNode) == 0xE8, "CPhysical::m_pMovingListNode");
static_assert(offsetof(CPhysical, m_nCollisionRecords) == 0xEE, "CPhysical::m_nCollisionRecords");
static_assert(offsetof(CPhysical, m_nNumCollisionRecords) == 0xEE, "CPhysical::m_nNumCollisionRecords");
static_assert(offsetof(CPhysical, m_aCollisionRecords) == 0xF0, "CPhysical::m_aCollisionRecords");
static_assert(offsetof(CPhysical, m_apCollisionRecords) == 0xF0, "CPhysical::m_apCollisionRecords");
static_assert(offsetof(CPhysical, m_fDistanceTravelled) == 0x108, "CPhysical::m_fDistanceTravelled");
static_assert(offsetof(CPhysical, m_fDamageImpulse) == 0x10C, "CPhysical::m_fDamageImpulse");
static_assert(offsetof(CPhysical, m_pDamageEntity) == 0x110, "CPhysical::m_pDamageEntity");
static_assert(offsetof(CPhysical, m_vecDamageNormal) == 0x114, "CPhysical::m_vecDamageNormal");
static_assert(offsetof(CPhysical, m_nDamagePieceType) == 0x120, "CPhysical::m_nDamagePieceType");
static_assert(sizeof(CPhysical) == 0x128, "CPhysical");
static_assert(offsetof(CVehicle, AutoPilot) == 0x12C, "CVehicle::AutoPilot");
static_assert(offsetof(CVehicle, m_autoPilot) == 0x12C, "CVehicle::m_autoPilot");
static_assert(offsetof(CVehicle, m_currentColour1) == 0x19C, "CVehicle::m_currentColour1");
static_assert(offsetof(CVehicle, m_nPrimaryColor) == 0x19C, "CVehicle::m_nPrimaryColor");
static_assert(offsetof(CVehicle, m_currentColour2) == 0x19D, "CVehicle::m_currentColour2");
static_assert(offsetof(CVehicle, m_nSecondaryColor) == 0x19D, "CVehicle::m_nSecondaryColor");
static_assert(offsetof(CVehicle, m_aExtras) == 0x19E, "CVehicle::m_aExtras");
static_assert(offsetof(CVehicle, m_anExtras) == 0x19E, "CVehicle::m_anExtras");
static_assert(offsetof(CVehicle, m_nAlarmState) == 0x1A0, "CVehicle::m_nAlarmState");
static_assert(offsetof(CVehicle, pDriver) == 0x1A4, "CVehicle::pDriver");
static_assert(offsetof(CVehicle, m_pDriver) == 0x1A4, "CVehicle::m_pDriver");
static_assert(offsetof(CVehicle, pPassengers) == 0x1A8, "CVehicle::pPassengers");
static_assert(offsetof(CVehicle, m_apPassengers) == 0x1A8, "CVehicle::m_apPassengers");
static_assert(offsetof(CVehicle, m_nNumPassengers) == 0x1C8, "CVehicle::m_nNumPassengers");
static_assert(offsetof(CVehicle, m_nNumGettingIn) == 0x1C9, "CVehicle::m_nNumGettingIn");
static_assert(offsetof(CVehicle, m_nGettingInFlags) == 0x1CA, "CVehicle::m_nGettingInFlags");
static_assert(offsetof(CVehicle, m_nGettingOutFlags) == 0x1CB, "CVehicle::m_nGettingOutFlags");
static_assert(offsetof(CVehicle, m_nNumMaxPassengers) == 0x1CC, "CVehicle::m_nNumMaxPassengers");
static_assert(offsetof(CVehicle, m_nMaxPassengers) == 0x1CC, "CVehicle::m_nMaxPassengers");
static_assert(offsetof(CVehicle, m_pCarFire) == 0x1E4, "CVehicle::m_pCarFire");
static_assert(offsetof(CVehicle, m_fSteerAngle) == 0x1E8, "CVehicle::m_fSteerAngle");
static_assert(offsetof(CVehicle, m_fGasPedal) == 0x1EC, "CVehicle::m_fGasPedal");
static_assert(offsetof(CVehicle, m_fBrakePedal) == 0x1F0, "CVehicle::m_fBrakePedal");
static_assert(offsetof(CVehicle, VehicleCreatedBy) == 0x1F4, "CVehicle::VehicleCreatedBy");
static_assert(offsetof(CVehicle, m_nCreatedBy) == 0x1F4, "CVehicle::m_nCreatedBy");
static_assert(offsetof(CVehicle, m_nPacManPickupsCarried) == 0x1FB, "CVehicle::m_nPacManPickupsCarried");
static_assert(sizeof(((CVehicle *)0)->m_nPacManPickupsCarried) == 1, "CVehicle::m_nPacManPickupsCarried: plugin-sdk's size");
static_assert(offsetof(CVehicle, m_fHealth) == 0x200, "CVehicle::m_fHealth");
static_assert(offsetof(CVehicle, m_nTimeOfDeath) == 0x210, "CVehicle::m_nTimeOfDeath");
static_assert(offsetof(CVehicle, m_pBlowUpEntity) == 0x218, "CVehicle::m_pBlowUpEntity");
static_assert(offsetof(CVehicle, m_nDoorLock) == 0x224, "CVehicle::m_nDoorLock");
static_assert(offsetof(CVehicle, m_eDoorLock) == 0x224, "CVehicle::m_eDoorLock");
static_assert(offsetof(CVehicle, m_nRadioStation) == 0x229, "CVehicle::m_nRadioStation");
static_assert(offsetof(CVehicle, m_nCarHornTimer) == 0x22C, "CVehicle::m_nCarHornTimer");
static_assert(offsetof(CVehicle, m_bSirenOrAlarm) == 0x22E, "CVehicle::m_bSirenOrAlarm");
static_assert(offsetof(CVehicle, m_vehType) == 0x284, "CVehicle::m_vehType");
static_assert(sizeof(((CVehicle *)0)->m_vehType) == 4, "CVehicle::m_vehType: plugin-sdk's size");
static_assert(offsetof(CVehicle, m_nVehicleClass) == 0x284, "CVehicle::m_nVehicleClass");
static_assert(sizeof(((CVehicle *)0)->m_nVehicleClass) == 4, "CVehicle::m_nVehicleClass: plugin-sdk's size");
static_assert(sizeof(CVehicle) == 0x288, "CVehicle");
static_assert(offsetof(CDamageManager, m_engineStatus) == 0x4, "CDamageManager::m_engineStatus");
static_assert(offsetof(CDamageManager, m_nEngineStatus) == 0x4, "CDamageManager::m_nEngineStatus");
static_assert(offsetof(CDamageManager, m_wheelStatus) == 0x5, "CDamageManager::m_wheelStatus");
static_assert(offsetof(CDamageManager, m_anWheelStatus) == 0x5, "CDamageManager::m_anWheelStatus");
static_assert(offsetof(CDamageManager, m_doorStatus) == 0x9, "CDamageManager::m_doorStatus");
static_assert(offsetof(CDamageManager, m_anDoorStatus) == 0x9, "CDamageManager::m_anDoorStatus");
static_assert(offsetof(CDamageManager, m_lightStatus) == 0x10, "CDamageManager::m_lightStatus");
static_assert(offsetof(CDamageManager, m_nLightStatus) == 0x10, "CDamageManager::m_nLightStatus");
static_assert(offsetof(CDamageManager, m_panelStatus) == 0x14, "CDamageManager::m_panelStatus");
static_assert(offsetof(CDamageManager, m_nPanelStatus) == 0x14, "CDamageManager::m_nPanelStatus");
static_assert(sizeof(CDamageManager) == 0x1C, "CDamageManager");
static_assert(offsetof(CAutomobile, Damage) == 0x288, "CAutomobile::Damage");
static_assert(offsetof(CAutomobile, m_carDamage) == 0x288, "CAutomobile::m_carDamage");
static_assert(sizeof(CDoor) == 0x24, "CDoor");
static_assert(offsetof(CAutomobile, Doors) == 0x2A4, "CAutomobile::Doors");
static_assert(offsetof(CAutomobile, m_aDoors) == 0x2A4, "CAutomobile::m_aDoors");
static_assert(offsetof(CAutomobile, m_aCarNodes) == 0x37C, "CAutomobile::m_aCarNodes");
static_assert(offsetof(CAutomobile, m_pBombRigger) == 0x4DC, "CAutomobile::m_pBombRigger");
static_assert(offsetof(CAutomobile, m_fFireBlowUpTimer) == 0x530, "CAutomobile::m_fFireBlowUpTimer");
static_assert(offsetof(CAutomobile, m_pSetOnFireEntity) == 0x574, "CAutomobile::m_pSetOnFireEntity");
static_assert(offsetof(CAutomobile, m_fCarGunLR) == 0x580, "CAutomobile::m_fCarGunLR");
static_assert(offsetof(CAutomobile, m_fCarGunUD) == 0x584, "CAutomobile::m_fCarGunUD");
static_assert(sizeof(CAutomobile) == 0x5A8, "CAutomobile");
static_assert(offsetof(CBaseModelInfo, m_name) == 0x4, "CBaseModelInfo::m_name");
static_assert(offsetof(CBaseModelInfo, m_szName) == 0x4, "CBaseModelInfo::m_szName");
static_assert(offsetof(CBaseModelInfo, m_colModel) == 0x1C, "CBaseModelInfo::m_colModel");
static_assert(offsetof(CBaseModelInfo, m_pColModel) == 0x1C, "CBaseModelInfo::m_pColModel");
static_assert(offsetof(CBaseModelInfo, m_refCount) == 0x26, "CBaseModelInfo::m_refCount");
static_assert(offsetof(CBaseModelInfo, m_nRefCount) == 0x26, "CBaseModelInfo::m_nRefCount");
static_assert(offsetof(CBaseModelInfo, m_type) == 0x2A, "CBaseModelInfo::m_type");
static_assert(sizeof(((CBaseModelInfo *)0)->m_type) == 1, "CBaseModelInfo::m_type: plugin-sdk's size");
static_assert(offsetof(CBaseModelInfo, m_nType) == 0x2A, "CBaseModelInfo::m_nType");
static_assert(sizeof(((CBaseModelInfo *)0)->m_nType) == 1, "CBaseModelInfo::m_nType: plugin-sdk's size");
static_assert(offsetof(CBaseModelInfo, m_bOwnsColModel) == 0x2C, "CBaseModelInfo::m_bOwnsColModel");
static_assert(offsetof(CBaseModelInfo, m_bDoWeOwnTheColModel) == 0x2C, "CBaseModelInfo::m_bDoWeOwnTheColModel");
static_assert(sizeof(CBaseModelInfo) == 0x30, "CBaseModelInfo");
static_assert(offsetof(CBoat, m_bIsAnchored) == 0x2C1, "CBoat::m_bIsAnchored");
static_assert(sizeof(CBoat) == 0x484, "CBoat");
static_assert(sizeof(CBridge) == 0x1, "CBridge");
static_assert(sizeof(CBuilding) == 0x64, "CBuilding");
static_assert(sizeof(CBulletTraces) == 0x1, "CBulletTraces");
static_assert(offsetof(CCam, Mode) == 0xC, "CCam::Mode");
static_assert(offsetof(CCam, m_nCamMode) == 0xC, "CCam::m_nCamMode");
static_assert(offsetof(CCam, Alpha) == 0xA8, "CCam::Alpha");
static_assert(offsetof(CCam, m_fVerticalAngle) == 0xA8, "CCam::m_fVerticalAngle");
static_assert(offsetof(CCam, FOV) == 0xB0, "CCam::FOV");
static_assert(offsetof(CCam, m_fFOV) == 0xB0, "CCam::m_fFOV");
static_assert(offsetof(CCam, Beta) == 0xB8, "CCam::Beta");
static_assert(offsetof(CCam, m_fHorizontalAngle) == 0xB8, "CCam::m_fHorizontalAngle");
static_assert(offsetof(CCam, Front) == 0x140, "CCam::Front");
static_assert(offsetof(CCam, m_vecFront) == 0x140, "CCam::m_vecFront");
static_assert(sizeof(CCam) == 0x1A4, "CCam");
static_assert(offsetof(CCamera, m_bCamDirectlyBehind) == 0x4E, "CCamera::m_bCamDirectlyBehind");
static_assert(offsetof(CCamera, m_bFirstPersonBeingUsed) == 0x53, "CCamera::m_bFirstPersonBeingUsed");
static_assert(offsetof(CCamera, m_bIgnoreFadingStuffForMusic) == 0x59, "CCamera::m_bIgnoreFadingStuffForMusic");
static_assert(offsetof(CCamera, m_bLookingAtPlayer) == 0x5E, "CCamera::m_bLookingAtPlayer");
static_assert(offsetof(CCamera, m_WideScreenOn) == 0x70, "CCamera::m_WideScreenOn");
static_assert(offsetof(CCamera, m_bWideScreenOn) == 0x70, "CCamera::m_bWideScreenOn");
static_assert(offsetof(CCamera, ActiveCam) == 0x76, "CCamera::ActiveCam");
static_assert(offsetof(CCamera, m_nActiveCam) == 0x76, "CCamera::m_nActiveCam");
static_assert(offsetof(CCamera, m_uiFirstPersonCamLastInputTime) == 0x7C, "CCamera::m_uiFirstPersonCamLastInputTime");
static_assert(offsetof(CCamera, m_nFirstPersonCamLastInputTime) == 0x7C, "CCamera::m_nFirstPersonCamLastInputTime");
static_assert(offsetof(CCamera, m_BlurType) == 0xA8, "CCamera::m_BlurType");
static_assert(offsetof(CCamera, m_nBlurType) == 0xA8, "CCamera::m_nBlurType");
static_assert(offsetof(CCamera, CamFrontXNorm) == 0xD0, "CCamera::CamFrontXNorm");
static_assert(offsetof(CCamera, m_fCamFrontXNorm) == 0xD0, "CCamera::m_fCamFrontXNorm");
static_assert(offsetof(CCamera, CamFrontYNorm) == 0xD4, "CCamera::CamFrontYNorm");
static_assert(offsetof(CCamera, m_fCamFrontYNorm) == 0xD4, "CCamera::m_fCamFrontYNorm");
static_assert(offsetof(CCamera, GenerationDistMultiplier) == 0xF0, "CCamera::GenerationDistMultiplier");
static_assert(offsetof(CCamera, m_fGenerationDistMultiplier) == 0xF0, "CCamera::m_fGenerationDistMultiplier");
static_assert(offsetof(CCamera, Cams) == 0x1A4, "CCamera::Cams");
static_assert(offsetof(CCamera, m_asCams) == 0x1A4, "CCamera::m_asCams");
static_assert(offsetof(CCamera, pToGarageWeAreIn) == 0x690, "CCamera::pToGarageWeAreIn");
static_assert(offsetof(CCamera, m_pToGarageWeAreIn) == 0x690, "CCamera::m_pToGarageWeAreIn");
static_assert(offsetof(CCamera, pToGarageWeAreInForHackAvoidFirstPerson) == 0x694, "CCamera::pToGarageWeAreInForHackAvoidFirstPerson");
static_assert(offsetof(CCamera, m_pToGarageWeAreInForHackAvoidFirstPerson) == 0x694, "CCamera::m_pToGarageWeAreInForHackAvoidFirstPerson");
static_assert(offsetof(CCamera, m_arrPathArray) == 0x7A8, "CCamera::m_arrPathArray");
static_assert(sizeof(((CCamera *)0)->m_arrPathArray) == 12800, "CCamera::m_arrPathArray: plugin-sdk's size");
static_assert(offsetof(CCamera, m_aPathSplines) == 0x7A8, "CCamera::m_aPathSplines");
static_assert(sizeof(((CCamera *)0)->m_aPathSplines) == 12800, "CCamera::m_aPathSplines: plugin-sdk's size");
static_assert(offsetof(CCamera, m_cameraMatrix) == 0xE8A8, "CCamera::m_cameraMatrix");
static_assert(offsetof(CCamera, m_CameraMatrix) == 0xE8A8, "CCamera::m_CameraMatrix");
static_assert(offsetof(CCamera, m_bFading) == 0xE8F3, "CCamera::m_bFading");
static_assert(offsetof(CCamera, m_bMusicFading) == 0xE8F4, "CCamera::m_bMusicFading");
static_assert(offsetof(CCamera, m_fFLOATingFade) == 0xE998, "CCamera::m_fFLOATingFade");
static_assert(offsetof(CCamera, m_fFLOATingFadeMusic) == 0xE99C, "CCamera::m_fFLOATingFadeMusic");
static_assert(offsetof(CCamera, m_fTimeToFadeOut) == 0xE9A0, "CCamera::m_fTimeToFadeOut");
static_assert(offsetof(CCamera, m_iFadingDirection) == 0xE9C0, "CCamera::m_iFadingDirection");
static_assert(offsetof(CCamera, m_nFadingDirection) == 0xE9C0, "CCamera::m_nFadingDirection");
static_assert(sizeof(CCamera) == 0xE9D8, "CCamera");
static_assert(sizeof(CCarAI) == 0x1, "CCarAI");
static_assert(sizeof(CCarCtrl) == 0x1, "CCarCtrl");
static_assert(offsetof(CPed, CharCreatedBy) == 0x160, "CPed::CharCreatedBy");
static_assert(offsetof(CPed, m_nCharCreatedBy) == 0x160, "CPed::m_nCharCreatedBy");
static_assert(offsetof(CPed, m_objective) == 0x164, "CPed::m_objective");
static_assert(offsetof(CPed, m_eObjective) == 0x164, "CPed::m_eObjective");
static_assert(offsetof(CPed, m_prevObjective) == 0x168, "CPed::m_prevObjective");
static_assert(offsetof(CPed, m_ePrevObjective) == 0x168, "CPed::m_ePrevObjective");
static_assert(offsetof(CPed, m_pedInObjective) == 0x16C, "CPed::m_pedInObjective");
static_assert(offsetof(CPed, m_pPedInObjective) == 0x16C, "CPed::m_pPedInObjective");
static_assert(offsetof(CPed, m_carInObjective) == 0x170, "CPed::m_carInObjective");
static_assert(offsetof(CPed, m_pCarInObjective) == 0x170, "CPed::m_pCarInObjective");
static_assert(offsetof(CPed, m_nextRoutePointPos) == 0x174, "CPed::m_nextRoutePointPos");
static_assert(offsetof(CPed, m_vecNextRoutePointPos) == 0x174, "CPed::m_vecNextRoutePointPos");
static_assert(offsetof(CPed, m_leader) == 0x180, "CPed::m_leader");
static_assert(offsetof(CPed, m_pGangLeader) == 0x180, "CPed::m_pGangLeader");
static_assert(offsetof(CPed, m_fearFlags) == 0x188, "CPed::m_fearFlags");
static_assert(offsetof(CPed, m_nFearFlags) == 0x188, "CPed::m_nFearFlags");
static_assert(offsetof(CPed, m_eventOrThreat) == 0x190, "CPed::m_eventOrThreat");
static_assert(offsetof(CPed, m_vec2dEventOrThreat) == 0x190, "CPed::m_vec2dEventOrThreat");
static_assert(offsetof(CPed, m_eventType) == 0x198, "CPed::m_eventType");
static_assert(offsetof(CPed, m_nEventType) == 0x198, "CPed::m_nEventType");
static_assert(offsetof(CPed, m_fAngleToEvent) == 0x1A0, "CPed::m_fAngleToEvent");
static_assert(offsetof(CPed, m_pFrames) == 0x1A4, "CPed::m_pFrames");
static_assert(offsetof(CPed, m_apFrames) == 0x1A4, "CPed::m_apFrames");
static_assert(offsetof(CPed, m_animGroup) == 0x1D4, "CPed::m_animGroup");
static_assert(sizeof(((CPed *)0)->m_animGroup) == 4, "CPed::m_animGroup: plugin-sdk's size");
static_assert(offsetof(CPed, m_nAnimGroupId) == 0x1D4, "CPed::m_nAnimGroupId");
static_assert(sizeof(((CPed *)0)->m_nAnimGroupId) == 4, "CPed::m_nAnimGroupId: plugin-sdk's size");
static_assert(offsetof(CPed, m_pVehicleAnim) == 0x1D8, "CPed::m_pVehicleAnim");
static_assert(offsetof(CPedIK, m_flags) == 0x24, "CPedIK::m_flags");
static_assert(sizeof(CPedIK) == 0x28, "CPedIK");
static_assert(offsetof(CPed, m_pedIK) == 0x1F0, "CPed::m_pedIK");
static_assert(offsetof(CPed, m_PedIK) == 0x1F0, "CPed::m_PedIK");
static_assert(offsetof(CPed, m_nPedState) == 0x224, "CPed::m_nPedState");
static_assert(offsetof(CPed, m_ePedState) == 0x224, "CPed::m_ePedState");
static_assert(offsetof(CPed, m_nLastPedState) == 0x228, "CPed::m_nLastPedState");
static_assert(offsetof(CPed, m_eLastPedState) == 0x228, "CPed::m_eLastPedState");
static_assert(offsetof(CPed, m_nMoveState) == 0x22C, "CPed::m_nMoveState");
static_assert(offsetof(CPed, m_eMoveState) == 0x22C, "CPed::m_eMoveState");
static_assert(offsetof(CPed, m_nStoredMoveState) == 0x230, "CPed::m_nStoredMoveState");
static_assert(offsetof(CPed, m_nWaitState) == 0x238, "CPed::m_nWaitState");
static_assert(offsetof(CPed, m_eWaitState) == 0x238, "CPed::m_eWaitState");
static_assert(offsetof(CPed, m_nWaitTimer) == 0x23C, "CPed::m_nWaitTimer");
static_assert(offsetof(CPed, m_nPathDir) == 0x2B4, "CPed::m_nPathDir");
static_assert(offsetof(CPed, m_fHealth) == 0x2C0, "CPed::m_fHealth");
static_assert(offsetof(CPed, m_fArmour) == 0x2C4, "CPed::m_fArmour");
static_assert(offsetof(CPed, m_fRotationCur) == 0x2DC, "CPed::m_fRotationCur");
static_assert(offsetof(CPed, m_nGetUpTimer) == 0x4C8, "CPed::m_nGetUpTimer");
static_assert(offsetof(CPed, m_fRotationDest) == 0x2E0, "CPed::m_fRotationDest");
static_assert(offsetof(CPed, m_vehDoor) == 0x2E8, "CPed::m_vehDoor");
static_assert(offsetof(CPed, m_nVehicleDoor) == 0x2E8, "CPed::m_nVehicleDoor");
static_assert(offsetof(CPed, m_pCurrentPhysSurface) == 0x2EC, "CPed::m_pCurrentPhysSurface");
static_assert(offsetof(CPed, m_pCurSurface) == 0x2FC, "CPed::m_pCurSurface");
static_assert(offsetof(CPed, m_vecSeekPos) == 0x300, "CPed::m_vecSeekPos");
static_assert(offsetof(CPed, m_pSeekTarget) == 0x30C, "CPed::m_pSeekTarget");
static_assert(offsetof(CPed, m_pMyVehicle) == 0x310, "CPed::m_pMyVehicle");
static_assert(offsetof(CPed, m_pVehicle) == 0x310, "CPed::m_pVehicle");
static_assert(offsetof(CPed, bInVehicle) == 0x314, "CPed::bInVehicle");
static_assert(offsetof(CPed, m_bInVehicle) == 0x314, "CPed::m_bInVehicle");
static_assert(offsetof(CPed, m_distanceToCountSeekDone) == 0x318, "CPed::m_distanceToCountSeekDone");
static_assert(offsetof(CPed, m_fDistanceToCountSeekDone) == 0x318, "CPed::m_fDistanceToCountSeekDone");
static_assert(offsetof(CPed, m_nPedType) == 0x32C, "CPed::m_nPedType");
static_assert(sizeof(((CPed *)0)->m_nPedType) == 4, "CPed::m_nPedType: plugin-sdk's size");
static_assert(offsetof(CPed, m_ePedType) == 0x32C, "CPed::m_ePedType");
static_assert(sizeof(((CPed *)0)->m_ePedType) == 4, "CPed::m_ePedType: plugin-sdk's size");
static_assert(offsetof(CPed, m_pedStats) == 0x330, "CPed::m_pedStats");
static_assert(offsetof(CPed, m_pPedStats) == 0x330, "CPed::m_pPedStats");
static_assert(offsetof(CPed, m_fleeFrom) == 0x33C, "CPed::m_fleeFrom");
static_assert(offsetof(CPed, m_pFleeFrom) == 0x33C, "CPed::m_pFleeFrom");
static_assert(offsetof(CPed, m_fleeTimer) == 0x340, "CPed::m_fleeTimer");
static_assert(offsetof(CPed, m_nFleeTimer) == 0x340, "CPed::m_nFleeTimer");
static_assert(offsetof(CPed, m_pCollidingEntity) == 0x34C, "CPed::m_pCollidingEntity");
static_assert(offsetof(CWeapon, m_eWeaponType) == 0x0, "CWeapon::m_eWeaponType");
static_assert(offsetof(CWeapon, m_eWeaponState) == 0x4, "CWeapon::m_eWeaponState");
static_assert(offsetof(CWeapon, m_nAmmoInClip) == 0x8, "CWeapon::m_nAmmoInClip");
static_assert(offsetof(CWeapon, m_nAmmoTotal) == 0xC, "CWeapon::m_nAmmoTotal");
static_assert(sizeof(CWeapon) == 0x18, "CWeapon");
static_assert(offsetof(CPed, m_weapons) == 0x35C, "CPed::m_weapons");
static_assert(offsetof(CPed, m_aWeapons) == 0x35C, "CPed::m_aWeapons");
static_assert(offsetof(CPed, m_currentWeapon) == 0x498, "CPed::m_currentWeapon");
static_assert(offsetof(CPed, m_nCurrentWeapon) == 0x498, "CPed::m_nCurrentWeapon");
static_assert(offsetof(CPed, m_pPointGunAt) == 0x49C, "CPed::m_pPointGunAt");
static_assert(offsetof(CPed, m_pFire) == 0x4B4, "CPed::m_pFire");
static_assert(offsetof(CPed, m_pLookTarget) == 0x4B8, "CPed::m_pLookTarget");
static_assert(offsetof(CPed, m_fLookDirection) == 0x4BC, "CPed::m_fLookDirection");
static_assert(offsetof(CPed, m_chatTimer) == 0x4D0, "CPed::m_chatTimer");
static_assert(offsetof(CPed, m_nChatTimer) == 0x4D0, "CPed::m_nChatTimer");
static_assert(offsetof(CPed, m_attackTimer) == 0x4D4, "CPed::m_attackTimer");
static_assert(offsetof(CPed, m_nAttackTimer) == 0x4D4, "CPed::m_nAttackTimer");
static_assert(offsetof(CPed, m_carJackTimer) == 0x4DC, "CPed::m_carJackTimer");
static_assert(offsetof(CPed, m_nCarJackTimer) == 0x4DC, "CPed::m_nCarJackTimer");
static_assert(offsetof(CPed, m_objectiveTimer) == 0x4E0, "CPed::m_objectiveTimer");
static_assert(offsetof(CPed, m_nObjectiveTimer) == 0x4E0, "CPed::m_nObjectiveTimer");
static_assert(offsetof(CPed, m_bodyPartBleeding) == 0x4F2, "CPed::m_bodyPartBleeding");
static_assert(offsetof(CPed, m_nBodyPartBleeding) == 0x4F2, "CPed::m_nBodyPartBleeding");
static_assert(offsetof(CPed, m_lastWepDam) == 0x51E, "CPed::m_lastWepDam");
static_assert(offsetof(CPed, m_nLastWepDam) == 0x51E, "CPed::m_nLastWepDam");
static_assert(offsetof(CPed, m_pWeaponModel) == 0x4C0, "CPed::m_pWeaponModel");
static_assert(sizeof(((CPed *)0)->m_pWeaponModel) == 4, "CPed::m_pWeaponModel: plugin-sdk's size");
static_assert(offsetof(CPed, m_nWepModelID) == 0x4C0, "CPed::m_nWepModelID");
static_assert(sizeof(((CPed *)0)->m_nWepModelID) == 4, "CPed::m_nWepModelID: plugin-sdk's size");
static_assert(offsetof(CPed, m_lastQueuedSound) == 0x528, "CPed::m_lastQueuedSound");
static_assert(offsetof(CPed, m_nLastQueuedSound) == 0x528, "CPed::m_nLastQueuedSound");
static_assert(offsetof(CPed, m_queuedSound) == 0x52A, "CPed::m_queuedSound");
static_assert(offsetof(CPed, m_nQueuedSound) == 0x52A, "CPed::m_nQueuedSound");
static_assert(sizeof(CPed) == 0x53C, "CPed");
static_assert(sizeof(CCivilianPed) == 0x53C, "CCivilianPed");
static_assert(sizeof(CClock) == 0x1, "CClock");
static_assert(sizeof(CClumpModelInfo) == 0x34, "CClumpModelInfo");
static_assert(offsetof(CBox, min) == 0x0, "CBox::min");
static_assert(offsetof(CBox, m_vecMin) == 0x0, "CBox::m_vecMin");
static_assert(offsetof(CBox, max) == 0xC, "CBox::max");
static_assert(offsetof(CBox, m_vecMax) == 0xC, "CBox::m_vecMax");
static_assert(sizeof(CBox) == 0x18, "CBox");
static_assert(sizeof(CColBox) == 0x1C, "CColBox");
static_assert(offsetof(CSphere, radius) == 0xC, "CSphere::radius");
static_assert(offsetof(CSphere, m_fRadius) == 0xC, "CSphere::m_fRadius");
static_assert(sizeof(CSphere) == 0x10, "CSphere");
static_assert(sizeof(CColSphere) == 0x14, "CColSphere");
static_assert(offsetof(CColModel, boundingSphere) == 0x0, "CColModel::boundingSphere");
static_assert(offsetof(CColModel, m_boundSphere) == 0x0, "CColModel::m_boundSphere");
static_assert(offsetof(CColModel, boundingBox) == 0x14, "CColModel::boundingBox");
static_assert(offsetof(CColModel, m_boundBox) == 0x14, "CColModel::m_boundBox");
static_assert(sizeof(CColModel) == 0x58, "CColModel");
static_assert(offsetof(CColPoint, point) == 0x0, "CColPoint::point");
static_assert(offsetof(CColPoint, m_vecPoint) == 0x0, "CColPoint::m_vecPoint");
static_assert(sizeof(CColPoint) == 0x28, "CColPoint");
static_assert(sizeof(CCollision) == 0x1, "CCollision");
static_assert(offsetof(CControllerState, LeftStickX) == 0x0, "CControllerState::LeftStickX");
static_assert(offsetof(CControllerState, LeftStickY) == 0x2, "CControllerState::LeftStickY");
static_assert(offsetof(CControllerState, RightStickX) == 0x4, "CControllerState::RightStickX");
static_assert(offsetof(CControllerState, LeftShoulder1) == 0x8, "CControllerState::LeftShoulder1");
static_assert(offsetof(CControllerState, LeftShoulder2) == 0xA, "CControllerState::LeftShoulder2");
static_assert(offsetof(CControllerState, RightShoulder1) == 0xC, "CControllerState::RightShoulder1");
static_assert(offsetof(CControllerState, RightShoulder2) == 0xE, "CControllerState::RightShoulder2");
static_assert(offsetof(CControllerState, DPadLeft) == 0x14, "CControllerState::DPadLeft");
static_assert(offsetof(CControllerState, DPadRight) == 0x16, "CControllerState::DPadRight");
static_assert(offsetof(CControllerState, Square) == 0x1C, "CControllerState::Square");
static_assert(offsetof(CControllerState, ButtonSquare) == 0x1C, "CControllerState::ButtonSquare");
static_assert(offsetof(CControllerState, Triangle) == 0x1E, "CControllerState::Triangle");
static_assert(offsetof(CControllerState, ButtonTriangle) == 0x1E, "CControllerState::ButtonTriangle");
static_assert(offsetof(CControllerState, Cross) == 0x20, "CControllerState::Cross");
static_assert(offsetof(CControllerState, ButtonCross) == 0x20, "CControllerState::ButtonCross");
static_assert(offsetof(CControllerState, Circle) == 0x22, "CControllerState::Circle");
static_assert(offsetof(CControllerState, ButtonCircle) == 0x22, "CControllerState::ButtonCircle");
static_assert(offsetof(CControllerState, LeftShock) == 0x24, "CControllerState::LeftShock");
static_assert(offsetof(CControllerState, ShockButtonL) == 0x24, "CControllerState::ShockButtonL");
static_assert(offsetof(CControllerState, RightShock) == 0x26, "CControllerState::RightShock");
static_assert(offsetof(CControllerState, ShockButtonR) == 0x26, "CControllerState::ShockButtonR");
static_assert(sizeof(CControllerState) == 0x2A, "CControllerState");
static_assert(offsetof(CCopPed, m_bIsInPursuit) == 0x544, "CCopPed::m_bIsInPursuit");
static_assert(offsetof(CCopPed, m_bIsDisabledCop) == 0x545, "CCopPed::m_bIsDisabledCop");
static_assert(offsetof(CCopPed, m_bZoneDisabled) == 0x549, "CCopPed::m_bZoneDisabled");
static_assert(sizeof(CCopPed) == 0x558, "CCopPed");
static_assert(sizeof(CCoronas) == 0x1, "CCoronas");
static_assert(offsetof(CCrane, m_pCraneEntity) == 0x0, "CCrane::m_pCraneEntity");
static_assert(offsetof(CCrane, m_pHook) == 0x4, "CCrane::m_pHook");
static_assert(offsetof(CCrane, m_fHookAngle) == 0x44, "CCrane::m_fHookAngle");
static_assert(offsetof(CCrane, m_fHookOffset) == 0x48, "CCrane::m_fHookOffset");
static_assert(offsetof(CCrane, m_fHookHeight) == 0x4C, "CCrane::m_fHookHeight");
static_assert(offsetof(CCrane, m_vecHookCurPos) == 0x5C, "CCrane::m_vecHookCurPos");
static_assert(offsetof(CCrane, m_pVehiclePickedUp) == 0x70, "CCrane::m_pVehiclePickedUp");
static_assert(offsetof(CCrane, m_nCraneState) == 0x79, "CCrane::m_nCraneState");
static_assert(offsetof(CCrane, m_bIsCrusher) == 0x7B, "CCrane::m_bIsCrusher");
static_assert(sizeof(CCrane) == 0x80, "CCrane");
static_assert(sizeof(CCranes) == 0x1, "CCranes");
static_assert(sizeof(CCredits) == 0x1, "CCredits");
static_assert(offsetof(CCrimeBeingQd, m_nType) == 0x0, "CCrimeBeingQd::m_nType");
static_assert(offsetof(CCrimeBeingQd, m_nCrimeType) == 0x0, "CCrimeBeingQd::m_nCrimeType");
static_assert(sizeof(CCrimeBeingQd) == 0x1C, "CCrimeBeingQd");
static_assert(offsetof(CObject, m_objectMatrix) == 0x128, "CObject::m_objectMatrix");
static_assert(offsetof(CObject, m_mObjectCoords) == 0x128, "CObject::m_mObjectCoords");
static_assert(offsetof(CObject, m_fUprootLimit) == 0x170, "CObject::m_fUprootLimit");
static_assert(offsetof(CObject, ObjectCreatedBy) == 0x174, "CObject::ObjectCreatedBy");
static_assert(offsetof(CObject, m_nObjectCreatedBy) == 0x174, "CObject::m_nObjectCreatedBy");
static_assert(offsetof(CObject, m_nCollisionDamageEffect) == 0x17C, "CObject::m_nCollisionDamageEffect");
static_assert(sizeof(CObject) == 0x198, "CObject");
static_assert(sizeof(CCutsceneObject) == 0x198, "CCutsceneObject");
static_assert(sizeof(CCutsceneHead) == 0x19C, "CCutsceneHead");
static_assert(sizeof(CCutsceneMgr) == 0x1, "CCutsceneMgr");
static_assert(sizeof(CDarkel) == 0x1, "CDarkel");
static_assert(offsetof(CDirectory::DirectoryInfo, offset) == 0x0, "CDirectory::DirectoryInfo::offset");
static_assert(offsetof(CDirectory::DirectoryInfo, m_nOffset) == 0x0, "CDirectory::DirectoryInfo::m_nOffset");
static_assert(offsetof(CDirectory::DirectoryInfo, size) == 0x4, "CDirectory::DirectoryInfo::size");
static_assert(offsetof(CDirectory::DirectoryInfo, m_nSize) == 0x4, "CDirectory::DirectoryInfo::m_nSize");
static_assert(offsetof(CDirectory::DirectoryInfo, name) == 0x8, "CDirectory::DirectoryInfo::name");
static_assert(offsetof(CDirectory::DirectoryInfo, m_szName) == 0x8, "CDirectory::DirectoryInfo::m_szName");
static_assert(sizeof(CDirectory::DirectoryInfo) == 0x20, "CDirectory::DirectoryInfo");
static_assert(offsetof(CDirectory, maxEntries) == 0x4, "CDirectory::maxEntries");
static_assert(offsetof(CDirectory, m_nCapacity) == 0x4, "CDirectory::m_nCapacity");
static_assert(offsetof(CDirectory, numEntries) == 0x8, "CDirectory::numEntries");
static_assert(offsetof(CDirectory, m_nNumEntries) == 0x8, "CDirectory::m_nNumEntries");
static_assert(sizeof(CDirectory) == 0xC, "CDirectory");
static_assert(sizeof(CDraw) == 0x1, "CDraw");
static_assert(sizeof(CDummy) == 0x68, "CDummy");
static_assert(sizeof(CDummyPed) == 0x70, "CDummyPed");
static_assert(offsetof(CEmergencyPed, m_nEmergencyPedState) == 0x540, "CEmergencyPed::m_nEmergencyPedState");
static_assert(sizeof(((CEmergencyPed *)0)->m_nEmergencyPedState) == 4, "CEmergencyPed::m_nEmergencyPedState: plugin-sdk's size");
static_assert(offsetof(CEmergencyPed, m_pAttendedAccident) == 0x544, "CEmergencyPed::m_pAttendedAccident");
static_assert(offsetof(CEmergencyPed, m_pAttendedFire) == 0x548, "CEmergencyPed::m_pAttendedFire");
static_assert(sizeof(CEmergencyPed) == 0x554, "CEmergencyPed");
static_assert(sizeof(CEntryInfoNode) == 0x14, "CEntryInfoNode");
static_assert(sizeof(CEventList) == 0x1, "CEventList");
static_assert(sizeof(CExplosion) == 0x3C, "CExplosion");
static_assert(sizeof(CFileMgr) == 0x1, "CFileMgr");
static_assert(offsetof(CFire, m_bIsOngoing) == 0x0, "CFire::m_bIsOngoing");
static_assert(offsetof(CFire, m_vecPos) == 0x4, "CFire::m_vecPos");
static_assert(offsetof(CFire, m_vecPosition) == 0x4, "CFire::m_vecPosition");
static_assert(offsetof(CFire, m_pEntity) == 0x10, "CFire::m_pEntity");
static_assert(offsetof(CFire, m_pSource) == 0x14, "CFire::m_pSource");
static_assert(offsetof(CFire, m_nExtinguishTime) == 0x18, "CFire::m_nExtinguishTime");
static_assert(offsetof(CFire, m_fStrength) == 0x2C, "CFire::m_fStrength");
static_assert(sizeof(CFire) == 0x30, "CFire");
static_assert(offsetof(CFireManager, m_aFires) == 0x4, "CFireManager::m_aFires");
static_assert(sizeof(CFireManager) == 0x784, "CFireManager");
static_assert(sizeof(CFont) == 0x1, "CFont");
static_assert(sizeof(CGame) == 0x1, "CGame");
static_assert(sizeof(CGameLogic) == 0x1, "CGameLogic");
static_assert(offsetof(CGarage, m_eGarageType) == 0x0, "CGarage::m_eGarageType");
static_assert(sizeof(((CGarage *)0)->m_eGarageType) == 1, "CGarage::m_eGarageType: plugin-sdk's size");
static_assert(offsetof(CGarage, m_nType) == 0x0, "CGarage::m_nType");
static_assert(sizeof(((CGarage *)0)->m_nType) == 1, "CGarage::m_nType: plugin-sdk's size");
static_assert(offsetof(CGarage, m_eGarageState) == 0x1, "CGarage::m_eGarageState");
static_assert(sizeof(((CGarage *)0)->m_eGarageState) == 1, "CGarage::m_eGarageState: plugin-sdk's size");
static_assert(offsetof(CGarage, m_nState) == 0x1, "CGarage::m_nState");
static_assert(sizeof(((CGarage *)0)->m_nState) == 1, "CGarage::m_nState: plugin-sdk's size");
static_assert(offsetof(CGarage, m_nTargetModelIndex) == 0x8, "CGarage::m_nTargetModelIndex");
static_assert(sizeof(((CGarage *)0)->m_nTargetModelIndex) == 4, "CGarage::m_nTargetModelIndex: plugin-sdk's size");
static_assert(offsetof(CGarage, m_nVehicleModelIndex) == 0x8, "CGarage::m_nVehicleModelIndex");
static_assert(sizeof(((CGarage *)0)->m_nVehicleModelIndex) == 4, "CGarage::m_nVehicleModelIndex: plugin-sdk's size");
static_assert(offsetof(CGarage, m_pDoor1) == 0xC, "CGarage::m_pDoor1");
static_assert(offsetof(CGarage, m_pDoorOne) == 0xC, "CGarage::m_pDoorOne");
static_assert(offsetof(CGarage, m_bRotatedDoor) == 0x19, "CGarage::m_bRotatedDoor");
static_assert(offsetof(CGarage, m_bDoorSwingOpen) == 0x19, "CGarage::m_bDoorSwingOpen");
static_assert(offsetof(CGarage, m_bCameraFollowsPlayer) == 0x1A, "CGarage::m_bCameraFollowsPlayer");
static_assert(offsetof(CGarage, m_fX1) == 0x1C, "CGarage::m_fX1");
static_assert(offsetof(CGarage, m_fLeftCoord) == 0x1C, "CGarage::m_fLeftCoord");
static_assert(offsetof(CGarage, m_fX2) == 0x20, "CGarage::m_fX2");
static_assert(offsetof(CGarage, m_fRightCoord) == 0x20, "CGarage::m_fRightCoord");
static_assert(offsetof(CGarage, m_fY1) == 0x24, "CGarage::m_fY1");
static_assert(offsetof(CGarage, m_fFrontCoord) == 0x24, "CGarage::m_fFrontCoord");
static_assert(offsetof(CGarage, m_fY2) == 0x28, "CGarage::m_fY2");
static_assert(offsetof(CGarage, m_fBackCoord) == 0x28, "CGarage::m_fBackCoord");
static_assert(offsetof(CGarage, m_fZ1) == 0x2C, "CGarage::m_fZ1");
static_assert(offsetof(CGarage, m_fUpCoord) == 0x2C, "CGarage::m_fUpCoord");
static_assert(offsetof(CGarage, m_fZ2) == 0x30, "CGarage::m_fZ2");
static_assert(offsetof(CGarage, m_fDownCoord) == 0x30, "CGarage::m_fDownCoord");
static_assert(offsetof(CGarage, m_fDoorPos) == 0x34, "CGarage::m_fDoorPos");
static_assert(offsetof(CGarage, m_fDoorCurrentAngle) == 0x34, "CGarage::m_fDoorCurrentAngle");
static_assert(offsetof(CGarage, m_fDoorHeight) == 0x38, "CGarage::m_fDoorHeight");
static_assert(offsetof(CGarage, m_fDoorOpenAngle) == 0x38, "CGarage::m_fDoorOpenAngle");
static_assert(offsetof(CGarage, m_fDoor1Z) == 0x4C, "CGarage::m_fDoor1Z");
static_assert(offsetof(CGarage, m_fDoorOnePosnZ) == 0x4C, "CGarage::m_fDoorOnePosnZ");
static_assert(offsetof(CGarage, m_pTarget) == 0x5C, "CGarage::m_pTarget");
static_assert(offsetof(CGarage, m_pTargetCar) == 0x5C, "CGarage::m_pTargetCar");
static_assert(sizeof(CGarage) == 0x8C, "CGarage");
static_assert(sizeof(CGarages) == 0x1, "CGarages");
static_assert(sizeof(CGeneral) == 0x1, "CGeneral");
static_assert(sizeof(CGlass) == 0x1, "CGlass");
static_assert(offsetof(CHeli, m_heliStatus) == 0x2A8, "CHeli::m_heliStatus");
static_assert(offsetof(CHeli, m_nHeliStatus) == 0x2A8, "CHeli::m_nHeliStatus");
static_assert(offsetof(CHeli, m_nBulletDamage) == 0x308, "CHeli::m_nBulletDamage");
static_assert(sizeof(CHeli) == 0x33C, "CHeli");
static_assert(sizeof(CHud) == 0x1, "CHud");
static_assert(offsetof(CKeyboardState, F) == 0x0, "CKeyboardState::F");
static_assert(offsetof(CKeyboardState, FKeys) == 0x0, "CKeyboardState::FKeys");
static_assert(offsetof(CKeyboardState, VK_KEYS) == 0x18, "CKeyboardState::VK_KEYS");
static_assert(offsetof(CKeyboardState, standardKeys) == 0x18, "CKeyboardState::standardKeys");
static_assert(offsetof(CKeyboardState, ESC) == 0x218, "CKeyboardState::ESC");
static_assert(offsetof(CKeyboardState, esc) == 0x218, "CKeyboardState::esc");
static_assert(offsetof(CKeyboardState, LEFT) == 0x22A, "CKeyboardState::LEFT");
static_assert(offsetof(CKeyboardState, left) == 0x22A, "CKeyboardState::left");
static_assert(offsetof(CKeyboardState, RIGHT) == 0x22C, "CKeyboardState::RIGHT");
static_assert(offsetof(CKeyboardState, right) == 0x22C, "CKeyboardState::right");
static_assert(offsetof(CKeyboardState, ENTER) == 0x23C, "CKeyboardState::ENTER");
static_assert(offsetof(CKeyboardState, enter) == 0x23C, "CKeyboardState::enter");
static_assert(offsetof(CKeyboardState, BACKSP) == 0x254, "CKeyboardState::BACKSP");
static_assert(offsetof(CKeyboardState, back) == 0x254, "CKeyboardState::back");
static_assert(offsetof(CKeyboardState, EXTENTER) == 0x25A, "CKeyboardState::EXTENTER");
static_assert(offsetof(CKeyboardState, extenter) == 0x25A, "CKeyboardState::extenter");
static_assert(offsetof(CKeyboardState, LSHIFT) == 0x25C, "CKeyboardState::LSHIFT");
static_assert(offsetof(CKeyboardState, lshift) == 0x25C, "CKeyboardState::lshift");
static_assert(offsetof(CKeyboardState, RSHIFT) == 0x25E, "CKeyboardState::RSHIFT");
static_assert(offsetof(CKeyboardState, rshift) == 0x25E, "CKeyboardState::rshift");
static_assert(offsetof(CKeyboardState, LCTRL) == 0x262, "CKeyboardState::LCTRL");
static_assert(offsetof(CKeyboardState, lctrl) == 0x262, "CKeyboardState::lctrl");
static_assert(offsetof(CKeyboardState, RCTRL) == 0x264, "CKeyboardState::RCTRL");
static_assert(offsetof(CKeyboardState, rctrl) == 0x264, "CKeyboardState::rctrl");
static_assert(sizeof(CKeyboardState) == 0x270, "CKeyboardState");
static_assert(offsetof(CMenuManager, m_bMenuActive) == 0x111, "CMenuManager::m_bMenuActive");
static_assert(offsetof(CMenuManager, m_nCurrScreen) == 0x548, "CMenuManager::m_nCurrScreen");
static_assert(offsetof(CMenuManager, m_nCurrentMenuPage) == 0x548, "CMenuManager::m_nCurrentMenuPage");
static_assert(offsetof(CMenuManager, m_nCurrOption) == 0x54C, "CMenuManager::m_nCurrOption");
static_assert(offsetof(CMenuManager, m_nCurrentMenuEntry) == 0x54C, "CMenuManager::m_nCurrentMenuEntry");
static_assert(offsetof(CMenuManager, m_nCurrSaveSlot) == 0x55C, "CMenuManager::m_nCurrSaveSlot");
static_assert(offsetof(CMenuManager, m_nCurrentSaveSlot) == 0x55C, "CMenuManager::m_nCurrentSaveSlot");
static_assert(sizeof(CMenuManager) == 0x564, "CMenuManager");
static_assert(sizeof(CMessages) == 0x1, "CMessages");
static_assert(sizeof(CMissionCleanup) == 0x194, "CMissionCleanup");
static_assert(sizeof(CModelInfo) == 0x1, "CModelInfo");
static_assert(offsetof(CMouseControllerState, LMB) == 0x0, "CMouseControllerState::LMB");
static_assert(sizeof(((CMouseControllerState *)0)->LMB) == 1, "CMouseControllerState::LMB: plugin-sdk's size");
static_assert(offsetof(CMouseControllerState, lmb) == 0x0, "CMouseControllerState::lmb");
static_assert(sizeof(((CMouseControllerState *)0)->lmb) == 1, "CMouseControllerState::lmb: plugin-sdk's size");
static_assert(offsetof(CMouseControllerState, WHEELUP) == 0x3, "CMouseControllerState::WHEELUP");
static_assert(sizeof(((CMouseControllerState *)0)->WHEELUP) == 1, "CMouseControllerState::WHEELUP: plugin-sdk's size");
static_assert(offsetof(CMouseControllerState, wheelUp) == 0x3, "CMouseControllerState::wheelUp");
static_assert(sizeof(((CMouseControllerState *)0)->wheelUp) == 1, "CMouseControllerState::wheelUp: plugin-sdk's size");
static_assert(offsetof(CMouseControllerState, WHEELDN) == 0x4, "CMouseControllerState::WHEELDN");
static_assert(sizeof(((CMouseControllerState *)0)->WHEELDN) == 1, "CMouseControllerState::WHEELDN: plugin-sdk's size");
static_assert(offsetof(CMouseControllerState, wheelDown) == 0x4, "CMouseControllerState::wheelDown");
static_assert(sizeof(((CMouseControllerState *)0)->wheelDown) == 1, "CMouseControllerState::wheelDown: plugin-sdk's size");
static_assert(offsetof(CMouseControllerState, x) == 0x8, "CMouseControllerState::x");
static_assert(sizeof(CMouseControllerState) == 0x10, "CMouseControllerState");
static_assert(offsetof(COnscreenTimerEntry, m_nTimerOffset) == 0x0, "COnscreenTimerEntry::m_nTimerOffset");
static_assert(offsetof(COnscreenTimerEntry, m_nCounterOffset) == 0x4, "COnscreenTimerEntry::m_nCounterOffset");
static_assert(offsetof(COnscreenTimerEntry, m_aTimerText) == 0x8, "COnscreenTimerEntry::m_aTimerText");
static_assert(offsetof(COnscreenTimerEntry, m_szTimerTextKey) == 0x8, "COnscreenTimerEntry::m_szTimerTextKey");
static_assert(offsetof(COnscreenTimerEntry, m_aCounterText) == 0x12, "COnscreenTimerEntry::m_aCounterText");
static_assert(offsetof(COnscreenTimerEntry, m_szCounterTextKey) == 0x12, "COnscreenTimerEntry::m_szCounterTextKey");
static_assert(offsetof(COnscreenTimerEntry, m_nType) == 0x1C, "COnscreenTimerEntry::m_nType");
static_assert(sizeof(COnscreenTimerEntry) == 0x74, "COnscreenTimerEntry");
static_assert(offsetof(COnscreenTimer, m_sEntries) == 0x0, "COnscreenTimer::m_sEntries");
static_assert(offsetof(COnscreenTimer, m_bDisabled) == 0x75, "COnscreenTimer::m_bDisabled");
static_assert(sizeof(COnscreenTimer) == 0x78, "COnscreenTimer");
static_assert(sizeof(CPacManPickups) == 0x1, "CPacManPickups");
static_assert(offsetof(CPad, NewState) == 0x0, "CPad::NewState");
static_assert(offsetof(CPad, OldState) == 0x2A, "CPad::OldState");
static_assert(offsetof(CPad, Mode) == 0xD4, "CPad::Mode");
static_assert(offsetof(CPad, bHornHistory) == 0xD9, "CPad::bHornHistory");
static_assert(offsetof(CPad, iCurrHornHistory) == 0xDE, "CPad::iCurrHornHistory");
static_assert(offsetof(CPad, DisablePlayerControls) == 0xDF, "CPad::DisablePlayerControls");
static_assert(offsetof(CPad, bApplyBrakes) == 0xE0, "CPad::bApplyBrakes");
static_assert(sizeof(CPad) == 0xFC, "CPad");
static_assert(sizeof(CPager) == 0x164, "CPager");
static_assert(sizeof(CParticle) == 0x68, "CParticle");
static_assert(offsetof(CParticleObject, m_nRemoveTimer) == 0x58, "CParticleObject::m_nRemoveTimer");
static_assert(offsetof(CParticleObject, m_Type) == 0x5C, "CParticleObject::m_Type");
static_assert(offsetof(CParticleObject, m_eType) == 0x5C, "CParticleObject::m_eType");
static_assert(offsetof(CParticleObject, m_nState) == 0x68, "CParticleObject::m_nState");
static_assert(offsetof(CParticleObject, m_vecTarget) == 0x6C, "CParticleObject::m_vecTarget");
static_assert(offsetof(CParticleObject, m_fSize) == 0x7C, "CParticleObject::m_fSize");
static_assert(offsetof(CParticleObject, m_Color) == 0x80, "CParticleObject::m_Color");
static_assert(offsetof(CParticleObject, m_color) == 0x80, "CParticleObject::m_color");
static_assert(offsetof(CParticleObject, m_bRemove) == 0x84, "CParticleObject::m_bRemove");
static_assert(sizeof(CParticleObject) == 0x88, "CParticleObject");
static_assert(offsetof(CPathNode, pos) == 0x0, "CPathNode::pos");
static_assert(offsetof(CPathNode, m_vecPos) == 0x0, "CPathNode::m_vecPos");
static_assert(offsetof(CPathNode, firstLink) == 0x18, "CPathNode::firstLink");
static_assert(offsetof(CPathNode, m_nFirstLink) == 0x18, "CPathNode::m_nFirstLink");
static_assert(offsetof(CPathNode, numLinks) == 0x1A, "CPathNode::numLinks");
static_assert(offsetof(CPathNode, m_nNumLinks) == 0x1A, "CPathNode::m_nNumLinks");
static_assert(sizeof(CPathNode) == 0x20, "CPathNode");
static_assert(offsetof(CPathFind, m_pathNodes) == 0x0, "CPathFind::m_pathNodes");
static_assert(offsetof(CPathFind, m_aPathNodes) == 0x0, "CPathFind::m_aPathNodes");
static_assert(offsetof(CPathFind, m_connections) == 0x3434A, "CPathFind::m_connections");
static_assert(offsetof(CPathFind, m_anConnections) == 0x3434A, "CPathFind::m_anConnections");
static_assert(offsetof(CPathFind, m_numPathNodes) == 0x45BD8, "CPathFind::m_numPathNodes");
static_assert(offsetof(CPathFind, m_nNumPathNodes) == 0x45BD8, "CPathFind::m_nNumPathNodes");
static_assert(offsetof(CPathFind, m_numCarPathNodes) == 0x45BDC, "CPathFind::m_numCarPathNodes");
static_assert(offsetof(CPathFind, m_nNumCarPathNodes) == 0x45BDC, "CPathFind::m_nNumCarPathNodes");
static_assert(sizeof(CPathFind) == 0x49BF4, "CPathFind");
static_assert(offsetof(CPedModelInfo, m_animGroup) == 0x34, "CPedModelInfo::m_animGroup");
static_assert(offsetof(CPedModelInfo, m_nAnimGroupId) == 0x34, "CPedModelInfo::m_nAnimGroupId");
static_assert(offsetof(CPedModelInfo, m_pedType) == 0x38, "CPedModelInfo::m_pedType");
static_assert(offsetof(CPedModelInfo, m_nPedType) == 0x38, "CPedModelInfo::m_nPedType");
static_assert(offsetof(CPedModelInfo, m_pedStatType) == 0x3C, "CPedModelInfo::m_pedStatType");
static_assert(offsetof(CPedModelInfo, m_nPedStatType) == 0x3C, "CPedModelInfo::m_nPedStatType");
static_assert(offsetof(CPedModelInfo, m_carsCanDrive) == 0x40, "CPedModelInfo::m_carsCanDrive");
static_assert(offsetof(CPedModelInfo, m_nCarsCanDriveMask) == 0x40, "CPedModelInfo::m_nCarsCanDriveMask");
static_assert(sizeof(CPedModelInfo) == 0x48, "CPedModelInfo");
static_assert(offsetof(CPedStats, m_flags) == 0x30, "CPedStats::m_flags");
static_assert(sizeof(CPedStats) == 0x34, "CPedStats");
static_assert(offsetof(CPedType, m_flag) == 0x0, "CPedType::m_flag");
static_assert(sizeof(((CPedType *)0)->m_flag) == 4, "CPedType::m_flag: plugin-sdk's size");
static_assert(offsetof(CPedType, m_Type) == 0x0, "CPedType::m_Type");
static_assert(sizeof(((CPedType *)0)->m_Type) == 4, "CPedType::m_Type: plugin-sdk's size");
static_assert(sizeof(CPedType) == 0x20, "CPedType");
static_assert(offsetof(CPhone, m_vecPos) == 0x0, "CPhone::m_vecPos");
static_assert(offsetof(CPhone, m_pEntity) == 0x28, "CPhone::m_pEntity");
static_assert(offsetof(CPhone, m_nState) == 0x2C, "CPhone::m_nState");
static_assert(offsetof(CPhone, m_visibleToCam) == 0x30, "CPhone::m_visibleToCam");
static_assert(offsetof(CPhone, m_bVisibleToCam) == 0x30, "CPhone::m_bVisibleToCam");
static_assert(sizeof(CPhone) == 0x34, "CPhone");
static_assert(offsetof(CPhoneInfo, m_nMax) == 0x0, "CPhoneInfo::m_nMax");
static_assert(offsetof(CPhoneInfo, m_nScriptPhonesMax) == 0x4, "CPhoneInfo::m_nScriptPhonesMax");
static_assert(offsetof(CPhoneInfo, m_aPhones) == 0x8, "CPhoneInfo::m_aPhones");
static_assert(sizeof(CPhoneInfo) == 0xA30, "CPhoneInfo");
static_assert(offsetof(CPickup, m_eType) == 0x0, "CPickup::m_eType");
static_assert(offsetof(CPickup, m_nPickupType) == 0x0, "CPickup::m_nPickupType");
static_assert(offsetof(CPickup, m_bRemoved) == 0x1, "CPickup::m_bRemoved");
static_assert(offsetof(CPickup, m_nQuantity) == 0x2, "CPickup::m_nQuantity");
static_assert(offsetof(CPickup, m_pObject) == 0x4, "CPickup::m_pObject");
static_assert(offsetof(CPickup, m_nTimer) == 0x8, "CPickup::m_nTimer");
static_assert(offsetof(CPickup, m_eModelIndex) == 0xC, "CPickup::m_eModelIndex");
static_assert(sizeof(((CPickup *)0)->m_eModelIndex) == 2, "CPickup::m_eModelIndex: plugin-sdk's size");
static_assert(offsetof(CPickup, m_nModelIndex) == 0xC, "CPickup::m_nModelIndex");
static_assert(sizeof(((CPickup *)0)->m_nModelIndex) == 2, "CPickup::m_nModelIndex: plugin-sdk's size");
static_assert(offsetof(CPickup, m_nIndex) == 0xE, "CPickup::m_nIndex");
static_assert(offsetof(CPickup, m_nReferenceIndex) == 0xE, "CPickup::m_nReferenceIndex");
static_assert(offsetof(CPickup, m_vecPos) == 0x10, "CPickup::m_vecPos");
static_assert(sizeof(CPickup) == 0x1C, "CPickup");
static_assert(sizeof(CPickups) == 0x1, "CPickups");
static_assert(offsetof(CPlane, m_bIsDropOffCesna) == 0x29A, "CPlane::m_bIsDropOffCesna");
static_assert(sizeof(CPlane) == 0x29C, "CPlane");
static_assert(offsetof(CPlayerInfo, m_pPed) == 0x0, "CPlayerInfo::m_pPed");
static_assert(offsetof(CPlayerInfo, m_pRemoteVehicle) == 0x4, "CPlayerInfo::m_pRemoteVehicle");
static_assert(offsetof(CPlayerInfo, m_nMoney) == 0xAC, "CPlayerInfo::m_nMoney");
static_assert(offsetof(CPlayerInfo, m_nVisibleMoney) == 0xB0, "CPlayerInfo::m_nVisibleMoney");
static_assert(offsetof(CPlayerInfo, m_nDisplayMoney) == 0xB0, "CPlayerInfo::m_nDisplayMoney");
static_assert(offsetof(CPlayerInfo, m_nCollectedPackages) == 0xB4, "CPlayerInfo::m_nCollectedPackages");
static_assert(offsetof(CPlayerInfo, m_nCollectablesCollected) == 0xB4, "CPlayerInfo::m_nCollectablesCollected");
static_assert(offsetof(CPlayerInfo, m_nTotalPackages) == 0xB8, "CPlayerInfo::m_nTotalPackages");
static_assert(offsetof(CPlayerInfo, m_nCollectablesTotal) == 0xB8, "CPlayerInfo::m_nCollectablesTotal");
static_assert(offsetof(CPlayerInfo, m_WBState) == 0xD8, "CPlayerInfo::m_WBState");
static_assert(sizeof(((CPlayerInfo *)0)->m_WBState) == 1, "CPlayerInfo::m_WBState: plugin-sdk's size");
static_assert(offsetof(CPlayerInfo, m_nPlayerState) == 0xD8, "CPlayerInfo::m_nPlayerState");
static_assert(sizeof(((CPlayerInfo *)0)->m_nPlayerState) == 1, "CPlayerInfo::m_nPlayerState: plugin-sdk's size");
static_assert(offsetof(CPlayerInfo, m_bInRemoteMode) == 0xE0, "CPlayerInfo::m_bInRemoteMode");
static_assert(sizeof(((CPlayerInfo *)0)->m_bInRemoteMode) == 1, "CPlayerInfo::m_bInRemoteMode: plugin-sdk's size");
static_assert(offsetof(CPlayerInfo, m_bFadeAfterRemoteVehicleExplosion) == 0xE0, "CPlayerInfo::m_bFadeAfterRemoteVehicleExplosion");
static_assert(sizeof(((CPlayerInfo *)0)->m_bFadeAfterRemoteVehicleExplosion) == 1, "CPlayerInfo::m_bFadeAfterRemoteVehicleExplosion: plugin-sdk's size");
static_assert(offsetof(CPlayerInfo, m_bInfiniteSprint) == 0x114, "CPlayerInfo::m_bInfiniteSprint");
static_assert(offsetof(CPlayerInfo, m_bGetOutOfJailFree) == 0x116, "CPlayerInfo::m_bGetOutOfJailFree");
static_assert(offsetof(CPlayerInfo, m_bGetOutOfHospitalFree) == 0x117, "CPlayerInfo::m_bGetOutOfHospitalFree");
static_assert(sizeof(CPlayerInfo) == 0x13C, "CPlayerInfo");
static_assert(offsetof(CPlayerPed, m_pWanted) == 0x53C, "CPlayerPed::m_pWanted");
static_assert(offsetof(CPlayerPed, m_pArrestingCop) == 0x540, "CPlayerPed::m_pArrestingCop");
static_assert(offsetof(CPlayerPed, m_fMoveSpeed) == 0x544, "CPlayerPed::m_fMoveSpeed");
static_assert(offsetof(CPlayerPed, m_nSelectedWepSlot) == 0x554, "CPlayerPed::m_nSelectedWepSlot");
static_assert(sizeof(((CPlayerPed *)0)->m_nSelectedWepSlot) == 1, "CPlayerPed::m_nSelectedWepSlot: plugin-sdk's size");
static_assert(offsetof(CPlayerPed, m_nHitAnimDelayTimer) == 0x55C, "CPlayerPed::m_nHitAnimDelayTimer");
static_assert(offsetof(CPlayerPed, m_fAttackButtonCounter) == 0x560, "CPlayerPed::m_fAttackButtonCounter");
static_assert(offsetof(CPlayerPed, m_bHaveTargetSelected) == 0x564, "CPlayerPed::m_bHaveTargetSelected");
static_assert(offsetof(CPlayerPed, m_bAdrenalineActive) == 0x57C, "CPlayerPed::m_bAdrenalineActive");
static_assert(offsetof(CPlayerPed, m_nAdrenalineTime) == 0x580, "CPlayerPed::m_nAdrenalineTime");
static_assert(offsetof(CPlayerPed, m_bCanBeDamaged) == 0x584, "CPlayerPed::m_bCanBeDamaged");
static_assert(offsetof(CPlayerPed, m_fFPSMoveHeading) == 0x5EC, "CPlayerPed::m_fFPSMoveHeading");
static_assert(sizeof(CPlayerPed) == 0x5F0, "CPlayerPed");
static_assert(sizeof(CPointLights) == 0x1, "CPointLights");
static_assert(sizeof(CPools) == 0x1, "CPools");
static_assert(sizeof(CPopulation) == 0x1, "CPopulation");
static_assert(sizeof(CProjectile) == 0x198, "CProjectile");
static_assert(offsetof(CProjectileInfo, m_eWeaponType) == 0x0, "CProjectileInfo::m_eWeaponType");
static_assert(offsetof(CProjectileInfo, m_nWeaponType) == 0x0, "CProjectileInfo::m_nWeaponType");
static_assert(offsetof(CProjectileInfo, m_pSource) == 0x4, "CProjectileInfo::m_pSource");
static_assert(offsetof(CProjectileInfo, m_pCreator) == 0x4, "CProjectileInfo::m_pCreator");
static_assert(offsetof(CProjectileInfo, m_bInUse) == 0xC, "CProjectileInfo::m_bInUse");
static_assert(offsetof(CProjectileInfo, m_bActive) == 0xC, "CProjectileInfo::m_bActive");
static_assert(sizeof(CProjectileInfo) == 0x1C, "CProjectileInfo");
static_assert(sizeof(CPtrList) == 0x4, "CPtrList");
static_assert(sizeof(CPtrNode) == 0xC, "CPtrNode");
static_assert(sizeof(CRadar) == 0x1, "CRadar");
static_assert(offsetof(CReference, next) == 0x0, "CReference::next");
static_assert(offsetof(CReference, m_pNext) == 0x0, "CReference::m_pNext");
static_assert(offsetof(CReference, pentity) == 0x4, "CReference::pentity");
static_assert(offsetof(CReference, m_ppEntity) == 0x4, "CReference::m_ppEntity");
static_assert(sizeof(CReference) == 0x8, "CReference");
static_assert(sizeof(CReferences) == 0x1, "CReferences");
static_assert(sizeof(CRemote) == 0x1, "CRemote");
static_assert(sizeof(CRenderer) == 0x1, "CRenderer");
static_assert(sizeof(CRestart) == 0x1, "CRestart");
static_assert(sizeof(CRubbish) == 0x1, "CRubbish");
static_assert(offsetof(CRunningScript, next) == 0x0, "CRunningScript::next");
static_assert(offsetof(CRunningScript, m_pNext) == 0x0, "CRunningScript::m_pNext");
static_assert(offsetof(CRunningScript, m_abScriptName) == 0x8, "CRunningScript::m_abScriptName");
static_assert(offsetof(CRunningScript, m_szName) == 0x8, "CRunningScript::m_szName");
static_assert(offsetof(CRunningScript, m_nIp) == 0x10, "CRunningScript::m_nIp");
static_assert(offsetof(CRunningScript, m_anLocalVariables) == 0x30, "CRunningScript::m_anLocalVariables");
static_assert(offsetof(CRunningScript, m_bCondResult) == 0x78, "CRunningScript::m_bCondResult");
static_assert(offsetof(CRunningScript, m_bIsMissionScript) == 0x79, "CRunningScript::m_bIsMissionScript");
static_assert(offsetof(CRunningScript, m_bUseMissionCleanup) == 0x79, "CRunningScript::m_bUseMissionCleanup");
static_assert(offsetof(CRunningScript, m_nWakeTime) == 0x7C, "CRunningScript::m_nWakeTime");
static_assert(sizeof(((CRunningScript *)0)->m_nWakeTime) == 4, "CRunningScript::m_nWakeTime: plugin-sdk's size");
static_assert(offsetof(CRunningScript, m_nAndOrState) == 0x80, "CRunningScript::m_nAndOrState");
static_assert(offsetof(CRunningScript, m_nLogicalOp) == 0x80, "CRunningScript::m_nLogicalOp");
static_assert(offsetof(CRunningScript, m_bNotFlag) == 0x82, "CRunningScript::m_bNotFlag");
static_assert(offsetof(CRunningScript, m_bMissionFlag) == 0x85, "CRunningScript::m_bMissionFlag");
static_assert(offsetof(CRunningScript, m_bIsMission) == 0x85, "CRunningScript::m_bIsMission");
static_assert(sizeof(CRunningScript) == 0x88, "CRunningScript");
static_assert(sizeof(CShadows) == 0x1, "CShadows");
static_assert(sizeof(CShotInfo) == 0x2C, "CShotInfo");
static_assert(sizeof(CSpecialParticleStuff) == 0x1, "CSpecialParticleStuff");
static_assert(sizeof(CSprite2d) == 0x4, "CSprite2d");
static_assert(sizeof(CStats) == 0x1, "CStats");
static_assert(sizeof(CStoredCollPoly) == 0x28, "CStoredCollPoly");
static_assert(sizeof(CStreaming) == 0x1, "CStreaming");
static_assert(offsetof(CStreamingInfo, cdPosn) == 0xC, "CStreamingInfo::cdPosn");
static_assert(offsetof(CStreamingInfo, m_nCdPosn) == 0xC, "CStreamingInfo::m_nCdPosn");
static_assert(offsetof(CStreamingInfo, cdSize) == 0x10, "CStreamingInfo::cdSize");
static_assert(offsetof(CStreamingInfo, m_nCdSize) == 0x10, "CStreamingInfo::m_nCdSize");
static_assert(offsetof(CStreamingInfo, m_loadState) == 0x8, "CStreamingInfo::m_loadState");
static_assert(offsetof(CStreamingInfo, m_nLoadState) == 0x8, "CStreamingInfo::m_nLoadState");
static_assert(sizeof(CStreamingInfo) == 0x14, "CStreamingInfo");
static_assert(sizeof(CText) == 0x14, "CText");
static_assert(offsetof(tBuildingSwap, m_pBuilding) == 0x0, "tBuildingSwap::m_pBuilding");
static_assert(offsetof(tBuildingSwap, m_nNewModel) == 0x4, "tBuildingSwap::m_nNewModel");
static_assert(offsetof(tBuildingSwap, m_nOldModel) == 0x8, "tBuildingSwap::m_nOldModel");
static_assert(sizeof(tBuildingSwap) == 0xC, "tBuildingSwap");
static_assert(offsetof(script_sphere_struct, m_bInUse) == 0x0, "script_sphere_struct::m_bInUse");
static_assert(offsetof(script_sphere_struct, m_vecCenter) == 0x8, "script_sphere_struct::m_vecCenter");
static_assert(offsetof(script_sphere_struct, m_fRadius) == 0x14, "script_sphere_struct::m_fRadius");
static_assert(sizeof(script_sphere_struct) == 0x18, "script_sphere_struct");
static_assert(sizeof(CTheScripts) == 0x1, "CTheScripts");
static_assert(sizeof(CTheZones) == 0x1, "CTheZones");
static_assert(sizeof(CTimeCycle) == 0x1, "CTimeCycle");
static_assert(sizeof(CTimer) == 0x1, "CTimer");
static_assert(sizeof(CTrafficLights) == 0x1, "CTrafficLights");
static_assert(sizeof(CTrainDoor) == 0x18, "CTrainDoor");
static_assert(offsetof(CTrain, Doors) == 0x2A8, "CTrain::Doors");
static_assert(offsetof(CTrain, m_aTrainDoors) == 0x2A8, "CTrain::m_aTrainDoors");
static_assert(sizeof(CTrain) == 0x2E4, "CTrain");
static_assert(sizeof(CTreadable) == 0x94, "CTreadable");
static_assert(sizeof(CTxdStore) == 0x1, "CTxdStore");
static_assert(sizeof(CUserDisplay) == 0x1, "CUserDisplay");
static_assert(offsetof(CVehicleModelInfo, m_vehicleType) == 0x58, "CVehicleModelInfo::m_vehicleType");
static_assert(sizeof(((CVehicleModelInfo *)0)->m_vehicleType) == 4, "CVehicleModelInfo::m_vehicleType: plugin-sdk's size");
static_assert(offsetof(CVehicleModelInfo, m_nVehicleType) == 0x58, "CVehicleModelInfo::m_nVehicleType");
static_assert(sizeof(((CVehicleModelInfo *)0)->m_nVehicleType) == 4, "CVehicleModelInfo::m_nVehicleType: plugin-sdk's size");
static_assert(offsetof(CVehicleModelInfo, m_numDoors) == 0x64, "CVehicleModelInfo::m_numDoors");
static_assert(sizeof(((CVehicleModelInfo *)0)->m_numDoors) == 4, "CVehicleModelInfo::m_numDoors: plugin-sdk's size");
static_assert(offsetof(CVehicleModelInfo, m_nNumDoors) == 0x64, "CVehicleModelInfo::m_nNumDoors");
static_assert(sizeof(((CVehicleModelInfo *)0)->m_nNumDoors) == 4, "CVehicleModelInfo::m_nNumDoors: plugin-sdk's size");
static_assert(offsetof(CVehicleModelInfo, m_positions) == 0x74, "CVehicleModelInfo::m_positions");
static_assert(offsetof(CVehicleModelInfo, m_vecDummyPos) == 0x74, "CVehicleModelInfo::m_vecDummyPos");
static_assert(sizeof(CVehicleModelInfo) == 0x1F8, "CVehicleModelInfo");
static_assert(sizeof(CVisibilityPlugins) == 0x1, "CVisibilityPlugins");
static_assert(offsetof(CWanted, m_nChaos) == 0x0, "CWanted::m_nChaos");
static_assert(offsetof(CWanted, m_nChaosLevel) == 0x0, "CWanted::m_nChaosLevel");
static_assert(offsetof(CWanted, m_fCrimeSensitivity) == 0xC, "CWanted::m_fCrimeSensitivity");
static_assert(offsetof(CWanted, m_fMultiplier) == 0xC, "CWanted::m_fMultiplier");
static_assert(offsetof(CWanted, m_CurrentCops) == 0x10, "CWanted::m_CurrentCops");
static_assert(offsetof(CWanted, m_nCopsInPursuit) == 0x10, "CWanted::m_nCopsInPursuit");
static_assert(offsetof(CWanted, m_RoadblockDensity) == 0x14, "CWanted::m_RoadblockDensity");
static_assert(sizeof(((CWanted *)0)->m_RoadblockDensity) == 2, "CWanted::m_RoadblockDensity: plugin-sdk's size");
static_assert(offsetof(CWanted, m_nChanceOnRoadBlock) == 0x14, "CWanted::m_nChanceOnRoadBlock");
static_assert(sizeof(((CWanted *)0)->m_nChanceOnRoadBlock) == 2, "CWanted::m_nChanceOnRoadBlock: plugin-sdk's size");
static_assert(offsetof(CWanted, m_nWantedLevel) == 0x18, "CWanted::m_nWantedLevel");
static_assert(offsetof(CWanted, m_aCrimes) == 0x1C, "CWanted::m_aCrimes");
static_assert(offsetof(CWanted, m_aCrimesBeingQd) == 0x1C, "CWanted::m_aCrimesBeingQd");
static_assert(offsetof(CWanted, m_pCops) == 0x1DC, "CWanted::m_pCops");
static_assert(offsetof(CWanted, m_apCopsInPursuit) == 0x1DC, "CWanted::m_apCopsInPursuit");
static_assert(sizeof(CWanted) == 0x204, "CWanted");
static_assert(offsetof(CWaterCannon, m_nId) == 0x0, "CWaterCannon::m_nId");
static_assert(offsetof(CWaterCannon, m_abUsed) == 0x18C, "CWaterCannon::m_abUsed");
static_assert(sizeof(CWaterCannon) == 0x19C, "CWaterCannon");
static_assert(sizeof(CWaterCannons) == 0x1, "CWaterCannons");
static_assert(sizeof(CWaterLevel) == 0x1, "CWaterLevel");
static_assert(offsetof(CWeaponInfo, m_eWeaponFire) == 0x0, "CWeaponInfo::m_eWeaponFire");
static_assert(offsetof(CWeaponInfo, m_nAmountofAmmunition) == 0x10, "CWeaponInfo::m_nAmountofAmmunition");
static_assert(sizeof(((CWeaponInfo *)0)->m_nAmountofAmmunition) == 4, "CWeaponInfo::m_nAmountofAmmunition: plugin-sdk's size");
static_assert(offsetof(CWeaponInfo, m_vecFireOffset) == 0x28, "CWeaponInfo::m_vecFireOffset");
static_assert(offsetof(CWeaponInfo, m_AnimToPlay) == 0x34, "CWeaponInfo::m_AnimToPlay");
static_assert(sizeof(((CWeaponInfo *)0)->m_AnimToPlay) == 4, "CWeaponInfo::m_AnimToPlay: plugin-sdk's size");
static_assert(offsetof(CWeaponInfo, m_nAnimToPlay) == 0x34, "CWeaponInfo::m_nAnimToPlay");
static_assert(sizeof(((CWeaponInfo *)0)->m_nAnimToPlay) == 4, "CWeaponInfo::m_nAnimToPlay: plugin-sdk's size");
static_assert(offsetof(CWeaponInfo, m_nModelId) == 0x4C, "CWeaponInfo::m_nModelId");
static_assert(sizeof(CWeaponInfo) == 0x54, "CWeaponInfo");
static_assert(sizeof(CWeather) == 0x1, "CWeather");
static_assert(sizeof(CWorld) == 0x1, "CWorld");
static_assert(offsetof(CZone, name) == 0x0, "CZone::name");
static_assert(offsetof(CZone, m_aName) == 0x0, "CZone::m_aName");
static_assert(sizeof(CZone) == 0x38, "CZone");
static_assert(offsetof(C_PcSave, nErrorCode) == 0x0, "C_PcSave::nErrorCode");
static_assert(sizeof(((C_PcSave *)0)->nErrorCode) == 4, "C_PcSave::nErrorCode: plugin-sdk's size");
static_assert(sizeof(C_PcSave) == 0x4, "C_PcSave");
static_assert(offsetof(CoopScriptState, player) == 0x0, "CoopScriptState::player");
static_assert(offsetof(CoopScriptState, car) == 0x1, "CoopScriptState::car");
static_assert(offsetof(CoopScriptState, stuntTurn) == 0x2, "CoopScriptState::stuntTurn");
static_assert(offsetof(CoopScriptState, guestOnlyIp) == 0x4, "CoopScriptState::guestOnlyIp");
static_assert(offsetof(CoopScriptState, guestOnlyFrame) == 0x8, "CoopScriptState::guestOnlyFrame");
static_assert(offsetof(CoopScriptState, guestLocate) == 0xC, "CoopScriptState::guestLocate");
static_assert(offsetof(CoopScriptState, sceneStart) == 0xD, "CoopScriptState::sceneStart");
static_assert(sizeof(CoopScriptState) == 0x10, "CoopScriptState");
static_assert(offsetof(GlobalScene, camera) == 0x4, "GlobalScene::camera");
static_assert(offsetof(GlobalScene, m_pCamera) == 0x4, "GlobalScene::m_pCamera");
static_assert(sizeof(GlobalScene) == 0x8, "GlobalScene");
static_assert(offsetof(RsGlobalType, width) == 0x4, "RsGlobalType::width");
static_assert(offsetof(RsGlobalType, height) == 0x8, "RsGlobalType::height");
static_assert(offsetof(RsGlobalType, maximumWidth) == 0xC, "RsGlobalType::maximumWidth");
static_assert(offsetof(RsGlobalType, screenWidth) == 0xC, "RsGlobalType::screenWidth");
static_assert(offsetof(RsGlobalType, maximumHeight) == 0x10, "RsGlobalType::maximumHeight");
static_assert(offsetof(RsGlobalType, screenHeight) == 0x10, "RsGlobalType::screenHeight");
static_assert(offsetof(RsGlobalType, maxFPS) == 0x14, "RsGlobalType::maxFPS");
static_assert(sizeof(RsGlobalType) == 0x44, "RsGlobalType");
static_assert(sizeof(TxdDef) == 0x1C, "TxdDef");
static_assert(offsetof(cAudioCollision, m_pEntity1) == 0x0, "cAudioCollision::m_pEntity1");
static_assert(offsetof(cAudioCollision, m_pEntity2) == 0x4, "cAudioCollision::m_pEntity2");
static_assert(offsetof(cAudioCollision, m_fIntensity2) == 0x10, "cAudioCollision::m_fIntensity2");
static_assert(offsetof(cAudioCollision, m_vecPosition) == 0x14, "cAudioCollision::m_vecPosition");
static_assert(sizeof(cAudioCollision) == 0x28, "cAudioCollision");
static_assert(offsetof(cAudioCollisionManager, m_asCollisions2) == 0x190, "cAudioCollisionManager::m_asCollisions2");
static_assert(sizeof(cAudioCollisionManager) == 0x354, "cAudioCollisionManager");
static_assert(offsetof(tSound, m_nEntityIndex) == 0x0, "tSound::m_nEntityIndex");
static_assert(offsetof(tSound, m_nSampleIndex) == 0x8, "tSound::m_nSampleIndex");
static_assert(offsetof(tSound, m_nVolume) == 0x18, "tSound::m_nVolume");
static_assert(offsetof(tSound, m_nLoopCount) == 0x20, "tSound::m_nLoopCount");
static_assert(offsetof(tSound, m_vecPos) == 0x3C, "tSound::m_vecPos");
static_assert(sizeof(tSound) == 0x5C, "tSound");
static_assert(offsetof(cAudioManager, m_asActiveSamples) == 0x1414, "cAudioManager::m_asActiveSamples");
static_assert(offsetof(tAudioEntity, m_nType) == 0x0, "tAudioEntity::m_nType");
static_assert(offsetof(tAudioEntity, m_pEntity) == 0x4, "tAudioEntity::m_pEntity");
static_assert(sizeof(tAudioEntity) == 0x28, "tAudioEntity");
static_assert(offsetof(cAudioManager, m_asAudioEntities) == 0x1DC8, "cAudioManager::m_asAudioEntities");
static_assert(offsetof(cAudioManager, m_sCollisionManager) == 0x477C, "cAudioManager::m_sCollisionManager");
static_assert(sizeof(cAudioManager) == 0x4B14, "cAudioManager");
static_assert(offsetof(cAudioScriptObject, AudioId) == 0x0, "cAudioScriptObject::AudioId");
static_assert(offsetof(cAudioScriptObject, m_nAudioId) == 0x0, "cAudioScriptObject::m_nAudioId");
static_assert(offsetof(cAudioScriptObject, Posn) == 0x4, "cAudioScriptObject::Posn");
static_assert(offsetof(cAudioScriptObject, m_vecPosition) == 0x4, "cAudioScriptObject::m_vecPosition");
static_assert(offsetof(cAudioScriptObject, AudioEntity) == 0x10, "cAudioScriptObject::AudioEntity");
static_assert(offsetof(cAudioScriptObject, m_nStatusIndex) == 0x10, "cAudioScriptObject::m_nStatusIndex");
static_assert(sizeof(cAudioScriptObject) == 0x14, "cAudioScriptObject");
static_assert(sizeof(cDMAudio) == 0x1, "cDMAudio");
static_assert(sizeof(cMusicManager) == 0x95C, "cMusicManager");
static_assert(offsetof(intro_script_rectangle, m_bIsUsed) == 0x0, "intro_script_rectangle::m_bIsUsed");
static_assert(offsetof(intro_script_rectangle, isUsed) == 0x0, "intro_script_rectangle::isUsed");
static_assert(offsetof(intro_script_rectangle, m_bBeforeFade) == 0x1, "intro_script_rectangle::m_bBeforeFade");
static_assert(offsetof(intro_script_rectangle, drawBeforeFade) == 0x1, "intro_script_rectangle::drawBeforeFade");
static_assert(offsetof(intro_script_rectangle, m_nTextureId) == 0x2, "intro_script_rectangle::m_nTextureId");
static_assert(offsetof(intro_script_rectangle, spriteIdx) == 0x2, "intro_script_rectangle::spriteIdx");
static_assert(offsetof(intro_script_rectangle, m_sRect) == 0x4, "intro_script_rectangle::m_sRect");
static_assert(offsetof(intro_script_rectangle, rect) == 0x4, "intro_script_rectangle::rect");
static_assert(offsetof(intro_script_rectangle, m_sColor) == 0x14, "intro_script_rectangle::m_sColor");
static_assert(offsetof(intro_script_rectangle, color) == 0x14, "intro_script_rectangle::color");
static_assert(sizeof(intro_script_rectangle) == 0x18, "intro_script_rectangle");
static_assert(offsetof(intro_text_line, m_fScaleX) == 0x0, "intro_text_line::m_fScaleX");
static_assert(offsetof(intro_text_line, letterWidth) == 0x0, "intro_text_line::letterWidth");
static_assert(offsetof(intro_text_line, m_fScaleY) == 0x4, "intro_text_line::m_fScaleY");
static_assert(offsetof(intro_text_line, letterHeight) == 0x4, "intro_text_line::letterHeight");
static_assert(offsetof(intro_text_line, m_sColor) == 0x8, "intro_text_line::m_sColor");
static_assert(offsetof(intro_text_line, color) == 0x8, "intro_text_line::color");
static_assert(offsetof(intro_text_line, m_bJustify) == 0xC, "intro_text_line::m_bJustify");
static_assert(offsetof(intro_text_line, justify) == 0xC, "intro_text_line::justify");
static_assert(offsetof(intro_text_line, m_bCentered) == 0xD, "intro_text_line::m_bCentered");
static_assert(offsetof(intro_text_line, centered) == 0xD, "intro_text_line::centered");
static_assert(offsetof(intro_text_line, m_bBackground) == 0xE, "intro_text_line::m_bBackground");
static_assert(offsetof(intro_text_line, withBackground) == 0xE, "intro_text_line::withBackground");
static_assert(offsetof(intro_text_line, m_bBackgroundOnly) == 0xF, "intro_text_line::m_bBackgroundOnly");
static_assert(offsetof(intro_text_line, backgroundOnly) == 0xF, "intro_text_line::backgroundOnly");
static_assert(offsetof(intro_text_line, m_fWrapX) == 0x10, "intro_text_line::m_fWrapX");
static_assert(offsetof(intro_text_line, wrapWidth) == 0x10, "intro_text_line::wrapWidth");
static_assert(offsetof(intro_text_line, m_fCenterSize) == 0x14, "intro_text_line::m_fCenterSize");
static_assert(offsetof(intro_text_line, centerWidth) == 0x14, "intro_text_line::centerWidth");
static_assert(offsetof(intro_text_line, m_sBackgroundColor) == 0x18, "intro_text_line::m_sBackgroundColor");
static_assert(offsetof(intro_text_line, backgroundBoxColor) == 0x18, "intro_text_line::backgroundBoxColor");
static_assert(offsetof(intro_text_line, m_bTextProportional) == 0x1C, "intro_text_line::m_bTextProportional");
static_assert(offsetof(intro_text_line, proportional) == 0x1C, "intro_text_line::proportional");
static_assert(offsetof(intro_text_line, m_bTextBeforeFade) == 0x1D, "intro_text_line::m_bTextBeforeFade");
static_assert(offsetof(intro_text_line, drawBeforeFade) == 0x1D, "intro_text_line::drawBeforeFade");
static_assert(offsetof(intro_text_line, m_bRightJustify) == 0x1E, "intro_text_line::m_bRightJustify");
static_assert(offsetof(intro_text_line, rightJustify) == 0x1E, "intro_text_line::rightJustify");
static_assert(offsetof(intro_text_line, m_nFont) == 0x20, "intro_text_line::m_nFont");
static_assert(offsetof(intro_text_line, font) == 0x20, "intro_text_line::font");
static_assert(offsetof(intro_text_line, m_fAtX) == 0x24, "intro_text_line::m_fAtX");
static_assert(offsetof(intro_text_line, xPosition) == 0x24, "intro_text_line::xPosition");
static_assert(offsetof(intro_text_line, m_fAtY) == 0x28, "intro_text_line::m_fAtY");
static_assert(offsetof(intro_text_line, yPosition) == 0x28, "intro_text_line::yPosition");
static_assert(offsetof(intro_text_line, m_Text) == 0x2C, "intro_text_line::m_Text");
static_assert(offsetof(intro_text_line, text) == 0x2C, "intro_text_line::text");
static_assert(sizeof(intro_text_line) == 0x414, "intro_text_line");
static_assert(offsetof(sRadarTrace, m_nColor) == 0x0, "sRadarTrace::m_nColor");
static_assert(offsetof(sRadarTrace, m_nColour) == 0x0, "sRadarTrace::m_nColour");
static_assert(offsetof(sRadarTrace, m_eBlipType) == 0x4, "sRadarTrace::m_eBlipType");
static_assert(offsetof(sRadarTrace, m_nBlipType) == 0x4, "sRadarTrace::m_nBlipType");
static_assert(offsetof(sRadarTrace, m_nEntityHandle) == 0x8, "sRadarTrace::m_nEntityHandle");
static_assert(offsetof(sRadarTrace, m_vec2DPos) == 0xC, "sRadarTrace::m_vec2DPos");
static_assert(offsetof(sRadarTrace, m_vecPos) == 0x14, "sRadarTrace::m_vecPos");
static_assert(offsetof(sRadarTrace, m_BlipIndex) == 0x20, "sRadarTrace::m_BlipIndex");
static_assert(offsetof(sRadarTrace, m_nBlipIndex) == 0x20, "sRadarTrace::m_nBlipIndex");
static_assert(offsetof(sRadarTrace, m_bDim) == 0x22, "sRadarTrace::m_bDim");
static_assert(offsetof(sRadarTrace, m_bInUse) == 0x23, "sRadarTrace::m_bInUse");
static_assert(offsetof(sRadarTrace, m_Radius) == 0x24, "sRadarTrace::m_Radius");
static_assert(offsetof(sRadarTrace, m_fSphereRadius) == 0x24, "sRadarTrace::m_fSphereRadius");
static_assert(offsetof(sRadarTrace, m_wScale) == 0x28, "sRadarTrace::m_wScale");
static_assert(sizeof(((sRadarTrace *)0)->m_wScale) == 2, "sRadarTrace::m_wScale: plugin-sdk's size");
static_assert(offsetof(sRadarTrace, m_nBlipSize) == 0x28, "sRadarTrace::m_nBlipSize");
static_assert(sizeof(((sRadarTrace *)0)->m_nBlipSize) == 2, "sRadarTrace::m_nBlipSize: plugin-sdk's size");
static_assert(offsetof(sRadarTrace, m_eBlipDisplay) == 0x2A, "sRadarTrace::m_eBlipDisplay");
static_assert(offsetof(sRadarTrace, m_nBlipDisplay) == 0x2A, "sRadarTrace::m_nBlipDisplay");
static_assert(offsetof(sRadarTrace, m_eRadarSprite) == 0x2C, "sRadarTrace::m_eRadarSprite");
static_assert(offsetof(sRadarTrace, m_nRadarSprite) == 0x2C, "sRadarTrace::m_nRadarSprite");
static_assert(sizeof(sRadarTrace) == 0x30, "sRadarTrace");
static_assert(offsetof(tMessage, m_pText) == 0x0, "tMessage::m_pText");
static_assert(offsetof(tMessage, m_nFlag) == 0x4, "tMessage::m_nFlag");
static_assert(offsetof(tMessage, m_nTime) == 0x8, "tMessage::m_nTime");
static_assert(offsetof(tMessage, m_nStartTime) == 0xC, "tMessage::m_nStartTime");
static_assert(offsetof(tMessage, m_nNumber) == 0x10, "tMessage::m_nNumber");
static_assert(offsetof(tMessage, m_pString) == 0x28, "tMessage::m_pString");
static_assert(sizeof(tMessage) == 0x2C, "tMessage");
static_assert(offsetof(tBigMessage, m_Stack) == 0x0, "tBigMessage::m_Stack");
static_assert(sizeof(tBigMessage) == 0xB0, "tBigMessage");

inline void CMatrix::SetRotate(float x, float y, float z) { return (this->*AsiFn<void (CMatrix::*)(float, float, float)>(A3(0x4b93a0, 0x4b9490, 0x4b9420)))(x, y, z); }
inline void CMatrix::SetRotateZ(float angle) { return (this->*AsiFn<void (CMatrix::*)(float)>(A3(0x4b9370, 0x4b9460, 0x4b93f0)))(angle); }
inline void CMatrix::SetRotateZOnly(float angle) { return (this->*AsiFn<void (CMatrix::*)(float)>(A3(0x4b9280, 0x4b9370, 0x4b9300)))(angle); }
inline void CMatrix::SetUnity() { return (this->*AsiFn<void (CMatrix::*)()>(A3(0x4b9010, 0x4b9100, 0x4b9090)))(); }
inline void CMatrix::UpdateRW() { return (this->*AsiFn<void (CMatrix::*)()>(A3(0x4b8ec0, 0x4b8fb0, 0x4b8f40)))(); }
inline unsigned int &C3dMarkers::NumActiveMarkers = *(unsigned int *)A3(0x8f2a08, 0x8f2abc, 0x902bfc);
inline C3dMarker (&C3dMarkers::m_aMarkerArray)[32] = *(C3dMarker (*)[32])A3(0x72d408, 0x72d408, 0x73d548);
inline void C3dMarkers::PlaceMarkerSet(unsigned int nId, unsigned short nType, CVector &point, float fSize, unsigned char bRed, unsigned char bGreen, unsigned char bBlue, unsigned char bAlpha, unsigned short nPulsePeriod, float fPulseFraction, short nRotateRate) { return AsiFn<void (__cdecl *)(unsigned int, unsigned short, CVector &, float, unsigned char, unsigned char, unsigned char, unsigned char, unsigned short, float, short)>(A3(0x51bb80, 0x51bdb0, 0x51bd40))(nId, nType, point, fSize, bRed, bGreen, bBlue, bAlpha, nPulsePeriod, fPulseFraction, nRotateRate); }
inline CAnimBlendAssociation *CAnimBlendAssocGroup::GetAnimation(unsigned int id) { return (this->*AsiFn<CAnimBlendAssociation *(CAnimBlendAssocGroup::*)(unsigned int)>(A3(0x4013d0, 0x4013d0, 0x4013d0)))(id); }
inline void CAnimBlendAssociation::SetCurrentTime(float time) { return (this->*AsiFn<void (CAnimBlendAssociation::*)(float)>(A3(0x401700, 0x401700, 0x401700)))(time); }
inline CAnimBlendAssociation *CAnimManager::AddAnimation(RpClump *clump, int groupId, int animId) { return AsiFn<CAnimBlendAssociation *(__cdecl *)(RpClump *, int, int)>(A3(0x403620, 0x403620, 0x403620))(clump, groupId, animId); }
inline CAnimBlendAssociation *CAnimManager::BlendAnimation(RpClump *clump, int groupId, int animId, float delta) { return AsiFn<CAnimBlendAssociation *(__cdecl *)(RpClump *, int, int, float)>(A3(0x403710, 0x403710, 0x403710))(clump, groupId, animId, delta); }
inline CVector &CPlaceable::GetPosition() { return (this->*AsiFn<CVector &(CPlaceable::*)()>(A3(0x4cbac0, 0x4cbb60, 0x4cbaf0)))(); }
inline void CPlaceable::SetHeading(float angle) { return (this->*AsiFn<void (CPlaceable::*)(float)>(A3(0x49fa00, 0x49faf0, 0x49fa80)))(angle); }
inline CVector CEntity::GetBoundCentre() { return (this->*AsiFn<CVector (CEntity::*)()>(A3(0x474290, 0x474290, 0x474290)))(); }
inline float CEntity::GetBoundRadius() { return (this->*AsiFn<float (CEntity::*)()>(A3(0x474310, 0x474310, 0x474310)))(); }
inline CRect CEntity::GetBoundRect() { return (this->*AsiFn<CRect (CEntity::*)()>((uintptr_t)vtbl[7]))(); }
inline float CEntity::GetDistanceFromCentreOfMassToBaseOfModel() { return (this->*AsiFn<float (CEntity::*)()>(A3(0x4755c0, 0x4755c0, 0x4755c0)))(); }
inline bool CEntity::GetIsOnScreen() { return (this->*AsiFn<bool (CEntity::*)()>(A3(0x474cc0, 0x474cc0, 0x474cc0)))(); }
inline bool CEntity::GetIsTouching(const CVector &posn, float radius) { return (this->*AsiFn<bool (CEntity::*)(const CVector &, float)>(A3(0x474c10, 0x474c10, 0x474c10)))(posn, radius); }
inline void CEntity::RegisterReference(CEntity **entity) { return (this->*AsiFn<void (CEntity::*)(CEntity **)>(A3(0x4a7480, 0x4a7570, 0x4a7500)))(entity); }
inline void CEntity::Teleport(CVector point) { return (this->*AsiFn<void (CEntity::*)(CVector)>((uintptr_t)vtbl[11]))(point); }
inline void CEntity::UpdateRwFrame() { return (this->*AsiFn<void (CEntity::*)()>(A3(0x474330, 0x474330, 0x474330)))(); }
inline void CPhysical::AddToMovingList() { return (this->*AsiFn<void (CPhysical::*)()>(A3(0x4958f0, 0x4959b0, 0x495940)))(); }
inline void CPhysical::ApplyMoveForce(float jx, float jy, float jz) { return (this->*AsiFn<void (CPhysical::*)(float, float, float)>(A3(0x4959a0, 0x495a60, 0x4959f0)))(jx, jy, jz); }
inline bool CPhysical::GetHasCollidedWith(CEntity *entity) { return (this->*AsiFn<bool (CPhysical::*)(CEntity *)>(A3(0x497240, 0x497300, 0x497290)))(entity); }
inline void CPhysical::RemoveFromMovingList() { return (this->*AsiFn<void (CPhysical::*)()>(A3(0x495940, 0x495a00, 0x495990)))(); }
inline bool &CVehicle::bAllDodosCheat = *(bool *)A3(0x95cd75, 0x95cf2d, 0x96d06d);
inline bool &CVehicle::bCheat3 = *(bool *)A3(0x95cd66, 0x95cf1e, 0x96d05e);
inline bool &CVehicle::bWheelsOnlyCheat = *(bool *)A3(0x95cd78, 0x95cf30, 0x96d070);
inline bool CVehicle::AddPassenger(CPed *passenger) { return (this->*AsiFn<bool (CVehicle::*)(CPed *)>(A3(0x551d90, 0x551ed0, 0x551e80)))(passenger); }
inline bool CVehicle::AddPassenger(CPed *passenger, unsigned char number) { return (this->*AsiFn<bool (CVehicle::*)(CPed *, unsigned char)>(A3(0x551e10, 0x551f50, 0x551f00)))(passenger, number); }
inline void CVehicle::BlowUpCar(CEntity *entity) { return (this->*AsiFn<void (CVehicle::*)(CEntity *)>((uintptr_t)vtbl[29]))(entity); }
inline void CVehicle::BurstTyre(unsigned char wheel) { return (this->*AsiFn<void (CVehicle::*)(unsigned char)>((uintptr_t)vtbl[31]))(wheel); }
inline bool CVehicle::CanBeDeleted() { return (this->*AsiFn<bool (CVehicle::*)()>(A3(0x5511b0, 0x5512f0, 0x5512a0)))(); }
inline bool CVehicle::CanPedExitCar() { return (this->*AsiFn<bool (CVehicle::*)()>(A3(0x5523c0, 0x552500, 0x5524b0)))(); }
inline void CVehicle::ChangeLawEnforcerState(unsigned char enable) { return (this->*AsiFn<void (CVehicle::*)(unsigned char)>(A3(0x552820, 0x552960, 0x552910)))(enable); }
inline void CVehicle::InflictDamage(CEntity *entity, eWeaponType weaponType, float damage) { return (this->*AsiFn<void (CVehicle::*)(CEntity *, eWeaponType, float)>(A3(0x551950, 0x551a90, 0x551a40)))(entity, weaponType, damage); }
inline bool CVehicle::IsRoomForPedToLeaveCar(unsigned int component, CVector *doorOffset) { return (this->*AsiFn<bool (CVehicle::*)(unsigned int, CVector *)>((uintptr_t)vtbl[32]))(component, doorOffset); }
inline bool CVehicle::IsVehicleNormal() { return (this->*AsiFn<bool (CVehicle::*)()>(A3(0x5527e0, 0x552920, 0x5528d0)))(); }
inline void CVehicle::RemoveDriver() { return (this->*AsiFn<void (CVehicle::*)()>(A3(0x5520a0, 0x5521e0, 0x552190)))(); }
inline void CVehicle::RemovePassenger(CPed *passenger) { return (this->*AsiFn<void (CVehicle::*)(CPed *)>(A3(0x551eb0, 0x551ff0, 0x551fa0)))(passenger); }
inline int CDamageManager::GetDoorStatus(int door) { return (this->*AsiFn<int (CDamageManager::*)(int)>(A3(0x545930, 0x545b30, 0x545ae0)))(door); }
inline int CDamageManager::GetLightStatus(eLights light) { return (this->*AsiFn<int (CDamageManager::*)(eLights)>(A3(0x545890, 0x545a90, 0x545a40)))(light); }
inline int CDamageManager::GetPanelStatus(int panel) { return (this->*AsiFn<int (CDamageManager::*)(int)>(A3(0x5458e0, 0x545ae0, 0x545a90)))(panel); }
inline void CDamageManager::SetDoorStatus(int door, unsigned int status) { return (this->*AsiFn<void (CDamageManager::*)(int, unsigned int)>(A3(0x545920, 0x545b20, 0x545ad0)))(door, status); }
inline void CDamageManager::SetLightStatus(eLights light, unsigned int status) { return (this->*AsiFn<void (CDamageManager::*)(eLights, unsigned int)>(A3(0x545860, 0x545a60, 0x545a10)))(light, status); }
inline void CDamageManager::SetPanelStatus(int panel, unsigned int status) { return (this->*AsiFn<void (CDamageManager::*)(int, unsigned int)>(A3(0x5458b0, 0x545ab0, 0x545a60)))(panel, status); }
inline float CDoor::GetAngleOpenRatio() { return (this->*AsiFn<float (CDoor::*)()>(A3(0x545f80, 0, 0)))(); }
inline void CAutomobile::BlowUpCar(CEntity *culprit) { return (this->*AsiFn<void (CAutomobile::*)(CEntity *)>((uintptr_t)vtbl[29]))(culprit); }
inline CAutomobile::CAutomobile(int32 a0, uint8 a1) { (this->*AsiFn<void (CAutomobile::*)(int32, uint8)>(A3(0x52c6b0, 0x52c8f0, 0x52c880)))(a0, a1); }
inline void CAutomobile::Fix() { return (this->*AsiFn<void (CAutomobile::*)()>(A3(0x53c240, 0x53c480, 0x53c430)))(); }
inline bool CAutomobile::IsDoorFullyOpen(eDoors door) { return (this->*AsiFn<bool (CAutomobile::*)(eDoors)>((uintptr_t)vtbl[25]))(door); }
inline bool CAutomobile::IsDoorMissing(eDoors door) { return (this->*AsiFn<bool (CAutomobile::*)(eDoors)>((uintptr_t)vtbl[27]))(door); }
inline bool CAutomobile::IsDoorReady(eDoors door) { return (this->*AsiFn<bool (CAutomobile::*)(eDoors)>((uintptr_t)vtbl[24]))(door); }
inline void CAutomobile::OpenDoor(int component, eDoors door, float angle) { return (this->*AsiFn<void (CAutomobile::*)(int, eDoors, float)>((uintptr_t)vtbl[22]))(component, door, angle); }
inline void CAutomobile::ResetSuspension() { return (this->*AsiFn<void (CAutomobile::*)()>(A3(0x5353a0, 0x5355e0, 0x535570)))(); }
inline void CAutomobile::SetBumperDamage(int component, ePanels panel, bool noFlyingComponents) { return (this->*AsiFn<void (CAutomobile::*)(int, ePanels, bool)>(A3(0x530120, 0x530360, 0x5302f0)))(component, panel, noFlyingComponents); }
inline void CAutomobile::SetDoorDamage(int component, eDoors door, bool noFlyingComponents) { return (this->*AsiFn<void (CAutomobile::*)(int, eDoors, bool)>(A3(0x530200, 0x530440, 0x5303d0)))(component, door, noFlyingComponents); }
inline void CAutomobile::SetPanelDamage(int component, ePanels panel, bool noFlyingComponents) { return (this->*AsiFn<void (CAutomobile::*)(int, ePanels, bool)>(A3(0x5301a0, 0x5303e0, 0x530370)))(component, panel, noFlyingComponents); }
inline void CBoat::BlowUpCar(CEntity *entity) { return (this->*AsiFn<void (CBoat::*)(CEntity *)>((uintptr_t)vtbl[29]))(entity); }
inline CBoat::CBoat(int a0, uint8 a1) { (this->*AsiFn<void (CBoat::*)(int, uint8)>(A3(0x53e3e0, 0x53e620, 0x53e5d0)))(a0, a1); }
inline float &CBridge::OldLift = *(float *)A3(0x8f6254, 0x8f640c, 0x90654c);
inline eBridgeState &CBridge::State = *(eBridgeState *)A3(0x8f2a1c, 0x8f2ad0, 0x902c10);
inline unsigned int &CBridge::TimeOfBridgeBecomingOperational = *(unsigned int *)A3(0x8f2bc0, 0x8f2c74, 0x902db4);
inline void CBuilding::ReplaceWithNewModel(int modelIndex) { return (this->*AsiFn<void (CBuilding::*)(int)>(A3(0x405850, 0x405850, 0x405850)))(modelIndex); }
inline void CBulletTraces::AddTrace(CVector *origin, CVector *target) { return AsiFn<void (__cdecl *)(CVector *, CVector *)>(A3(0x518e90, 0x5190c0, 0x519050))(origin, target); }
inline bool &CCamera::m_bUseMouse3rdPerson = *(bool *)A3(0x5f03d8, 0x5f03d8, 0x5fd3d8);
inline void CCamera::Fade(float timeOut, short direction) { return (this->*AsiFn<void (CCamera::*)(float, short)>(A3(0x46b3a0, 0x46b370, 0x46b370)))(timeOut, direction); }
inline int CCamera::GetScreenFadeStatus() { return (this->*AsiFn<int (CCamera::*)()>(A3(0x46b9c0, 0x46b990, 0x46b990)))(); }
inline bool CCamera::IsSphereVisible(const CVector &center, float radius) { return (this->*AsiFn<bool (CCamera::*)(const CVector &, float)>(A3(0x43d3b0, 0x43d3b0, 0x43d3b0)))(center, radius); }
inline bool CCamera::IsSphereVisible(const CVector &center, float radius, const CMatrix *matrix) { return (this->*AsiFn<bool (CCamera::*)(const CVector &, float, const CMatrix *)>(A3(0x42c760, 0x42c760, 0x42c760)))(center, radius, matrix); }
inline void CCamera::Restore() { return (this->*AsiFn<void (CCamera::*)()>(A3(0x46f990, 0x46f970, 0x46f970)))(); }
inline void CCamera::RestoreWithJumpCut() { return (this->*AsiFn<void (CCamera::*)()>(A3(0x46fae0, 0x46fac0, 0x46fac0)))(); }
inline void CCamera::SetCamPositionForFixedMode(const CVector &source, const CVector &offset) { return (this->*AsiFn<void (CCamera::*)(const CVector &, const CVector &)>(A3(0x46fcc0, 0x46fca0, 0x46fca0)))(source, offset); }
inline void CCamera::SetCameraDirectlyBehindForFollowPed_CamOnAString() { return (this->*AsiFn<void (CCamera::*)()>(A3(0x46fc60, 0x46fc40, 0x46fc40)))(); }
inline void CCamera::SetCameraDirectlyInFrontForFollowPed_CamOnAString() { return (this->*AsiFn<void (CCamera::*)()>(A3(0x46fc90, 0x46fc70, 0x46fc70)))(); }
inline void CCamera::SetFadeColour(unsigned char red, unsigned char green, unsigned char blue) { return (this->*AsiFn<void (CCamera::*)(unsigned char, unsigned char, unsigned char)>(A3(0x46fd00, 0x46fce0, 0x46fce0)))(red, green, blue); }
inline void CCamera::SetMotionBlur(int red, int green, int blue, int value, int type) { return (this->*AsiFn<void (CCamera::*)(int, int, int, int, int)>(A3(0x46fd40, 0x46fd20, 0x46fd20)))(red, green, blue, value, type); }
inline void CCamera::SetNearClipScript(float clip) { return (this->*AsiFn<void (CCamera::*)(float)>(A3(0x46fd90, 0x46fd70, 0x46fd70)))(clip); }
inline void CCamera::SetParametersForScriptInterpolation(float stopMoving, float catchUp, unsigned int time) { return (this->*AsiFn<void (CCamera::*)(float, float, unsigned int)>(A3(0x46fde0, 0x46fdc0, 0x46fdc0)))(stopMoving, catchUp, time); }
inline void CCamera::SetWideScreenOff() { return (this->*AsiFn<void (CCamera::*)()>(A3(0x46ff10, 0x46fef0, 0x46fef0)))(); }
inline void CCamera::SetWideScreenOn() { return (this->*AsiFn<void (CCamera::*)()>(A3(0x46ff00, 0x46fee0, 0x46fee0)))(); }
inline void CCamera::SetZoomValueCamStringScript(short dist) { return (this->*AsiFn<void (CCamera::*)(short)>(A3(0x46ff90, 0x46ff70, 0x46ff70)))(dist); }
inline void CCamera::SetZoomValueFollowPedScript(short dist) { return (this->*AsiFn<void (CCamera::*)(short)>(A3(0x46ff30, 0x46ff10, 0x46ff10)))(dist); }
inline void CCamera::TakeControl(CEntity *target, short mode, short typeOfSwitch, int controller) { return (this->*AsiFn<void (CCamera::*)(CEntity *, short, short, int)>(A3(0x471500, 0x4714e0, 0x4714e0)))(target, mode, typeOfSwitch, controller); }
inline void CCamera::TakeControlNoEntity(const CVector &pos, short typeOfSwitch, int controller) { return (this->*AsiFn<void (CCamera::*)(const CVector &, short, int)>(A3(0x4715b0, 0x471590, 0x471590)))(pos, typeOfSwitch, controller); }
inline void CCarAI::AddPoliceCarOccupants(CVehicle *vehicle) { return AsiFn<void (__cdecl *)(CVehicle *)>(A3(0x415c60, 0x415c60, 0x415c60))(vehicle); }
inline float &CCarCtrl::CarDensityMultiplier = *(float *)A3(0x5ec8b4, 0x5ec8b4, 0x5f98b4);
inline unsigned int &CCarCtrl::LastTimeLawEnforcerCreated = *(unsigned int *)A3(0x8f5ff0, 0x8f60a4, 0x9061e4);
inline int &CCarCtrl::NumLawEnforcerCars = *(int *)A3(0x8f1b38, 0x8f1bec, 0x901d2c);
inline int &CCarCtrl::NumParkedCars = *(int *)A3(0x8f29e0, 0x8f2a94, 0x902bd4);
inline int &CCarCtrl::NumRandomCars = *(int *)A3(0x943118, 0x9432d0, 0x953410);
inline void CCarCtrl::JoinCarWithRoadSystem(CVehicle *vehicle) { return AsiFn<void (__cdecl *)(CVehicle *)>(A3(0x41f820, 0x41f820, 0x41f820))(vehicle); }
inline void CCarCtrl::RegisterVehicleOfInterest(CVehicle *vehicle) { return AsiFn<void (__cdecl *)(CVehicle *)>(A3(0x41f6e0, 0x41f6e0, 0x41f6e0))(vehicle); }
inline void CCarCtrl::SwitchVehicleToRealPhysics(CVehicle *vehicle) { return AsiFn<void (__cdecl *)(CVehicle *)>(A3(0x41f7f0, 0x41f7f0, 0x41f7f0))(vehicle); }
inline void CPedIK::GetComponentPosition(RwV3d &pos, unsigned int node) { return (this->*AsiFn<void (CPedIK::*)(RwV3d &, unsigned int)>(A3(0x4ed0f0, 0x4ed1a0, 0x4ed130)))(pos, node); }
inline void CPedIK::RotateTorso(AnimBlendFrameData * a0, const float * a1, bool a2) { return (this->*AsiFn<void (CPedIK::*)(AnimBlendFrameData *, const float *, bool)>(A3(0x4eddb0, 0x4ede60, 0x4eddf0)))(a0, a1, a2); }
inline bool CWeapon::Fire(CEntity *shooter, CVector *fireSource) { return (this->*AsiFn<bool (CWeapon::*)(CEntity *, CVector *)>(A3(0x55c380, 0x55c4b0, 0x55c460)))(shooter, fireSource); }
inline bool CWeapon::IsTypeMelee() { return (this->*AsiFn<bool (CWeapon::*)()>(A3(0x563fb0, 0x5640e0, 0x564090)))(); }
inline bool &CPed::bNastyLimbsCheat = *(bool *)A3(0x95cd44, 0x95cefc, 0x96d03c);
inline void CPed::ClearAimFlag() { return (this->*AsiFn<void (CPed::*)()>(A3(0x4c6a50, 0x4c6af0, 0x4c6a80)))(); }
inline void CPed::ClearAttack() { return (this->*AsiFn<void (CPed::*)()>(A3(0x4e6790, 0x4e6840, 0x4e67d0)))(); }
inline void CPed::ClearAttackByRemovingAnim() { return (this->*AsiFn<void (CPed::*)()>(A3(0x4e67f0, 0x4e68a0, 0x4e6830)))(); }
inline void CPed::ClearFlee() { return (this->*AsiFn<void (CPed::*)()>(A3(0x4d1ea0, 0x4d1f40, 0x4d1ed0)))(); }
inline void CPed::ClearLookFlag() { return (this->*AsiFn<void (CPed::*)()>(A3(0x4c64f0, 0x4c6590, 0x4c6520)))(); }
inline void CPed::ClearObjective() { return (this->*AsiFn<void (CPed::*)()>(A3(0x4d8df0, 0x4d8e90, 0x4d8e20)))(); }
inline void CPed::ClearWeapons() { return (this->*AsiFn<void (CPed::*)()>(A3(0x4cfb70, 0x4cfc10, 0x4cfba0)))(); }
inline int CPed::GetLocalDirection(const CVector2D &posOffset) { return (this->*AsiFn<int (CPed::*)(const CVector2D &)>(A3(0x4cce20, 0x4ccec0, 0x4cce50)))(posOffset); }
inline void CPed::GetNearestTrainPedPosition(CVehicle *vehicle, CVector &enterPos) { return (this->*AsiFn<void (CPed::*)(CVehicle *, CVector &)>(A3(0x4e2e50, 0x4e2f00, 0x4e2e90)))(vehicle, enterPos); }
inline CVector CPed::GetPositionToOpenCarDoor(CVehicle *vehicle, unsigned int doorNode) { return AsiFn<CVector (__cdecl *)(CVehicle *, unsigned int)>(A3(0x4e1a30, 0x4e1ae0, 0x4e1a70))(vehicle, doorNode); }
inline int CPed::GetWeaponSlot(eWeaponType type) { return (this->*AsiFn<int (CPed::*)(eWeaponType)>(A3(0x4cfa40, 0x4cfae0, 0x4cfa70)))(type); }
inline unsigned int CPed::GiveWeapon(eWeaponType type, unsigned int ammo) { return (this->*AsiFn<unsigned int (CPed::*)(eWeaponType, unsigned int)>(A3(0x4cf9b0, 0x4cfa50, 0x4cf9e0)))(type, ammo); }
inline void CPed::GrantAmmo(eWeaponType type, unsigned int ammo) { return (this->*AsiFn<void (CPed::*)(eWeaponType, unsigned int)>(A3(0x4cfad0, 0x4cfb70, 0x4cfb00)))(type, ammo); }
inline bool CPed::InflictDamage(CEntity *damagedBy, eWeaponType type, float damage, ePedPieceTypes pedPiece, unsigned char direction) { return (this->*AsiFn<bool (CPed::*)(CEntity *, eWeaponType, float, ePedPieceTypes, unsigned char)>(A3(0x4ea420, 0x4ea4d0, 0x4ea460)))(damagedBy, type, damage, pedPiece, direction); }
inline bool CPed::IsPedInControl() { return (this->*AsiFn<bool (CPed::*)()>(A3(0x4ce6c0, 0x4ce760, 0x4ce6f0)))(); }
inline bool CPed::IsPlayer() { return (this->*AsiFn<bool (CPed::*)()>(A3(0x4d48e0, 0x4d4980, 0x4d4910)))(); }
inline void CPed::KillPedWithCar(CVehicle *vehicle, float impulse) { return (this->*AsiFn<void (CPed::*)(CVehicle *, float)>(A3(0x4ec430, 0x4ec4e0, 0x4ec470)))(vehicle, impulse); }
inline void CPed::ReactToAttack(CEntity *attacker) { return (this->*AsiFn<void (CPed::*)(CEntity *)>(A3(0x4ddec0, 0x4ddf70, 0x4ddf00)))(attacker); }
inline void CPed::ReactToPointGun(CEntity *entWithGun) { return (this->*AsiFn<void (CPed::*)(CEntity *)>(A3(0x4dd980, 0x4dda30, 0x4dd9c0)))(entWithGun); }
inline void CPed::RemoveBodyPart(int nodeId, char direction) { return (this->*AsiFn<void (CPed::*)(int, char)>(A3(0x4eaee0, 0x4eaf90, 0x4eaf20)))(nodeId, direction); }
inline void CPed::RemoveInCarAnims() { return (this->*AsiFn<void (CPed::*)()>(A3(0x4e4e20, 0x4e4ed0, 0x4e4e60)))(); }
inline void CPed::RestorePreviousState() { return (this->*AsiFn<void (CPed::*)()>(A3(0x4c5e30, 0x4c5ed0, 0x4c5e60)))(); }
inline void CPed::Say(unsigned short audio) { return (this->*AsiFn<void (CPed::*)(unsigned short)>(A3(0x4e5a10, 0x4e5ac0, 0x4e5a50)))(audio); }
inline void CPed::SetAimFlag(float direction) { return (this->*AsiFn<void (CPed::*)(float)>(A3(0x4c6960, 0x4c6a00, 0x4c6990)))(direction); }
inline void CPed::SetAmmo(eWeaponType type, unsigned int ammo) { return (this->*AsiFn<void (CPed::*)(eWeaponType, unsigned int)>(A3(0x4cfb20, 0x4cfbc0, 0x4cfb50)))(type, ammo); }
inline void CPed::SetBeingDraggedFromCar(CVehicle *vehicle, unsigned int doorNode, bool quickJack) { return (this->*AsiFn<void (CPed::*)(CVehicle *, unsigned int, bool)>(A3(0x4e0640, 0x4e06f0, 0x4e0680)))(vehicle, doorNode, quickJack); }
inline void CPed::SetCarJack(CVehicle *vehicle) { return (this->*AsiFn<void (CPed::*)(CVehicle *)>(A3(0x4e0220, 0x4e02d0, 0x4e0260)))(vehicle); }
inline void CPed::SetChat(CEntity *chatWith, unsigned int time) { return (this->*AsiFn<void (CPed::*)(CEntity *, unsigned int)>(A3(0x4d3a60, 0x4d3b00, 0x4d3a90)))(chatWith, time); }
inline void CPed::SetCurrentWeapon(int type) { return (this->*AsiFn<void (CPed::*)(int)>(A3(0x4cfa60, 0x4cfb00, 0x4cfa90)))(type); }
inline void CPed::SetDead() { return (this->*AsiFn<void (CPed::*)()>(A3(0x4d3970, 0x4d3a10, 0x4d39a0)))(); }
inline void CPed::SetDie(int animId, float delta, float speed) { return (this->*AsiFn<void (CPed::*)(int, float, float)>(A3(0x4d37d0, 0x4d3870, 0x4d3800)))(animId, delta, speed); }
inline void CPed::SetDuck(unsigned int time) { return (this->*AsiFn<void (CPed::*)(unsigned int)>(A3(0x4e4920, 0x4e49d0, 0x4e4960)))(time); }
inline void CPed::SetEnterTrain(CVehicle *train, unsigned int unused) { return (this->*AsiFn<void (CPed::*)(CVehicle *, unsigned int)>(A3(0x4e32d0, 0x4e3380, 0x4e3310)))(train, unused); }
inline void CPed::SetEvasiveDive(CPhysical *reason, unsigned char onlyRandomJump) { return (this->*AsiFn<void (CPed::*)(CPhysical *, unsigned char)>(A3(0x4d33a0, 0x4d3440, 0x4d33d0)))(reason, onlyRandomJump); }
inline void CPed::SetExitCar(CVehicle *vehicle, unsigned int doorNode) { return (this->*AsiFn<void (CPed::*)(CVehicle *, unsigned int)>(A3(0x4e1010, 0x4e10c0, 0x4e1050)))(vehicle, doorNode); }
inline void CPed::SetExitTrain(CVehicle *train) { return (this->*AsiFn<void (CPed::*)(CVehicle *)>(A3(0x4e3640, 0x4e36f0, 0x4e3680)))(train); }
inline void CPed::SetFall(int extraTime, int animId, unsigned char evenIfNotInControl) { return (this->*AsiFn<void (CPed::*)(int, int, unsigned char)>(A3(0x4d09b0, 0x4d0a50, 0x4d09e0)))(extraTime, animId, evenIfNotInControl); }
inline void CPed::SetFlee(const CVector2D &from, int time) { return (this->*AsiFn<void (CPed::*)(const CVector2D &, int)>(A3(0x4d1c40, 0x4d1ce0, 0x4d1c70)))(from, time); }
inline void CPed::SetFlee(CEntity *fleeFrom, int time) { return (this->*AsiFn<void (CPed::*)(CEntity *, int)>(A3(0x4d1d70, 0x4d1e10, 0x4d1da0)))(fleeFrom, time); }
inline void CPed::SetIdle() { return (this->*AsiFn<void (CPed::*)()>(A3(0x4d0600, 0x4d06a0, 0x4d0630)))(); }
inline void CPed::SetInvestigateEvent(eEventType type, CVector2D pos, float distanceToCountDone, unsigned short time, float angle) { return (this->*AsiFn<void (CPed::*)(eEventType, CVector2D, float, unsigned short, float)>(A3(0x4e9a80, 0x4e9b30, 0x4e9ac0)))(type, pos, distanceToCountDone, time, angle); }
inline void CPed::SetLeader(CEntity * a0) { return (this->*AsiFn<void (CPed::*)(CEntity *)>(A3(0x4d72c0, 0x4d7360, 0x4d72f0)))(a0); }
inline void CPed::SetLookFlag(CEntity *target, bool keepTryingToLook) { return (this->*AsiFn<void (CPed::*)(CEntity *, bool)>(A3(0x4c6460, 0x4c6500, 0x4c6490)))(target, keepTryingToLook); }
inline void CPed::SetLookFlag(float direction, bool keepTryingToLook) { return (this->*AsiFn<void (CPed::*)(float, bool)>(A3(0x4c63e0, 0x4c6480, 0x4c6410)))(direction, keepTryingToLook); }
inline void CPed::SetLookTimer(unsigned int time) { return (this->*AsiFn<void (CPed::*)(unsigned int)>(A3(0x4d12e0, 0x4d1380, 0x4d1310)))(time); }
inline void CPed::SetModelIndex(unsigned int modelIndex) { return (this->*AsiFn<void (CPed::*)(unsigned int)>((uintptr_t)vtbl[3]))(modelIndex); }
inline void CPed::SetMoveAnim() { return (this->*AsiFn<void (CPed::*)()>((uintptr_t)vtbl[18]))(); }
inline void CPed::SetMoveState(eMoveState state) { return (this->*AsiFn<void (CPed::*)(eMoveState)>(A3(0x4c5a30, 0x4c5ad0, 0x4c5a60)))(state); }
inline void CPed::SetObjective(eObjective objective) { return (this->*AsiFn<void (CPed::*)(eObjective)>(A3(0x4d82c0, 0x4d8360, 0x4d82f0)))(objective); }
inline void CPed::SetObjective(eObjective objective, CVector dest) { return (this->*AsiFn<void (CPed::*)(eObjective, CVector)>(A3(0x4d8a90, 0x4d8b30, 0x4d8ac0)))(objective, dest); }
inline void CPed::SetObjective(eObjective objective, void *entity) { return (this->*AsiFn<void (CPed::*)(eObjective, void *)>(A3(0x4d83e0, 0x4d8480, 0x4d8410)))(objective, entity); }
inline void CPed::SetPedPositionInCar() { return (this->*AsiFn<void (CPed::*)()>(A3(0x4d4970, 0x4d4a10, 0x4d49a0)))(); }
inline void CPed::SetPedPositionInTrain() { return (this->*AsiFn<void (CPed::*)()>(A3(0x4e33c0, 0x4e3470, 0x4e3400)))(); }
inline void CPed::SetWaitState(eWaitState state, void *time) { return (this->*AsiFn<void (CPed::*)(eWaitState, void *)>(A3(0x4d58d0, 0x4d5970, 0x4d5900)))(state, time); }
inline bool CPed::SetWanderPath(char pathStateDest) { return (this->*AsiFn<bool (CPed::*)(char)>(A3(0x4d2750, 0x4d27f0, 0x4d2780)))(pathStateDest); }
inline void CPed::StartFightDefend(unsigned char direction, unsigned char hitLevel, unsigned char strength) { return (this->*AsiFn<void (CPed::*)(unsigned char, unsigned char, unsigned char)>(A3(0x4e7780, 0x4e7830, 0x4e77c0)))(direction, hitLevel, strength); }
inline void CPed::StopNonPartialAnims() { return (this->*AsiFn<void (CPed::*)()>(A3(0x4c5d50, 0x4c5df0, 0x4c5d80)))(); }
inline void CPed::Teleport(CVector pos) { return (this->*AsiFn<void (CPed::*)(CVector)>((uintptr_t)vtbl[11]))(pos); }
inline void CPed::WarpPedIntoCar(CVehicle *vehicle) { return (this->*AsiFn<void (CPed::*)(CVehicle *)>(A3(0x4d7d20, 0x4d7dc0, 0x4d7d50)))(vehicle); }
inline CCivilianPed::CCivilianPed(ePedType a0, uint32 a1) { (this->*AsiFn<void (CCivilianPed::*)(ePedType, uint32)>(A3(0x4bff30, 0x4c0020, 0x4bffb0)))(a0, a1); }
inline unsigned char &CClock::ms_nGameClockHours = *(unsigned char *)A3(0x95cda6, 0x95cf5f, 0x96d09f);
inline unsigned char &CClock::ms_nGameClockMinutes = *(unsigned char *)A3(0x95cdc8, 0x95cf80, 0x96d0c0);
inline unsigned short &CClock::ms_nGameClockSeconds = *(unsigned short *)A3(0x95cc7c, 0x95ce34, 0x96cf74);
inline void CClock::SetGameClock(unsigned char hours, unsigned char minutes) { return AsiFn<void (__cdecl *)(unsigned char, unsigned char)>(A3(0x4733c0, 0x4733c0, 0x4733c0))(hours, minutes); }
inline CColPoint::CColPoint() { (this->*AsiFn<void (CColPoint::*)()>(A3(0x454310, 0x454310, 0x454310)))(); }
inline eLevelName &CCollision::ms_collisionInMemory = *(eLevelName *)A3(0x8f6250, 0, 0);
inline void CCollision::SortOutCollisionAfterLoad() { return AsiFn<void (__cdecl *)()>(A3(0x40b900, 0, 0))(); }
inline void CControllerState::Clear() { return (this->*AsiFn<void (CControllerState::*)()>(A3(0x4916c0, 0, 0)))(); }
inline CCopPed::CCopPed(eCopType a0) { (this->*AsiFn<void (CCopPed::*)(eCopType)>(A3(0x4c11b0, 0x4c12a0, 0x4c1230)))(a0); }
inline void CCopPed::ClearPursuit() { return (this->*AsiFn<void (CCopPed::*)()>(A3(0x4c28c0, 0x4c2960, 0x4c28f0)))(); }
inline void CCopPed::SetArrestPlayer(CPed *player) { return (this->*AsiFn<void (CCopPed::*)(CPed *)>(A3(0x4c2b00, 0x4c2ba0, 0x4c2b30)))(player); }
inline void CCoronas::RegisterCorona(unsigned int id, unsigned char red, unsigned char green, unsigned char blue, unsigned char alpha, const CVector &coors, float size, float drawDist, unsigned char coronaType, unsigned char flareType, unsigned char reflection, unsigned char LOScheck, unsigned char drawStreak, float someAngle) { return AsiFn<void (__cdecl *)(unsigned int, unsigned char, unsigned char, unsigned char, unsigned char, const CVector &, float, float, unsigned char, unsigned char, unsigned char, unsigned char, unsigned char, float)>(A3(0x4fa080, 0x4fa160, 0x4fa0f0))(id, red, green, blue, alpha, coors, size, drawDist, coronaType, flareType, reflection, LOScheck, drawStreak, someAngle); }
inline void CCrane::CalcHookCoordinates(float *pX, float *pY, float *pZ) { return (this->*AsiFn<void (CCrane::*)(float *, float *, float *)>(A3(0x544f80, 0x5451c0, 0x545170)))(pX, pY, pZ); }
inline void CCrane::SetHookMatrix() { return (this->*AsiFn<void (CCrane::*)()>(A3(0x545000, 0x545240, 0x5451f0)))(); }
inline unsigned int &CCranes::CarsCollectedMilitaryCrane = *(unsigned int *)A3(0x8f6248, 0x8f6400, 0x906540);
inline int &CCranes::NumCranes = *(int *)A3(0x8e28ac, 0x8e285c, 0x8f299c);
inline CCrane (&CCranes::aCranes)[8] = *(CCrane (*)[8])A3(0x6fa4e0, 0x6fa4e0, 0x70a620);
inline void CCredits::Start() { return AsiFn<void (__cdecl *)()>(A3(0x4fe760, 0x4fe840, 0x4fe7d0))(); }
inline void CCredits::Stop() { return AsiFn<void (__cdecl *)()>(A3(0x4fe780, 0x4fe860, 0x4fe7f0))(); }
inline short &CObject::nBodyCastHealth = *(short *)A3(0x5f7d4c, 0x5f7b34, 0x604b2c);
inline CObject::CObject(int32 a0, bool a1) { (this->*AsiFn<void (CObject::*)(int32, bool)>(A3(0x4bace0, 0x4badd0, 0x4bad60)))(a0, a1); }
inline void CObject::ObjectDamage(float amount) { return (this->*AsiFn<void (CObject::*)(float)>(A3(0x4bb240, 0x4bb330, 0x4bb2c0)))(amount); }
inline unsigned int &CCutsceneMgr::ms_cutsceneLoadStatus = *(unsigned int *)A3(0x95cb40, 0, 0);
inline char (&CCutsceneMgr::ms_cutsceneName)[8] = *(char (*)[8])A3(0x70d9d0, 0, 0);
inline CVector &CCutsceneMgr::ms_cutsceneOffset = *(CVector *)A3(0x8f2c0c, 0, 0);
inline bool &CCutsceneMgr::ms_cutsceneProcessing = *(bool *)A3(0x95cd9f, 0, 0);
inline bool &CCutsceneMgr::ms_loaded = *(bool *)A3(0x95cd95, 0, 0);
inline unsigned int &CCutsceneMgr::ms_numCutsceneObjs = *(unsigned int *)A3(0x942fa4, 0, 0);
inline CCutsceneObject *(&CCutsceneMgr::ms_pCutsceneObjects)[50] = *(CCutsceneObject *(*)[50])A3(0x862170, 0, 0);
inline bool &CCutsceneMgr::ms_running = *(bool *)A3(0x95ccf5, 0, 0);
inline CCutsceneHead *CCutsceneMgr::AddCutsceneHead(CObject *object, int modelIndex) { return AsiFn<CCutsceneHead *(__cdecl *)(CObject *, int)>(A3(0x404cd0, 0, 0))(object, modelIndex); }
inline CCutsceneObject *CCutsceneMgr::CreateCutsceneObject(int modelIndex) { return AsiFn<CCutsceneObject *(__cdecl *)(int)>(A3(0x404be0, 0, 0))(modelIndex); }
inline void CCutsceneMgr::DeleteCutsceneData() { return AsiFn<void (__cdecl *)()>(A3(0x4048e0, 0, 0))(); }
inline void CCutsceneMgr::FinishCutscene() { return AsiFn<void (__cdecl *)()>(A3(0x405140, 0, 0))(); }
inline int CCutsceneMgr::GetCutsceneTimeInMilleseconds() { return AsiFn<int (__cdecl *)()>(A3(0x4051b0, 0, 0))(); }
inline void CCutsceneMgr::LoadCutsceneData(const char *cutsceneName) { return AsiFn<void (__cdecl *)(const char *)>(A3(0x404650, 0, 0))(cutsceneName); }
inline void CCutsceneMgr::SetCutsceneAnim(const char *animName, CObject *object) { return AsiFn<void (__cdecl *)(const char *, CObject *)>(A3(0x404d20, 0, 0))(animName, object); }
inline void CCutsceneMgr::SetHeadAnim(const char *animName, CObject *object) { return AsiFn<void (__cdecl *)(const char *, CObject *)>(A3(0x404d80, 0, 0))(animName, object); }
inline int &CDarkel::KillsNeeded = *(int *)A3(0x8f1ab8, 0x8f1b6c, 0x901cac);
inline int &CDarkel::ModelToKill = *(int *)A3(0x8f2c78, 0x8f2d2c, 0x902e6c);
inline int &CDarkel::ModelToKill2 = *(int *)A3(0x885b40, 0x885af0, 0x895c30);
inline int &CDarkel::ModelToKill3 = *(int *)A3(0x885b3c, 0x885aec, 0x895c2c);
inline int &CDarkel::ModelToKill4 = *(int *)A3(0x885b34, 0x885ae4, 0x895c24);
inline unsigned short &CDarkel::Status = *(unsigned short *)A3(0x95ccb4, 0x95ce6c, 0x96cfac);
inline int &CDarkel::TimeLimit = *(int *)A3(0x885bac, 0x885b5c, 0x895c9c);
inline unsigned int &CDarkel::TimeOfFrenzyStart = *(unsigned int *)A3(0x9430d8, 0x943290, 0x9533d0);
inline eWeaponType &CDarkel::WeaponType = *(eWeaponType *)A3(0x9430f0, 0x9432a8, 0x9533e8);
inline bool &CDarkel::bNeedHeadShot = *(bool *)A3(0x95cdca, 0x95cf82, 0x96d0c2);
inline bool &CDarkel::bProperKillFrenzy = *(bool *)A3(0x95cd98, 0x95cf51, 0x96d091);
inline bool &CDarkel::bStandardSoundAndMessages = *(bool *)A3(0x95cdb6, 0x95cf6e, 0x96d0ae);
inline bool CDarkel::FrenzyOnGoing() { return AsiFn<bool (__cdecl *)()>(A3(0x420e60, 0x420e60, 0x420e60))(); }
inline void CDarkel::ResetOnPlayerDeath() { return AsiFn<void (__cdecl *)()>(A3(0x420e70, 0x420e70, 0x420e70))(); }
inline void CDarkel::StartFrenzy(eWeaponType weaponType, int time, unsigned short kill, int model, wchar *text, int model2, int model3, int model4, bool standardSound, bool headShot) { return AsiFn<void (__cdecl *)(eWeaponType, int, unsigned short, int, wchar *, int, int, int, bool, bool)>(A3(0x4210e0, 0x4210e0, 0x4210e0))(weaponType, time, kill, model, text, model2, model3, model4, standardSound, headShot); }
inline void CDirectory::AddItem(const CDirectory::DirectoryInfo &entry) { return (this->*AsiFn<void (CDirectory::*)(const CDirectory::DirectoryInfo &)>(A3(0x473600, 0x473600, 0x473600)))(entry); }
inline bool CDirectory::FindItem(const char *name, unsigned int &outOffset, unsigned int &outSize) { return (this->*AsiFn<bool (CDirectory::*)(const char *, unsigned int &, unsigned int &)>(A3(0x4736e0, 0x4736e0, 0x4736e0)))(name, outOffset, outSize); }
inline unsigned char &CDraw::FadeBlue = *(unsigned char *)A3(0x95cd53, 0x95cf0b, 0x96d04b);
inline unsigned char &CDraw::FadeGreen = *(unsigned char *)A3(0x95cd71, 0x95cf29, 0x96d069);
inline unsigned char &CDraw::FadeRed = *(unsigned char *)A3(0x95cd90, 0x95cf48, 0x96d088);
inline unsigned char &CDraw::FadeValue = *(unsigned char *)A3(0x95cd68, 0x95cf20, 0x96d060);
inline CEmergencyPed::CEmergencyPed(uint32 a0) { (this->*AsiFn<void (CEmergencyPed::*)(uint32)>(A3(0x4c2e40, 0x4c2ee0, 0x4c2e70)))(a0); }
inline void CEventList::RegisterEvent(eEventType type, eEventEntity entityType, CEntity *entity, CPed *criminal, int time) { return AsiFn<void (__cdecl *)(eEventType, eEventEntity, CEntity *, CPed *, int)>(A3(0x475c50, 0x475c50, 0x475c50))(type, entityType, entity, criminal, time); }
inline void CEventList::ReportCrimeForEvent(eEventType type, int crimeId, bool bPoliceDontReallyCare) { return AsiFn<void (__cdecl *)(eEventType, int, bool)>(A3(0x476070, 0x476070, 0x476070))(type, crimeId, bPoliceDontReallyCare); }
inline bool CExplosion::AddExplosion(CEntity *victim, CEntity *creator, eExplosionType explosionType, const CVector &posn, unsigned int time) { return AsiFn<bool (__cdecl *)(CEntity *, CEntity *, eExplosionType, const CVector &, unsigned int)>(A3(0x5591c0, 0, 0))(victim, creator, explosionType, posn, time); }
inline char (&CFileMgr::ms_dirName)[128] = *(char (*)[128])A3(0x713ca8, 0x713ca8, 0x723de8);
inline char (&CFileMgr::ms_rootDirName)[128] = *(char (*)[128])A3(0x5f18f8, 0x5f17f0, 0x5fe7f0);
inline void CFileMgr::ChangeDir(const char *dir) { return AsiFn<void (__cdecl *)(const char *)>(A3(0x478fb0, 0x478fb0, 0x478fb0))(dir); }
inline int CFileMgr::CloseFile(int fileHandle) { return AsiFn<int (__cdecl *)(int)>(A3(0x479200, 0x479200, 0x479200))(fileHandle); }
inline int CFileMgr::OpenFile(const char *filePath, const char *mode) { return AsiFn<int (__cdecl *)(const char *, const char *)>(A3(0x479100, 0x479100, 0x479100))(filePath, mode); }
inline int CFileMgr::Read(int a0, const char * a1, int a2) { return AsiFn<int (__cdecl *)(int, const char *, int)>(A3(0x479140, 0x479140, 0x479140))(a0, a1, a2); }
inline bool CFileMgr::Seek(int fileHandle, int offset, int origin) { return AsiFn<bool (__cdecl *)(int, int, int)>(A3(0x479180, 0x479180, 0x479180))(fileHandle, offset, origin); }
inline void CFileMgr::SetDir(const char *dir) { return AsiFn<void (__cdecl *)(const char *)>(A3(0x479020, 0x479020, 0x479020))(dir); }
inline void CFire::Extinguish() { return (this->*AsiFn<void (CFire::*)()>(A3(0x479d40, 0x479d40, 0x479d40)))(); }
inline void CFireManager::SetScriptFireAudio(short fireIndex, bool state) { return (this->*AsiFn<void (CFireManager::*)(short, bool)>(A3(0x47a040, 0x47a040, 0x47a040)))(fireIndex, state); }
inline void CFireManager::StartFire(CVector pos, float strength, unsigned char propagation) { return (this->*AsiFn<void (CFireManager::*)(CVector, float, unsigned char)>(A3(0x479500, 0x479500, 0x479500)))(pos, strength, propagation); }
inline CFire *CFireManager::StartFire(CEntity * a0, CEntity * a1, float a2, bool a3) { return (this->*AsiFn<CFire *(CFireManager::*)(CEntity *, CEntity *, float, bool)>(A3(0x479590, 0x479590, 0x479590)))(a0, a1, a2, a3); }
inline float CFont::GetStringWidth(wchar * a0, bool a1) { return AsiFn<float (__cdecl *)(wchar *, bool)>(A3(0x5018a0, 0, 0))(a0, a1); }
inline void CFont::PrintString(float a0, float a1, wchar * a2) { return AsiFn<void (__cdecl *)(float, float, wchar *)>(A3(0x500f50, 0, 0))(a0, a1, a2); }
inline void CFont::SetBackgroundOff() { return AsiFn<void (__cdecl *)()>(A3(0x501cf0, 0, 0))(); }
inline void CFont::SetCentreOff() { return AsiFn<void (__cdecl *)()>(A3(0x501cb0, 0, 0))(); }
inline void CFont::SetCentreOn() { return AsiFn<void (__cdecl *)()>(A3(0x501c90, 0, 0))(); }
inline void CFont::SetCentreSize(float size) { return AsiFn<void (__cdecl *)(float)>(A3(0x501cd0, 0, 0))(size); }
inline void CFont::SetFontStyle(short style) { return AsiFn<void (__cdecl *)(short)>(A3(0x501db0, 0, 0))(style); }
inline void CFont::SetJustifyOff() { return AsiFn<void (__cdecl *)()>(A3(0x501c80, 0, 0))(); }
inline void CFont::SetPropOn() { return AsiFn<void (__cdecl *)()>(A3(0x501da0, 0, 0))(); }
inline void CFont::SetRightJustifyOff() { return AsiFn<void (__cdecl *)()>(A3(0x501d70, 0, 0))(); }
inline void CFont::SetScale(float width, float height) { return AsiFn<void (__cdecl *)(float, float)>(A3(0x501b80, 0, 0))(width, height); }
inline eLevelName &CGame::currLevel = *(eLevelName *)A3(0x941514, 0x9416cc, 0x95180c);
inline bool &CGame::nastyGame = *(bool *)A3(0x5f4dd4, 0x5f4cc4, 0x601cbc);
inline bool &CGame::noProstitutes = *(bool *)A3(0x95cdcf, 0x95cf87, 0x96d0c7);
inline bool &CGame::playingIntro = *(bool *)A3(0x95cdc2, 0x95cf7a, 0x96d0ba);
inline void CGameLogic::RestorePlayerStuffDuringResurrection(CPlayerPed *player, CVector pos, float angle) { return AsiFn<void (__cdecl *)(CPlayerPed *, CVector, float)>(A3(0x421a60, 0x421a60, 0x421a60))(player, pos, angle); }
inline bool CGarage::IsAnyOtherCarTouchingGarage(CVehicle *vehicle) { return (this->*AsiFn<bool (CGarage::*)(CVehicle *)>(A3(0x425c90, 0, 0)))(vehicle); }
inline bool CGarage::IsEntityEntirelyInside3D(CEntity *entity, float radius) { return (this->*AsiFn<bool (CGarage::*)(CEntity *, float)>(A3(0x4254f0, 0, 0)))(entity, radius); }
inline bool CGarage::IsEntityEntirelyOutside(CEntity *entity, float radius) { return (this->*AsiFn<bool (CGarage::*)(CEntity *, float)>(A3(0x425740, 0, 0)))(entity, radius); }
inline void CGarage::UpdateCrusherAngle() { return (this->*AsiFn<void (CGarage::*)()>(A3(0x4268a0, 0, 0)))(); }
inline void CGarage::UpdateDoorsHeight() { return (this->*AsiFn<void (CGarage::*)()>(A3(0x426730, 0, 0)))(); }
inline unsigned int &CGarages::NumGarages = *(unsigned int *)A3(0x8f29f4, 0, 0);
inline CGarage (&CGarages::aGarages)[32] = *(CGarage (*)[32])A3(0x72bcd0, 0, 0);
inline bool &CGarages::bCamShouldBeOutisde = *(bool *)A3(0x95cdb2, 0, 0);
inline int CGarages::AddOne(CVector pointFront, CVector pointBack, unsigned char type, unsigned int vehicleModelIndex) { return AsiFn<int (__cdecl *)(CVector, CVector, unsigned char, unsigned int)>(A3(0x421fa0, 0, 0))(pointFront, pointBack, type, vehicleModelIndex); }
inline void CGarages::ChangeGarageType(short index, unsigned char type, unsigned int vehicleModelIndex) { return AsiFn<void (__cdecl *)(short, unsigned char, unsigned int)>(A3(0x4222a0, 0, 0))(index, type, vehicleModelIndex); }
inline void CGarages::GivePlayerDetonator() { return AsiFn<void (__cdecl *)()>(A3(0x427bd0, 0, 0))(); }
inline void CGarages::SetTargetCarForMissonGarage(int16 a0, CVehicle * a1) { return AsiFn<void (__cdecl *)(int16, CVehicle *)>(A3(0x426bd0, 0, 0))(a0, a1); }
inline void CGarages::TriggerMessage(char *text, short numberInString, unsigned short time, short numberInString2) { return AsiFn<void (__cdecl *)(char *, short, unsigned short, short)>(A3(0x426b20, 0, 0))(text, numberInString, time, numberInString2); }
inline float CGeneral::GetATanOfXY(float x, float y) { return AsiFn<float (__cdecl *)(float, float)>(A3(0x48cc30, 0x48cd30, 0x48ccc0))(x, y); }
inline float CGeneral::GetRadianAngleBetweenPoints(float x1, float y1, float x2, float y2) { return AsiFn<float (__cdecl *)(float, float, float, float)>(A3(0x48ca50, 0x48cb50, 0x48cae0))(x1, y1, x2, y2); }
inline float CGeneral::LimitRadianAngle(float angle) { return AsiFn<float (__cdecl *)(float)>(A3(0x48cb90, 0x48cc90, 0x48cc20))(angle); }
inline void CGlass::WasGlassHitByBullet(CEntity *entity, CVector point) { return AsiFn<void (__cdecl *)(CEntity *, CVector)>(A3(0x504670, 0x504750, 0x5046e0))(entity, point); }
inline void CGlass::WindowRespondsToCollision(CEntity *entity, float amount, CVector speed, CVector point, bool explosion) { return AsiFn<void (__cdecl *)(CEntity *, float, CVector, CVector, bool)>(A3(0x503f10, 0x503ff0, 0x503f80))(entity, amount, speed, point, explosion); }
inline CHeli *(&CHeli::pHelis)[4] = *(CHeli *(*)[4])A3(0x72cf50, 0x72cf50, 0x73d090);
inline CHeli::CHeli(int32 a0, uint8 a1) { (this->*AsiFn<void (CHeli::*)(int32, uint8)>(A3(0x547220, 0x547420, 0x5473d0)))(a0, a1); }
inline bool CHeli::TestBulletCollision(CVector *lineStart, CVector *lineEnd, CVector *bulletPos, int damage) { return AsiFn<bool (__cdecl *)(CVector *, CVector *, CVector *, int)>(A3(0x54ab30, 0x54acb0, 0x54ac60))(lineStart, lineEnd, bulletPos, damage); }
inline bool CHeli::TestRocketCollision(CVector *coors) { return AsiFn<bool (__cdecl *)(CVector *)>(A3(0x54aa30, 0x54abb0, 0x54ab60))(coors); }
inline wchar (&CHud::m_BigMessage)[6][128] = *(wchar (*)[6][128])A3(0x664ce0, 0, 0);
inline wchar (&CHud::m_HelpMessage)[256] = *(wchar (*)[256])A3(0x86b888, 0, 0);
inline bool &CHud::m_HelpMessageQuick = *(bool *)A3(0x95ccf7, 0, 0);
inline int16 &CHud::m_ItemToFlash = *(int16 *)A3(0x95cc82, 0, 0);
inline void CHud::SetHelpMessage(wchar *message, bool quick) { return AsiFn<void (__cdecl *)(wchar *, bool)>(A3(0x5051e0, 0, 0))(message, quick); }
inline int8 &CMenuManager::m_PrefsFrameLimiter = *(int8 *)A3(0x5f2e60, 0, 0);
inline float &CMenuManager::m_PrefsLOD = *(float *)A3(0x8f42c4, 0, 0);
inline int8 &CMenuManager::m_PrefsUseWideScreen = *(int8 *)A3(0x95cd23, 0, 0);
inline void CMenuManager::DoSettingsBeforeStartingAGame() { return (this->*AsiFn<void (CMenuManager::*)()>(A3(0x48ab40, 0, 0)))(); }
inline void CMenuManager::RequestFrontEndStartUp() { return AsiFn<void (__cdecl *)()>(A3(0x488770, 0, 0))(); }
inline tBigMessage (&CMessages::BIGMessages)[6] = *(tBigMessage (*)[6])A3(0x773628, 0, 0);
inline tMessage (&CMessages::BriefMessages)[8] = *(tMessage (*)[8])A3(0x8786e0, 0, 0);
inline void CMessages::AddBigMessage(wchar * a0, uint32 a1, uint16 a2) { return AsiFn<void (__cdecl *)(wchar *, uint32, uint16)>(A3(0x529eb0, 0, 0))(a0, a1, a2); }
inline void CMessages::AddBigMessageWithNumber(wchar * a0, uint32 a1, uint16 a2, int32 a3, int32 a4, int32 a5, int32 a6, int32 a7, int32 a8) { return AsiFn<void (__cdecl *)(wchar *, uint32, uint16, int32, int32, int32, int32, int32, int32)>(A3(0x52ad10, 0, 0))(a0, a1, a2, a3, a4, a5, a6, a7, a8); }
inline void CMessages::AddMessage(wchar * a0, uint32 a1, uint16 a2) { return AsiFn<void (__cdecl *)(wchar *, uint32, uint16)>(A3(0x529900, 0, 0))(a0, a1, a2); }
inline void CMessages::AddMessageJumpQ(wchar * a0, uint32 a1, uint16 a2) { return AsiFn<void (__cdecl *)(wchar *, uint32, uint16)>(A3(0x529a10, 0, 0))(a0, a1, a2); }
inline void CMessages::AddMessageWithNumber(wchar * a0, uint32 a1, uint16 a2, int32 a3, int32 a4, int32 a5, int32 a6, int32 a7, int32 a8) { return AsiFn<void (__cdecl *)(wchar *, uint32, uint16, int32, int32, int32, int32, int32, int32)>(A3(0x52a850, 0, 0))(a0, a1, a2, a3, a4, a5, a6, a7, a8); }
inline void CMessages::AddMessageWithString(wchar * a0, uint32 a1, uint16 a2, wchar * a3) { return AsiFn<void (__cdecl *)(wchar *, uint32, uint16, wchar *)>(A3(0x52af30, 0, 0))(a0, a1, a2, a3); }
inline void CMessages::ClearSmallMessagesOnly() { return AsiFn<void (__cdecl *)()>(A3(0x529e00, 0, 0))(); }
inline void CMessages::ClearThisBigPrint(wchar * a0) { return AsiFn<void (__cdecl *)(wchar *)>(A3(0x52b3c0, 0, 0))(a0); }
inline int CMessages::WideStringCopy(wchar *dst, const wchar *src, unsigned short size) { return AsiFn<int (__cdecl *)(wchar *, const wchar *, unsigned short)>(A3(0x5294b0, 0, 0))(dst, src, size); }
inline void CMissionCleanup::Init() { return (this->*AsiFn<void (CMissionCleanup::*)()>(A3(0x437ae0, 0x437ae0, 0x437ae0)))(); }
inline void CMissionCleanup::Process() { return (this->*AsiFn<void (CMissionCleanup::*)()>(A3(0x437c10, 0x437c10, 0x437c10)))(); }
inline CBaseModelInfo *(&CModelInfo::ms_modelInfoPtrs)[5500] = *(CBaseModelInfo *(*)[5500])A3(0x83d408, 0, 0);
inline CPedModelInfo *CModelInfo::AddPedModel(int index) { return AsiFn<CPedModelInfo *(__cdecl *)(int)>(A3(0x50bad0, 0x50bbc0, 0x50bb50))(index); }
inline CBaseModelInfo *CModelInfo::GetModelInfo(const char *name, int *index) { return AsiFn<CBaseModelInfo *(__cdecl *)(const char *, int *)>(A3(0x50b860, 0x50b950, 0x50b8e0))(name, index); }
inline bool CModelInfo::IsBoatModel(int index) { return AsiFn<bool (__cdecl *)(int)>(A3(0x50bb90, 0x50bc80, 0x50bc10))(index); }
inline void COnscreenTimer::AddClock(unsigned int offset, char *gxt) { return (this->*AsiFn<void (COnscreenTimer::*)(unsigned int, char *)>(A3(0x429350, 0x429350, 0x429350)))(offset, gxt); }
inline void COnscreenTimer::AddCounter(unsigned int offset, unsigned short type, char *gxt) { return (this->*AsiFn<void (COnscreenTimer::*)(unsigned int, unsigned short, char *)>(A3(0x4293b0, 0x4293b0, 0x4293b0)))(offset, type, gxt); }
inline void COnscreenTimer::Init() { return (this->*AsiFn<void (COnscreenTimer::*)()>(A3(0x429220, 0x429220, 0x429220)))(); }
inline void COnscreenTimer::Process() { return (this->*AsiFn<void (COnscreenTimer::*)()>(A3(0x429320, 0x429320, 0x429320)))(); }
inline void CPacManPickups::GenerateOnePMPickUp(CVector pos) { return AsiFn<void (__cdecl *)(CVector)>(A3(0x432f20, 0x432f20, 0x432f20))(pos); }
inline int CPacManPickups::QueryPowerPillsEatenInRace() { return AsiFn<int (__cdecl *)()>(A3(0x4333a0, 0x4333a0, 0x4333a0))(); }
inline void CPacManPickups::ResetPowerPillsEatenInRace() { return AsiFn<void (__cdecl *)()>(A3(0x4333b0, 0x4333b0, 0x4333b0))(); }
inline CKeyboardState &CPad::NewKeyState = *(CKeyboardState *)A3(0x6e60d0, 0, 0);
inline CMouseControllerState &CPad::NewMouseControllerState = *(CMouseControllerState *)A3(0x8809f0, 0, 0);
inline CKeyboardState &CPad::OldKeyState = *(CKeyboardState *)A3(0x6f1e70, 0, 0);
inline void CPad::AddToPCCheatString(char name) { return (this->*AsiFn<void (CPad::*)(char)>(A3(0x492450, 0, 0)))(name); }
inline short CPad::GetAccelerate() { return (this->*AsiFn<short (CPad::*)()>(A3(0x493780, 0, 0)))(); }
inline short CPad::GetBrake() { return (this->*AsiFn<short (CPad::*)()>(A3(0x4935a0, 0, 0)))(); }
inline bool CPad::GetCarGunFired() { return (this->*AsiFn<bool (CPad::*)()>(A3(0x493490, 0, 0)))(); }
inline short CPad::GetCarGunLeftRight() { return (this->*AsiFn<short (CPad::*)()>(A3(0x4930c0, 0, 0)))(); }
inline short CPad::GetCarGunUpDown() { return (this->*AsiFn<short (CPad::*)()>(A3(0x493070, 0, 0)))(); }
inline bool CPad::GetExitVehicle() { return (this->*AsiFn<bool (CPad::*)()>(A3(0x4935f0, 0, 0)))(); }
inline bool CPad::GetHorn() { return (this->*AsiFn<bool (CPad::*)()>(A3(0x493350, 0, 0)))(); }
inline CPad *CPad::GetPad(int padNumber) { return AsiFn<CPad *(__cdecl *)(int)>(A3(0x492f60, 0, 0))(padNumber); }
inline bool CPad::GetTarget() { return (this->*AsiFn<bool (CPad::*)()>(A3(0x493970, 0, 0)))(); }
inline void CPad::StartShake(short time, unsigned char frequency) { return (this->*AsiFn<void (CPad::*)(short, unsigned char)>(A3(0x492230, 0, 0)))(time, frequency); }
inline void CPager::AddMessage(wchar * a0, uint16 a1, uint16 a2, uint16 a3) { return (this->*AsiFn<void (CPager::*)(wchar *, uint16, uint16, uint16)>(A3(0x52b940, 0, 0)))(a0, a1, a2, a3); }
inline void CPager::AddMessageWithNumber(wchar * a0, int32 a1, int32 a2, int32 a3, int32 a4, int32 a5, int32 a6, uint16 a7, uint16 a8, uint16 a9) { return (this->*AsiFn<void (CPager::*)(wchar *, int32, int32, int32, int32, int32, int32, uint16, uint16, uint16)>(A3(0x52bb50, 0, 0)))(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9); }
inline CParticle *CParticle::AddParticle(tParticleType type, const CVector &pos, const CVector &direction, CEntity *entity, float size, int rotationSpeed, int rotation, int currentFrame, int lifeSpan) { return AsiFn<CParticle *(__cdecl *)(tParticleType, const CVector &, const CVector &, CEntity *, float, int, int, int, int)>(A3(0x50d140, 0x50d330, 0x50d2c0))(type, pos, direction, entity, size, rotationSpeed, rotation, currentFrame, lifeSpan); }
inline CParticleObject *CParticleObject::AddObject(unsigned short type, const CVector &pos, const CVector &target, float size, unsigned int lifeTime, const RwRGBA &color, unsigned char remove) { return AsiFn<CParticleObject *(__cdecl *)(unsigned short, const CVector &, const CVector &, float, unsigned int, const RwRGBA &, unsigned char)>(A3(0x4bc5b0, 0x4bc6a0, 0x4bc630))(type, pos, target, size, lifeTime, color, remove); }
inline CParticleObject *CParticleObject::AddObject(unsigned short type, const CVector &pos, unsigned char remove) { return AsiFn<CParticleObject *(__cdecl *)(unsigned short, const CVector &, unsigned char)>(A3(0x4bc4d0, 0x4bc5c0, 0x4bc550))(type, pos, remove); }
inline void CParticleObject::RemoveObject() { return (this->*AsiFn<void (CParticleObject::*)()>(A3(0x4bc9f0, 0x4bcae0, 0x4bca70)))(); }
inline int32 CPathFind::FindNodeClosestToCoors(CVector a0, uint8 a1, float a2, bool a3, bool a4) { return (this->*AsiFn<int32 (CPathFind::*)(CVector, uint8, float, bool, bool)>(A3(0x42cc30, 0x42cc30, 0x42cc30)))(a0, a1, a2, a3, a4); }
inline float CPathFind::FindNodeOrientationForCarPlacement(unsigned int nodeId) { return (this->*AsiFn<float (CPathFind::*)(unsigned int)>(A3(0x42cfc0, 0x42cfc0, 0x42cfc0)))(nodeId); }
inline CPedType *(&CPedType::ms_apPedType)[23] = *(CPedType *(*)[23])A3(0x941594, 0, 0);
inline bool &CPhoneInfo::bDisplayingPhoneMessage = *(bool *)A3(0x6283ac, 0, 0);
inline bool &CPhoneInfo::bPickingUpPhone = *(bool *)A3(0x6283b4, 0, 0);
inline int CPhoneInfo::GrabPhone(float x, float y) { return (this->*AsiFn<int (CPhoneInfo::*)(float, float)>(A3(0x42fdb0, 0x42fdb0, 0x42fdb0)))(x, y); }
inline void CPhoneInfo::SetPhoneMessage_Repeatedly(int index, wchar *text_1, wchar *text_2, wchar *text_3, wchar *text_4, wchar *text_5, wchar *text_6) { return (this->*AsiFn<void (CPhoneInfo::*)(int, wchar *, wchar *, wchar *, wchar *, wchar *, wchar *)>(A3(0x42ff30, 0x42ff30, 0x42ff30)))(index, text_1, text_2, text_3, text_4, text_5, text_6); }
inline CPickup (&CPickups::aPickUps)[336] = *(CPickup (*)[336])A3(0x878c98, 0x878c48, 0x888d88);
inline void CPickups::AddToCollectedPickupsArray(int index) { return AsiFn<void (__cdecl *)(int)>(A3(0x433d60, 0x433d60, 0x433d60))(index); }
inline int CPickups::GenerateNewOne(CVector pos, unsigned int modelIndex, unsigned char type, unsigned int quantity) { return AsiFn<int (__cdecl *)(CVector, unsigned int, unsigned char, unsigned int)>(A3(0x4304b0, 0x4304b0, 0x4304b0))(pos, modelIndex, type, quantity); }
inline bool CPickups::GivePlayerGoodiesWithPickUpMI(unsigned short modelId, int playerId) { return AsiFn<bool (__cdecl *)(unsigned short, int)>(A3(0x4339f0, 0x4339f0, 0x4339f0))(modelId, playerId); }
inline int CPickups::ModelForWeapon(eWeaponType weaponType) { return AsiFn<int (__cdecl *)(eWeaponType)>(A3(0x430690, 0x430690, 0x430690))(weaponType); }
inline void CPickups::RemovePickUp(int handle) { return AsiFn<void (__cdecl *)(int)>(A3(0x4307a0, 0x4307a0, 0x4307a0))(handle); }
inline eWeaponType CPickups::WeaponForModel(int model) { return AsiFn<eWeaponType (__cdecl *)(int)>(A3(0x4306f0, 0x4306f0, 0x4306f0))(model); }
inline void CPlane::CreateIncomingCesna() { return AsiFn<void (__cdecl *)()>(A3(0x54e000, 0, 0))(); }
inline CVector CPlane::FindDrugPlaneCoordinates() { return AsiFn<CVector (__cdecl *)()>(A3(0x54e280, 0x54e3c0, 0x54e370))(); }
inline bool CPlane::TestRocketCollision(CVector *coors) { return AsiFn<bool (__cdecl *)(CVector *)>(A3(0x54de90, 0x54e010, 0x54dfc0))(coors); }
inline void CPlayerInfo::BlowUpRCBuggy() { return (this->*AsiFn<void (CPlayerInfo::*)()>(A3(0x4a15c0, 0, 0)))(); }
inline void CPlayerInfo::MakePlayerSafe(bool safe) { return (this->*AsiFn<void (CPlayerInfo::*)(bool)>(A3(0x4a1400, 0, 0)))(safe); }
inline void CPlayerInfo::PlayerFailedCriticalMission() { return (this->*AsiFn<void (CPlayerInfo::*)()>(A3(0x4a1380, 0, 0)))(); }
inline CPlayerPed::CPlayerPed() { (this->*AsiFn<void (CPlayerPed::*)()>(A3(0x4ef7e0, 0x4ef890, 0x4ef820)))(); }
inline void CPlayerPed::ClearAdrenaline() { return (this->*AsiFn<void (CPlayerPed::*)()>(A3(0x4f3730, 0x4f37e0, 0x4f3770)))(); }
inline void CPlayerPed::MakeChangesForNewWeapon(char weaponType) { return (this->*AsiFn<void (CPlayerPed::*)(char)>(A3(0x4f2560, 0x4f2610, 0x4f25a0)))(weaponType); }
inline void CPlayerPed::SetWantedLevel(int level) { return (this->*AsiFn<void (CPlayerPed::*)(int)>(A3(0x4f3190, 0x4f3240, 0x4f31d0)))(level); }
inline void CPlayerPed::SetWantedLevelNoDrop(int level) { return (this->*AsiFn<void (CPlayerPed::*)(int)>(A3(0x4f31b0, 0x4f3260, 0x4f31f0)))(level); }
inline void CPointLights::AddLight(unsigned char lightType, CVector point, CVector direction, float radius, float red, float green, float blue, unsigned char fogType, bool generateExtraShadows) { return AsiFn<void (__cdecl *)(unsigned char, CVector, CVector, float, float, float, float, unsigned char, bool)>(A3(0x510790, 0, 0))(lightType, point, direction, radius, red, green, blue, fogType, generateExtraShadows); }
inline CPool<cAudioScriptObject> *&CPools::ms_pAudioScriptObjectPool = *(CPool<cAudioScriptObject> **)A3(0x8f1b6c, 0x8f1c20, 0x901d60);
inline CDummyPool *&CPools::ms_pDummyPool = *(CDummyPool **)A3(0x8f2c18, 0x8f2ccc, 0x902e0c);
inline CPool<CEntryInfoNode> *&CPools::ms_pEntryInfoNodePool = *(CPool<CEntryInfoNode> **)A3(0x941448, 0x941600, 0x951740);
inline CPool<CPed, CPlayerPed> *&CPools::ms_pPedPool = *(CPool<CPed, CPlayerPed> **)A3(0x8f2c60, 0x8f2d14, 0x902e54);
inline CPool<CPtrNode> *&CPools::ms_pPtrNodePool = *(CPool<CPtrNode> **)A3(0x943044, 0x9431fc, 0x95333c);
inline CPool<CTreadable> *&CPools::ms_pTreadablePool = *(CPool<CTreadable> **)A3(0x8f2568, 0x8f261c, 0x90275c);
inline CPool<CBuilding> *CPools::GetBuildingPool() { return AsiFn<CPool<CBuilding> *(__cdecl *)()>(A3(0x545320, 0x545560, 0x545510))(); }
inline CObject *CPools::GetObject(int handle) { return AsiFn<CObject *(__cdecl *)(int)>(A3(0x4a1b20, 0x4a1c10, 0x4a1ba0))(handle); }
inline CObjectPool *CPools::GetObjectPool() { return AsiFn<CObjectPool *(__cdecl *)()>(A3(0x545310, 0x545550, 0x545500))(); }
inline int CPools::GetObjectRef(CObject *object) { return AsiFn<int (__cdecl *)(CObject *)>(A3(0x4a1b00, 0x4a1bf0, 0x4a1b80))(object); }
inline CPed *CPools::GetPed(int handle) { return AsiFn<CPed *(__cdecl *)(int)>(A3(0x4a1aa0, 0x4a1b90, 0x4a1b20))(handle); }
inline int CPools::GetPedRef(CPed *ped) { return AsiFn<int (__cdecl *)(CPed *)>(A3(0x4a1a80, 0x4a1b70, 0x4a1b00))(ped); }
inline CVehicle *CPools::GetVehicle(int handle) { return AsiFn<CVehicle *(__cdecl *)(int)>(A3(0x4a1ae0, 0x4a1bd0, 0x4a1b60))(handle); }
inline CPool<CVehicle, CAutomobile> *CPools::GetVehiclePool() { return AsiFn<CPool<CVehicle, CAutomobile> *(__cdecl *)()>(A3(0x545300, 0x545540, 0x5454f0))(); }
inline int CPools::GetVehicleRef(CVehicle *vehicle) { return AsiFn<int (__cdecl *)(CVehicle *)>(A3(0x4a1ac0, 0x4a1bb0, 0x4a1b40))(vehicle); }
inline unsigned int &CPopulation::ms_nNumCop = *(unsigned int *)A3(0x885afc, 0x885aac, 0x895bec);
inline unsigned int &CPopulation::ms_nTotalMissionPeds = *(unsigned int *)A3(0x8f5f70, 0x8f6024, 0x906164);
inline CPed *CPopulation::AddPed(ePedType pedType, unsigned int modelIndexOrCopType, const CVector &coors) { return AsiFn<CPed *(__cdecl *)(ePedType, unsigned int, const CVector &)>(A3(0x4f5280, 0x4f5330, 0x4f52c0))(pedType, modelIndexOrCopType, coors); }
inline void CPopulation::RemovePed(CPed *ped) { return AsiFn<void (__cdecl *)(CPed *)>(A3(0x4f56f0, 0x4f57a0, 0x4f5730))(ped); }
inline CProjectile *(&CProjectileInfo::ms_apProjectile)[32] = *(CProjectile *(*)[32])A3(0x87c748, 0, 0);
inline bool CProjectileInfo::AddProjectile(CEntity *creator, eWeaponType weaponType, CVector posn, float force) { return AsiFn<bool (__cdecl *)(CEntity *, eWeaponType, CVector, float)>(A3(0x55b030, 0, 0))(creator, weaponType, posn, force); }
inline CProjectileInfo *CProjectileInfo::GetProjectileInfo(int index) { return AsiFn<CProjectileInfo *(__cdecl *)(int)>(A3(0x55b010, 0, 0))(index); }
inline bool CProjectileInfo::IsProjectileInRange(float x1, float y1, float z1, float x2, float y2, float z2, bool bDestroy) { return AsiFn<bool (__cdecl *)(float, float, float, float, float, float, bool)>(A3(0x55ba50, 0, 0))(x1, y1, z1, x2, y2, z2, bDestroy); }
inline CSprite2d &CRadar::CentreSprite = *(CSprite2d *)A3(0x8f6268, 0x8f6420, 0x906560);
inline sRadarTrace (&CRadar::ms_RadarTrace)[32] = *(sRadarTrace (*)[32])A3(0x6ed5e0, 0x6ed5e0, 0x6fd720);
inline void CRadar::ChangeBlipBrightness(int i, int bright) { return AsiFn<void (__cdecl *)(int, int)>(A3(0x4a57a0, 0x4a5890, 0x4a5820))(i, bright); }
inline void CRadar::ChangeBlipColour(int i, unsigned int colour) { return AsiFn<void (__cdecl *)(int, unsigned int)>(A3(0x4a5770, 0x4a5860, 0x4a57f0))(i, colour); }
inline void CRadar::ChangeBlipScale(int i, int scale) { return AsiFn<void (__cdecl *)(int, int)>(A3(0x4a57e0, 0x4a58d0, 0x4a5860))(i, scale); }
inline void CRadar::ClearBlip(int i) { return AsiFn<void (__cdecl *)(int)>(A3(0x4a5720, 0x4a5810, 0x4a57a0))(i); }
inline int CRadar::GetActualBlipArrayIndex(int i) { return AsiFn<int (__cdecl *)(int)>(A3(0x4a41c0, 0x4a42b0, 0x4a4240))(i); }
inline float CRadar::LimitRadarPoint(CVector2D &point) { return AsiFn<float (__cdecl *)(CVector2D &)>(A3(0x4a4f30, 0x4a5020, 0x4a4fb0))(point); }
inline int CRadar::SetCoordBlip(eBlipType type, CVector pos, unsigned int colour, eBlipDisplay display) { return AsiFn<int (__cdecl *)(eBlipType, CVector, unsigned int, eBlipDisplay)>(A3(0x4a5590, 0x4a5680, 0x4a5610))(type, pos, colour, display); }
inline int32 CRadar::SetEntityBlip(eBlipType a0, int32 a1, int32 a2, eBlipDisplay a3) { return AsiFn<int32 (__cdecl *)(eBlipType, int32, int32, eBlipDisplay)>(A3(0x4a5640, 0x4a5730, 0x4a56c0))(a0, a1, a2, a3); }
inline void CRadar::TransformRadarPointToScreenSpace(CVector2D &out, const CVector2D &in) { return AsiFn<void (__cdecl *)(CVector2D &, const CVector2D &)>(A3(0x4a5040, 0x4a5130, 0x4a50c0))(out, in); }
inline void CRadar::TransformRealWorldPointToRadarSpace(CVector2D &out, const CVector2D &in) { return AsiFn<void (__cdecl *)(CVector2D &, const CVector2D &)>(A3(0x4a50d0, 0x4a51c0, 0x4a5150))(out, in); }
inline CReference *&CReferences::pEmptyList = *(CReference **)A3(0x8f1af8, 0x8f1bac, 0x901cec);
inline void CRemote::GivePlayerRemoteControlledCar(float x, float y, float z, float angle, unsigned short modelIndex) { return AsiFn<void (__cdecl *)(float, float, float, float, unsigned short)>(A3(0x435c30, 0x435c30, 0x435c30))(x, y, z, angle, modelIndex); }
inline void CRemote::TakeRemoteControlledCarFromPlayer() { return AsiFn<void (__cdecl *)()>(A3(0x435da0, 0x435da0, 0x435da0))(); }
inline float &CRenderer::ms_lodDistScale = *(float *)A3(0x5f726c, 0, 0);
inline float (&CRestart::HospitalRestartHeadings)[8] = *(float (*)[8])A3(0x6f1d40, 0x6f1d40, 0x701e80);
inline CVector (&CRestart::HospitalRestartPoints)[8] = *(CVector (*)[8])A3(0x87f9b0, 0x87f960, 0x88faa0);
inline unsigned short &CRestart::NumberOfHospitalRestarts = *(unsigned short *)A3(0x95cc46, 0x95cdfe, 0x96cf3e);
inline unsigned short &CRestart::NumberOfPoliceRestarts = *(unsigned short *)A3(0x95cc44, 0x95cdfc, 0x96cf3c);
inline unsigned char &CRestart::OverrideHospitalLevel = *(unsigned char *)A3(0x95cd4c, 0x95cf04, 0x96d044);
inline unsigned char &CRestart::OverridePoliceStationLevel = *(unsigned char *)A3(0x95cd50, 0x95cf08, 0x96d048);
inline float (&CRestart::PoliceRestartHeadings)[8] = *(float (*)[8])A3(0x6f1d20, 0x6f1d20, 0x701e60);
inline CVector (&CRestart::PoliceRestartPoints)[8] = *(CVector (*)[8])A3(0x846228, 0x846228, 0x856368);
inline void CRestart::CancelOverrideRestart() { return AsiFn<void (__cdecl *)()>(A3(0x4366f0, 0x4366f0, 0x4366f0))(); }
inline void CRestart::OverrideNextRestart(const CVector &pos, float heading) { return AsiFn<void (__cdecl *)(const CVector &, float)>(A3(0x4366c0, 0x4366c0, 0x4366c0))(pos, heading); }
inline void CRubbish::SetVisibility(bool visible) { return AsiFn<void (__cdecl *)(bool)>(A3(0x512aa0, 0x512cb0, 0x512c40))(visible); }
inline CoopScriptState &CRunningScript::Asi_m_coop() const { return AsiSide<CoopScriptState, 403>(this); }
inline void CRunningScript::CollectParameters(unsigned int *arg0, short count) { return (this->*AsiFn<void (CRunningScript::*)(unsigned int *, short)>(A3(0x4382e0, 0, 0)))(arg0, count); }
inline char CRunningScript::ProcessOneCommand() { return (this->*AsiFn<char (CRunningScript::*)()>(A3(0x439500, 0, 0)))(); }
inline void CShadows::StoreShadowToBeRendered(unsigned char shadowTextureType, CVector *posn, float frontX, float frontY, float sideX, float sideY, short intensity, unsigned char red, unsigned char green, unsigned char blue) { return AsiFn<void (__cdecl *)(unsigned char, CVector *, float, float, float, float, short, unsigned char, unsigned char, unsigned char)>(A3(0x513550, 0, 0))(shadowTextureType, posn, frontX, frontY, sideX, sideY, intensity, red, green, blue); }
inline bool CShotInfo::AddShot(CEntity *sourceEntity, eWeaponType weaponType, CVector startPos, CVector endPos) { return AsiFn<bool (__cdecl *)(CEntity *, eWeaponType, CVector, CVector)>(A3(0x55bd70, 0x55bea0, 0x55be50))(sourceEntity, weaponType, startPos, endPos); }
inline void CSpecialParticleStuff::UpdateBoatFoamAnimation(CMatrix *matrix) { return AsiFn<void (__cdecl *)(CMatrix *)>(A3(0x51c040, 0x51c270, 0x51c200))(matrix); }
inline void CSprite2d::Delete() { return (this->*AsiFn<void (CSprite2d::*)()>(A3(0x51ea00, 0x51ec30, 0x51ebc0)))(); }
inline void CSprite2d::Draw(float x1, float y1, float x2, float y2, float x3, float y3, float x4, float y4, const CRGBA &color) { return (this->*AsiFn<void (CSprite2d::*)(float, float, float, float, float, float, float, float, const CRGBA &)>(A3(0x51ee40, 0x51f070, 0x51f000)))(x1, y1, x2, y2, x3, y3, x4, y4, color); }
inline void CSprite2d::DrawRect(const CRect &rect, const CRGBA &color) { return AsiFn<void (__cdecl *)(const CRect &, const CRGBA &)>(A3(0x51f970, 0x51fba0, 0x51fb30))(rect, color); }
inline void CSprite2d::SetTexture(char *name) { return (this->*AsiFn<void (CSprite2d::*)(char *)>(A3(0x51ea40, 0x51ec70, 0x51ec00)))(name); }
inline int &CStats::BestStuntJump = *(int *)A3(0x885b50, 0, 0);
inline int32 &CStats::BestTimeBombDefusal = *(int32 *)A3(0x880e24, 0, 0);
inline int &CStats::CommercialPassed = *(int *)A3(0x8f4334, 0, 0);
inline int &CStats::CriminalsCaught = *(int *)A3(0x8f2518, 0, 0);
inline int &CStats::DaysPassed = *(int *)A3(0x8f2bb8, 0, 0);
inline int &CStats::ElBurroTime = *(int *)A3(0x8e2a6c, 0, 0);
inline int (&CStats::FastestTimes)[16] = *(int (*)[16])A3(0x6e9128, 0, 0);
inline int &CStats::FiresExtinguished = *(int *)A3(0x8f5fec, 0, 0);
inline int &CStats::HeadsPopped = *(int *)A3(0x8f647c, 0, 0);
inline int &CStats::HighestLevelAmbulanceMission = *(int *)A3(0x8f2a04, 0, 0);
inline int (&CStats::HighestScores)[16] = *(int (*)[16])A3(0x8622b0, 0, 0);
inline int &CStats::IndustrialPassed = *(int *)A3(0x8e2a68, 0, 0);
inline char (&CStats::LastMissionPassedName)[8] = *(char (*)[8])A3(0x70d828, 0, 0);
inline int &CStats::LivesSavedWithAmbulance = *(int *)A3(0x8f57e0, 0, 0);
inline int &CStats::LongestFlightInDodo = *(int *)A3(0x8f5fe4, 0, 0);
inline float &CStats::MaximumJumpDistance = *(float *)A3(0x8f2bdc, 0, 0);
inline int &CStats::MaximumJumpFlips = *(int *)A3(0x8f2524, 0, 0);
inline float &CStats::MaximumJumpHeight = *(float *)A3(0x940564, 0, 0);
inline int &CStats::MaximumJumpSpins = *(int *)A3(0x8f29b0, 0, 0);
inline int &CStats::MissionsGiven = *(int *)A3(0x9430e8, 0, 0);
inline int &CStats::MissionsPassed = *(int *)A3(0x940768, 0, 0);
inline int &CStats::MoneyMadeWithTaxi = *(int *)A3(0x941544, 0, 0);
inline int &CStats::NumberKillFrenziesPassed = *(int *)A3(0x8e287c, 0, 0);
inline int &CStats::NumberOfUniqueJumpsFound = *(int *)A3(0x885b74, 0, 0);
inline int &CStats::PassengersDroppedOffWithTaxi = *(int *)A3(0x940724, 0, 0);
inline int (&CStats::PedsKilledOfThisType)[23] = *(int (*)[23])A3(0x880dbc, 0, 0);
inline int &CStats::PeopleKilledByPlayer = *(int *)A3(0x8f1b7c, 0, 0);
inline float &CStats::ProgressMade = *(float *)A3(0x8f6224, 0, 0);
inline int &CStats::Record4x4Mayhem = *(int *)A3(0x885b70, 0, 0);
inline int &CStats::Record4x4One = *(int *)A3(0x940570, 0, 0);
inline int &CStats::Record4x4Three = *(int *)A3(0x880fa8, 0, 0);
inline int &CStats::Record4x4Two = *(int *)A3(0x94058c, 0, 0);
inline int &CStats::SuburbanPassed = *(int *)A3(0x8f2740, 0, 0);
inline int &CStats::TimeTakenDefuseMission = *(int *)A3(0x880e24, 0, 0);
inline int &CStats::TotalNumberKillFrenzies = *(int *)A3(0x8e2884, 0, 0);
inline int &CStats::TotalNumberMissions = *(int *)A3(0x8e2820, 0, 0);
inline int &CStats::TotalNumberOfUniqueJumps = *(int *)A3(0x8e2dc0, 0, 0);
inline float &CStats::TotalProgressInGame = *(float *)A3(0x885b2c, 0, 0);
inline void CStats::LoadStats(unsigned char *bufferPointer, unsigned int structSize) { return AsiFn<void (__cdecl *)(unsigned char *, unsigned int)>(A3(0x04ab670, 0, 0))(bufferPointer, structSize); }
inline void CStats::SaveStats(unsigned char *bufferPointer, unsigned int *structSize) { return AsiFn<void (__cdecl *)(unsigned char *, unsigned int *)>(A3(0x04ab3e0, 0, 0))(bufferPointer, structSize); }
inline unsigned int &CStreaming::ms_memoryAvailable = *(unsigned int *)A3(0x880f8c, 0, 0);
inline unsigned int &CStreaming::ms_memoryUsed = *(unsigned int *)A3(0x940568, 0, 0);
inline CDirectory *&CStreaming::ms_pExtraObjectsDir = *(CDirectory **)A3(0x95cb90, 0, 0);
inline unsigned int &CStreaming::ms_streamingBufferSize = *(unsigned int *)A3(0x942fb0, 0, 0);
inline bool CStreaming::HasModelLoaded(int32 a0) { return AsiFn<bool (__cdecl *)(int32)>(A3(0x54a5f0, 0, 0))(a0); }
inline void CStreaming::LoadAllRequestedModels(bool onlyQuickRequests) { return AsiFn<void (__cdecl *)(bool)>(A3(0x40a440, 0, 0))(onlyQuickRequests); }
inline void CStreaming::LoadScene(const CVector &point) { return AsiFn<void (__cdecl *)(const CVector &)>(A3(0x40a6d0, 0, 0))(point); }
inline void CStreaming::RemoveUnusedBigBuildings(eLevelName levelName) { return AsiFn<void (__cdecl *)(eLevelName)>(A3(0x408640, 0, 0))(levelName); }
inline void CStreaming::RemoveUnusedBuildings(eLevelName levelName) { return AsiFn<void (__cdecl *)(eLevelName)>(A3(0x4083a0, 0, 0))(levelName); }
inline void CStreaming::RequestIslands(eLevelName levelName) { return AsiFn<void (__cdecl *)(eLevelName)>(A3(0x408210, 0, 0))(levelName); }
inline void CStreaming::RequestModel(int modelIndex, int flags) { return AsiFn<void (__cdecl *)(int, int)>(A3(0x407ea0, 0, 0))(modelIndex, flags); }
inline void CStreaming::RequestSpecialChar(int index, const char *txdname, int modelrequestflag) { return AsiFn<void (__cdecl *)(int, const char *, int)>(A3(0x40ada0, 0, 0))(index, txdname, modelrequestflag); }
inline void CStreaming::RequestSpecialModel(int slot, const char *name, int modelrequestflag) { return AsiFn<void (__cdecl *)(int, const char *, int)>(A3(0x40a890, 0, 0))(slot, name, modelrequestflag); }
inline void CStreaming::SetMissionDoesntRequireSpecialChar(int index) { return AsiFn<void (__cdecl *)(int)>(A3(0x40ade0, 0, 0))(index); }
inline bool CStreamingInfo::GetCdPosnAndSize(unsigned int &posn, unsigned int &size) { return (this->*AsiFn<bool (CStreamingInfo::*)(unsigned int &, unsigned int &)>(A3(0x4063e0, 0, 0)))(posn, size); }
inline void CStreamingInfo::SetCdPosnAndSize(unsigned int posn, unsigned int size) { return (this->*AsiFn<void (CStreamingInfo::*)(unsigned int, unsigned int)>(A3(0x406410, 0, 0)))(posn, size); }
inline wchar *CText::Get(const char *key) { return (this->*AsiFn<wchar *(CText::*)(const char *)>(A3(0x52c5a0, 0x52c7e0, 0x52c770)))(key); }
inline tBuildingSwap (&CTheScripts::BuildingSwapArray)[25] = *(tBuildingSwap (*)[25])A3(0x880e30, 0, 0);
inline unsigned char &CTheScripts::FailCurrentMission = *(unsigned char *)A3(0x95cd41, 0, 0);
inline intro_script_rectangle (&CTheScripts::IntroRectangles)[16] = *(intro_script_rectangle (*)[16])A3(0x72d108, 0, 0);
inline intro_text_line (&CTheScripts::IntroTextLines)[2] = *(intro_text_line (*)[2])A3(0x70ea68, 0, 0);
inline CEntity * (&CTheScripts::InvisibilitySettingArray)[20] = *(CEntity * (*)[20])A3(0x8620f0, 0, 0);
inline CMissionCleanup &CTheScripts::MissionCleanUp = *(CMissionCleanup *)A3(0x8f2a24, 0, 0);
inline int32 (&CTheScripts::MultiScriptArray)[120] = *(int32 (*)[120])A3(0x6f0558, 0, 0);
inline unsigned short &CTheScripts::NumberOfIntroRectanglesThisFrame = *(unsigned short *)A3(0x95cc32, 0, 0);
inline unsigned int &CTheScripts::OnAMissionFlag = *(unsigned int *)A3(0x8f1b64, 0, 0);
inline unsigned char (&CTheScripts::ScriptSpace)[163840] = *(unsigned char (*)[163840])A3(0x74b248, 0, 0);
inline script_sphere_struct (&CTheScripts::ScriptSphereArray)[16] = *(script_sphere_struct (*)[16])A3(0x727d60, 0, 0);
inline CSprite2d (&CTheScripts::ScriptSprites)[16] = *(CSprite2d (*)[16])A3(0x72b090, 0, 0);
inline bool &CTheScripts::bAlreadyRunningAMissionScript = *(bool *)A3(0x95cdb3, 0, 0);
inline CRunningScript *&CTheScripts::pActiveScripts = *(CRunningScript **)A3(0x8e2bf4, 0, 0);
inline CRunningScript *&CTheScripts::pIdleScripts = *(CRunningScript **)A3(0x9430d4, 0, 0);
inline void CTheScripts::ClearSpaceForMissionEntity(const CVector &position, CEntity *entity) { return AsiFn<void (__cdecl *)(const CVector &, CEntity *)>(A3(0x454060, 0, 0))(position, entity); }
inline void CTheScripts::HighlightImportantArea(uint32 a0, float a1, float a2, float a3, float a4, float a5) { return AsiFn<void (__cdecl *)(uint32, float, float, float, float, float)>(A3(0x454320, 0, 0))(a0, a1, a2, a3, a4, a5); }
inline bool CTheScripts::IsPlayerOnAMission() { return AsiFn<bool (__cdecl *)()>(A3(0x439410, 0, 0))(); }
inline bool CTheScripts::IsPlayerStopped(CPlayerInfo *info) { return AsiFn<bool (__cdecl *)(CPlayerInfo *)>(A3(0x4546c0, 0, 0))(info); }
inline eLevelName &CTheZones::m_CurrLevel = *(eLevelName *)A3(0x8f2bc8, 0, 0);
inline CZone *CTheZones::FindSmallestZonePositionType(const CVector * a0, eZoneType a1) { return AsiFn<CZone *(__cdecl *)(const CVector *, eZoneType)>(A3(0x4b6790, 0, 0))(a0, a1); }
inline eLevelName CTheZones::FindZoneForPoint(const CVector &pos) { return AsiFn<eLevelName (__cdecl *)(const CVector &)>(A3(0x4b8430, 0, 0))(pos); }
inline eLevelName CTheZones::GetLevelFromPosition(const CVector * a0) { return AsiFn<eLevelName (__cdecl *)(const CVector *)>(A3(0x4b6910, 0, 0))(a0); }
inline int &CTimeCycle::m_nCurrentSkyTopBlue = *(int *)A3(0x8f29b8, 0x8f2a6c, 0x902bac);
inline int &CTimeCycle::m_nCurrentSkyTopGreen = *(int *)A3(0x943074, 0x94322c, 0x95336c);
inline int &CTimeCycle::m_nCurrentSkyTopRed = *(int *)A3(0x9403c0, 0x940578, 0x9506b8);
inline unsigned int &CTimer::m_FrameCounter = *(unsigned int *)A3(0x9412ec, 0x9414a4, 0x9515e4);
inline int &CTimer::m_snTimeInMilliseconds = *(int *)A3(0x885b48, 0x885af8, 0x895c38);
inline float &CTimer::ms_fTimeScale = *(float *)A3(0x8f2c20, 0x8f2cd4, 0x902e14);
inline float &CTimer::ms_fTimeStep = *(float *)A3(0x8e2cb4, 0x8e2d68, 0x8f2ea8);
inline void CTimer::Resume() { return AsiFn<void (__cdecl *)()>(A3(0x4ad370, 0x4ad460, 0x4ad3f0))(); }
inline void CTimer::Stop() { return AsiFn<void (__cdecl *)()>(A3(0x4ad480, 0x4ad570, 0x4ad500))(); }
inline void CTimer::Suspend() { return AsiFn<void (__cdecl *)()>(A3(0x4ad310, 0x4ad400, 0x4ad390))(); }
inline void CTimer::StartUserPause() { return AsiFn<void (__cdecl *)()>(A3(0x4ad490, 0x4ad580, 0x4ad510))(); }
inline void CTimer::EndUserPause() { return AsiFn<void (__cdecl *)()>(A3(0x4ad4a0, 0x4ad590, 0x4ad520))(); }
inline void CTimer::Update() { return AsiFn<void (__cdecl *)()>(A3(0x4acf70, 0x4ad060, 0x4acff0))(); }
inline unsigned char CTrafficLights::LightForCars1() { return AsiFn<unsigned char (__cdecl *)()>(A3(0x455760, 0x455760, 0x455760))(); }
inline unsigned char CTrafficLights::LightForCars2() { return AsiFn<unsigned char (__cdecl *)()>(A3(0x455790, 0x455790, 0x455790))(); }
inline unsigned char CTrafficLights::LightForPeds() { return AsiFn<unsigned char (__cdecl *)()>(A3(0x4557d0, 0x4557d0, 0x4557d0))(); }
inline bool CTrainDoor::IsFullyOpen() { return (this->*AsiFn<bool (CTrainDoor::*)()>(A3(0x546120, 0x546320, 0x5462d0)))(); }
inline CVector (&CTrain::aStationCoors)[3] = *(CVector (*)[3])A3(0x8f5f8c, 0x8f6040, 0x906180);
inline void CTrain::AddPassenger(CPed *passenger) { return (this->*AsiFn<void (CTrain::*)(CPed *)>(A3(0x5504a0, 0x5505e0, 0x550590)))(passenger); }
inline CPool<TxdDef> *&CTxdStore::ms_pTxdPool = *(CPool<TxdDef> **)A3(0x8f5fb8, 0, 0);
inline void CTxdStore::AddRef(int id) { return AsiFn<void (__cdecl *)(int)>(A3(0x527930, 0, 0))(id); }
inline int CTxdStore::AddTxdSlot(const char *name) { return AsiFn<int (__cdecl *)(const char *)>(A3(0x5274e0, 0, 0))(name); }
inline int CTxdStore::FindTxdSlot(const char *name) { return AsiFn<int (__cdecl *)(const char *)>(A3(0x5275d0, 0, 0))(name); }
inline bool CTxdStore::LoadTxd(int id, const char *name) { return AsiFn<bool (__cdecl *)(int, const char *)>(A3(0x5276b0, 0, 0))(id, name); }
inline void CTxdStore::PopCurrentTxd() { return AsiFn<void (__cdecl *)()>(A3(0x527910, 0, 0))(); }
inline void CTxdStore::PushCurrentTxd() { return AsiFn<void (__cdecl *)()>(A3(0x527900, 0, 0))(); }
inline void CTxdStore::RemoveTxd(int id) { return AsiFn<void (__cdecl *)(int)>(A3(0x527870, 0, 0))(id); }
inline void CTxdStore::SetCurrentTxd(int id) { return AsiFn<void (__cdecl *)(int)>(A3(0x5278c0, 0, 0))(id); }
inline COnscreenTimer &CUserDisplay::OnscnTimer = *(COnscreenTimer *)A3(0x862238, 0x8621e8, 0x872328);
inline CPager &CUserDisplay::Pager = *(CPager *)A3(0x8f2744, 0x8f27f8, 0x902938);
inline int CVehicleModelInfo::GetMaximumNumberOfPassengersFromNumberOfDoors(int modelIndex) { return AsiFn<int (__cdecl *)(int)>(A3(0x5219d0, 0x521c10, 0x521ba0))(modelIndex); }
inline void CVehicleModelInfo::SetComponentsToUse(int8 a0, int8 a1) { return AsiFn<void (__cdecl *)(int8, int8)>(A3(0x427820, 0, 0))(a0, a1); }
inline int CVisibilityPlugins::GetClumpAlpha(RpClump *clump) { return AsiFn<int (__cdecl *)(RpClump *)>(A3(0x528f70, 0x5291b0, 0x529140))(clump); }
inline void CVisibilityPlugins::SetClumpAlpha(RpClump *clump, int alpha) { return AsiFn<void (__cdecl *)(RpClump *, int)>(A3(0x528f50, 0x529190, 0x529120))(clump, alpha); }
inline int &CWanted::MaximumWantedLevel = *(int *)A3(0x5f7714, 0x5f74fc, 0x6044f4);
inline int &CWanted::nMaximumWantedLevel = *(int *)A3(0x5f7718, 0x5f7500, 0x6044f8);
inline int CWanted::NumOfHelisRequired() { return (this->*AsiFn<int (CWanted::*)()>(A3(0x4adc00, 0x4adcf0, 0x4adc80)))(); }
inline void CWanted::RegisterCrime_Immediately(eCrimeType crimeType, const CVector &pos, unsigned int crimeId, bool bPoliceDontReallyCare) { return (this->*AsiFn<void (CWanted::*)(eCrimeType, const CVector &, unsigned int, bool)>(A3(0x4ada10, 0x4adb00, 0x4ada90)))(crimeType, pos, crimeId, bPoliceDontReallyCare); }
inline void CWanted::Reset() { return (this->*AsiFn<void (CWanted::*)()>(A3(0x4ad790, 0x4ad880, 0x4ad810)))(); }
inline void CWanted::SetMaximumWantedLevel(int level) { return AsiFn<void (__cdecl *)(int)>(A3(0x4adae0, 0x4adbd0, 0x4adb60))(level); }
inline void CWanted::Update() { return (this->*AsiFn<void (CWanted::*)()>(A3(0x4ad7b0, 0x4ad8a0, 0x4ad830)))(); }
inline CWaterCannon (&CWaterCannons::aCannons)[3] = *(CWaterCannon (*)[3])A3(0x8f2ca8, 0x8f2d5c, 0x902e9c);
inline void CWaterCannons::UpdateOne(unsigned int id, CVector *pos, CVector *dir) { return AsiFn<void (__cdecl *)(unsigned int, CVector *, CVector *)>(A3(0x522470, 0x5226b0, 0x522640))(id, pos, dir); }
inline bool CWaterLevel::GetWaterLevelNoWaves(float a0, float a1, float a2, float * a3) { return AsiFn<bool (__cdecl *)(float, float, float, float *)>(A3(0x555440, 0, 0))(a0, a1, a2, a3); }
inline CWeaponInfo *CWeaponInfo::GetWeaponInfo(eWeaponType weaponType) { return AsiFn<CWeaponInfo *(__cdecl *)(eWeaponType)>(A3(0x564fd0, 0, 0))(weaponType); }
inline float &CWeather::CloudCoverage = *(float *)A3(0x8e2818, 0x8e27c8, 0x8f2908);
inline float &CWeather::Foggyness = *(float *)A3(0x885af4, 0x885aa4, 0x895be4);
inline float &CWeather::InterpolationValue = *(float *)A3(0x8f2520, 0x8f25d4, 0x902714);
inline bool &CWeather::LightningBurst = *(bool *)A3(0x95cdac, 0x95cf65, 0x96d0a5);
inline unsigned int &CWeather::LightningDuration = *(unsigned int *)A3(0x940578, 0x940730, 0x950870);
inline bool &CWeather::LightningFlash = *(bool *)A3(0x95cda3, 0x95cf5c, 0x96d09c);
inline unsigned int &CWeather::LightningFlashLastChange = *(unsigned int *)A3(0x8e2c0c, 0x8e2cc0, 0x8f2e00);
inline unsigned int &CWeather::LightningStart = *(unsigned int *)A3(0x8f5f84, 0x8f6038, 0x906178);
inline short &CWeather::NewWeatherType = *(short *)A3(0x95cc70, 0x95ce28, 0x96cf68);
inline short &CWeather::OldWeatherType = *(short *)A3(0x95ccec, 0x95cea4, 0x96cfe4);
inline float &CWeather::Rain = *(float *)A3(0x8e2bfc, 0x8e2cb0, 0x8f2df0);
inline float &CWeather::WetRoads = *(float *)A3(0x8f5ff8, 0x8f60ac, 0x9061ec);
inline unsigned int &CWeather::WhenToPlayLightningSound = *(unsigned int *)A3(0x8f57e4, 0x8f5898, 0x9059d8);
inline float &CWeather::Wind = *(float *)A3(0x8e2bf8, 0x8e2cac, 0x8f2dec);
inline bool &CWeather::bScriptsForceRain = *(bool *)A3(0x95cd7d, 0x95cf35, 0x96d075);
inline void CWeather::ForceWeatherNow(short weather) { return AsiFn<void (__cdecl *)(short)>(A3(0x523180, 0x5233c0, 0x523350))(weather); }
inline unsigned char &CWorld::PlayerInFocus = *(unsigned char *)A3(0x95cd61, 0, 0);
inline CPlayerInfo (&CWorld::Players)[1] = *(CPlayerInfo (*)[1])A3(0x9412f0, 0, 0);
inline bool &CWorld::bProcessCutsceneOnly = *(bool *)A3(0x95cd8b, 0, 0);
inline CPtrList (&CWorld::ms_bigBuildingsList)[4] = *(CPtrList (*)[4])A3(0x6fab60, 0, 0);
inline void CWorld::Add(CEntity *entity) { return AsiFn<void (__cdecl *)(CEntity *)>(A3(0x4ae930, 0, 0))(entity); }
inline void CWorld::ClearCarsFromArea(float x1, float y1, float z1, float x2, float y2, float z2) { return AsiFn<void (__cdecl *)(float, float, float, float, float, float)>(A3(0x4b50e0, 0, 0))(x1, y1, z1, x2, y2, z2); }
inline void CWorld::ClearExcitingStuffFromArea(const CVector &point, float radius, unsigned char bRemoveProjectilesAndShadows) { return AsiFn<void (__cdecl *)(const CVector &, float, unsigned char)>(A3(0x4b4e70, 0, 0))(point, radius, bRemoveProjectilesAndShadows); }
inline float CWorld::FindGroundZFor3DCoord(float x, float y, float z, bool *outResult) { return AsiFn<float (__cdecl *)(float, float, float, bool *)>(A3(0x4b3ae0, 0, 0))(x, y, z, outResult); }
inline float CWorld::FindGroundZForCoord(float x, float y) { return AsiFn<float (__cdecl *)(float, float)>(A3(0x4b3a80, 0, 0))(x, y); }
inline void CWorld::FindMissionEntitiesIntersectingCube(const CVector &cornerA, const CVector &cornerB, short *outCount, short maxCount, CEntity **outEntities, bool vehicles, bool peds, bool objects) { return AsiFn<void (__cdecl *)(const CVector &, const CVector &, short *, short, CEntity **, bool, bool, bool)>(A3(0x4b3680, 0, 0))(cornerA, cornerB, outCount, maxCount, outEntities, vehicles, peds, objects); }
inline void CWorld::FindObjectsOfTypeInRange(unsigned int modelId, const CVector &point, float radius, bool b2D, short *outCount, short maxCount, CEntity **outEntities, bool buildings, bool vehicles, bool peds, bool objects, bool dummies) { return AsiFn<void (__cdecl *)(unsigned int, const CVector &, float, bool, short *, short, CEntity **, bool, bool, bool, bool, bool)>(A3(0x4b2600, 0, 0))(modelId, point, radius, b2D, outCount, maxCount, outEntities, buildings, vehicles, peds, objects, dummies); }
inline void CWorld::FindObjectsOfTypeInRangeSectorList(unsigned int modelId, CPtrList &list, const CVector &point, float radius, bool b2D, short *outCount, short maxCount, CEntity **outEntities) { return AsiFn<void (__cdecl *)(unsigned int, CPtrList &, const CVector &, float, bool, short *, short, CEntity **)>(A3(0x4b2960, 0, 0))(modelId, list, point, radius, b2D, outCount, maxCount, outEntities); }
inline bool CWorld::GetIsLineOfSightClear(const CVector & a0, const CVector & a1, bool a2, bool a3, bool a4, bool a5, bool a6, bool a7, bool a8) { return AsiFn<bool (__cdecl *)(const CVector &, const CVector &, bool, bool, bool, bool, bool, bool, bool)>(A3(0x4aeaa0, 0, 0))(a0, a1, a2, a3, a4, a5, a6, a7, a8); }
inline bool CWorld::ProcessLineOfSight(const CVector & a0, const CVector & a1, CColPoint & a2, CEntity *& a3, bool a4, bool a5, bool a6, bool a7, bool a8, bool a9, bool a10) { return AsiFn<bool (__cdecl *)(const CVector &, const CVector &, CColPoint &, CEntity *&, bool, bool, bool, bool, bool, bool, bool)>(A3(0x4af970, 0, 0))(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10); }
inline bool CWorld::ProcessVerticalLine(const CVector &origin, float distance, CColPoint &outColPoint, CEntity *&outEntity, bool buildings, bool vehicles, bool peds, bool objects, bool dummies, bool doSeeThroughCheck, CStoredCollPoly *outCollPoly) { return AsiFn<bool (__cdecl *)(const CVector &, float, CColPoint &, CEntity *&, bool, bool, bool, bool, bool, bool, CStoredCollPoly *)>(A3(0x4b0de0, 0, 0))(origin, distance, outColPoint, outEntity, buildings, vehicles, peds, objects, dummies, doSeeThroughCheck, outCollPoly); }
inline void CWorld::Remove(CEntity *entity) { return AsiFn<void (__cdecl *)(CEntity *)>(A3(0x4ae9d0, 0, 0))(entity); }
inline void CWorld::RemoveReferencesToDeletedObject(CEntity *entity) { return AsiFn<void (__cdecl *)(CEntity *)>(A3(0x4b3bf0, 0, 0))(entity); }
inline void CWorld::StopAllLawEnforcersInTheirTracks() { return AsiFn<void (__cdecl *)()>(A3(0x4b5bc0, 0, 0))(); }
inline CEntity *CWorld::TestSphereAgainstWorld(CVector sphereCenter, float sphereRadius, CEntity *ignoreEntity, bool buildings, bool vehicles, bool peds, bool objects, bool dummies, bool doSeeThroughCheck) { return AsiFn<CEntity *(__cdecl *)(CVector, float, CEntity *, bool, bool, bool, bool, bool, bool)>(A3(0x4b4710, 0, 0))(sphereCenter, sphereRadius, ignoreEntity, buildings, vehicles, peds, objects, dummies, doSeeThroughCheck); }
inline void CWorld::UseDetonator(CEntity *creator) { return AsiFn<void (__cdecl *)(CEntity *)>(A3(0x4b4650, 0, 0))(creator); }
inline void C_PcSave::PopulateSlotInfo() { return (this->*AsiFn<void (C_PcSave::*)()>(A3(0x592090, 0x592340, 0x592230)))(); }
inline bool C_PcSave::SaveSlot(int slot) { return (this->*AsiFn<bool (C_PcSave::*)(int)>(A3(0x591ec0, 0x592170, 0x592060)))(slot); }
inline cAudioScriptObject::cAudioScriptObject() { (this->*AsiFn<void (cAudioScriptObject::*)()>(A3(0x57c3c0, 0x57c710, 0x57c610)))(); }
inline void cDMAudio::ChangeMusicMode(unsigned char mode) { return (this->*AsiFn<void (cDMAudio::*)(unsigned char)>(A3(0x57ccf0, 0x57d040, 0x57cf40)))(mode); }
inline void cDMAudio::ClearMissionAudio() { return (this->*AsiFn<void (cDMAudio::*)()>(A3(0x57ce20, 0x57d170, 0x57d070)))(); }
inline int cDMAudio::CreateLoopingScriptObject(cAudioScriptObject *object) { return (this->*AsiFn<int (cDMAudio::*)(cAudioScriptObject *)>(A3(0x57cb00, 0x57ce50, 0x57cd50)))(object); }
inline void cDMAudio::CreateOneShotScriptObject(cAudioScriptObject *object) { return (this->*AsiFn<void (cDMAudio::*)(cAudioScriptObject *)>(A3(0x57cb60, 0x57ceb0, 0x57cdb0)))(object); }
inline void cDMAudio::DestroyLoopingScriptObject(int audioEntity) { return (this->*AsiFn<void (cDMAudio::*)(int)>(A3(0x57cb40, 0x57ce90, 0x57cd90)))(audioEntity); }
inline bool cDMAudio::IsAudioInitialised() { return (this->*AsiFn<bool (cDMAudio::*)()>(A3(0x57cab0, 0x57ce00, 0x57cd00)))(); }
inline void cDMAudio::PlayFrontEndSound(unsigned short frontend, unsigned int volume) { return (this->*AsiFn<void (cDMAudio::*)(unsigned short, unsigned int)>(A3(0x57cc20, 0x57cf70, 0x57ce70)))(frontend, volume); }
inline void cDMAudio::PlayFrontEndTrack(unsigned char track, unsigned char frontendFlag) { return (this->*AsiFn<void (cDMAudio::*)(unsigned char, unsigned char)>(A3(0x57cc80, 0x57cfd0, 0x57ced0)))(track, frontendFlag); }
inline void cDMAudio::PlayLoadedMissionAudio() { return (this->*AsiFn<void (cDMAudio::*)()>(A3(0x57cde0, 0x57d130, 0x57d030)))(); }
inline void cDMAudio::PlayOneShot(int audioEntity, unsigned short oneShot, float volume) { return (this->*AsiFn<void (cDMAudio::*)(int, unsigned short, float)>(A3(0x57c840, 0x57cb90, 0x57ca90)))(audioEntity, oneShot, volume); }
inline void cDMAudio::PlayPreloadedCutSceneMusic() { return (this->*AsiFn<void (cDMAudio::*)()>(A3(0x57cd30, 0x57d080, 0x57cf80)))(); }
inline void cDMAudio::PlayRadioAnnouncement(unsigned char announcement) { return (this->*AsiFn<void (cDMAudio::*)(unsigned char)>(A3(0x57cc60, 0x57cfb0, 0x57ceb0)))(announcement); }
inline void cDMAudio::PlaySuspectLastSeen(float x, float y, float z) { return (this->*AsiFn<void (cDMAudio::*)(float, float, float)>(A3(0x57cbb0, 0x57cf00, 0x57ce00)))(x, y, z); }
inline void cDMAudio::PreloadCutSceneMusic(unsigned char track) { return (this->*AsiFn<void (cDMAudio::*)(unsigned char)>(A3(0x57cd10, 0x57d060, 0x57cf60)))(track); }
inline void cDMAudio::PreloadMissionAudio(char *name) { return (this->*AsiFn<void (cDMAudio::*)(char *)>(A3(0x57cd70, 0x57d0c0, 0x57cfc0)))(name); }
inline void cDMAudio::ReportCrime(eCrimeType crime, const CVector &pos) { return (this->*AsiFn<void (cDMAudio::*)(eCrimeType, const CVector &)>(A3(0x57cad0, 0x57ce20, 0x57cd20)))(crime, pos); }
inline void cDMAudio::SetEffectsFadeVol(unsigned char volume) { return (this->*AsiFn<void (cDMAudio::*)(unsigned char)>(A3(0x57c8f0, 0x57cc40, 0x57cb40)))(volume); }
inline void cDMAudio::SetMissionAudioLocation(float x, float y, float z) { return (this->*AsiFn<void (cDMAudio::*)(float, float, float)>(A3(0x57cdb0, 0x57d100, 0x57d000)))(x, y, z); }
inline void cDMAudio::SetMusicFadeVol(unsigned char volume) { return (this->*AsiFn<void (cDMAudio::*)(unsigned char)>(A3(0x57c920, 0x57cc70, 0x57cb70)))(volume); }
inline void cDMAudio::SetRadioChannel(unsigned char radio, int pos) { return (this->*AsiFn<void (cDMAudio::*)(unsigned char, int)>(A3(0x57ce80, 0x57d1d0, 0x57d0d0)))(radio, pos); }
inline void cDMAudio::StopCutSceneMusic() { return (this->*AsiFn<void (cDMAudio::*)()>(A3(0x57cd50, 0x57d0a0, 0x57cfa0)))(); }
uint8 &AsiMessageFor(const void *);
inline uint8 &tMessage::Asi_m_nCoopFor() const { return AsiMessageFor(this); }

inline cAudioManager &AudioManager = *(cAudioManager *)A3(0x880fc0, 0, 0);
inline cDMAudio &DMAudio = *(cDMAudio *)A3(0x95cdbe, 0x95cf76, 0x96d0b6);
inline int &DropOffCesnaMissionStartTime = *(int *)A3(0x64cff4, 0x64cff4, 0x65cffc);
inline CMenuManager &FrontEndMenuManager = *(CMenuManager *)A3(0x8f59d8, 0, 0);
inline int16 &MI_BODYCAST = *(int16 *)A3(0x5f5b50, 0, 0);
inline int16 &MI_BULLION = *(int16 *)A3(0x5f5a9c, 0, 0);
inline int16 &MI_MAGNET = *(int16 *)A3(0x5f5b34, 0, 0);
inline int16 &MI_MONEY = *(int16 *)A3(0x5f5a08, 0, 0);
inline int16 &MI_PICKUP_ADRENALINE = *(int16 *)A3(0x5f5b10, 0, 0);
inline int16 &MI_PICKUP_BODYARMOUR = *(int16 *)A3(0x5f5b14, 0, 0);
inline int16 &MI_PICKUP_BRIBE = *(int16 *)A3(0x5f5b24, 0, 0);
inline int16 &MI_PICKUP_HEALTH = *(int16 *)A3(0x5f5b1c, 0, 0);
inline cMusicManager &MusicManager = *(cMusicManager *)A3(0x8f3964, 0, 0);
inline C_PcSave &PcSaveHelper = *(C_PcSave *)A3(0x8e2c60, 0x8e2d14, 0x8f2e54);
inline RsGlobalType &RsGlobal = *(RsGlobalType *)A3(0x8f4360, 0, 0);
inline GlobalScene &Scene = *(GlobalScene *)A3(0x726768, 0x726768, 0x7368a8);
inline int32 (&ScriptParams)[32] = *(int32 (*)[32])A3(0x6ed460, 0, 0);
inline CCamera &TheCamera = *(CCamera *)A3(0x6facf8, 0x6facf8, 0x70ae38);
inline CPathFind &ThePaths = *(CPathFind *)A3(0x8f6754, 0x8f690c, 0x906a4c);
inline CText &TheText = *(CText *)A3(0x941520, 0x9416d8, 0x951818);
inline char (&ValidSaveName)[260] = *(char (*)[260])A3(0x8e2cbc, 0x8e2d70, 0x8f2eb0);
extern RwFrame *frame;
inline CFireManager &gFireManager = *(CFireManager *)A3(0x8f31d0, 0x8f3284, 0x9033c4);
inline int &gGameState = *(int *)A3(0x8f5838, 0, 0);
inline CParticleObject (&gPObjectArray)[100] = *(CParticleObject (*)[100])A3(0x62a58c, 0, 0);
inline CPhoneInfo &gPhoneInfo = *(CPhoneInfo *)A3(0x732a20, 0x732a20, 0x742b60);
inline CProjectileInfo (&gaProjectileInfo)[32] = *(CProjectileInfo (*)[32])A3(0x64ed50, 0, 0);
extern CVector pos;
extern int16 retval;
extern uint32 tmp;
inline int32 &gNumImages = *(int32 *)A3(0x621270, 0, 0);
uint8 &AsiMessageFor(const void * a0);
inline void AsciiToUnicode(const char *str_ascii, wchar *str_unicode) { return AsiFn<void (__cdecl *)(const char *, wchar *)>(A3(0x5009c0, 0, 0))(str_ascii, str_unicode); }
inline void CamShakeNoPos(CCamera *camera, float strength) { return AsiFn<void (__cdecl *)(CCamera *, float)>(A3(0x46b100, 0x46b0e0, 0x46b0e0))(camera, strength); }
inline bool CheckSlotDataValid(int slot) { return AsiFn<bool (__cdecl *)(int)>(A3(0x591a40, 0x591cf0, 0x591be0))(slot); }
inline CVector FindPlayerCoors() { return AsiFn<CVector (__cdecl *)()>(A3(0x4a1030, 0, 0))(); }
inline float FindPlayerHeading() { return AsiFn<float (__cdecl *)()>(A3(0x4a1220, 0, 0))(); }
inline CPlayerPed *FindPlayerPed() { return AsiFn<CPlayerPed *(__cdecl *)()>(A3(0x4a1150, 0, 0))(); }
inline CVector &FindPlayerSpeed() { return AsiFn<CVector &(__cdecl *)()>(A3(0x4a1090, 0, 0))(); }
inline CTrain *FindPlayerTrain() { return AsiFn<CTrain *(__cdecl *)()>(A3(0x4a1120, 0, 0))(); }
inline CVehicle *FindPlayerVehicle() { return AsiFn<CVehicle *(__cdecl *)()>(A3(0x4a10c0, 0, 0))(); }
inline void FireOneInstantHitRound(CVector *source, CVector *target, int damage) { return AsiFn<void (__cdecl *)(CVector *, CVector *, int)>(A3(0x563b00, 0x563c30, 0x563be0))(source, target, damage); }
bool IsPlayerCheckCommand(int32 a0);
bool IsPlayerKindCommand(int32 a0);
inline void MakeValidSaveName(int slot) { return AsiFn<void (__cdecl *)(int)>(A3(0x591b10, 0x591dc0, 0x591cb0))(slot); }
inline CAnimBlendAssociation *RpAnimBlendClumpGetAssociation(RpClump *clump, unsigned int id) { return AsiFn<CAnimBlendAssociation *(__cdecl *)(RpClump *, unsigned int)>(A3(0x4055c0, 0x4055c0, 0x4055c0))(clump, id); }
inline CAnimBlendAssociation *RpAnimBlendClumpGetFirstAssociation(RpClump *clump) { return AsiFn<CAnimBlendAssociation *(__cdecl *)(RpClump *)>(A3(0x4031b0, 0x4031b0, 0x4031b0))(clump); }
inline void RpAnimBlendClumpRemoveAllAssociations(RpClump *clump) { return AsiFn<void (__cdecl *)(RpClump *)>(A3(0x405560, 0x405560, 0x405560))(clump); }
inline CAnimBlendAssociation *RpAnimBlendGetNextAssociation(CAnimBlendAssociation *assoc) { return AsiFn<CAnimBlendAssociation *(__cdecl *)(CAnimBlendAssociation *)>(A3(0x405780, 0x405780, 0x405780))(assoc); }
inline RpClump *RpClumpForAllAtomics(RpClump *clump, RpAtomic *(*callback)(RpAtomic *, void *), void *pData) { return AsiFn<RpClump *(__cdecl *)(RpClump *, RpAtomic *(*)(RpAtomic *, void *), void *)>(A3(0x59edd0, 0, 0))(clump, callback, pData); }
inline RwMatrix *RwFrameGetLTM(RwFrame *frame) { return AsiFn<RwMatrix *(__cdecl *)(RwFrame *)>(A3(0x5a1ce0, 0, 0))(frame); }
RwFrame *RwFrameGetParent(const RwFrame * a0);
inline RwV3d *RwV3dTransformPoints(RwV3d *pointsOut, const RwV3d *pointsIn, RwInt32 numPoints, const RwMatrix *matrix) { return AsiFn<RwV3d *(__cdecl *)(RwV3d *, const RwV3d *, RwInt32, const RwMatrix *)>(A3(0x5a37d0, 0, 0))(pointsOut, pointsIn, numPoints, matrix); }
void ScriptCancelOverrideRestart();
void ScriptEnablePlayerControlCamera();
void ScriptEnterCarAsDriver(CPed * a0, CVehicle * a1);
void ScriptEnterCarAsPassenger(CPed * a0, CVehicle * a1);
void ScriptOverrideNextRestart(CVector a0, float a1);
void ScriptPlayerFacesChar(CPed * a0, CPed * a1);
void ScriptPlayerLooksAtChar(CPed * a0, CPed * a1);
void ScriptPlayerStopsLooking(CPed * a0);
void ScriptRestartCriticalMission(CVector a0, float a1);
void ScriptWarpPlayerFromCarToCoord(int32 a0, CVector a1);
int _stricmp(const char * a0, const char * a1);
int myrand();
CVector operator*(const CMatrix &mat, const CVector &vec);
inline bool CdStreamAddImage(const char * a0) { return AsiFn<bool (__cdecl *)(const char *)>(A3(0x406270, 0, 0))(a0); }

#define m_coop Asi_m_coop()
#define m_nCoopFor Asi_m_nCoopFor()

#include "inline.h"
