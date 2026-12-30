// GTA III's side of the co-op code: the coop*.cpp/.h files are the same text in both game trees (tools/coop-shared.sh checks it);
// what only one game has lives in its own coop_game.h, coop_game.cpp and cooptest_game.inc. Included by coop_internal.h.
#pragma once
#include "CutsceneHead.h"
#include "Cranes.h"
#include "Train.h"

#define COOP_GAME_NAME "III"
#define COOP_DAT_FILE "data/gta3.dat"	// the game's main data file (the version check hashes its size)
#define COOP_PROTOCOL 76	// the wire's protocol, the oldest this build speaks and the layout's hash (docs/WIRE.md in the core)
#define COOP_PROTOCOL_MIN 76
#define COOP_PROTOCOL_WIRE 0xb54cbb45u

#define COOP_TRAIN_MATCH_M 40.0f	// metres: the train nearest a listed place within this is the one meant

// WIRE BEGIN (hashed into COOP_WIRE_HASH, see coop_internal.h)
#define COOP_MISC_BLIPS NUMRADARBLIPS	// the misc packet carries every script radar blip
#define COOP_MISC_TEXTS MAX_NUM_INTRO_TEXT_LINES	// ... and every DISPLAY_TEXT line
#define COOP_MISC_TEXT_LEN 128	// a DISPLAY_TEXT line's characters (MiscText)
#define COOP_WEAPON_SLOTS WEAPONTYPE_TOTAL_INVENTORY_WEAPONS	// the player's weapons, one per type (ProfileHeader)
#define COOP_PED_TYPES NUM_PEDTYPES	// ped types the stats count kills by (MiscGame)
struct MiscCrane { float angle, offset, height; };
struct MiscPlanes { int32 status[4]; };	// the Cesna missions: drug run status/start, drop-off status/start (CPlane::CoopState)
// WIRE END

// side state only III has (host.game, guest.game, guest.link.game, coopLink.game)
struct CoopHostGame {
	// the RC car made for the guest (a vehicle handle, 0 none): the host's script gave the host one (GIVE_REMOTE_CONTROLLED_CAR_TO_PLAYER);
	// removed at rcDropAt (ms, 0 none); rcGoneAt: when the last one went
	int32 rcRef; uint32 rcDropAt, rcMadeAt, rcGoneAt;
	// RC cars the host was given while the guest still drove its own: the guest gets that many more when its own is gone (Toyminator counts
	// the host's five)
	uint8 rcOwed;
	// the host's script hands out RC cars (from its first give to its BLOW_UP_RC_BUGGY, or 5 s after the host last had one at rcHostAt)
	bool rcSession; uint32 rcHostAt;
	float rcX, rcY, rcZ, rcHeading;	// where the guest's is made: 4 m beside the spot the script gives the host's at
};
struct CoopGuestGame {
	// my RC car: the host car it is a copy of (0 none), the script ended it, when the host gave it, driven by me now
	int32 rcId; uint8 rcEnd; uint32 rcSince; bool rcOn;
	int32 hooker;	// GuestHookerFrame: the handle (this game's) of the host's prostitute taken over for my car, 0 none
	uint32 hookerAt;	// when she was taken (ms) / last asked for one
	bool hookerSat;	// she has sat in my car
};
struct CoopGuestLinkGame {
	// GameApplyMiscGame: this game's own SET_MAX_WANTED_LEVEL before the host's, + 1 (0: never changed), put back when the link goes
	int8 ownMaxWanted;
	int32 statsHad[64];	// GameApplyMiscGame: the host's record stats as last applied (applied and logged on a change)
	// event 200: the host's garages that leave the camera to the player (bit i: aGarages[i].m_bCameraFollowsPlayer,
	// NO_SPECIAL_CAMERA_FOR_THIS_GARAGE)
	uint32 garageFollow;
	int8 camGarage;	// GameGarageCameras: the garage whose camera my player has now, + 1 (0 none; logged on a change)
};
struct CoopLinkGame {
	uint32 trainExitStart;	// AvatarTrain: the avatar's step-out began
	// CCoop::VehGunFired (host): rounds held per police heli, sent at most every 150 ms
	struct { int32 veh; uint32 at; uint8 n; } vehGun[4]; int vehGunNext;
	uint32 vehGunSaid;	// ShowVehGun (guest): its log line, once a second
	// GameAdrenalineTimeScale (guest): the host was told my pill slows the world (EV_GAME 5 on), not yet that it ended
	bool adrenalineSent;
	float timeScaleSaid;	// AdrenalineFrame: the time scale last logged (0: not yet)
	// GarageFollowFrame (host): the NO_SPECIAL_CAMERA mask last sent as event 200, and whether one went since the guest entered this world
	uint32 garageFollowSent; bool garageFollowKnown;
	// CCoop::BoatFoam: the script object UPDATE_BOAT_FOAM_ANIMATION runs on (host handle, 0 none); host: when last sent, guest: when last
	// told (the guest draws it 1.5 s on), foamDrawn: round its copy here (logged once)
	int32 foamObj; uint32 foamAt; bool foamDrawn;
};

// weapons and ped states go on the wire and into the logs as III's numbers (VC maps its own onto them)
static inline int CoopTestWeapon(int iii){ return iii; }
static inline int CoopLogWeapon(int w){ return w; }
// GiveWeapon indexes m_weapons[type] (13 slots), GetWeaponInfo its table
static inline bool
CoopWeaponOK(int t)
{
	return t >= 0 && t < WEAPONTYPE_TOTAL_INVENTORY_WEAPONS;
}

// the weapon's second model (VC's minigun barrels): none in III
static inline int CoopWeaponModel2(int t){ return -1; }
// first person (sniper, M16, rocket launcher): the engine plays nothing on the player, so the other side's avatar stood with its gun down. It holds the
// AK's aim (WEAPON_AK_body at 0.65 s): rendered with the aim IK on, 0.48-0.88 s points the rifle forward; up to 0.4 s (the weapon data's loop start)
// it is still being raised, pointing up. The rocket launcher: its own WEAPON_sniper at 0.3 s, level at the shoulder in both hands (the AK's pointed
// it up; at 0.4 s it rose above the head, one hand off)
static inline bool
CoopFirstPersonAimAnim(int w, int &id, int &group, int &ms)
{
	bool rocket = w == WEAPONTYPE_ROCKETLAUNCHER;
	id = CWeaponInfo::GetWeaponInfo(rocket ? WEAPONTYPE_ROCKETLAUNCHER : WEAPONTYPE_AK47)->m_AnimToPlay;
	group = ASSOCGRP_STD;
	ms = rocket ? 300 : 650;
	return true;
}
static inline int CoopLogState(int s){ return s; }

// engine calls whose form differs between the games
static inline int8 CoopBikeLean(CVehicle *v){ return 0; }	// a bike's m_fLeanLRAngle x100 (no bikes here)
static inline bool CoopCanExitCar(CVehicle *v){ return v->CanPedExitCar(); }
// the guest's adrenaline pill tells the host when it slows and ends (EV_GAME 5, GameAdrenalineTimeScale): its pickup sets no slow motion
// of its own
static inline bool
CoopPillClockSent(void)
{
	return true;
}
static inline uint8 CoopArea(void){ return 0; }	// CGame::currArea (one area here)
static inline void SetCoopArea(uint8 a){}
#define COOP_MAX_AREA 0
#define COOP_WEAPON_TYPES WEAPONTYPE_TOTAL_INVENTORY_WEAPONS	// weapon types the info table has
// the level a point lies in (CWorld's big building lists)
static inline eLevelName
CoopLevelAt(const CVector &pos)
{
	return CTheZones::FindZoneForPoint(pos);
}
// a crane's hook: it moves with its crane
static inline bool
CoopIsCraneHook(CEntity *e)
{
	return e->GetModelIndex() == MI_MAGNET;
}
// a script object hung under an RC car (VC's Demolition Man bombs): world flag 64 (the guest's RC) or 128 (the host's)
static inline int
CoopObjCarried(CObject *o)
{
	return 0;
}
bool CoopGuestRcAt(CVector *at);	// host: where the guest's RC car is
#include "Remote.h"
#define COOP_WIDESCREEN CMenuManager::m_PrefsUseWideScreen
#define COOP_LINKUP_STATE() do{}while(0)	// host, a guest linking: script screen state of this game for it (VC: DISPLAY_RADAR)
#define COOP_WEAPON_M16 WEAPONTYPE_M16	// the assault rifle
// the TAXI script (14): its globals ($N, offset 4N; read from main.scm) but the player handle $132 and the lifetime fares $395 /
// 100-fare reward $399 (one count for both), banked for a second job
static const int16 taxiGlobals[] = { 12, 207, 397, 398, 400, 401, 498, 1446, 1447, 1448, 1449, 1450, 1451, 1452, 1453, 1454, 1455, 1456,
	1457, 1461, 1462, 1463, 1464, 1465, 1466, 1467, 1468, 1470, 1471, 1472, 1473, 1474, 1475, 1476, 1477, 1478, 1479, 1480, 1481, 1482 };
#define COOP_TAXI_DEST_X 1467	// the fare's destination ($x, $y)
#define COOP_TAXI_DEST_Y 1468
#define COOP_TAXI_REGIONS 3	// the taxi's destination lists (an island each) and the extra destinations of each (coop_sidejob_game.inc)
#define COOP_TAXI_EXTRAS 20
#define COOP_TAXI_DRAW 398	// the drawn destination number
#define COOP_TAXI_FARE 1451	// the fare (ped handle)
#define COOP_TAXI_FARES 1452	// the shift's fares
// the game runs its original main.scm. The mission numbers, the script globals ($N) and the script positions in the co-op code are that
// script's: with another one (a total conversion) nothing may read or write by them
bool GameScriptKnown(void);
// a side mission's number (7-14), 0: not one (none is known in another main.scm)
static inline int
CoopSideNum(int n)
{
	return n >= 7 && n <= 14 && GameScriptKnown() ? n : 0;
}
#define COOP_EXIT_BUDGET 4000	// ms an exit or drag sequence this game's engine plays on a copy is left alone
// made as a CHeli: Catalina's heli too (as a CAutomobile its suspension lines would go into the ped collision model both helis share, and
// every ped collision on the guest would crash)
static inline bool
CoopHeliModel(int m)
{
	return m == MI_CHOPPER || m == MI_ESCAPE;
}
// a plane of the engine's own kind (VC's CPlane: the air train, the dead Dodo), no wheels: a mirror made as a car crashed in CAutomobile's
// wheel setup (a mod put one in traffic)
static inline bool
CoopPlaneModel(int m)
{
	return false;
}
// a vehicle's kind for the stand-in of a model the other game lacks (NpcVeh.fade bits 1-3): 0 car, 1 boat, 2 heli, 3 bike
static inline int CoopVehClass(CVehicle *v){ return v->IsBoat() ? 1 : CoopHeliModel(v->GetModelIndex()) ? 2 : 0; }
static inline int CoopStockVehicle(int cls){ return cls == 1 ? MI_REEFER : cls == 2 ? MI_CHOPPER : MI_STALLION; }
#define COOP_ANIM_FIRST(g) 0	// an anim group's first anim id (its assocList is indexed from it)
#define COOP_WEAPON_AK WEAPONTYPE_AK47	// the gang rifle (its anim)
// a move state's gait: idle, walk, run, sprint; -1 none
static inline int
CoopGait(int ms)
{
	return ms >= PEDMOVE_STILL && ms <= PEDMOVE_SPRINT ? ms - PEDMOVE_STILL : -1;
}
#define COOP_SPECIAL_SLOTS 4	// the special-character model slots (MI_SPECIAL01..)
static inline float CoopBikeLeanAngle(CVehicle *v){ return 0.0f; }	// a bike's m_fLeanLRAngle (no bikes here)
// a car's slowdown from a ped it knocks down: the same for every car (CPed::KillPedWithCar takes no mass, 0x4ECD7F)
static inline float
CoopRunOverScale(CVehicle *car)
{
	return 1.0f;
}
#define COOP_ONSCN_CLOCK (CUserDisplay::OnscnTimer.m_sEntries[0])	// the script's on-screen clock and counter (one entry here)
#define COOP_ONSCN_COUNTER (CUserDisplay::OnscnTimer.m_sEntries[0])
#define COOP_CLOCK_OFF m_nTimerOffset
#define COOP_CLOCK_TEXT m_aTimerText
#define COOP_CUT_ENSURE_ANIM(name) ((void)0)
#define COOP_AUDIO_SLOT(a)	// the mission audio slot argument (one slot here)
#define COOP_AUDIO_SLOT_(a)
// script sounds only this game has
#define COOP_GAME_SCRIPT_SOUNDS { SCRIPT_SOUND_EVIDENCE_PICKUP, SOUND_EVIDENCE_PICKUP }, { SCRIPT_SOUND_UNLOAD_GOLD, SOUND_UNLOAD_GOLD },
#define COOP_CREDITS_MUSIC() DMAudio.PreloadCutSceneMusic(STREAMED_SOUND_GAME_COMPLETED)	// the end credits' tune
#define COOP_BLIP_SHORT(t) 0	// a blip shown only near (VC's m_bShortRange)
#define COOP_BLIP_SET_SHORT(t, v) ((void)0)
#define COOP_BLIP_POS(x, y) CVector2D(x, y)
#define COOP_LOCATE_MARKER 0, 128, 255, 128, 2048	// the "locate here" cylinder: blue in III (CShadows::RenderIndicatorShadow)
#define FIRST_STORY_MISSION 19	// Give Me Liberty + Luigi's Girls; the story ends with The Exchange (79)
// test hooks (cooptest.inc)
#define COOP_SOAK_MISSIONS 60	// story mission scripts a soak picks from (from FIRST_STORY_MISSION)
#define COOP_INTRO_SCRIPT "eight"	// the prologue mission script's name
#define COOP_PLAYER_OUTFIT "playerp"	// an outfit the player can wear
// the mission's cutscenes animate "player": a launch dresses the player in it (the prologue left "playerp")
#define COOP_LAUNCH_DRESSES_PLAYER 1
#define COOP_TEST_OBJECT MI_BULLION	// a small loose object for object tests
#define COOP_FRAME_LIMITER CMenuManager::m_PrefsFrameLimiter
#define COOP_ZONE_AT(p) CTheZones::FindSmallestZonePositionType(&(p), ZONE_DEFAULT)	// the smallest named zone a point lies in
// a ped's task changing hands (PedTask): the objectives CPed::SetObjective(obj, entity) takes a ped for, those it takes a car for, the last wait state
#define COOP_OBJ_PED_CASES case OBJECTIVE_KILL_CHAR_ON_FOOT: case OBJECTIVE_KILL_CHAR_ANY_MEANS: case OBJECTIVE_MUG_CHAR: \
	case OBJECTIVE_FLEE_CHAR_ON_FOOT_TILL_SAFE: case OBJECTIVE_FLEE_CHAR_ON_FOOT_ALWAYS: case OBJECTIVE_GOTO_CHAR_ON_FOOT: \
	case OBJECTIVE_GUARD_ATTACK: case OBJECTIVE_FOLLOW_CHAR_IN_FORMATION:
#define COOP_OBJ_CAR_CASES case OBJECTIVE_LEAVE_CAR: case OBJECTIVE_FLEE_CAR: case OBJECTIVE_ENTER_CAR_AS_PASSENGER: \
	case OBJECTIVE_ENTER_CAR_AS_DRIVER: case OBJECTIVE_DESTROY_CAR: case OBJECTIVE_SOLICIT_VEHICLE: case OBJECTIVE_BUY_ICE_CREAM:
// and those it takes a point or nothing for that need no target or route of the other side's (wait, flee till safe, guard a spot, wait in its
// car (then get out), go/run to an area, steal any car): any other is dropped
#define COOP_OBJ_PLAIN_CASES case OBJECTIVE_WAIT_ON_FOOT: case 2: case 3: case 5: case 6: case 20: case OBJECTIVE_GOTO_AREA_ON_FOOT: case 22: \
	case 32:
#define COOP_WAITSTATE_LAST WAITSTATE_FINISH_FLEE
#define COOP_EVENT_LAST 20	// the last event type CPed::InvestigateEvent's switch knows (0x4e9d55: event-6 <= 14)
#define COOP_GARAGE_MINX(g) ((g).m_fX1)	// a garage's bounding box
#define COOP_AVATAR_ID 89	// the avatar's ped model id: free in III's ide files (VC wears 89 itself): usually; ClaimAvatarModel
extern int coopAvatarModel;
#define MI_COOPAVATAR coopAvatarModel
#define COOP_GARAGE_MAXX(g) ((g).m_fX2)
#define COOP_GARAGE_MINY(g) ((g).m_fY1)
#define COOP_GARAGE_MAXY(g) ((g).m_fY2)
#define COOP_GARAGE_MINZ(g) ((g).m_fZ1)
#define COOP_BODYCAST(o) ((int)(o)->nBodyCastHealth)
#define COOP_MELEE_WEAPON WEAPONTYPE_BASEBALLBAT	// a melee blow on a car
#define COOP_MELEE_PROOF(v) 0
#define COOP_PACMAN_CARRIED(v) ((int)(v)->m_nPacManPickupsCarried)
#define COOP_STAY_ON_JACK(p, on) ((void)0)	// VC: a passenger stays when the driver is jacked
#define COOP_ADD_CLOCK(t) CUserDisplay::OnscnTimer.AddClock(t, nil)
#define COOP_ADD_COUNTER(c) CUserDisplay::OnscnTimer.AddCounter(c, COUNTER_DISPLAY_NUMBER, nil)
#define COOP_TEST_PUSH 0.25f	// COOP_TESTPUSH's shove, x mass
// the guest wakes at the host's hospital or police station; before the first mission (a menu co-op start) beside the host
#define COOP_RESPAWN_AT_RESTARTS (CStats::MissionsPassed > 0)
#define COOP_KILL_NORTH 1	// COOP_SCRIPTKILLDIST puts the killer north, off the host-guest line
#define COOP_TEST_SPOTS \
	{ "flat", 1300.0f, -875.0f, 15.0f, 0.0f },	/* harbour yard: open, level, facing north */ \
	{ "shop", 1005.0f, -428.0f, 17.0f, 270.0f },	/* west of the shop windows at x 1012..1035 y -418..-442, facing them */ \
	{ "station0", 0.0f, 0.0f, 0.0f, 0.0f },	/* the platform of El station 0, from the track data */ \
	{ "runway", -1380.0f, -985.0f, 11.0f, 270.0f },	/* west end of the airport runway, facing east along it */

#define COOP_HELP_FOREVER false	// III has no help text that stays until cleared
#define COOP_SET_HELP(text, quick, forever) CHud::SetHelpMessage(text, quick)
#define COOP_HUD_FONT FONT_BANK	// the co-op HUD lines and waiting screen
#define COOP_HUD_MASK 'X'	// a hidden address's or code's characters on the co-op screens (the HUD font's '*' is a small raised star)
#define COOP_HUD_STAR ']'	// the wanted star of III's HUD: a character of the font below
#define COOP_HUD_STAR_FONT FONT_HEADING
#define COOP_HUD_STAR_COLOUR 193, 164, 120	// a lit star, r, g, b
#define COOP_PANEL_LIFT 62.0f	// the co-op panel's bottom above the screen's margin, in 448-high HUD units: above III's centre messages
#define COOP_STATIC_WAITING(e) 0	// III entities have no bIsStaticWaitingForCollision

// the keys: engine constants the shared files name, by co-op name (tools/coop-shared.sh check refuses a bare engine one there).
// A game without one gives a value nothing has (-1).
#define COOP_ANIM_ARREST ANIM_STD_ARREST
#define COOP_ANIM_BOAT_DRIVE ANIM_STD_BOAT_DRIVE
#define COOP_ANIM_CAR_DRIVEBY_LEFT ANIM_STD_CAR_DRIVEBY_LEFT
#define COOP_ANIM_CAR_DRIVEBY_RIGHT ANIM_STD_CAR_DRIVEBY_RIGHT
#define COOP_ANIM_CAR_DRIVE_LEFT ANIM_STD_CAR_DRIVE_LEFT
#define COOP_ANIM_CAR_DRIVE_RIGHT ANIM_STD_CAR_DRIVE_RIGHT
#define COOP_ANIM_CAR_LOOKBEHIND ANIM_STD_CAR_LOOKBEHIND
#define COOP_ANIM_CAR_SIT ANIM_STD_CAR_SIT
#define COOP_ANIM_CAR_SIT_LO ANIM_STD_CAR_SIT_LO
#define COOP_ANIM_CAR_SIT_P ANIM_STD_CAR_SIT_P
#define COOP_ANIM_CAR_SIT_P_LO ANIM_STD_CAR_SIT_P_LO
#define COOP_ANIM_FIGHT_IDLE ANIM_STD_FIGHT_IDLE
#define COOP_ANIM_HIGHIMPACT_FRONT ANIM_STD_HIGHIMPACT_FRONT
#define COOP_ANIM_IDLE ANIM_STD_IDLE
#define COOP_ANIM_IDLE_TIRED ANIM_STD_IDLE_TIRED
#define COOP_ANIM_KO_FRONT ANIM_STD_KO_FRONT
#define COOP_ANIM_NUM ANIM_STD_NUM
#define COOP_ANIM_RUN ANIM_STD_RUN
#define COOP_ANIM_RUNFAST ANIM_STD_RUNFAST
#define COOP_ANIM_WALK ANIM_STD_WALK
// standing idles' partial variations, a look either way, a chat's hands, a scratch: the std group's own order (no name of its own here)
#define COOP_ANIM_ROADCROSS ((AnimationId)158)
#define COOP_ANIM_CHAT ((AnimationId)11)
#define COOP_ANIM_XPRESS_SCRATCH ((AnimationId)157)
#define COOP_ANIM_TRANS_SCALE (1.0f/128.0f)	// a compressed key frame's translation unit
#define COOP_CAM_PATH(i) (&TheCamera.m_arrPathArray[800*(i)])	// a cutscene camera's spline i (FOV, up, source, target): inline, 800 each
#define COOP_CAM_DROP() 1.0f	// the cutscene camera sits this far below its splines plus the scene offset
#define COOP_ANIMGRP_PLAYER ASSOCGRP_PLAYER
#define COOP_ANIMGRP_STD ASSOCGRP_STD
// revive (coop_revive.cpp): CPR is in the standard group, always loaded; the player's top health
#define COOP_REVIVE_CPR_GROUP 0
#define COOP_REVIVE_CPR_ANIM 162
#define COOP_REVIVE_KNEEL_ANIM 162
#define COOP_PLAYER_MAX_HEALTH 100.0f
#define COOP_WEAPON_BASEBALLBAT WEAPONTYPE_BASEBALLBAT
#define COOP_WEAPON_COLT45 WEAPONTYPE_COLT45
#define COOP_WEAPON_DETONATOR WEAPONTYPE_DETONATOR
#define COOP_WEAPON_DROWNING WEAPONTYPE_DROWNING
#define COOP_WEAPON_EXPLOSION WEAPONTYPE_EXPLOSION
#define COOP_WEAPON_FALL WEAPONTYPE_FALL
#define COOP_WEAPON_FLAMETHROWER WEAPONTYPE_FLAMETHROWER
#define COOP_WEAPON_GRENADE WEAPONTYPE_GRENADE
#define COOP_WEAPON_MOLOTOV WEAPONTYPE_MOLOTOV
#define COOP_WEAPON_RAMMEDBYCAR WEAPONTYPE_RAMMEDBYCAR
#define COOP_WEAPON_ROCKETLAUNCHER WEAPONTYPE_ROCKETLAUNCHER
#define COOP_WEAPON_RUNOVERBYCAR WEAPONTYPE_RUNOVERBYCAR
#define COOP_WEAPON_SNIPERRIFLE WEAPONTYPE_SNIPERRIFLE
#define COOP_WEAPON_TOTALWEAPONS WEAPONTYPE_TOTALWEAPONS
#define COOP_WEAPON_UNARMED WEAPONTYPE_UNARMED
#define COOP_WEAPON_UNIDENTIFIED WEAPONTYPE_UNIDENTIFIED
#define COOP_WEAPON_UZI WEAPONTYPE_UZI
#define COOP_WEAPON_UZI_DRIVEBY ((eWeaponType)19)	// plugin-sdk has the enum constant but not iii/engine/engine.h
#define COOP_MODEL_ARMY MI_ARMY
#define COOP_MODEL_BARRACKS MI_BARRACKS
#define COOP_MODEL_COOPAVATAR MI_COOPAVATAR
#define COOP_MODEL_COP MI_COP
#define COOP_MODEL_ENFORCER MI_ENFORCER
#define COOP_MODEL_FBI MI_FBI
#define COOP_MODEL_FBICAR MI_FBICAR
#define COOP_MODEL_FIREMAN MI_FIREMAN
#define COOP_MODEL_FIRETRUCK MI_FIRETRUCK
#define COOP_MODEL_GRENADE MI_GRENADE
#define COOP_MODEL_MALE01 MI_MALE01
#define COOP_MODEL_MEDIC MI_MEDIC
#define COOP_MODEL_MISSILE MI_MISSILE
#define COOP_MODEL_MOLOTOV MI_MOLOTOV
#define COOP_MODEL_MONEY MI_MONEY
#define COOP_MODEL_PICKUP_ADRENALINE MI_PICKUP_ADRENALINE
#define COOP_MODEL_PICKUP_BRIBE MI_PICKUP_BRIBE
#define COOP_MODEL_PICKUP_HEALTH MI_PICKUP_HEALTH
#define COOP_MODEL_PICKUP_INFO MI_PICKUP_INFO
#define COOP_MODEL_PICKUP_BODYARMOUR MI_PICKUP_BODYARMOUR
#define COOP_MODEL_PLAYER MI_PLAYER
#define COOP_MODEL_POLICE MI_POLICE
#define COOP_MODEL_RHINO MI_RHINO
#define COOP_MODEL_KILLFRENZY MI_PICKUP_KILLFRENZY	// a rampage's pickup
#define COOP_PICKUP_TYPES (PICKUP_ON_STREET_SLOW + 1)	// the pickup types (plugin-sdk's ePickupType: the last one)
#define COOP_DODO_SPOTS { \
	/* Portland: the pavement at the safehouse alley's west end, the flights in front of the green door (the package rewards fill the alley) */ \
	{ 845.0f, -325.2f, 8.0f }, { 845.0f, -329.2f, 8.0f }, \
	{ 100.0f, -464.0f, 16.0f }, { 100.0f, -468.0f, 16.0f },	/* Staunton: the safehouse yard, clear of its reward rows */ \
	{ -652.0f, -14.0f, 19.0f }, { -648.0f, -14.0f, 19.0f },	/* Shoreside: in front of the safehouse garages, north of the reward row */ \
}
#define COOP_MODEL_SPECIAL01 MI_SPECIAL01
#define COOP_MODEL_STALLION MI_STALLION
#define COOP_MODEL_SWAT MI_SWAT
#define COOP_MOVE_NONE PEDMOVE_NONE
#define COOP_MOVE_RUN PEDMOVE_RUN
#define COOP_MOVE_SPRINT PEDMOVE_SPRINT
#define COOP_MOVE_STILL PEDMOVE_STILL
#define COOP_MOVE_WALK PEDMOVE_WALK
#define COOP_PED_ARRESTED PED_ARRESTED
#define COOP_PED_ARREST_PLAYER PED_ARREST_PLAYER
#define COOP_PED_CARJACK PED_CARJACK
#define COOP_PED_CHAT PED_CHAT
#define COOP_PED_DEAD PED_DEAD
#define COOP_PED_DIE PED_DIE
#define COOP_PED_DRAG_FROM_CAR PED_DRAG_FROM_CAR
#define COOP_PED_DRIVING PED_DRIVING
#define COOP_PED_ENTER_CAR PED_ENTER_CAR
#define COOP_PED_EXIT_CAR PED_EXIT_CAR
#define COOP_PED_FALL PED_FALL
#define COOP_PED_FLAG_PLAYER1 PED_FLAG_PLAYER1
#define COOP_PED_FLEE_ENTITY PED_FLEE_ENTITY
#define COOP_PED_FLEE_POS PED_FLEE_POS
#define COOP_PED_HANDR PED_HANDR
#define COOP_PED_IDLE PED_IDLE
#define COOP_PED_INVESTIGATE PED_INVESTIGATE
#define COOP_PED_MID PED_MID
#define COOP_PED_NONE PED_NONE
#define COOP_PED_OPEN_DOOR PED_OPEN_DOOR
#define COOP_PED_SEEK_CAR PED_SEEK_CAR
#define COOP_PED_SEEK_ENTITY PED_SEEK_ENTITY
#define COOP_PED_SEEK_POS PED_SEEK_POS
#define COOP_PED_SNIPER_MODE PED_SNIPER_MODE
#define COOP_PED_STEAL_CAR PED_STEAL_CAR
#define COOP_PED_WANDER_PATH PED_WANDER_PATH
#define COOP_EXPLOSION_CAR EXPLOSION_CAR
#define COOP_EXPLOSION_GRENADE EXPLOSION_GRENADE
#define COOP_EXPLOSION_HELI_BOMB EXPLOSION_HELI_BOMB
#define COOP_EXPLOSION_MOLOTOV EXPLOSION_MOLOTOV
#define COOP_EXPLOSION_ROCKET EXPLOSION_ROCKET
#ifdef MENU_MAP
#define COOP_RADAR_NORTH_UP() (CMenuManager::bMenuMapActive)	// the pause menu's map: no turning with the camera
#else
#define COOP_RADAR_NORTH_UP() false
#endif
#define COOP_RADAR_SPRITE_COUNT RADAR_SPRITE_COUNT
#define COOP_RADAR_SPRITE_NONE RADAR_SPRITE_NONE
#define COOP_RADAR_TRACE_RED RADAR_TRACE_RED

// what the shared files ask about an id without knowing this engine's numbering (macros: the same bytes as the expressions they replaced)
#define CoopAnimIsStd(id) ((id) < ANIM_STD_NUM)	// in the standard group every ped has (past it: a weapon's or a scene's own group)
#define CoopAnimIsGait(id) ((id) <= ANIM_STD_IDLE)	// walk, run, sprint, idle: the move state plays them
// a car entry or exit anim (a van's rear door ones lie apart)
#define CoopAnimIsCarDoor(id) (((id) >= ANIM_STD_CAR_ALIGN_DOOR_LHS && (id) <= ANIM_STD_CAR_SHUFFLE_LO_RHS) \
	|| ((id) >= ANIM_STD_VAN_OPEN_DOOR_REAR_LHS && (id) <= ANIM_STD_VAN_GET_OUT_REAR_RHS))
#define CoopObjectiveNeedsAttractor(o) false	// III has no ped attractors
// a run into a wall, falling, the gestures of a wait, a turn on the spot and the punch at whoever bumps into it: what the engine starts by itself on any ped
#define COOP_ANIM_IS_FALL(id) ((id) == ANIM_STD_HIT_WALL || (id) == ANIM_STD_XPRESS_SCRATCH || (id) == ANIM_STD_ROADCROSS || (id) == ANIM_STD_PUNCH \
	|| (id) == ANIM_STD_TURN_180 || COOP_ANIM_IS_AIR(id))
#define COOP_ANIM_IS_AIR(id) ((id) >= ANIM_STD_FALL && (id) <= ANIM_STD_FALL_COLLAPSE)	// falling and landing
#define CoopAnimIsDeathPose(id) (((id) >= ANIM_STD_KO_FRONT && (id) <= ANIM_STD_HIGHIMPACT_RIGHT) || (id) == ANIM_STD_HIT_FLOOR \
	|| (id) == ANIM_STD_HIT_FLOOR_FRONT || (id) == ANIM_STD_FALL_COLLAPSE || (id) == ANIM_STD_DROWN)
#define CoopAnimIsFight(id) ((id) >= ANIM_STD_FIGHT_IDLE && (id) <= ANIM_STD_PARTIAL_PUNCH)
#define CoopAnimHitByGun(dir) (ANIM_STD_HITBYGUN_FRONT + (dir))	// the flinch of a shot from front, left, back, right (0-3)
#define CoopAnimHighImpact(dir) (ANIM_STD_HIGHIMPACT_FRONT + (dir))	// the knock-down, same directions
#define CoopWeaponIsGun(w) ((w) >= WEAPONTYPE_COLT45 && (w) <= WEAPONTYPE_SNIPERRIFLE)	// a bullet weapon (a hit's kind 2)
#define CoopMoveOK(ms) ((ms) >= PEDMOVE_STILL && (ms) <= PEDMOVE_SPRINT)	// a move state off the wire
#define CoopMoveOfGait(g) (PEDMOVE_STILL + (g))	// CoopGait's inverse
// a ped that gets out without shutting the door (it flees); the seat list carries it
#define CoopLeavesDoorOpen(p) PedLeavesDoorOpen(p)
#define CoopTestLeaveOpen(p) PedFleesAfterExitSet(p, true)	// the tests: it gets out like that
// a seated ped a script made safe from shots (VC: SET_CHAR_CAN_BE_SHOT_IN_VEHICLE 0); the seat list carries it
#define CoopOccShielded(p) (false)
#define CoopOccShield(p, on) ((void)0)
// the guest's projectiles the host shows in flight (CoopProj)
#define CoopProjSent(t) ((t) == WEAPONTYPE_GRENADE || (t) == WEAPONTYPE_MOLOTOV || (t) == WEAPONTYPE_ROCKETLAUNCHER)
#define CoopProjModel(t) ((t) == WEAPONTYPE_GRENADE ? MI_GRENADE : (t) == WEAPONTYPE_MOLOTOV ? MI_MOLOTOV : MI_MISSILE)
#define CoopWorldObjToo(o) false	// an object no script made that the world list carries all the same (VC: a spike strip's segments)
#define COOP_ONSCN_MORE 0	// on-screen counters past the first (TextHeader.more)
#define COOP_WEATHER_MAX WEATHER_FOGGY
#define COOP_ONSCN_COUNTER_N(i) (CUserDisplay::OnscnTimer.m_sEntries[0])
#define CoopOwnCounters() false
#define CoopObjAreaBits(o) 0	// WorldObj.flags bits 8-13: the area a script object shows in (VC)
#define CoopObjSetArea(o, flags) ((void)0)
// a blow (a hit's kind 1: the hit player defends or falls)
#define CoopWeaponIsMelee(w) ((w) == WEAPONTYPE_UNARMED || (w) == WEAPONTYPE_BASEBALLBAT)
#define CoopVehGameBit(v) false	// NpcVeh.vflags 128, the game's own vehicle bit (VC: a heli a script sent crashing down)
#define CoopVehGameBitApply(v, on) ((void)0)
#define CoopCopCarToo(m) false	// police car models past the five keyed ones (VC: the vice squad's Cheetah)
#define CoopPedGameBit(p) false	// NpcPed.entryBits bit 4, the game's own ped bit (VC: a script's SET_CHAR_NEVER_TARGETTED)
#define CoopPedGameBitApply(p, on) ((void)0)
#define CoopPedArea(p) 0	// NpcPed.fade bits 1-5: the interior a ped belongs to (VC)
#define CoopSetPedArea(p, a) ((void)0)
// NpcPed.fade's high byte: 1 + the body part shot or blown off a ped (its last one: a blast can take several)
#define CoopPedLostPart(p) ((p)->m_bodyPartBleeding >= 0 ? 1 + (p)->m_bodyPartBleeding : 0)
// the host's ped lost it (headshot, blast, EXPLODE_CHAR_HEAD): its copy here too (the guest saw a whole body); RemoveBodyPart hides the
// limb of an unskinned clump and throws it, a skinned head is scaled away by the render (bBodyPartJustCameOff)
#define CoopPedLosePart(p, part) do{ int n_ = (int)(part) - 1; if(n_ >= 0 && n_ < PED_NODE_MAX && (p)->m_bodyPartBleeding != n_ \
	&& CGame::nastyGame && (p)->m_rwObject && (p)->m_pFrames[n_]){ (p)->RemoveBodyPart((PedNode)n_, 0); (p)->bBodyPartJustCameOff = true; \
	(p)->m_bodyPartBleeding = n_; printf("[COOP] mirror ped (model %d) lost body part %d\n", (p)->GetModelIndex(), n_); } }while(0)
// the mouse follow camera's Beta that puts it behind a ped of heading h: III's Front is (cos Beta, sin Beta)
#define COOP_MOUSECAM_BETA_BEHIND(h) ((h) + 1.5707963f)
#define COOP_MOUSECAM_ALPHA_UP 1.0f	// the mouse follow camera's Alpha per radian of upward look (test aimlock)

// ---- CCoop members only this game has, free functions (coop.h keeps the ones both games share)
// III, guest: after CGarages::Update (which runs no garage here): CGarage::UpdateCamera for its own player in each copy, with the
// host's NO_SPECIAL_CAMERA flags (event 200)
void GameGarageCameras(void);
// III, host: a garage snaps the camera behind the player (an Import/Export delivery): true when the guest is its customer, whose camera
// it is (event 201), not the host's
bool GameGarageCameraBehind(class CGarage *g);
// III: CPlayerPed's adrenaline would set the time scale (on: the pill slows this frame; off: it ran out or ClearAdrenaline): true, set
// it as vanilla does; false, the host sets the shared world's (the guest's pill goes to the host as EV_GAME 5)
bool GameAdrenalineTimeScale(class CPlayerPed *p, bool on);
// the engine's two unnamed player-control locks: SAFE is the one MakePlayerSafe and a script's hold put on (the other player's ctrlLock), SCRIPT
// the one SET_PLAYER_CONTROL puts on
#define COOP_PLAYERCONTROL_SAFE PLAYERCONTROL_UNK8
#define COOP_PLAYERCONTROL_SCRIPT PLAYERCONTROL_UNK10
