// III's own part of coop_script.cpp, included by coop_script_game.cpp: cutscene heads, cranes, the Cesnas, the lift bridge, PlaceAtContact (none)
#include "Bridge.h"

void
GameCutsceneHead(const CutEv &e, char *name, bool loaded)
{
	CObject *o = CutObj(e.id);
	if(e.type == 5){
		if(!loaded || !o || e.a < 0 || e.a >= MODELINFOSIZE) return;
		if(!CStreaming::HasModelLoaded(e.a)){
			CStreaming::RequestModel(e.a, STREAMFLAGS_DEPENDENCY);
			CTimer::Stop();
			CStreaming::LoadAllRequestedModels(false);
			CTimer::Update();
		}
		if(!CModelInfo::GetModelInfo(e.a) || !CModelInfo::GetModelInfo(e.a)->GetRwObject()){
			printf("[COOP] cutscene head model %d did not load\n", e.a);
			return;
		}
		CutMapAdd(e.id2, CCutsceneMgr::AddCutsceneHead(o, e.a));
	}else if(loaded && o){
		CTimer::Stop();
		CCutsceneMgr::SetHeadAnim(name, o);
		CTimer::Update();
	}
}

// the RC car events (coop_mirror_game.inc: RcGive, RcTake, RcGuestFrame)
// what III's script sets on the player's screen (the numbers are VC's for the same commands, 90-105 in coop_script.cpp)
void GameBoatFoamEvent(int32 id);	// coop_game.cpp
void GameGarageFollowEvent(uint32 mask);	// coop_game.cpp
void GameBoatFoamFrame(void);
static void
GameScriptPlayerEvent(const CutEv &e)
{
	switch(e.type){
	// FORCE_RAIN (the number is VC's for the same command)
	case CUT_FORCE_RAIN:
		CWeather::bScriptsForceRain = e.a != 0;
		printf("[COOP] script forces rain %d for the guest\n", e.a);
		break;
	// UPDATE_BOAT_FOAM_ANIMATION (CCoop::BoatFoam)
	case CUT_BOAT_FOAM:
		GameBoatFoamEvent(e.id);
		break;
	// the host's NO_SPECIAL_CAMERA_FOR_THIS_GARAGE mask (GameGarageCameras runs each garage's camera check here)
	case CUT_GARAGE_CAMERA_MASK:
		GameGarageFollowEvent((uint32)e.id);
		break;
	// GameGarageCameraBehind: a garage I am the customer of puts my camera behind me (vanilla: an Import/Export delivery closing)
	case CUT_GARAGE_CAMERA_BEHIND:
		TheCamera.SetCameraDirectlyBehindForFollowPed_CamOnAString();
		printf("[COOP] garage %d puts my camera behind me (I am its customer)\n", e.id);	// always on
		break;
	// FLASH_HUD_OBJECT
	case CUT_FLASH_HUD:
		CHud::m_ItemToFlash = e.a;
		printf("[COOP] script flashes HUD item %d for the guest\n", e.a);
		break;
	// OVERRIDE_NEXT_RESTART
	case CUT_OVERRIDE_RESTART:
		CRestart::OverrideNextRestart(CVector(e.x, e.y, e.z), e.tx);
		printf("[COOP] script overrides my next restart: %.1f %.1f %.1f\n", e.x, e.y, e.z);
		break;
	// CANCEL_OVERRIDE_RESTART
	case CUT_CANCEL_OVERRIDE_RESTART:
		CRestart::CancelOverrideRestart();
		printf("[COOP] script cancels my restart override\n");
		break;
	// RESTART_CRITICAL_MISSION: the host's story mission failed and starts again at its point for both: my screen fades and my player comes
	// back 2 m to the right of it
	case CUT_RESTART_CRITICAL_MISSION: {
		float h = DEGTORAD(e.tx);
		CVector at(e.x + 2.0f*Cos(h), e.y + 2.0f*Sin(h), e.z);
		// (already dead or busted: the restart it is waiting for comes here instead of the hospital)
		CRestart::OverrideNextRestart(at, e.tx);
		CPlayerInfo &pi = CWorld::Players[CWorld::PlayerInFocus];
		bool was = pi.m_WBState == WBSTATE_PLAYING;
		pi.PlayerFailedCriticalMission();
		// always on
		printf("[COOP] the host's story mission failed: I start again at %.0f %.0f %.0f (%s)\n",
			at.x, at.y, at.z, was ? "fading out" : "after my own restart");
		break; }
	// TURN_PLAYER_TO_FACE_CHAR / TURN_CHAR_TO_FACE_CHAR of the player's ped: mine turns to the same spot when it stands within 30 m of it
	// (a held scene's talk), on foot as the command; a = 1: the guest is that script's player, always
	case CUT_TURN_PLAYER_TO_CHAR: {
		CPlayerPed *me = FindPlayerPed();
		if(!me || me->bInVehicle) break;
		CVector2D d(me->GetPosition().x - e.x, me->GetPosition().y - e.y);
		if(!e.a && d.MagnitudeSqr() > SQR(30.0f)){
			printf("[COOP] script turns the player to %.0f %.0f: mine is %.0f m off, left as it is\n", e.x, e.y, d.Magnitude());
			break;
		}
		float angle = CGeneral::GetATanOfXY(d.x, d.y) + HALFPI;
		if(angle > TWOPI) angle -= TWOPI;
		me->m_fRotationCur = me->m_fRotationDest = angle;
		me->SetHeading(angle);
		printf("[COOP] script turns the player to face %.0f %.0f for the guest: heading %.0f\n", e.x, e.y, RADTODEG(angle));	// always on
		break; }
	// PLAYER_LOOK_AT_CHAR_ALWAYS: mine looks at my copy of that char (-1: the host's player, its avatar here) when within 50 m of it
	case CUT_PLAYER_LOOK_AT_CHAR: {
		CPlayerPed *me = FindPlayerPed();
		CPed *at = e.id == -1 ? (CPed*)proxy : nil;
		if(!at)
			for(int k = 0; k < COOP_MIRROR_PEDS; k++)
				if(guest.mirrorPeds[k].ped && guest.mirrorPeds[k].id == e.id) at = guest.mirrorPeds[k].ped;
		if(!me || !at || (at->GetPosition() - me->GetPosition()).MagnitudeSqr() > SQR(50.0f)){
			printf("[COOP] script: the player looks at char %d: %s\n", e.id, at ? "mine is over 50 m from it" : "no copy of it here");
			break;
		}
		me->SetLookFlag(at, true);
		me->SetLookTimer(60000);
		printf("[COOP] script: the player looks at char %d for the guest\n", e.id);	// always on
		break; }
	case CUT_STOP_PLAYER_LOOKING: {	// STOP_PLAYER_LOOKING: mine too
		CPlayerPed *me = FindPlayerPed();
		if(!me) break;
		me->ClearLookFlag();
		me->bKeepTryingToLook = false;
		if(me->GetPedState() == PED_LOOK_HEADING || me->GetPedState() == PED_LOOK_ENTITY) me->RestorePreviousState();
		printf("[COOP] script: the player stops looking for the guest\n");	// always on
		break; }
	// ENABLE_PLAYER_CONTROL_CAMERA (after a fixed camera, 5 uses in main): my pad's camera bit too (set by my first-person camera, which a
	// replayed fixed camera never clears)
	case CUT_PLAYER_CONTROL_CAMERA: {
		bool was = CPad::GetPad(0)->IsPlayerControlsDisabledBy(PLAYERCONTROL_CAMERA);
		CPad::GetPad(0)->SetEnablePlayerControls(PLAYERCONTROL_CAMERA);
		printf("[COOP] script enables the camera controls for the guest (held by the camera: %d)\n", (int)was);	// always on
		break; }
	}
}

void
GameRcEvent(const CutEv &e)
{
	switch(e.type){
		case CUT_RC_GIVEN:	// the host made an RC car for me (its script gave the host one, or my last one blew up in an RC Toyz mission)
			// (one I still drive is no longer the host's: RcGuestFrame takes me out of it first)
			guest.game.rcId = e.id;
			guest.game.rcSince = NowMs();
			guest.game.rcEnd = 0;
			guest.game.rcOn = false;
			printf("[COOP] script gave me an RC car: host car %d (model %d)\n", e.id, e.a);	// always on
			break;
		// BLOW_UP_RC_BUGGY: the script's end of the RC cars
		case CUT_RC_ENDED:
			if(guest.game.rcId || CWorld::Players[0].m_pRemoteVehicle) guest.game.rcEnd = 1;
			break;
		case CUT_ISLAND_ANNOUNCEMENT:	// the host passed an island: the radio announces the next one opening
			if(e.a == STREAMED_SOUND_ANNOUNCE_COMMERCIAL_OPEN || e.a == STREAMED_SOUND_ANNOUNCE_SUBURBAN_OPEN){
				DMAudio.PlayRadioAnnouncement(e.a);
				printf("[COOP] script radio announcement %d for the guest\n", e.a);	// always on
			}
			break;
		default:
			GameScriptPlayerEvent(e);
			break;
	}
}
void GameBikeKnockRider(const CutEv &) {}
void GameMeleeBlow(const EvGame &) {}
void GamePickupSound(const EvGame &) {}
bool PlaceAtContact(int n) { return false; }

static MiscCrane craneGoal[NUM_CRANES];
static bool craneHave[NUM_CRANES];

void
CCoop::ApplyCrane(CCrane *c, float angle, float offset, float height)
{
	if(!c->m_pCraneEntity || !c->m_pHook) return;
	c->m_fHookAngle = angle;
	c->m_fHookOffset = offset;
	c->m_fHookHeight = height;
	c->CalcHookCoordinates(&c->m_vecHookCurPos.x, &c->m_vecHookCurPos.y, &c->m_vecHookCurPos.z);
	float fCos = Cos(angle), fSin = Sin(angle);
	c->m_pCraneEntity->GetRight().x = fCos;
	c->m_pCraneEntity->GetForward().y = fCos;
	c->m_pCraneEntity->GetRight().y = fSin;
	c->m_pCraneEntity->GetForward().x = -fSin;
	c->m_pCraneEntity->GetMatrix().UpdateRW();
	c->m_pCraneEntity->UpdateRwFrame();
	c->SetHookMatrix();
}

void
GameSendMisc(MiscHeader &h, uint8 *out)
{
	// part 1: cranes
	MiscCrane *c = (MiscCrane*)(out + sizeof(h));
	int n = Min((int)CCranes::NumCranes, (int)NUM_CRANES);
	for(int i = 0; i < n; i++){
		CCrane &o = CCranes::aCranes[i];
		c[i].angle = o.m_fHookAngle;
		c[i].offset = o.m_fHookOffset;
		c[i].height = o.m_fHookHeight;
	}
	h.numCranes = n;
	SendMiscPart(h, out, MISCPART_CRANES, n, sizeof(MiscCrane));
	// part 7: the drug-run and drop-off Cesnas
	MiscPlanes pl;
	CPlane::CoopState(pl.status);
	memcpy(out + sizeof(h), &pl, sizeof(pl));
	SendMiscPart(h, out, MISCPART_PLANES, 1, sizeof(pl));
}

bool
GameMiscPart(int part, const uint8 *body, int size)
{
	if(part == MISCPART_CRANES && size >= 0 && size % (int)sizeof(MiscCrane) == 0 && size/(int)sizeof(MiscCrane) <= NUM_CRANES){
		for(int i = 0; i < size/(int)sizeof(MiscCrane); i++){
			memcpy(&craneGoal[i], body + i*sizeof(MiscCrane), sizeof(MiscCrane));
			craneHave[i] = true;
		}
		return true;
	}
	if(part == MISCPART_PLANES && size == (int)sizeof(MiscPlanes)){
		MiscPlanes pl;
		memcpy(&pl, body, sizeof(pl));
		CPlane::CoopApply(pl.status);
		return true;
	}
	return false;
}

void GameJoinerEvents(void) {}	// (III has one text table: no mission text to load)

void
GameScriptLinkLost(void)
{
	CHud::m_ItemToFlash = -1;	// the host's FLASH_HUD_OBJECT
	CWeather::bScriptsForceRain = false;	// the host's FORCE_RAIN (event 97)
	CRestart::CancelOverrideRestart();	// the host's OVERRIDE_NEXT_RESTART (event 95): my own story's death goes to its own hospital again
	DMAudio.ClearMissionAudio();
	if(guest.link.game.ownMaxWanted){	// the host's SET_MAX_WANTED_LEVEL
		CWanted::SetMaximumWantedLevel(guest.link.game.ownMaxWanted - 1);
		// the game's own start value (SetMaximumWantedLevel(6) says 4800)
		if(guest.link.game.ownMaxWanted - 1 == 6) CWanted::nMaximumWantedLevel = 6400;
		printf("[COOP] link lost: max wanted level %d again\n", guest.link.game.ownMaxWanted - 1);
		guest.link.game.ownMaxWanted = 0;
	}
}

// The host's records on the guest's stats page (the story is shared: as VC's StatsWire): stunt jumps,
// taxi, paramedic, firefighter, vigilante, the off-road and Dodo records, the mission times and scores. All registered by script commands,
// so only the host's game ever counts them. One table both ways: MiscGame.gameStats, floats by their bits.
static void
StatsWire(int32 *w, bool apply)
{
	int n = 0;
	if(!apply) memset(w, 0, 64*sizeof(int32));
#define SW_F(v) do{ if(apply) memcpy(&(v), &w[n], 4); else memcpy(&w[n], &(v), 4); n++; }while(0)
#define SW_I(v) do{ if(apply) (v) = w[n]; else w[n] = (v); n++; }while(0)
	SW_F(CStats::MaximumJumpDistance);
	SW_F(CStats::MaximumJumpHeight);
	SW_I(CStats::MaximumJumpFlips);
	SW_I(CStats::MaximumJumpSpins);
	SW_I(CStats::BestStuntJump);
	SW_I(CStats::PassengersDroppedOffWithTaxi);
	SW_I(CStats::MoneyMadeWithTaxi);
	SW_I(CStats::LivesSavedWithAmbulance);
	SW_I(CStats::HighestLevelAmbulanceMission);
	SW_I(CStats::CriminalsCaught);
	SW_I(CStats::FiresExtinguished);
	SW_I(CStats::ElBurroTime);
	SW_I(CStats::Record4x4One);
	SW_I(CStats::Record4x4Two);
	SW_I(CStats::Record4x4Three);
	SW_I(CStats::Record4x4Mayhem);
	SW_I(CStats::LongestFlightInDodo);
	SW_I(CStats::TimeTakenDefuseMission);
	SW_I(CStats::BestTimeBombDefusal);
	for(int k = 0; k < CStats::TOTAL_FASTEST_TIMES; k++) SW_I(CStats::FastestTimes[k]);
	for(int k = 0; k < CStats::TOTAL_HIGHEST_SCORES; k++) SW_I(CStats::HighestScores[k]);
#undef SW_F
#undef SW_I
	static_assert(2 + 17 + CStats::TOTAL_FASTEST_TIMES + CStats::TOTAL_HIGHEST_SCORES + 1 <= 64, "MiscGame.gameStats is too short");
	if(!apply) w[63] = 0x53544154;	// "STAT": a zeroed block (an older or empty packet) is not applied
}

void
GameFillMiscGame(MiscGame &gm)
{
	StatsWire(gm.gameStats, false);
	gm.gameState[0] = (uint8)(Clamp(CWanted::MaximumWantedLevel, 0, 6) + 1);	// SET_MAX_WANTED_LEVEL (0: an older host, nothing to apply)
	// the odd jobs' lasting rewards (paramedic's sprint, vigilante's jail-free): their one-shot events reach only a guest linked then
	CPlayerInfo &pi = CWorld::Players[CWorld::PlayerInFocus];
	gm.gameState[1] = 0x80 | (pi.m_bInfiniteSprint ? 1 : 0) | (pi.m_bGetOutOfJailFree ? 2 : 0);	// 0x80: set (0 an older host)
	gm.bridgeElapsed =
		CBridge::TimeOfBridgeBecomingOperational ? (uint16)(CTimer::GetTimeInMilliseconds() - CBridge::TimeOfBridgeBecomingOperational)
		: 0xFFFFFFFF;
}

// The 100% checklist (pause menu CO-OP page): main.scm's 154 progress points, row by row, read from the flags its own
// PLAYER_MADE_PROGRESS calls are guarded by (tools/scmdec.py). Story: each mission's passed flag, script missions 15-79.
// Two flags are cleared later: Turismo's $278 is El Burro's phone (Big'n'Veiny clears it), so its once-only $300 counts;
// Kingdom Come clears Bling-bling Scramble's $339, so Kingdom Come's $342 counts for it too.
static const int16 storyFlags[] = { 289, 290, 291, 292, 248, 249, 250, 251, 252, 254, 255, 256, 257, 258, 259, 261, 262, 263, 264, 265,
	267, 268, 269, 270, 271, 300, 279, 280, 281, 316, 317, 318, 319, 320, 329, 330, 331, 332, 333, 322, 323, 324, 325, 326, 327,
	335, 336, 337, 339, 340, 341, 342, 349, 350, 351, 352, 354, 355, 356, 359, 360, 361, 362, 363, 368 };
static int
ScmFlags(int first, int n)
{
	int c = 0;
	for(int i = 0; i < n; i++) c += CoopScriptVar(first + i) != 0;
	return c;
}

static const char *islandNames[] = { "PORTLAND", "STAUNTON", "SHORESIDE" };
// RC and off-road missions: the passed flag and the island they start on (main.scm's launchers)
static const struct { const char *name; int16 flag; int8 island; } oneOffs[] = {
	{ "DIABLO DESTRUCTION", 409, 0 }, { "MAFIA MASSACRE", 410, 0 }, { "CASINO CALAMITY", 412, 1 }, { "RUMPO RAMPAGE", 411, 2 },
	{ "PATRIOT PLAYGROUND", 378, 0 }, { "A RIDE IN THE PARK", 379, 1 }, { "GRIPPED!", 380, 2 }, { "MULTISTOREY MAYHEM", 381, 1 } };

const char *
GameChecklistRow(int row, int *done, int *total, const char **where)
{
	static char name[40];
	*where = nil;
	if(!GameScriptKnown()) return nil;
	if(row == 0){
		*total = ARRAY_SIZE(storyFlags);
		*done = 0;
		for(int f : storyFlags) *done += CoopScriptVar(f) != 0 || (f == 339 && CoopScriptVar(342));
		return "STORY MISSIONS";
	}
	if(row >= 1 && row <= ARRAY_SIZE(oneOffs)){
		*total = 1;
		*done = CoopScriptVar(oneOffs[row-1].flag) != 0;
		*where = islandNames[oneOffs[row-1].island];
		return oneOffs[row-1].name;
	}
	row -= ARRAY_SIZE(oneOffs);
	// firefighter (fires put out, $1083-1085) and vigilante (criminals killed, $1075-1077) on each island: 20 each
	if(row >= 7 && row < 13){
		bool fire = row < 10;
		int i = (row - 7) % 3;
		*total = 20;
		*done = Clamp(CoopScriptVar((fire ? 1083 : 1075) + i), 0, 20);
		sprintf(name, "%s %s (IN TOTAL)", fire ? "FIREFIGHTER" : "VIGILANTE", islandNames[i]);
		return name;
	}
	switch(row){
	case 1:
		*total = 100;
		*done = Min(CWorld::Players[0].m_nCollectedPackages, 100);
		return "HIDDEN PACKAGES";
	case 2:
		*total = 20;
		*done = Min(CStats::NumberOfUniqueJumpsFound, 20);
		return "UNIQUE STUNT JUMPS";
	case 3:
		*total = 20;
		*done = Min(CStats::NumberKillFrenziesPassed, 20);
		return "RAMPAGES";
	case 4:
		*total = 12;
		*done = Clamp(CStats::HighestLevelAmbulanceMission, 0, 12);
		return "PARAMEDIC LEVEL (ONE GO)";
	// in all (points at 35 and 70)
	case 5:
		*total = 70;
		*done = Clamp(CoopScriptVar(1078), 0, 70);
		return "LIVES SAVED (IN TOTAL)";
	case 6:
		*total = 100;
		*done = Clamp(CoopScriptVar(395), 0, 100);
		return "TAXI FARES (IN TOTAL)";
	case 13:
		*total = 16;
		*done = ScmFlags(931, 16);
		return "PORTLAND IMPORT-EXPORT";
	case 14:
		*total = 16;
		*done = ScmFlags(982, 16);
		return "SHORESIDE IMPORT-EXPORT";
	case 15:
		*total = 7;
		*done = 0;
		for(int i = 0; i < 32; i++) *done += (CCranes::CarsCollectedMilitaryCrane >> i) & 1;
		return "EMERGENCY VEHICLE CRANE";
	}
	return nil;
}

void
GameApplyMiscGame(const MiscGame &gm)
{
	// each side's own bridge, in step (the cycle is a CTimer phase, which started whenever CommercialPassed arrived here)
	if(gm.bridgeElapsed != 0xFFFFFFFF) CBridge::TimeOfBridgeBecomingOperational = CTimer::GetTimeInMilliseconds() - gm.bridgeElapsed;
	if(gm.gameState[1] & 0x80){	// the host's odd-job rewards (GameFillMiscGame)
		CPlayerInfo &pi = CWorld::Players[CWorld::PlayerInFocus];
		pi.m_bInfiniteSprint = (gm.gameState[1] & 1) != 0;
		pi.m_bGetOutOfJailFree = (gm.gameState[1] & 2) != 0;
	}
	// the host's SET_MAX_WANTED_LEVEL: the guest's own crimes stop at the same stars (the HUD copy was clamped by it too)
	if(gm.gameState[0] && gm.gameState[0] - 1 != CWanted::MaximumWantedLevel){
		if(!guest.link.game.ownMaxWanted) guest.link.game.ownMaxWanted = (int8)(CWanted::MaximumWantedLevel + 1);
		CWanted::SetMaximumWantedLevel(gm.gameState[0] - 1);
		printf("[COOP] max wanted level %d from the host\n", gm.gameState[0] - 1);
	}
	if(gm.gameStats[63] == 0x53544154){
		int32 *had = guest.link.game.statsHad;
		if(memcmp(had, gm.gameStats, 64*sizeof(int32)) != 0){
			memcpy(had, gm.gameStats, 64*sizeof(int32));
			StatsWire((int32*)gm.gameStats, true);
			printf("[COOP] the host's record stats are on my stats page: jump %.0f m, taxi fares %d, paramedic level %d, fires %d, criminals %d\n",
				CStats::MaximumJumpDistance, CStats::PassengersDroppedOffWithTaxi, CStats::HighestLevelAmbulanceMission,
				CStats::FiresExtinguished, CStats::CriminalsCaught);
		}
	}
}

void
GameGuestMiscFrame(void)
{
	GameBoatFoamFrame();	// the host's UPDATE_BOAT_FOAM_ANIMATION
	float k = Min(1.0f, 0.2f*CTimer::GetTimeStep());	// the cranes' easing
	for(int i = 0; i < CCranes::NumCranes && i < NUM_CRANES; i++){
		if(!craneHave[i]) continue;
		CCrane &c = CCranes::aCranes[i];
		float da = craneGoal[i].angle - c.m_fHookAngle;
		while(da > PI) da -= TWOPI;
		while(da < -PI) da += TWOPI;
		CCoop::ApplyCrane(&c, c.m_fHookAngle + da*k, c.m_fHookOffset + (craneGoal[i].offset - c.m_fHookOffset)*k,
			c.m_fHookHeight + (craneGoal[i].height - c.m_fHookHeight)*k);
	}
}
