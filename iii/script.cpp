// script.cpp -- GTA III 1.0: what the host's script commands tell the guest (the CCoop::CutEvent lines inside the command
// handlers). Own code: every command passes GameScriptCommand, which reads the command's number and arguments at the script's
// position before the original handler runs, lets the handler run (or not: a command of a script whose player is the guest is
// the guest's alone) and then records the event. What an event means is the shared files' (CCoop::CutEvent, coop_script.cpp).
#include "engine.h"
#include "coop.h"
#include "coop_multi.h"
#include "../core/src/patch.h"
#include "opcodes.h"
#include <ctype.h>

struct Cmd { uint16 op; uint8 n, key; };	// n arguments; key: an 8-byte name stands 1 = before them, 2 = after them
static const Cmd cmds[] = {
	{OP_SHAKE_CAM, 1},
	{OP_SET_PLAYER_COORDINATES, 4},
	{OP_ADD_AMMO_TO_PLAYER, 3},
	{OP_ADD_PAGER_MESSAGE, 3, 1},
	{OP_POINT_CAMERA_AT_PLAYER, 3},
	{OP_POINT_CAMERA_AT_CAR, 3}, {OP_POINT_CAMERA_AT_CHAR, 3}, {OP_RESTORE_CAMERA, 0}, {OP_SHAKE_PAD, 3}, {OP_DO_FADE, 2},
	{OP_SET_FIXED_CAMERA_POSITION, 6},
	{OP_POINT_CAMERA_AT_POINT, 4},
	{OP_SET_PLAYER_HEADING, 2},
	{OP_SET_PLAYER_AMMO, 3},
	{OP_ADD_ONE_OFF_SOUND, 4},
	{OP_ADD_CONTINUOUS_SOUND, 4},
	{OP_REMOVE_SOUND, 1},
	{OP_GIVE_WEAPON_TO_PLAYER, 3},
	{OP_SET_PLAYER_CONTROL, 2},
	{OP_SET_CURRENT_PLAYER_WEAPON, 2},
	{OP_ADD_PAGER_MESSAGE_WITH_NUMBER, 4, 1}, {OP_APPLY_BRAKES_TO_PLAYERS_CAR, 2}, {OP_SET_PLAYER_HEALTH, 2}, {OP_SET_CAR_HEALTH, 2},
	{OP_LOAD_SPECIAL_CHARACTER, 1, 2}, {OP_SET_CUTSCENE_OFFSET, 3}, {OP_SET_CAN_RESPRAY_CAR, 2}, {OP_UNLOAD_SPECIAL_CHARACTER, 1},
	{OP_ADD_PARTICLE_EFFECT, 5},
	{OP_SWITCH_WIDESCREEN, 1},
	{OP_SET_CAR_PROOFS, 6},
	{OP_LOAD_CUTSCENE, 0, 2},
	{OP_CREATE_CUTSCENE_OBJECT, 1},
	{OP_SET_CUTSCENE_ANIM, 1, 2},
	{OP_START_CUTSCENE, 0},
	{OP_CLEAR_CUTSCENE, 0},
	{OP_RESTORE_CAMERA_JUMPCUT, 0},
	{OP_LOAD_SPECIAL_MODEL, 1, 2},
	{OP_CREATE_CUTSCENE_HEAD, 2}, {OP_SET_CUTSCENE_HEAD_ANIM, 1, 2}, {OP_SET_CAMERA_ZOOM, 1}, {OP_SET_PLAYER_NEVER_GETS_TIRED, 2},
	{OP_UNDRESS_CHAR, 1, 2},
	{OP_DRESS_CHAR, 1},
	{OP_ADD_ARMOUR_TO_PLAYER, 2},
	{OP_SET_CAMERA_BEHIND_PLAYER, 0},
	{OP_GIVE_PLAYER_DETONATOR, 0},
	{OP_LOAD_ALL_MODELS_NOW, 0}, {OP_LOAD_SPRITE, 1, 2}, {OP_LOAD_TEXTURE_DICTIONARY, 0, 2}, {OP_REMOVE_TEXTURE_DICTIONARY, 0},
	{OP_PLAY_MISSION_PASSED_TUNE, 1}, {OP_SET_CAR_WATERTIGHT, 2}, {OP_ADD_MOVING_PARTICLE_EFFECT, 12}, {OP_POLICE_RADIO_MESSAGE, 3},
	{OP_SET_CAR_STRONG, 2},
	{OP_SWITCH_RUBBISH, 1},
	{OP_REMOVE_ALL_PLAYER_WEAPONS, 1},
	{OP_SET_CAMERA_IN_FRONT_OF_PLAYER, 0},
	{OP_LOAD_SCENE, 3},
	{OP_LOAD_MISSION_AUDIO, 0, 2}, {OP_PLAY_MISSION_AUDIO, 0}, {OP_SET_MISSION_AUDIO_POSITION, 3}, {OP_SET_UPSIDEDOWN_CAR_NOT_DAMAGED, 2},
	{OP_MAKE_PLAYER_SAFE_FOR_CUTSCENE, 1}, {OP_SET_ALL_CARS_CAN_BE_DAMAGED, 1}, {OP_LOAD_COLLISION, 1}, {OP_CLEAR_MISSION_AUDIO, 0},
	{OP_SET_GET_OUT_OF_JAIL_FREE, 2}, {OP_SET_FREE_HEALTH_CARE, 2}, {OP_SET_NEAR_CLIP, 1}, {OP_SET_RADIO_CHANNEL, 2}, {OP_START_CREDITS, 0},
	{OP_STOP_CREDITS, 0},
	{OP_CREATE_SINGLE_PARTICLE, 8},
	{OP_SET_MUSIC_DOES_FADE, 1},
	{OP_PLAY_END_OF_GAME_TUNE, 0},
	{OP_STOP_END_OF_GAME_TUNE, 0},
	{OP_SET_SCRIPT_FIRE_AUDIO, 2},
	{OP_MAKE_CRAIGS_CAR_A_BIT_STRONGER, 2},
	{OP_LOAD_END_OF_GAME_TUNE, 0},
	{OP_SET_INTERPOLATION_PARAMETERS, 2},
	{OP_IS_PLAYER_PLAYING, 1},
	{OP_IS_PLAYER_DEAD, 1},
	{OP_HAS_PLAYER_BEEN_ARRESTED, 1},
	{OP_IS_PLAYER_TOUCHING_OBJECT, 2},
	{OP_IS_POINT_ON_SCREEN, 4},
	{OP_IS_CAR_ON_SCREEN, 1},
	{OP_IS_CHAR_ON_SCREEN, 1},
	{OP_IS_PLAYER_SHOOTING, 1},
	{OP_IS_PROJECTILE_IN_AREA, 6},
	{OP_IS_PLAYER_IN_CAR, 2},
	{OP_IS_PLAYER_PRESSING_HORN, 1},
	{OP_HAS_CHAR_SPOTTED_PLAYER, 2}, {OP_IS_CHAR_IN_PLAYERS_GROUP, 2}, {OP_IS_COLLISION_IN_MEMORY, 1}, {OP_IS_BUTTON_PRESSED, 2},
	{OP_SET_CHAR_OBJ_KILL_PLAYER_ON_FOOT, 2},
	{OP_SET_CHAR_OBJ_KILL_PLAYER_ANY_MEANS, 2},
	{OP_SET_CHAR_OBJ_FLEE_PLAYER_ON_FOOT_TILL_SAFE, 2},
	{OP_SET_CHAR_OBJ_FLEE_PLAYER_ON_FOOT_ALWAYS, 2}, {OP_SET_CHAR_OBJ_GOTO_PLAYER_ON_FOOT, 2}, {OP_TURN_CHAR_TO_FACE_PLAYER, 2},
	{OP_CHAR_LOOK_AT_PLAYER_ALWAYS, 2},
	{OP_SET_PLAYER_AS_LEADER, 2},
	{OP_SET_CHAR_OBJ_LEAVE_CAR, 2},
	{OP_SET_CHAR_OBJ_ENTER_CAR_AS_PASSENGER, 2},
	{OP_ALTER_WANTED_LEVEL, 2},
	{OP_ALTER_WANTED_LEVEL_NO_DROP, 2},
	{OP_CLEAR_WANTED_LEVEL, 1},
	{OP_STORE_WANTED_LEVEL, 1},
	{OP_SET_SWAT_REQUIRED, 1},
	{OP_SET_FBI_REQUIRED, 1},
	{OP_SET_ARMY_REQUIRED, 1},
	{OP_SET_POLICE_IGNORE_PLAYER, 2},
	{OP_SET_EVERYONE_IGNORE_PLAYER, 2},
	{OP_SET_WANTED_MULTIPLIER, 1},
	{OP_HAS_PICKUP_BEEN_COLLECTED, 1},
	{OP_TERMINATE_THIS_SCRIPT, 0},
	{OP_LOAD_AND_LAUNCH_MISSION_INTERNAL, 1},
	{OP_BLOW_UP_RC_BUGGY, 0},
	{OP_REGISTER_UNIQUE_JUMP_FOUND, 0},
	{OP_WARP_PLAYER_INTO_CAR, 2},
	{OP_WARP_PLAYER_FROM_CAR_TO_COORD, 4},
	{OP_CREATE_CHAR_INSIDE_CAR, 1},
	{OP_CREATE_CAR, 4},
	{OP_SET_TIME_SCALE, 1},
	{OP_ACTIVATE_SAVE_MENU, 0},
	{OP_START_KILL_FRENZY, 0}, {OP_START_KILL_FRENZY_HEADSHOT, 0}, {OP_GENERATE_RANDOM_INT_IN_RANGE, 2}, {OP_GET_RANDOM_CHAR_IN_ZONE, 0},
	{OP_DRAW_SHADOW, 10}, {OP_DRAW_CORONA, 9}, {OP_DRAW_LIGHT, 6}, {OP_DRAW_SPRITE, 9}, {OP_DRAW_RECT, 8}, {OP_DRAW_SPHERE, 4},
	{OP_LOCATE_PLAYER_ANY_MEANS_2D, 0},
	{OP_LOCATE_PLAYER_ON_FOOT_2D, 0},
	{OP_LOCATE_PLAYER_IN_CAR_2D, 0},
	{OP_LOCATE_STOPPED_PLAYER_ANY_MEANS_2D, 0},
	{OP_LOCATE_STOPPED_PLAYER_ON_FOOT_2D, 0}, {OP_LOCATE_STOPPED_PLAYER_IN_CAR_2D, 0}, {OP_LOCATE_PLAYER_ANY_MEANS_CHAR_2D, 0},
	{OP_LOCATE_PLAYER_ON_FOOT_CHAR_2D, 0},
	{OP_LOCATE_PLAYER_IN_CAR_CHAR_2D, 0},
	{OP_LOCATE_PLAYER_ANY_MEANS_3D, 0},
	{OP_LOCATE_PLAYER_ON_FOOT_3D, 0},
	{OP_LOCATE_PLAYER_IN_CAR_3D, 0}, {OP_LOCATE_STOPPED_PLAYER_ANY_MEANS_3D, 0}, {OP_LOCATE_STOPPED_PLAYER_ON_FOOT_3D, 0},
	{OP_LOCATE_STOPPED_PLAYER_IN_CAR_3D, 0}, {OP_LOCATE_PLAYER_ANY_MEANS_CHAR_3D, 0}, {OP_LOCATE_PLAYER_ON_FOOT_CHAR_3D, 0},
	{OP_LOCATE_PLAYER_IN_CAR_CHAR_3D, 0}, {OP_LOCATE_PLAYER_ANY_MEANS_CAR_2D, 0}, {OP_LOCATE_PLAYER_ON_FOOT_CAR_2D, 0},
	{OP_LOCATE_PLAYER_IN_CAR_CAR_2D, 0}, {OP_LOCATE_PLAYER_ANY_MEANS_CAR_3D, 0}, {OP_LOCATE_PLAYER_ON_FOOT_CAR_3D, 0},
	{OP_LOCATE_PLAYER_IN_CAR_CAR_3D, 0}, {OP_LOCATE_COLL_ANY_MEANS_PLAYER_2D, 0}, {OP_LOCATE_COLL_ON_FOOT_PLAYER_2D, 0},
	{OP_LOCATE_COLL_IN_CAR_PLAYER_2D, 0}, {OP_IS_PLAYER_IN_AREA_2D, 0}, {OP_IS_PLAYER_IN_AREA_3D, 0}, {OP_IS_PLAYER_IN_AREA_ON_FOOT_2D, 0},
	{OP_IS_PLAYER_IN_AREA_IN_CAR_2D, 0},
	{OP_IS_PLAYER_IN_AREA_ON_FOOT_3D, 0},
	{OP_IS_PLAYER_IN_AREA_IN_CAR_3D, 0},
	{OP_IS_PLAYER_IN_ANGLED_AREA_2D, 0},
	{OP_IS_PLAYER_IN_ANGLED_AREA_ON_FOOT_2D, 0}, {OP_IS_PLAYER_IN_ANGLED_AREA_IN_CAR_2D, 0}, {OP_IS_PLAYER_IN_ANGLED_AREA_3D, 0},
	{OP_IS_PLAYER_IN_ANGLED_AREA_ON_FOOT_3D, 0}, {OP_IS_PLAYER_IN_ANGLED_AREA_IN_CAR_3D, 0},
	{OP_OVERRIDE_NEXT_RESTART, 4}, {OP_CANCEL_OVERRIDE_RESTART, 0}, {OP_RESTART_CRITICAL_MISSION, 4}, {OP_PLAYER_LOOK_AT_CHAR_ALWAYS, 2},
	{OP_CAN_PLAYER_START_MISSION, 1},
	{OP_IS_PLAYER_LIFTING_A_PHONE, 1},
	{OP_IS_CAR_IN_AIR_PROPER, 1},
	{OP_STOP_PLAYER_LOOKING, 1},
	{OP_ENABLE_PLAYER_CONTROL_CAMERA, 0},
	{OP_TURN_PLAYER_TO_FACE_CHAR, 2},
	{OP_GET_AMMO_IN_PLAYER_WEAPON, 2},
	{OP_IS_WANTED_LEVEL_GREATER, 2},
	{OP_STORE_CAR_PLAYER_IS_IN, 1}, {OP_STORE_CAR_PLAYER_IS_IN_NO_SAVE, 1},
	{OP_EXPLODE_CAR, 1},
	{OP_SET_CAR_ONLY_DAMAGED_BY_PLAYER, 2},
	{OP_SET_CAR_STATUS, 2},
	{OP_SET_PLAYER_VISIBLE, 2},
	{OP_SET_CAR_HEADING, 2},
	{OP_SET_CAR_COORDINATES, 4},
	{OP_FLASH_HUD_OBJECT, 1}, {OP_FORCE_RAIN, 1},
	{OP_UPDATE_BOAT_FOAM_ANIMATION, 1}, {OP_SET_CHAR_OBJ_ENTER_CAR_AS_DRIVER, 2},
};

static int32 *const params = (int32 *)ADDR_ScriptParams;	// CTheScripts::ScriptParams
static int cutModel = -1;	// CREATE_CUTSCENE_OBJECT is running with this model
// UpdateCompareFlag (through CmpHook: the check is noted) for a check the original handler is not run for: its NOT bit is set here, as the
// exe's ProcessOneCommand does (+0x82; left as the command before had it, NOT IS_PLAYER_IN_CAR of the guest's car read true and ended the guest's taxi job)
bool CoopGuestOnPhone(void);
// AsiFn: CmpHook sits at the callers
static void
SetFlag(CRunningScript *s, bool f, bool neg)
{
	*((bool *)s + 0x82) = neg;
	(s->*AsiFn<void (CRunningScript::*)(bool)>(FN_CRunningScript_UpdateCompareFlag))(f);
}
// GET_RANDOM_CHAR_IN_ZONE of the taxi job: the fare comes near its driver
static bool fareNear;
static CVector farePos;
static CVector
Ground(const int32 *p)
{
	CVector v = *(CVector *)p;
	if(v.z <= -100.0f) v.z = CWorld::FindGroundZForCoord(v.x, v.y);
	return v;
}

// Takes a player out of its car at once (WARP_PLAYER_FROM_CAR_TO_COORD has this in line in the exe): the car loses the player,
// a driver's car is left parked, then the ped is put on its feet with the on-foot idle pose.
void
WarpPlayerOutOfCar(CPlayerPed *ped)
{
	CPlayerPed &pl = *ped;
	CVehicle *veh = pl.m_pMyVehicle;
	if(pl.bInVehicle && veh){
		if(veh->pDriver != ped)
			veh->RemovePassenger(ped);
		else{
			veh->RemoveDriver();
			veh->SetStatus(STATUS_ABANDONED);
			veh->bEngineOn = false;
			veh->AutoPilot.m_nCruiseSpeed = 0;
		}
	}
	pl.SetPedState(PED_IDLE);
	pl.m_pMyVehicle = nil;
	pl.bInVehicle = false;
	pl.bUsesCollision = true;
	pl.SetMoveSpeed(0.0f, 0.0f, 0.0f);
	// CPed::AddWeaponModel
	((void (__thiscall *)(CPed *, int))FN_CPed_AddWeaponModel)(ped, CWeaponInfo::GetWeaponInfo(pl.GetWeapon()->m_eWeaponType)->m_nModelId);
	pl.RemoveInCarAnims();
	CAnimBlendAssociation *sit = pl.m_pVehicleAnim;
	pl.m_pVehicleAnim = nil;
	if(sit) sit->blendDelta = -1000.0f;
	pl.SetMoveState(PEDMOVE_NONE);
	CAnimManager::BlendAnimation(pl.GetClump(), pl.m_animGroup, ANIM_STD_IDLE, 100.0f);
	((void (__thiscall *)(CPed *))FN_CPed_RestartNonPartialAnims)(ped);	// CPed::RestartNonPartialAnims
	((void (__thiscall *)(void *))FN_cAudioManager_PlayerJustLeftCar)((void *)EXE_AT(0x880FC0));	// AudioManager.PlayerJustLeftCar
}

static void __fastcall StoreCarHook(CRunningScript *s, void *, uint32 *ip, int n);

int8
GameScriptCommand(CRunningScript *s, int8 (*run)(CRunningScript *))
{
	// test only: every mission-script command with the result of the one before
	static const bool strace = TestEnv("COOP_SCRIPTTRACE") != nil;
	static uint16 at[0x500];
	if(!at[OP_SHAKE_CAM]) for(int i = 0; i < ARRAY_SIZE(cmds); i++) at[cmds[i].op] = i + 1;
	uint32 ip = s->m_nIp + 2;
	int op = *(uint16 *)&CTheScripts::ScriptSpace[s->m_nIp] & 0x7FFF;
	bool neg = (*(uint16 *)&CTheScripts::ScriptSpace[s->m_nIp] & 0x8000) != 0;
	if(strace && s->m_nIp >= SIZE_MAIN_SCRIPT && !(op == 1 || op == 2 || op == 0x4D || op == 0xD6))
		printf("[COOP] script %.8s ip %d op %03X cond %d%s\n",
			s->m_abScriptName, s->m_nIp, op, s->m_bCondResult, (void *)s == CCoop::sideMission2 ? " (second job)" : "");
	// PRINT_BIG logs it
	if(op == 0xBA && !strncmp((char *)&CTheScripts::ScriptSpace[ip], "M_FAIL", 8))
		printf("[COOP] mission failed (M_FAIL from %.8s at %d)\n", s->m_abScriptName, (int)(s->m_nIp - SIZE_MAIN_SCRIPT));
	// logs it
	if(op >= 0xBB && op <= 0xBD)
		printf("[COOP] script text %s %.8s\n",
			op == 0xBB ? "PRINT" : op == 0xBC ? "PRINT_NOW" : "PRINT_SOON", (char *)&CTheScripts::ScriptSpace[ip]);
	if(op >= ARRAY_SIZE(at) || !at[op]) return run(s);
	const Cmd &c = cmds[at[op] - 1];
	int32 P[12];
	char name[9] = "";
	#define F(i) (*(float *)&P[i])
	#define V(i) ((CVector *)&P[i])
	if(c.key == 1){
		memcpy(name, &CTheScripts::ScriptSpace[ip], 8);
		ip += 8;
	}
	// CollectParameters: reads, changes nothing
	if(c.n){
		((void (__thiscall *)(CRunningScript *, uint32 *, int16))FN_CRunningScript_CollectParameters)(s, &ip, c.n);
		memcpy(P, params, c.n * 4);
	}
	if(c.key == 2){
		memcpy(name, &CTheScripts::ScriptSpace[ip], 8);
		ip += 8;
	}
	bool skip = false, hostSide = false, isPlayer = false, guestCar = false, extra = false, replace = false;
	CPlayerPed *swapped = nil;
	int swapIdx = -1;
	CVector carFrom;
	switch(op){	// before the handler
	case OP_SET_PLAYER_COORDINATES: {
		CVector pos = Ground(P + 1);
		if(!CCoop::GuestScript()){
			CPlayerPed *ped = CWorld::Players[P[0]].m_pPed;
			// the host rides in the guest's car: the script moves the host, not the car
			if(ped->bInVehicle && CCoop::IsGuestCar(ped->m_pMyVehicle) && ped->m_pMyVehicle->pDriver != ped){
				printf("[COOP] script moves the host out of the guest's car to %.0f %.0f %.0f\n", pos.x, pos.y, pos.z);
				WarpPlayerOutOfCar(ped);
			}
			CVector gpos;
			bool gInVeh, gStopped;
			// the guest stands at the contact on foot: the host goes alone
			if(ped->bInVehicle && CCoop::PlayerCandidate(1, nil, &gpos, &gInVeh, &gStopped) && !gInVeh
				&& (ped->m_pMyVehicle->GetPosition() - pos).MagnitudeSqr2D() > 25.0f
				&& (gpos - pos).MagnitudeSqr2D() < (ped->m_pMyVehicle->GetPosition() - pos).MagnitudeSqr2D()){
				printf("[COOP] script moves the host to %.0f %.0f %.0f where the guest stands on foot: the host leaves its car behind\n",
					pos.x, pos.y, pos.z);
				WarpPlayerOutOfCar(ped);
			}
			CCoop::ScriptMovesHost(pos, s);
			break;
		}
		printf("[COOP] script moves the guest to %.0f %.0f %.0f (its own check started this)\n", pos.x, pos.y, pos.z);
		CCoop::CutEvent(CUT_PLAYER_COORDINATES, 0, 0, 0, &pos);
		s->m_nIp = ip;
		return 0;
	}
	case OP_SET_PLAYER_CONTROL:
		if(CCoop::GuestScript()){
			CCoop::guestOnlyHold = P[1] == 0;
			printf("[COOP] script %s the guest's controls (its own check started this)\n", CCoop::guestOnlyHold ? "holds" : "releases");
			s->m_nIp = ip;
			return 0;
		}
		if(!(hostSide = CCoop::HostSideCommand() || CCoop::HostAloneCommand())) CCoop::scriptHoldsPlayer = P[1] == 0;
		break;
	case OP_DO_FADE:
		if(!CCoop::GuestOwnsCamera()){
			if(CCoop::HostAloneCommand()) CCoop::HostOwnFade();
			return run(s);
		}
		s->m_nIp = ip;
		return 0;
	case OP_ADD_PAGER_MESSAGE:
		skip = CCoop::GuestTaxiCommand();
		break;
	case OP_POINT_CAMERA_AT_PLAYER: case OP_POINT_CAMERA_AT_CAR: case OP_POINT_CAMERA_AT_CHAR: case OP_RESTORE_CAMERA:
	case OP_SET_FIXED_CAMERA_POSITION:
	case OP_POINT_CAMERA_AT_POINT: case OP_SWITCH_WIDESCREEN: case OP_RESTORE_CAMERA_JUMPCUT:
		skip = CCoop::GuestOwnsCamera();
		isPlayer = op == OP_POINT_CAMERA_AT_CHAR && CPools::GetPedPool()->GetAt(P[0]) == FindPlayerPed();
		break;
	case OP_UNDRESS_CHAR: case OP_DRESS_CHAR: {
		CPed *p = CPools::GetPedPool()->GetAt(P[0]);
		isPlayer = p && p->IsPlayer();
		if(isPlayer && op == OP_UNDRESS_CHAR) CCoop::AvatarUndress();
		break;
	}
	case OP_SET_CAR_HEALTH: case OP_SET_CAN_RESPRAY_CAR: case OP_SET_CAR_PROOFS: case OP_SET_CAR_WATERTIGHT: case OP_SET_CAR_STRONG:
	case OP_SET_UPSIDEDOWN_CAR_NOT_DAMAGED: case OP_MAKE_CRAIGS_CAR_A_BIT_STRONGER: {
		CVehicle *v = CPools::GetVehiclePool()->GetAt(P[0]);
		if(!v || !CCoop::IsGuestCar(v)) return run(s);
		break;
	}
	case OP_LOAD_SPECIAL_CHARACTER: case OP_LOAD_SPECIAL_MODEL: case OP_LOAD_SPRITE: case OP_LOAD_MISSION_AUDIO:
		for(char *p = name; *p; p++) *p = tolower(*p);
		break;
	case OP_IS_PLAYER_PLAYING:	// in a side job both players (a failure fails both)
		if(P[0] == 0){
			extra = CCoop::ScriptPlayerPlaying(CWorld::Players[0].m_WBState == WBSTATE_PLAYING);
			replace = true;
		}
		break;
	case OP_IS_CAR_IN_AIR_PROPER: {	// the copy of the guest's car as the guest's game saw it (a stunt jump's start)
		CVehicle *v = CPools::GetVehiclePool()->GetAt(P[0]);
		if(v && CCoop::IsGuestCar(v)){
			extra = CCoop::ScriptCarInAir(v, v->m_nCollisionRecords == 0);
			replace = true;
		}
		break;
	}
	case OP_CAN_PLAYER_START_MISSION: {	// one start at a time, asked of the player at the contact (the guest's state when it reached it), and
		// a mission only with both players together
		CPlayerPed *pl = CWorld::Players[P[0]].m_pPed;
		extra = pl && CCoop::MissionStartTogether(s, CCoop::CanStartMission(s, pl->IsPedInControl() || pl->m_nPedState == PED_DRIVING));
		replace = true;
		break;
	}
	// the guest's call counts
	case OP_IS_PLAYER_LIFTING_A_PHONE:
		extra = P[0] == 0 && CoopGuestOnPhone();
		break;
	case OP_IS_CAR_ON_SCREEN: {
		CVehicle *v = CPools::GetVehiclePool()->GetAt(P[0]);
		extra = v && CCoop::OnGuestScreen(v);
		break;
	}
	case OP_IS_CHAR_ON_SCREEN: {
		CPed *p = CPools::GetPedPool()->GetAt(P[0]);
		extra = p && CCoop::OnGuestScreen(p);
		break;
	}
	// the guest in that car counts too, and the script's player is then the guest (its wanted level, the car a store takes next)
	case OP_IS_PLAYER_IN_CAR: {
		CVehicle *v = CPools::GetVehiclePool()->GetAt(P[1]);
		CPed *pl = CWorld::Players[P[0]].m_pPed;
		// (the guest took the host's cab: the host's taxi job is over)
		extra = v && !(pl && pl->bInVehicle && pl->m_pMyVehicle == v) && CCoop::CheckMayAskGuest() && CCoop::IsGuestCar(v)
			&& !CCoop::HostTaxiCommand();
		if(extra){
			CCoop::ScriptPlayer(s, 1);
			static uint32 said;
			if(!said || (int32)(CTimer::GetTimeInMilliseconds() - said) > 5000){
				said = CTimer::GetTimeInMilliseconds();
				printf("[COOP] %.8s: IS_PLAYER_IN_CAR passed by the guest's car: the guest is the script's player\n", s->m_abScriptName);
			}
		}
		break;
	}
	case OP_HAS_CHAR_SPOTTED_PLAYER: {
		CPed *p = CPools::GetPedPool()->GetAt(P[0]), *g = CCoop::GuestStandIn();
		// CPed::OurPedCanSeeThisOne
		extra = p && g && CCoop::NearerPlayer(p, CWorld::Players[P[1]].m_pPed) == g
			&& ((bool (__thiscall *)(CPed *, CEntity *))FN_CPed_OurPedCanSeeThisOne)(p, g);
		break;
	}
	case OP_IS_CHAR_IN_PLAYERS_GROUP: {
		CPed *p = CPools::GetPedPool()->GetAt(P[0]);
		extra = p && p->m_leader && p->m_leader == CCoop::GuestStandIn();
		break;
	}
	case OP_IS_COLLISION_IN_MEMORY: {
		CVector at = FindPlayerPed()->GetPosition();
		extra = CCoop::SideOwned() ? CTheZones::GetLevelFromPosition(&at) == P[0] : CCoop::ScriptIslandHere(P[0]);
		replace = true;	// the host's own check is not asked: the flag is this
		break;
	}
	case OP_IS_BUTTON_PRESSED:
		extra = P[0] == 0 && P[1] == 16 && CCoop::GuestCrossPressed();
		// (log throttle only)
		if(extra){
			static uint32 said;
			if(CTimer::GetTimeInMilliseconds() - said > 1000){
				said = CTimer::GetTimeInMilliseconds();
				printf("[COOP] script %.8s: its cross check passed by the guest's cross\n", s->m_abScriptName);
			}
		}
		break;
	case OP_SET_CHAR_OBJ_KILL_PLAYER_ON_FOOT: case OP_SET_CHAR_OBJ_KILL_PLAYER_ANY_MEANS:
	case OP_SET_CHAR_OBJ_FLEE_PLAYER_ON_FOOT_TILL_SAFE:
	case OP_SET_CHAR_OBJ_FLEE_PLAYER_ON_FOOT_ALWAYS: case OP_SET_CHAR_OBJ_GOTO_PLAYER_ON_FOOT: case OP_TURN_CHAR_TO_FACE_PLAYER:
	case OP_CHAR_LOOK_AT_PLAYER_ALWAYS: case OP_SET_PLAYER_AS_LEADER: {
		CPed *p = CPools::GetPedPool()->GetAt(P[0]);
		if(!p || P[1] < 0 || P[1] >= 2) break;
		CPed *t = op == OP_SET_PLAYER_AS_LEADER ? CCoop::GroupLeader(p,
			CWorld::Players[P[1]].m_pPed) : CCoop::NearerPlayer(p, CWorld::Players[P[1]].m_pPed);
		if(t && t != CWorld::Players[P[1]].m_pPed){
			swapIdx = P[1];
			swapped = CWorld::Players[P[1]].m_pPed;
			CWorld::Players[P[1]].m_pPed = (CPlayerPed *)t;
		}
		break;
	}
	case OP_SET_CHAR_OBJ_LEAVE_CAR: {
		CPed *p = CPools::GetPedPool()->GetAt(P[0]);
		CVehicle *v = CPools::GetVehiclePool()->GetAt(P[1]);
		if(p && v) CCoop::ScriptPlayerLeavesCar(p, v);
		break;
	}
	case OP_SET_CHAR_OBJ_ENTER_CAR_AS_PASSENGER: {
		CPed *p = CPools::GetPedPool()->GetAt(P[0]);
		CVehicle *v = CPools::GetVehiclePool()->GetAt(P[1]);
		if(p && v) CCoop::ScriptPedWantsSeat(p, v);
		break;
	}
	// what these commands do for the guest's game too
	// the guest's next restart too; a critical mission starts again for both
	case OP_OVERRIDE_NEXT_RESTART: case OP_RESTART_CRITICAL_MISSION: {
		CVector pos = Ground(P), h(F(3), 0.0f, 0.0f);
		CCoop::CutEvent(op == OP_OVERRIDE_NEXT_RESTART ? CUT_OVERRIDE_RESTART : CUT_RESTART_CRITICAL_MISSION, 0, 0, 0, &pos, nil, &h);
		break;
	}
	case OP_CANCEL_OVERRIDE_RESTART:
		CCoop::CutEvent(CUT_CANCEL_OVERRIDE_RESTART);
		break;
	// the guest's camera bit too (its first-person camera set it)
	case OP_ENABLE_PLAYER_CONTROL_CAMERA:
		CCoop::CutEvent(CUT_PLAYER_CONTROL_CAMERA);
		break;
	case OP_STOP_PLAYER_LOOKING:
		CCoop::CutEvent(CUT_STOP_PLAYER_LOOKING);
		break;
	// the guest's player looks at its copy of that char too; -1 the host's player (its avatar there)
	case OP_PLAYER_LOOK_AT_CHAR_ALWAYS: {
		CPed *t = CPools::GetPedPool()->GetAt(P[1]);
		if(t && !CCoop::IsProxy(t)) CCoop::CutEvent(CUT_PLAYER_LOOK_AT_CHAR, 0, t == FindPlayerPed() ? -1 : CPools::GetPedRef(t));
		break;
	}
	// the guest's player turns too; the guest alone passed the check: only it turns (as SET_PLAYER_HEADING)
	case OP_TURN_PLAYER_TO_FACE_CHAR: {
		CPed *t = CPools::GetPedPool()->GetAt(P[1]);
		if(!t) break;
		bool guestOnly = CCoop::GuestScript();
		CVector target = t->bInVehicle && t->m_pMyVehicle ? t->m_pMyVehicle->GetPosition() : t->GetPosition();
		CCoop::CutEvent(CUT_TURN_PLAYER_TO_CHAR, guestOnly ? 1 : 0, 0, 0, &target);
		if(guestOnly) skip = true;
		break;
	}
	case OP_SET_CHAR_OBJ_ENTER_CAR_AS_DRIVER: {	// the joined player holds that wheel: the host's player takes a passenger seat
		CPed *p = CPools::GetPedPool()->GetAt(P[0]);
		CVehicle *v = CPools::GetVehiclePool()->GetAt(P[1]);
		if(p && v && CCoop::ScriptDriverSeatHeld(p, v)){
			p->bScriptObjectiveCompleted = false;
			p->SetObjective(OBJECTIVE_ENTER_CAR_AS_PASSENGER, v);
			skip = true;
		}
		break;
	}
	case OP_WARP_PLAYER_INTO_CAR: {
		CVehicle *v = CPools::GetVehiclePool()->GetAt(P[1]);
		if(v) CCoop::ScriptTakesDriverSeat(v);
		CCoop::exitKeyHeldAtWarp = true;
		break;
	}
	case OP_CREATE_CHAR_INSIDE_CAR: {
		CVehicle *v = CPools::GetVehiclePool()->GetAt(P[0]);
		if(v) CCoop::ScriptTakesDriverSeat(v);
		break;
	}
	case OP_GENERATE_RANDOM_INT_IN_RANGE: {	// the taxi's destination: 20 more an island
		int out;
		if(!CCoop::TaxiDestination(s, P[0], P[1], &out)) return run(s);
		params[0] = out;
		((void (__thiscall *)(CRunningScript *, uint32 *, int16))FN_CRunningScript_StoreParameters)(s, &ip, 1);	// StoreParameters
		s->m_nIp = ip;
		return 0;
	}
	// the script's end of the RC cars: the guest's goes too
	case OP_BLOW_UP_RC_BUGGY:
		CCoop::RcTake(true);
		break;
	// always on (before the handler: its count to come)
	case OP_REGISTER_UNIQUE_JUMP_FOUND:
		printf("[COOP] unique jump found: %d of %d\n", CStats::NumberOfUniqueJumpsFound + 1, CStats::TotalNumberOfUniqueJumps);
		break;
	case OP_START_KILL_FRENZY: case OP_START_KILL_FRENZY_HEADSHOT:
		CCoop::FrenzyKey((char *)&CTheScripts::ScriptSpace[ip]);
		break;
	case OP_DRAW_CORONA: {
		CVector pos = Ground(P);
		CCoop::DrawEvent(DRAWT_CORONA, pos, F(3), P[6], P[7], P[8], P[4], P[5]);
		skip = CCoop::SideDrawIsGuests();
		break;
	}
	case OP_GET_AMMO_IN_PLAYER_WEAPON: {	// the players' ammo together (else a script says "out of explosives" while the guest carries grenades)
		int32 guestAmmo = P[0] == 0 && P[1] >= 0 && P[1] < 13 ? CCoop::GuestAmmo(P[1]) : -1;
		if(guestAmmo <= 0) return run(s);
		CPlayerPed *pl = CWorld::Players[0].m_pPed;
		int32 hostAmmo = pl && pl->m_weapons[P[1]].m_eWeaponType == (eWeaponType)P[1] ? pl->m_weapons[P[1]].m_nAmmoTotal : 0;
		static uint32 said;
		if(!said || CTimer::GetTimeInMilliseconds() - said > 5000){
			said = CTimer::GetTimeInMilliseconds();
			printf("[COOP] script ammo of weapon %d: host %d + guest %d\n", P[1], hostAmmo, guestAmmo);
		}
		params[0] = hostAmmo + guestAmmo;
		((void (__thiscall *)(CRunningScript *, uint32 *, int16))FN_CRunningScript_StoreParameters)(s, &ip, 1);	// StoreParameters
		s->m_nIp = ip;
		return 0;
	}
	case OP_STORE_CAR_PLAYER_IS_IN: case OP_STORE_CAR_PLAYER_IS_IN_NO_SAVE: {	// "in a car?" passed for the other player: its car
		CPlayerPed *p = FindPlayerPed();
		if(!p || p->bInVehicle || !CCoop::IsHostLinked()) break;
		// the exe's handler, asked with the player on foot, leaves its second argument unread: the script runs on from inside the command (a crash)
		CPed *other = p == CCoop::RealHostPed() ? CCoop::GuestPedFor(p) : CCoop::RealHostPed();
		CVehicle *v = other && other->bInVehicle ? other->m_pMyVehicle : nil;
		printf("[COOP] script stores the car of a player on foot: %s\n", v ? "the other player's car" : "none");
		params[0] = v ? CPools::GetVehiclePool()->GetIndex(v) : -1;
		if(op == OP_STORE_CAR_PLAYER_IS_IN) StoreCarHook(s, nil, &ip, 1);
		else ((void (__thiscall *)(CRunningScript *, uint32 *, int16))FN_CRunningScript_StoreParameters)(s, &ip, 1);
		s->m_nIp = ip;
		return 0;
	}
	case OP_IS_WANTED_LEVEL_GREATER:	// the stars of the player the script's last check named
		if(P[0] == 0 && CWorld::Players[0].m_pPed){
			extra = CCoop::ScriptWantedLevel(s, CWorld::Players[0].m_pPed->m_pWanted->GetWantedLevel()) > P[1];
			replace = true;
		}
		break;
	// the copy of the guest's car stays the player's
	case OP_SET_CAR_STATUS: {
		CVehicle *v = CPools::GetVehiclePool()->GetAt(P[0]);
		if(v && CCoop::ScriptCarStatus(v, P[1])) skip = true;
		break;
	}
	case OP_SET_CAR_COORDINATES: {
		CVehicle *v = CPools::GetVehiclePool()->GetAt(P[0]);
		if(v) carFrom = v->GetPosition();
		break;
	}
	case OP_FLASH_HUD_OBJECT:
		if(CHud::m_ItemToFlash != P[0]) CCoop::CutEvent(CUT_FLASH_HUD, P[0]);
		break;
	case OP_FORCE_RAIN:
		if(CWeather::bScriptsForceRain != (P[0] != 0)) CCoop::CutEvent(CUT_FORCE_RAIN, P[0] != 0);
		break;
#include "coop_script_cmds_before.inc"	// the cases both games share
	}
	if(extra && !skip){
		SetFlag(s, true, neg);
		s->m_nIp = ip;
		return 0;
	}
	if(replace && !extra){
		SetFlag(s, false, neg);
		s->m_nIp = ip;
		return 0;
	}
	if(op == OP_UNDRESS_CHAR) for(char *p = name; *p; p++) *p = tolower(*p);
	int8 r = 0;
	if(skip) s->m_nIp = ip; else r = run(s);
	if(swapIdx >= 0) CWorld::Players[swapIdx].m_pPed = swapped;
	cutModel = -1;
	switch(op){	// after it
	case OP_ADD_AMMO_TO_PLAYER:
		if(P[0] == 0) CCoop::CutEvent(CUT_ADD_AMMO, P[1], P[2]);
		break;
	case OP_ADD_PAGER_MESSAGE:
		CCoop::CutEvent(CUT_PAGER_MESSAGE, P[0], P[1], P[2], nil, name);
		break;
	case OP_SHAKE_PAD:
		CCoop::CutEvent(CUT_SHAKE_PAD, P[2], P[1]);
		break;
	case OP_SET_PLAYER_AMMO:
		CCoop::CutEvent(CUT_PLAYER_AMMO, P[1], P[2]);
		break;
	case OP_ADD_PAGER_MESSAGE_WITH_NUMBER:
		CCoop::CutEvent(CUT_PAGER_MESSAGE_NUMBER, P[1], P[2], P[3], nil, name, nil, P[0]);
		break;
	case OP_ADD_PARTICLE_EFFECT: {
		CVector pos = Ground(P + 1);
		CCoop::CutEvent(CUT_PARTICLE_EFFECT, P[0], P[4] != 0, 0, &pos);
		break;
	}
	case OP_CREATE_CUTSCENE_HEAD:
		CCoop::CutEvent(CUT_CUTSCENE_HEAD, P[1], P[0], params[0]);
		break;
	case OP_SET_CUTSCENE_HEAD_ANIM:
		CCoop::CutEvent(CUT_CUTSCENE_HEAD_ANIM, 0, P[0], 0, nil, name);
		break;
	case OP_UNDRESS_CHAR:
		if(isPlayer) CCoop::CutEvent(CUT_UNDRESS_CHAR, 0, 0, 0, nil, name);
		break;
	case OP_DRESS_CHAR:
		if(isPlayer) CCoop::CutEvent(CUT_DRESS_CHAR);
		break;
	// WEAPONTYPE_DETONATOR
	case OP_GIVE_PLAYER_DETONATOR:
		CCoop::CutEvent(CUT_GIVE_WEAPON, 12, 1);
		break;
	case OP_LOAD_MISSION_AUDIO:
		CCoop::CutEvent(CUT_LOAD_MISSION_AUDIO, 0, 0, 0, nil, name);
		break;
	case OP_PLAY_MISSION_AUDIO:
		CCoop::CutEvent(CUT_PLAY_MISSION_AUDIO);
		break;
	case OP_SET_MISSION_AUDIO_POSITION:
		CCoop::CutEvent(CUT_MISSION_AUDIO_POSITION, 0, 0, 0, V(0));
		break;
	// a contact's start is both players' scene
	case OP_MAKE_PLAYER_SAFE_FOR_CUTSCENE:
		CCoop::CutEvent(CUT_SAFE_FOR_CUTSCENE);
		CCoop::MissionStartCommitted(s);
		break;
	case OP_CLEAR_MISSION_AUDIO:
		CCoop::CutEvent(CUT_CLEAR_MISSION_AUDIO);
		break;
	case OP_HAS_PICKUP_BEEN_COLLECTED:
		if(CCoop::GuestCheckPassed()) CCoop::ScriptPlayer(s, CCoop::GuestCollected(P[0]) ? 1 : 0);
		break;
	case OP_LOCATE_PLAYER_ANY_MEANS_2D:
	case OP_LOCATE_PLAYER_ON_FOOT_2D:
	case OP_LOCATE_PLAYER_IN_CAR_2D:
	case OP_LOCATE_STOPPED_PLAYER_ANY_MEANS_2D:
	case OP_LOCATE_STOPPED_PLAYER_ON_FOOT_2D:
	case OP_LOCATE_STOPPED_PLAYER_IN_CAR_2D:
	case OP_LOCATE_PLAYER_ANY_MEANS_CHAR_2D:
	case OP_LOCATE_PLAYER_ON_FOOT_CHAR_2D:
	case OP_LOCATE_PLAYER_IN_CAR_CHAR_2D:
	case OP_LOCATE_PLAYER_ANY_MEANS_3D:
	case OP_LOCATE_PLAYER_ON_FOOT_3D:
	case OP_LOCATE_PLAYER_IN_CAR_3D:
	case OP_LOCATE_STOPPED_PLAYER_ANY_MEANS_3D:
	case OP_LOCATE_STOPPED_PLAYER_ON_FOOT_3D:
	case OP_LOCATE_STOPPED_PLAYER_IN_CAR_3D:
	case OP_LOCATE_PLAYER_ANY_MEANS_CHAR_3D:
	case OP_LOCATE_PLAYER_ON_FOOT_CHAR_3D:
	case OP_LOCATE_PLAYER_IN_CAR_CHAR_3D:
	case OP_LOCATE_PLAYER_ANY_MEANS_CAR_2D:
	case OP_LOCATE_PLAYER_ON_FOOT_CAR_2D:
	case OP_LOCATE_PLAYER_IN_CAR_CAR_2D:
	case OP_LOCATE_PLAYER_ANY_MEANS_CAR_3D:
	case OP_LOCATE_PLAYER_ON_FOOT_CAR_3D:
	case OP_LOCATE_PLAYER_IN_CAR_CAR_3D:
	case OP_LOCATE_COLL_ANY_MEANS_PLAYER_2D:
	case OP_LOCATE_COLL_ON_FOOT_PLAYER_2D:
	case OP_LOCATE_COLL_IN_CAR_PLAYER_2D:
	case OP_IS_PLAYER_IN_AREA_2D:
	case OP_IS_PLAYER_IN_AREA_3D:
	case OP_IS_PLAYER_IN_AREA_ON_FOOT_2D:
	case OP_IS_PLAYER_IN_AREA_IN_CAR_2D:
	case OP_IS_PLAYER_IN_AREA_ON_FOOT_3D:
	case OP_IS_PLAYER_IN_AREA_IN_CAR_3D:
	case OP_IS_PLAYER_IN_ANGLED_AREA_2D:
	case OP_IS_PLAYER_IN_ANGLED_AREA_ON_FOOT_2D:
	case OP_IS_PLAYER_IN_ANGLED_AREA_IN_CAR_2D:
	case OP_IS_PLAYER_IN_ANGLED_AREA_3D:
	case OP_IS_PLAYER_IN_ANGLED_AREA_ON_FOOT_3D:
	case OP_IS_PLAYER_IN_ANGLED_AREA_IN_CAR_3D:
		// the guest alone satisfied it: its save point must not open the host's menu
		if(CCoop::GuestCheckPassed()){
			bool g = FindPlayerPed() == CCoop::GuestStandIn();
			CCoop::guestLocateScript = g ? (void *)s : nil;
			s->m_coop.guestLocate = g;
			CCoop::SavePointCheck(s, !g);
		}
		else CCoop::SavePointCheck(s, false);
		break;
	case OP_SET_INTERPOLATION_PARAMETERS: {
		CVector v(F(0), 50.0f - F(0), 0.0f);
		CCoop::CutEvent(CUT_CAMERA_INTERPOLATION, 0, P[1], 0, &v);
		break;
	}
	// co-op's handler for it
	case OP_SET_CAR_ONLY_DAMAGED_BY_PLAYER: {
		CVehicle *v = CPools::GetVehiclePool()->GetAt(P[0]);
		if(v) CCoop::ScriptCarState(v);
		break;
	}
	// the guest's player too, and each avatar
	case OP_SET_PLAYER_VISIBLE:
		if(P[0] == 0 && CCoop::playerHidden != (P[1] == 0)) CCoop::ScriptHidPlayer(P[1] == 0);
		break;
	// co-op's handler for it
	case OP_SET_CAR_HEADING: {
		CVector at;
		CVehicle *v = CPools::GetVehiclePool()->GetAt(P[0]);
		if(v){
			at = v->GetPosition();
			CCoop::ScriptPosedCar(v, false, at);
		}
		break;
	}
	// co-op's handler for it
	case OP_SET_CAR_COORDINATES: {
		CVehicle *v = CPools::GetVehiclePool()->GetAt(P[0]);
		if(v) CCoop::ScriptPosedCar(v, true, carFrom);
		break;
	}
	// co-op's handler for it
	case OP_UPDATE_BOAT_FOAM_ANIMATION: {
		CObject *o = CPools::GetObjectPool()->GetAt(P[0]);
		if(o) CCoop::BoatFoam(o);
		break;
	}
#include "coop_script_cmds_after.inc"	// the cases both games share
	}
	return r;
}

// the cutscene's player object wears the mission starter's skin, and the other player follows it through the scene
typedef CCutsceneObject *(__cdecl *CutObjFn)(int);
static CutObjFn cutObjOrig;
static CCutsceneObject *__cdecl
CutObjHook(int model)
{
	int m = cutModel;
	cutModel = -1;
	if(m < 0) return cutObjOrig(model);	// the shared files' own call (the guest's replay)
	CCutsceneObject *o = cutObjOrig(CCoop::CutscenePlayerModel(m, CCoop::missionByGuest));
	CCoop::CutsceneLead(o, m, CCoop::missionByGuest);
	return o;
}

// a mission's cleanup takes the scripted camera and the letterbox off: the guest runs no cleanup
typedef void (__fastcall *CleanFn)(void *, void *);
static CleanFn cleanOrig;
static void __fastcall
CleanHook(void *c, void *)
{
	// the guest's side job ends (its camera is restored), or a scripted camera left to this cleanup (TheCamera.m_bLookingAtPlayer)
	if(CCoop::CleanupIsGuests() || !*(bool *)ADDR_TheCamera_plus5E) CCoop::CutEvent(CUT_RESTORE_CAMERA_JUMPCUT);
	cleanOrig(c, nil);
	CCoop::CutEvent(CUT_WIDESCREEN, 0);
	CCoop::MissionCleanupDone();	// the guest's stand-in (police ignore, crime sensitivity), mission audio and special characters too
}

// The exe's CAnimBlendAssocGroup::CreateAssociations takes every cutscene anim's model as loaded (the script waited for it). The
// guest's script did not wait, and a test's script-less cutscene neither: linked, the model is loaded by its name first; an anim
// still without a model is skipped with its hierarchy nil (the call at 0x4011A8 to GetModelFromName; 0x4011F7 the loop's next step;
// ebx the group, the slot's byte offset the second local, the association's hierarchy at 0x14).
static CBaseModelInfo *__cdecl
AnimModel(const char *name)
{
	typedef CBaseModelInfo *(__cdecl *Fn)(const char *);
	CBaseModelInfo *m = ((Fn)FN_GetModelFromName)(name);	// GetModelFromName
	int id;
	if(!m && CCoop::IsLinked() && CModelInfo::GetModelInfo(name, &id)){
		CStreaming::RequestModel(id, STREAMFLAGS_DEPENDENCY);
		CStreaming::LoadAllRequestedModels(false);
		m = ((Fn)FN_GetModelFromName)(name);	// GetModelFromName
		printf("[COOP] cutscene anim %s: model %d loaded for it here (%s)\n", name, id, m ? "ok" : "still no clump");
	}
	if(!m) printf("Cutscene anim %s has no model here\n", name);
	return m;
}
static __declspec(naked) void AnimModelStub(void)
{
	__asm {
		push dword ptr [esp + 4]
		call AnimModel
		add esp, 4
		test eax, eax
		jz none
		ret
	none:
		mov edx, [ebx]
		mov ecx, [esp + 0x10]
		mov dword ptr [edx + ecx + 0x14], 0
		add esp, 8
		push SITE_CAnimBlendAssocGroup_CreateAssociations_plusC7	// in CAnimBlendAssocGroup::CreateAssociations (0x401130)+0xC7
		ret
	}
}

// such a skipped association never got its node array, and the exe's FreeAnimBlendNodeArray frees it unasked (its RwFreeAlign call at 0x4016F4)
typedef void (__cdecl *FreeFn)(void *);
static FreeFn freeAlignOrig;
static void __cdecl FreeNodes(void *p) { if(p) freeAlignOrig(p); }

// a slot AnimModelStub skipped has no hierarchy: nil, or (as the Vice City plugin saw in a mission cutscene) a stale word of the heap. The
// exe's GetAnimation(name) reads its name (guest crash 0x401382 from SetCutsceneAnim, which also takes the copy as found). Own body for the
// lookup: a hierarchy counts only inside CAnimManager::ms_aAnimations; an anim not found is not set.
enum { ANIM_TABLE_BYTES = 250 * 0x28 };	// CAnimManager::ms_aAnimations[250], CAnimBlendHierarchy 0x28 bytes (plugin-sdk)
static void *__fastcall GetAnimHook(int *g, void *, const char *name)
{
	for(int i = 0; i < g[1]; i++){
		uintptr_t h = AnimAssocHierarchyAddr((void *)(g[0] + i*(int)sizeof(CAnimBlendAssociation)));
		bool inTable = h >= ADDR_CAnimManager_ms_aAnimations && h < ADDR_CAnimManager_ms_aAnimations + ANIM_TABLE_BYTES;
		if(inTable && !_stricmp((const char *)h, name)) return (void *)(g[0] + i*(int)sizeof(CAnimBlendAssociation));
	}
	return nil;
}
typedef void (__cdecl *CutAnimFn)(const char *, void *);
static CutAnimFn cutAnimOrig;
static void __cdecl CutAnimHook(const char *name, void *obj)
// CCutsceneMgr::ms_cutsceneAssociations
{ if(GetAnimHook((int *)ADDR_CCutsceneMgr_ms_cutsceneAssociations, nil, name)) cutAnimOrig(name, obj);
	else printf("[COOP] cutscene anim %s not here: its object keeps no anim\n", name); }
// the exe has this inside its SWAP_NEAREST_BUILDING_MODEL handler only: the 25 swaps at 0x880E30 (building, new model, old model). A building
// swapped back to its old model leaves the list, one swapped again keeps its first old model, a new one takes the first free row.
void CTheScripts::AddToBuildingSwapArray(CBuilding *b, int32 oldModel, int32 newModel)
{
	struct Swap {
		CBuilding *b;
		int32 nw, old;
	};
	Swap *a = (Swap *)EXE_AT(0x880E30), *e = nil;	// CTheScripts::BuildingSwapArray
	for(int i = 0; i < 25; i++){
		if(a[i].b == b){
			if(a[i].old == newModel){
				a[i].b = nil;
				a[i].old = a[i].nw = -1;
			} else a[i].nw = newModel;
			return;
		}
		if(!a[i].b && !e) e = &a[i];
	}
	if(e){
		e->b = b;
		e->nw = newModel;
		e->old = oldModel;
	}
}
void GameCutsceneHooks(void);	// cutscene.cpp
// CREATE_CHAR_AS_PASSENGER reads its seat at 0x441B17 (mov eax,[ScriptParams+12]); there [esp] is the pushed ped, [esp+4] the car's
// handle and [esp+8] the car (the exe reads it as [esp+4] after its pop ecx): in the stub, past the return and three pushes, [esp+24]
static int __cdecl PassengerSeat(CVehicle *v, int seat) { return CCoop::ScriptPassengerSeat(v, seat); }
static __declspec(naked) void PassengerSeatStub(void)
{
	__asm {
		push ecx
		push edx
		push dword ptr ds:[ADDR_CTheScripts_ScriptParams_plusC]	// CTheScripts::ScriptParams+0xC, used by ProcessCommands300To399
		push dword ptr [esp+24]
		call PassengerSeat
		add esp, 8
		pop edx
		pop ecx
		ret
	}
}

// the zone test of GET_RANDOM_CHAR_IN_ZONE (0x4469D1, call 0x4B6710 (pos*, zone), ped in esi): also within 90 m of the driver, not a fare just dropped
static bool __cdecl FareZone(void *pos, void *zone, CPed *ped)
{
	// unnamed function, called by CTheZones::GetLevelFromPosition and CTheZones::FindZoneForPoint and
	// CTheZones::FindSmallestZonePositionType
	if(!((bool (__cdecl *)(void *, void *))FN_unnamed_4B6710)(pos, zone)) return false;
	return !fareNear
		|| ((((CVector *)pos)->x - farePos.x) * (((CVector *)pos)->x - farePos.x)
			+ (((CVector *)pos)->y - farePos.y) * (((CVector *)pos)->y - farePos.y) <= 90.0f * 90.0f
			&& !CCoop::SideFareRecent(ped));
}
static __declspec(naked) void FareZoneStub(void)
{
	__asm {
		push esi
		push dword ptr [esp+12]
		push dword ptr [esp+12]
		call FareZone
		add esp, 12
		ret
	}
}

// STORE_CAR_PLAYER_IS_IN (call StoreParameters at 0x43D8D3): the side mission's variable is told which car went in
typedef void (__fastcall *StoreFn)(CRunningScript *, void *, uint32 *, int);
static StoreFn storeOrig;
static void __fastcall StoreCarHook(CRunningScript *s, void *, uint32 *ip, int n)
{
	// the variable at the script's position: type byte 2 global (ScriptSpace + int16), 3 local (script + 0x30 + 4 * index)
	if((void *)s == CCoop::sideMission){
		uint8 *a = &CTheScripts::ScriptSpace[*ip];
		CCoop::SideStoredCar(a[0] == 2 ? (int *)&CTheScripts::ScriptSpace[*(int16 *)(a + 1)]
			: (int *)&s->m_anLocalVariables[*(int16 *)(a + 1)]);
	}
	storeOrig(s, nil, ip, n);
}

// IS_BUTTON_PRESSED (call GetPadState at 0x43DB17): the side-mission key (19, 14) is the guest's too
bool GameScriptKnown(void);	// shared/iii/coop_game.cpp
typedef uint16 (__thiscall *PadFn)(CRunningScript *, int, int);
static PadFn padOrig;
static uint16 __fastcall PadHook(CRunningScript *s, void *, int pad, int state)
{
	pad = (int16)pad;
	state = (int16)state;
	uint16 r = padOrig(s, pad, state);
	if(pad == 0 && (state == 19 || state == 14) && GameScriptKnown()) r = CCoop::MissionKey(s, r != 0);
	return r;
}

// CTheScripts::AddScriptSphere (0x44FB30 cdecl id, x, y, z, radius; 16 slots, a full table overflows: -1), RemoveScriptSphere (0x44FBA0),
// AddToInvisibilitySwapArray (0x44FC90)
int32 CTheScripts::AddScriptSphere(int32 id, CVector pos, float radius)
{
	// CTheScripts::ScriptSphereArray
	for(int i = 0; ; i++){
		if(i == MAX_NUM_SCRIPT_SPHERES) return -1;
		if(!*(uint8 *)(ADDR_CTheScripts_ScriptSphereArray + i * 0x18)) break;
	}
	// in 0x44FA80+0xB0 (an unnamed function)
	return ((int32 (__cdecl *)(int32, float, float, float, float))FN_CTheScripts_AddScriptSphere)(id, pos.x, pos.y, pos.z, radius);
}
// in 0x44FA80+0x120 (an unnamed function)
void
CTheScripts::RemoveScriptSphere(int32 i)
{
	((void (__cdecl *)(int32))FN_CTheScripts_RemoveScriptSphere)(i);
}
// in 0x44FA80+0x210 (an unnamed function)
void
CTheScripts::AddToInvisibilitySwapArray(CEntity *e, bool remove)
{
	((void (__cdecl *)(CEntity *, bool))FN_CTheScripts_AddToInvisibilitySwapArray)(e, remove);
}


// CShadows::RenderIndicatorShadow (a locate's area highlight): the guest draws it too, and its own side job's marker is the guest's only
typedef void (__cdecl *IndFn)(uint32, uint8, void *, CVector *, float, float, float, float, int16);
static IndFn indOrig;
static void __cdecl IndHook(uint32 id, uint8 type, void *tex, CVector *pos, float fx, float fy, float sx, float sy, int16 in)
{
	CCoop::DrawEvent(DRAWT_LOCATE, *pos, fx > -sy ? fx : -sy);
	if(!CCoop::SideDrawIsGuests()) indOrig(id, type, tex, pos, fx, fy, sx, sy, in);
}

// CRunningScript::DoDeatharrestCheck: the guest wasted or busted fails the mission too (has this in the function; the script is in ebx
// at the exe's first IsRestartingAfterDeath call, 0x452A7A)
static uintptr_t deadOrig;
static __declspec(naked) void DeadStub(void) { __asm { call dword ptr [deadOrig]
	test al, al
	jnz done
	push ebx
	call GuestFailsMission
	add esp, 4
done:	ret } }

// CRunningScript::Init: the co-op state of a script slot starts empty (the side table outlives the slot's last script)
typedef void (__thiscall *InitFn)(CRunningScript *);
static InitFn scriptInit;
static void __fastcall
ScriptInitHook(CRunningScript *s)
{
	scriptInit(s);
	memset((void *)&s->m_coop, 0, sizeof(CoopScriptState));
}

// ---- payphones (CPhoneInfo::Update's co-op part): a phone the guest stands at, facing it, gives the guest the call; no animation
// here and the host's player stays free. Run after the exe's Update (its call in CGame::Process, 0x48C9EB). IS_PLAYER_LIFTING_A_PHONE
// counts the guest's call (CmdHook). States (Phones.h): 4 one-time set, 5 repeated set, 6 repeated shown once, 7 one-time started, 8 repeated started
static bool guestCall;
struct PhoneGuest {
	CPhone *ph;
	int num;	// the player number of the guest at that phone, 0 none
};
static void
AskAtPhone(const void *arg)
{
	PhoneGuest &g = **(PhoneGuest *const *)arg;
	if(g.num || !(g.ph->m_visibleToCam || CCoop::GuestNear(g.ph->m_vecPos, 30.0f))) return;
	if(CCoop::GuestAtPhone(g.ph->m_vecPos, g.ph->m_pEntity->GetForward())) g.num = CoopGuestNum();
}
static void __cdecl PhonesAfter(void)
{
	bool &picking = CPhoneInfo::bPickingUpPhone, &showing = CPhoneInfo::bDisplayingPhoneMessage;
	// 0x6283A8 PhoneEnableControlsTimer; 0x6283B0 pPhoneDisplayingMessages
	uint32 &enableAt = *(uint32 *)ADDR_PhoneEnableControlsTimer;
	void *&shown = *(void **)ADDR_pPhoneDisplayingMessages;
	if(guestCall && !showing) guestCall = false;	// the exe ended the call (its unlock of a player who was never locked does nothing)
	if(!CCoop::IsHostLinked() || picking || showing) return;
	CPhoneInfo &pi = *(CPhoneInfo *)ADDR_gPhoneInfo;	// gPhoneInfo
	for(int i = 0; i < pi.m_nScriptPhonesMax; i++){
		CPhone *ph = &pi.m_aPhones[i];
		int st = ph->m_nState;
		if(st != 4 && st != 5 && st != 6) continue;
		if(!ph->m_pEntity) continue;
		PhoneGuest at = { ph, 0 }, *atp = &at;
		CoopMultiEach(AskAtPhone, &atp);
		if(!at.num) continue;
		guestCall = true;
		printf("[COOP] player %d took the payphone call\n", at.num);
		wchar **msgs = &PhoneMessage(ph, 0);
		uint32 t = 0;
		CCoop::textFor = at.num;	// the caller's text
		for(int m = 0; m < 6; m++) if(msgs[m]){
			CMessages::AddMessage(msgs[m], 3000, 0);
			t += 3000;
		}
		CCoop::textFor = 1;
		showing = true;
		shown = ph;
		enableAt = CTimer::GetTimeInMilliseconds() + t;
		if(st == 4) ph->m_nState = (PhoneState)7;
		else {
			ph->m_nState = (PhoneState)8;
			PhoneStartTimer(ph) = CTimer::GetTimeInMilliseconds();
		}
		return;
	}
}
static void (__cdecl *phonesUpdate)(void *);
static void __fastcall
PhonesHook(void *pi, void *)
{
	((void (__thiscall *)(void *))phonesUpdate)(pi);
	PhonesAfter();
}
bool CoopGuestOnPhone(void) { return guestCall && CPhoneInfo::bDisplayingPhoneMessage; }

void
GameScriptHooks(void)
{
	patch::Begin("payphones: the guest takes a call");
	// call to CPhoneInfo::Update in CGame::Process (0x48C850)+0x19B
	phonesUpdate = (void (__cdecl *)(void *))patch::Call(SITE_PhonesHook_call, PhonesHook);
	patch::End();
	patch::Begin("script slot state");
	scriptInit = (InitFn)patch::Hook(FN_CRunningScript_Init, ScriptInitHook, 8);	// CRunningScript::Init
	patch::End();
	patch::Begin("mission failure for the guest");
	// call to CPlayerInfo::IsRestartingAfterDeath in 0x451E80+0xBFA (an unnamed function a table points to)
	deadOrig = patch::Call(SITE_DeadStub_call, DeadStub);
	patch::End();
	patch::Begin("cutscenes");	// the partner in cutscenes, the cutscene objects
	GameCutsceneHooks();
	cutObjOrig = (CutObjFn)patch::Hook(FN_CCutsceneMgr_CreateCutsceneObject, CutObjHook, 5);	// CCutsceneMgr::CreateCutsceneObject
	patch::End();
	// the exe's cutscene anim loader with nil checks added (an anim whose model is not here): a mod with its own loader
	// (III_Anim.asi takes 0x401300 and the loader's calls) turns this off and brings its own
	patch::Begin("cutscene anim loader checks");
	// call to 0x527000 in CAnimBlendAssociation::FreeAnimBlendNodeArray (0x4016F0)+0x4
	freeAlignOrig = (FreeFn)patch::Call(SITE_FreeNodes_call, FreeNodes);
	patch::Call(SITE_AnimModelStub_call, AnimModelStub);	// call to GetModelFromName in CAnimBlendAssocGroup::CreateAssociations (0x401130)+0x78
	// 0x401300 CAnimBlendAssocGroup::GetAnimation; 0x404D20 CCutsceneMgr::SetCutsceneAnim
	patch::Jump(SITE_GetAnimHook_jump, GetAnimHook);
	cutAnimOrig = (CutAnimFn)patch::Hook(FN_CCutsceneMgr_SetCutsceneAnim, CutAnimHook, 5);
	patch::End();
	patch::Begin("locate markers");
	indOrig = (IndFn)patch::Hook(FN_CShadows_RenderIndicatorShadow, IndHook, 7);	// CShadows::RenderIndicatorShadow
	patch::End();
	patch::Begin("mission cleanup");
	cleanOrig = (CleanFn)patch::Hook(FN_CMissionCleanup_Process, CleanHook, 5);	// CMissionCleanup::Process
	patch::End();
	patch::Begin("script car and pad checks");
	// call to 0x4385A0 in ProcessCommands200To299 (0x43D530)+0x3A3 case STORE_CAR_PLAYER_IS_IN
	storeOrig = (StoreFn)patch::Call(SITE_StoreCarHook_call, StoreCarHook);
	// call to 0x452C00 in ProcessCommands200To299 (0x43D530)+0x5E7 case IS_BUTTON_PRESSED
	padOrig = (PadFn)patch::Call(SITE_PadHook_call, PadHook);
	// 0x441B17 in 0x441840+0x2D7 (an unnamed function a table points to); 0x4469D1 call to 0x4B6710 in 0x4462B0+0x721 (an unnamed function
	// a table points to)
	patch::CallAt(SITE_PassengerSeatStub_call, PassengerSeatStub, "\xA1\x6C\xD4\x6E\x00", 5);
	patch::Call(SITE_FareZoneStub_call, FareZoneStub);
	patch::End();
}

// intro_text_line::Reset: the defaults the exe's script init sets (0x438BB7 on)
void intro_text_line::Reset(void)
{
	m_fScaleX = 0.48f;
	m_fScaleY = 1.12f;
	m_sColor = CRGBA(225, 225, 225, 255);
	m_bJustify = m_bRightJustify = m_bCentered = m_bBackground = m_bBackgroundOnly = false;
	m_fWrapX = 182.0f;
	m_fCenterSize = 640.0f;
	m_sBackgroundColor = CRGBA(128, 128, 128, 128);
	m_bTextProportional = true;
	m_bTextBeforeFade = false;
	m_nFont = 2;
	m_fAtX = m_fAtY = 0.0f;
	memset(m_Text, 0, sizeof(m_Text));
}

// own body: plugin-sdk has no 1.0 address for it (as CTheScripts::DrawScriptSpheres; the guest draws the host's ADD_SPHERE cylinders)
void CTheScripts::DrawScriptSpheres()
{
	for (int i = 0; i < MAX_NUM_SCRIPT_SPHERES; i++)
		if (ScriptSphereArray[i].m_bInUse)
			C3dMarkers::PlaceMarkerSet((uint32)(uintptr)&ScriptSphereArray[i], MARKERTYPE_CYLINDER, ScriptSphereArray[i].m_vecCenter,
				ScriptSphereArray[i].m_fRadius,
				SPHERE_MARKER_R, SPHERE_MARKER_G, SPHERE_MARKER_B, SPHERE_MARKER_A, SPHERE_MARKER_PULSE_PERIOD, SPHERE_MARKER_PULSE_FRACTION, 0);
}

// the test steps of cooptest_game.inc run these commands' own code through functions of ours; the exe has
// them in its command handler. Each runs here as one real command of a scratch script through the hooked ProcessOneCommand: the
// plugin's handling of the command (GameScriptCommand) and the exe's body both run, as when a mission script uses it.
struct ScmArg { bool f; int32 i; float v; };
static ScmArg
I(int32 i)
{
	ScmArg a = { false, i, 0.0f };
	return a;
}
static ScmArg
Fl(float v)
{
	ScmArg a = { true, 0, v };
	return a;
}
static int
PlayerIndex(CPed *p)
{
	for(int i = 0; i < 2; i++) if(CWorld::Players[i].m_pPed == p) return i;
	return 0;
}
static uint8 commandScript[0x200];	// a CRunningScript (0x88 in the exe), in the exe's list only while its command runs
static void
RunCommand(int op, int n, const ScmArg *a)
{
	CRunningScript *s = (CRunningScript *)commandScript;
	memset(commandScript, 0, sizeof(commandScript));
	((void (__thiscall *)(CRunningScript *))AsiFn<uintptr_t>(FN_CRunningScript_Init))(s);	// CRunningScript::Init (ScriptInitHook)
	memcpy(s->m_abScriptName, "cooptest", 8);
	const uint32 at = SIZE_MAIN_SCRIPT - 64;	// past the end of the main script's code, put back after the command
	uint8 keep[64], *b = &CTheScripts::ScriptSpace[at], *w = b;
	memcpy(keep, b, sizeof(keep));
	*(uint16 *)w = (uint16)op;
	w += 2;
	for(int k = 0; k < n; k++){
		// ARGUMENT_FLOAT: 1/16 fixed point in III
		if(a[k].f){
			*w++ = 6;
			*(int16 *)w = (int16)(a[k].v * 16.0f);
			w += 2;
		}
		// ARGUMENT_INT32
		else{
			*w++ = 1;
			memcpy(w, &a[k].i, 4);
			w += 4;
		}
	}
	s->m_nIp = at;
	printf("[COOP] test step runs command %04X through the exe's handler\n", op);
	// in the exe's list for the length of the command: a script outside it is taken for a mod's, and its events stay with the host
	s->m_pNext = CTheScripts::pActiveScripts;
	CTheScripts::pActiveScripts = s;
	void *ran = CCoop::runningScript;
	((int8 (__thiscall *)(CRunningScript *))AsiFn<uintptr_t>(FN_CRunningScript_ProcessOneCommand))(s);	// ProcessOneCommand (CmdHook)
	CTheScripts::pActiveScripts = s->m_pNext;
	CCoop::runningScript = ran;	// the step's own events after it are no mod's either
	memcpy(b, keep, sizeof(keep));
}
// CRunningScript::Init
CRunningScript::CRunningScript(void) {
	memset((void *)this, 0, sizeof(*this));
	((void (__thiscall *)(CRunningScript *))AsiFn<uintptr_t>(FN_CRunningScript_Init))(this);
}
void
ScriptOverrideNextRestart(CVector p, float h)
{
	ScmArg a[] = { Fl(p.x), Fl(p.y), Fl(p.z), Fl(h) };
	RunCommand(OP_OVERRIDE_NEXT_RESTART, 4, a);
}
void
ScriptRestartCriticalMission(CVector p, float h)
{
	ScmArg a[] = { Fl(p.x), Fl(p.y), Fl(p.z), Fl(h) };
	RunCommand(OP_RESTART_CRITICAL_MISSION, 4, a);
}
void ScriptCancelOverrideRestart(void) { RunCommand(OP_CANCEL_OVERRIDE_RESTART, 0, nil); }
void ScriptEnablePlayerControlCamera(void) { RunCommand(OP_ENABLE_PLAYER_CONTROL_CAMERA, 0, nil); }
void
ScriptPlayerFacesChar(CPed *p, CPed *t)
{
	ScmArg a[] = { I(PlayerIndex(p)), I(CPools::GetPedRef(t)) };
	RunCommand(OP_TURN_PLAYER_TO_FACE_CHAR, 2, a);
}
void
ScriptPlayerLooksAtChar(CPed *p, CPed *t)
{
	ScmArg a[] = { I(PlayerIndex(p)), I(CPools::GetPedRef(t)) };
	RunCommand(OP_PLAYER_LOOK_AT_CHAR_ALWAYS, 2, a);
}
void
ScriptPlayerStopsLooking(CPed *p)
{
	ScmArg a[] = { I(PlayerIndex(p)) };
	RunCommand(OP_STOP_PLAYER_LOOKING, 1, a);
}
void
ScriptEnterCarAsDriver(CPed *p, CVehicle *v)
{
	ScmArg a[] = { I(CPools::GetPedRef(p)), I(CPools::GetVehicleRef(v)) };
	RunCommand(OP_SET_CHAR_OBJ_ENTER_CAR_AS_DRIVER, 2, a);
}
void
ScriptEnterCarAsPassenger(CPed *p, CVehicle *v)
{
	ScmArg a[] = { I(CPools::GetPedRef(p)), I(CPools::GetVehicleRef(v)) };
	RunCommand(OP_SET_CHAR_OBJ_ENTER_CAR_AS_PASSENGER, 2, a);
}
void
ScriptWarpPlayerFromCarToCoord(int player, CVector p)
{
	ScmArg a[] = { I(player), Fl(p.x), Fl(p.y), Fl(p.z) };
	RunCommand(OP_WARP_PLAYER_FROM_CAR_TO_COORD, 4, a);
}
