// GTA III's part of coop_sidejob.cpp, included by coop_sidejob_game.cpp

// Paramedic (AMBULAN, mission 11) with two ambulances: the patients are shared. Each of the script's twelve patient blocks (ped $1306+3p,
// state $1308+3p; offsets in mission space) runs as the player carrying that patient: whoever passes the pick-up locate first (state 1,
// LOCATE_PLAYER_IN_CAR_CHAR_3D, the owner tried first) takes it, and its block, with the subroutines it calls, runs as that player with
// the script's car $1276 and damage baseline $1282 swapped to that player's. The level's count and timer are one. The owner leaving
// its ambulance still ends the job for both (the main loop's model check).
#include "Messages.h"
#include "Text.h"

static struct {
	int8 carrier[12];	// 0 nobody yet, 1 host, 2 guest
	int8 ctx;	// whose context the last block command ran in (a subroutine keeps it)
	int32 car[2], health[2];
} para;

enum { PARA_BLOCKS = 5248, PARA_BLOCK = 508, PARA_END = 11344, PARA_SUBS = 11898, PARA_SUBSEND = 12440, PARA_MAKE = 510 };


static void
ParaReset(void)
{
	memset(&para, 0, sizeof(para));
	para.car[0] = para.car[1] = -1;
	para.health[0] = para.health[1] = 1000;
}

// the partner's ambulance (the owner's model), remembered while it drives one
static void
ParaSeeCars(void)
{
	CVehicle *own = CPools::GetVehiclePool()->GetAt(CoopScriptVar(1276));
	if(!own) return;
	CVehicle *v[2] = { HostDrives(), GuestDrives() };
	for(int k = 0; k < 2; k++)
		if(v[k] && v[k]->GetModelIndex() == own->GetModelIndex()) para.car[k] = CPools::GetVehiclePool()->GetIndex(v[k]);
}

static int8
ParaRunAs(CRunningScript *s, const CommandStart &at, int who, bool retry)
{
	bool partner = (who == 2) != host.sideOwnerGuest;
	int32 &car = CoopScriptVar(1276), &hp = CoopScriptVar(1282);
	int32 ownCar = car, ownHp = hp;
	// its ambulance is gone: the owner's car (a block runs with a live one)
	if(partner && !CPools::GetVehiclePool()->GetAt(para.car[who-1])) partner = false;
	if(partner){
		car = para.car[who-1];
		hp = para.health[who-1];
	}
	int8 r;
	if(retry){
		CCoop::SideBegin(partner);
		r = RetryCommand(s, at);
	}else{
		CCoop::CompareBegin();
		CCoop::SideBegin(partner);
		r = s->ProcessOneCommandInner();
	}
	CCoop::SideEnd();
	if(partner){
		para.health[who-1] = hp;
		if(car >= 0) para.car[who-1] = car;
		car = ownCar;
		hp = ownHp;
	}
	return r;
}

// this job's level 1 got its second patient here: only then is level 2's count put back (not in single player)
static bool raised;

static int8
RunParamedicCommand(CRunningScript *s, const CommandStart &at, int32 cmd)
{
	int owner = host.sideOwnerGuest ? 2 : 1;
	int32 off = at.ip - SIZE_MAIN_SCRIPT;
	// two patients on level 1 while linked (main.scm makes level N's N patients from 510, $1280 the count, $1279 the ones made, $1295 the
	// level): each player has one to carry from the start. Level 2 is back to two ($1280 went 2 -> 3 at the level's end), so the twelve
	// patient slots still last the twelve levels
	if(off == PARA_MAKE && CoopScriptVar(1279) == 0){
		int32 &count = CoopScriptVar(1280), level = CoopScriptVar(1295);
		if(level == 1 && count == 1){	// a new job's first level, as main.scm made it
			raised = CCoop::IsHostLinked();
			if(raised){
				count = 2;
				printf("[COOP] ambulance: level 1 has two patients (linked)\n");	// always on
			}
		}else if(raised && level >= 2 && count == level + 1){
			raised = false;
			count = level;
			printf("[COOP] ambulance: level %d back to %d patients\n", level, level);	// always on
		}
	}
	int p = -1;
	if(off >= PARA_BLOCKS && off < PARA_END){
		p = (off - PARA_BLOCKS) / PARA_BLOCK;
		if(off == PARA_BLOCKS + PARA_BLOCK*p && CoopScriptVar(1308 + 3*p) <= 1) para.carrier[p] = 0;	// waiting or done: anyone's again
		// the partner's ambulance is gone (wrecked and removed): its patient's block runs as the owner (GET_CAR_HEALTH of a dead handle
		// read nil: host crash)
		if(para.carrier[p] && para.carrier[p] != owner && !CPools::GetVehiclePool()->GetAt(para.car[para.carrier[p]-1])){
			// always on
			printf("[COOP] ambulance: the %s's ambulance is gone: patient %d is the owner's again\n",
				para.carrier[p] == 2 ? "guest" : "host", p);
			para.carrier[p] = owner;
		}
		para.ctx = para.carrier[p] ? para.carrier[p] : owner;
	}else if(off < PARA_SUBS || off >= PARA_SUBSEND)
		para.ctx = owner;
	ParaSeeCars();
	int who = para.ctx;
	int8 r = ParaRunAs(s, at, who, false);
	int other = 3 - owner;
	if(p >= 0 && who == owner && !para.carrier[p] && cmd == COMMAND_LOCATE_PLAYER_IN_CAR_CHAR_3D && CoopScriptVar(1308 + 3*p) == 1
		&& CCoop::GuestCheckFailed() && (other == 1 ? HostDrives() : GuestDrives()) && para.car[other-1] >= 0){
		r = ParaRunAs(s, at, other, true);
		if(!CCoop::GuestCheckFailed()){
			para.carrier[p] = para.ctx = other;
			printf("[COOP] ambulance: patient %d carried by the %s\n", p, other == 2 ? "guest" : "host");
		}
	}else if(p >= 0 && cmd == COMMAND_LOCATE_PLAYER_IN_CAR_CHAR_3D && CoopScriptVar(1308 + 3*p) == 1 && !CCoop::GuestCheckFailed()
		&& !para.carrier[p]){
		para.carrier[p] = owner;
		printf("[COOP] ambulance: patient %d carried by the %s\n", p, owner == 2 ? "guest" : "host");
	}
	return r;
}

void GameSideReset(void){ ParaReset(); }
int
GameSideCarrier(void)
{
	int r = 0;
	for(int p = 0; p < 12; p++) if(para.carrier[p] > 0) r |= para.carrier[p];
	return r;
}
// Turismo (DIAB1, mission 40) with two racers. The start waits for both players stopped in cars of their own at the grid, one in the
// script's marker and one in a second marker 5 m beside it. The race loop's player part (RACE_TURN..RACE_TURNEND: place text, corona, the checkpoint locate,
// the next checkpoint and its blips) runs twice a frame, as the host and then as the guest, with the player's variables (checkpoints passed
// $2356, this checkpoint $2274-6, the next $2286-8, their blips $2340/1) swapped for the guest's copy; so does the making of the first blips.
// Texts, coronas and blips of a turn are that player's alone. The place counts the three racers and the other player. Either player
// passing the 18th checkpoint passes the mission; a racer doing it first still fails it.
enum {
	RACE_START = 1564,
	RACE_BLIPS = 2311,
	RACE_BLIPSEND = 2357,
	RACE_TURN = 2496,
	RACE_PLACE = 2500,
	RACE_LOCATE = 2701,
	RACE_TURNEND = 3943,
	RACE_CLEANUP = 10440
};
static const int16 raceVars[] = { 2356, 2274, 2275, 2276, 2286, 2287, 2288, 2340, 2341 };
static struct {
	bool on;	// the other player's copy is set up
	int8 turn;	// whose turn runs: 1 host, 2 guest
	int32 other[ARRAY_SIZE(raceVars)];	// the variables of the player whose turn it is not
	uint32 saidAt;
} race;

static void
RaceSwap(void)
{
	for(int i = 0; i < (int)ARRAY_SIZE(raceVars); i++){
		int32 &v = CoopScriptVar(raceVars[i]);
		int32 t = v;
		v = race.other[i];
		race.other[i] = t;
	}
}

static void
RaceEnd(void)
{
	if(race.turn == 2) RaceSwap();
	if(race.on){
		CRadar::ClearBlip(race.other[7]);
		CRadar::ClearBlip(race.other[8]);
	}
	memset(&race, 0, sizeof(race));
	race.turn = 1;
}

static bool
RacePos(int who, CVector *pos)
{
	CVehicle *v = who == 2 ? GuestDrives() : HostDrives();
	if(v) *pos = v->GetPosition();
	return v != nil;
}

// who's place, 0 first: the racers and the other player with more checkpoints, or as many and nearer to this one's next
static int
RacePlace(int who)
{
	CVector me, to(*(float*)&CoopScriptVar(2274), *(float*)&CoopScriptVar(2275), 0.0f), p;
	int mine = CoopScriptVar(2356), place = 0;
	if(!RacePos(who, &me)) me = who == 2 && host.sensor ? host.sensor->GetPosition() : FindPlayerCoors();
	float d = (me - to).Magnitude2D();
	for(int i = 0; i < 3; i++){
		CVehicle *v = CPools::GetVehiclePool()->GetAt(CoopScriptVar(2345 + i));
		int n = CoopScriptVar(2357 + i);
		if(v && v->GetStatus() != STATUS_WRECKED && (n != mine ? n > mine : (v->GetPosition() - to).Magnitude2D() < d)) place++;
	}
	if(RacePos(3 - who, &p) && (race.other[0] != mine ? race.other[0] > mine : (p - to).Magnitude2D() < d)) place++;
	return place;
}

// the grid slot who's car stands stopped in: 1 the script's marker, 2 the second one beside it (the racers stand 5 m apart on its other side), 0 neither
static int
RaceSlot(int who)
{
	CVector p;
	if(!RacePos(who, &p) || (who == 2 ? GuestDrives() : HostDrives())->GetMoveSpeed().MagnitudeSqr() >= sq(0.02f)
		|| Abs(p.y + 858.688f) > 2.0f)
		return 0;
	return Abs(p.x - 1042.94f) <= 2.0f ? 1 : Abs(p.x - 1037.94f) <= 2.0f ? 2 : 0;
}

static void
RaceGuestLine(const wchar *text, uint32 time, uint16 flag)
{
	host.guestNow.text = text;
	host.guestNow.time = time;
	host.guestNow.flag = flag;
	host.guestNow.start = CTimer::GetTimeInMilliseconds();
}

static bool
RunRaceCommand(CRunningScript *s, const CommandStart &at, int32 cmd, int8 *r)
{
	int32 off = at.ip - SIZE_MAIN_SCRIPT;
	if(off == RACE_CLEANUP){
		RaceEnd();
		return false;
	}
	if(off == RACE_START){	// a marker each: the script's and a second one, a player's car stopped in both
		*r = RunPlayerCheck(s, at);
		CTheScripts::HighlightImportantArea((uintptr)s + at.ip + 1, 1035.94f, -860.688f, 1039.94f, -856.688f, 13.75f);
		int a = RaceSlot(1), b = RaceSlot(2);
		if(!s->m_bCondResult && !(a && b && a != b)){
			s->m_bCondResult = true;
			if((int32)(NowMs() - race.saidAt) > 3000 || !race.saidAt){
				race.saidAt = NowMs();
				CCoop::textFor = 0;
				CMessages::AddMessageJumpQ(TheText.Get("CO_RACE"), 3500, 1);
				printf("[COOP] race: the start waits for a player in each marker (host in %d, guest in %d)\n", a, b);
			}
		}
		return true;
	}
	bool in = (off >= RACE_BLIPS && off < RACE_BLIPSEND) || (off >= RACE_TURN && off < RACE_TURNEND);
	if(race.turn == 2 && !in){	// the guest's turn is over (or it won: the pass is run with the host's variables back)
		RaceSwap();
		race.turn = 1;
		return false;
	}
	if(off == RACE_BLIPSEND || off == RACE_TURNEND){	// the host's turn is over: the same again as the guest
		if(!race.on){	// (linked mid-race: the guest starts at the first checkpoint, its blips come with its first one)
			race.on = true;
			race.other[0] = 0;
			for(int i = 0; i < 6; i++) race.other[1 + i] = CoopScriptVar(2289 + i);
			race.other[7] = race.other[8] = -1;
		}
		RaceSwap();
		race.turn = 2;
		s->m_nIp = SIZE_MAIN_SCRIPT + (off == RACE_BLIPSEND ? RACE_BLIPS : RACE_TURN);
		*r = 0;
		return true;
	}
	if(!in) return false;
	if(off == RACE_PLACE){
		int place = RacePlace(race.turn);
		CoopScriptVar(2363) = place;
		if(place == 4){
			if(race.turn == 2) RaceGuestLine(TheText.Get("CO_5TH"), 100, 1);
			else{
				CCoop::textFor = 1;
				CMessages::AddMessageJumpQ(TheText.Get("CO_5TH"), 100, 1);
			}
		}
	}
	host.drawOwner = CCoop::textFor = race.turn;
	if(cmd == COMMAND_PRINT_NOW && race.turn == 2){	// the guest's place: the text slot keeps the host's
		tMessage keep = CMessages::BriefMessages[0];
		*r = s->ProcessOneCommandInner();
		tMessage &m = CMessages::BriefMessages[0];
		RaceGuestLine(m.m_pText, m.m_nTime, m.m_nFlag);
		m = keep;
		host.drawOwner = 0;
		return true;
	}
	if(off == RACE_LOCATE && race.turn == 2){	// the guest's checkpoint: the guest's car alone
		bool swapped = CCoop::SensorSwap(true);
		*r = s->ProcessOneCommandInner();
		if(swapped) CCoop::SensorSwap(false); else s->m_bCondResult = false;
		if(s->m_bCondResult) printf("[COOP] race: the guest passed its checkpoint %d\n", CoopScriptVar(2356) + 1);
	}else{
		*r = s->ProcessOneCommandInner();	// (the locate too: the host's car alone)
		if(off == RACE_LOCATE && s->m_bCondResult) printf("[COOP] race: the host passed its checkpoint %d\n", CoopScriptVar(2356) + 1);
	}
	host.drawOwner = 0;
	return true;
}

// Bling-Bling Scramble (YD1, mission 63) with two racers. The start waits for both players stopped in the start box in cars of their own.
// The one checkpoint is taken by the host, the guest or a racer; each player has its own count (the guest's is in $3503 while its point is
// counted and said, to the guest alone). The result is the better player's: one of them must beat every racer.
enum { BLING_START = 785, BLING_LOCATE = 4835, BLING_POINT = 6072, BLING_POINTEND = 6117, BLING_RESULT = 5074 };
static struct { int32 guest; bool guestTurn; uint32 saidAt; } bling;

static void
BlingSwap(void)
{
	int32 &v = CoopScriptVar(3503);
	int32 t = v;
	v = bling.guest;
	bling.guest = t;
}
static bool
BlingAtStart(CVehicle *v)
{
	return v && v->GetMoveSpeed().MagnitudeSqr() < sq(0.02f) && Abs(v->GetPosition().x - 50.0f) <= 5.0f
		&& Abs(v->GetPosition().y - 70.0f) <= 5.0f;
}

static bool
RunBlingCommand(CRunningScript *s, const CommandStart &at, int8 *r)
{
	int32 off = at.ip - SIZE_MAIN_SCRIPT;
	if(off == BLING_START){
		bool a = BlingAtStart(HostDrives()), b = BlingAtStart(GuestDrives());
		*r = s->ProcessOneCommandInner();
		s->m_bCondResult = a && b;
		if(a != b && ((int32)(NowMs() - bling.saidAt) > 3000 || !bling.saidAt)){
			bling.saidAt = NowMs();
			CCoop::textFor = 0;
			CMessages::AddMessageJumpQ(TheText.Get("CO_RACE1"), 3500, 1);
			printf("[COOP] race: the start waits for both players in the marker (host %d, guest %d)\n", a, b);
		}
		return true;
	}
	if(off == BLING_LOCATE){	// the host's car alone, then the guest's
		host.drawOwner = 1;
		*r = s->ProcessOneCommandInner();
		host.drawOwner = 0;
		CVehicle *g = GuestDrives();
		if(s->m_bCondResult) printf("[COOP] race: the host took checkpoint %d, its %d\n", CoopScriptVar(3508) + 1, CoopScriptVar(3503) + 1);
		else if(g && Abs(g->GetPosition().x - *(float*)&CoopScriptVar(3472)) <= 6.0f
			&& Abs(g->GetPosition().y - *(float*)&CoopScriptVar(3473)) <= 6.0f){
			s->m_bCondResult = true;
			BlingSwap();
			bling.guestTurn = true;
			printf("[COOP] race: the guest took checkpoint %d, its %d\n", CoopScriptVar(3508) + 1, CoopScriptVar(3503) + 1);
		}
		return true;
	}
	if(off >= BLING_POINT && off < BLING_POINTEND){	// the point and its text: the taker's
		CCoop::textFor = bling.guestTurn ? 2 : 1;
		*r = s->ProcessOneCommandInner();
		return true;
	}
	if(off == BLING_POINTEND && bling.guestTurn){
		BlingSwap();
		bling.guestTurn = false;
	}
	if(off == BLING_RESULT){
		printf("[COOP] race: the host took %d checkpoints, the guest %d\n", CoopScriptVar(3503), bling.guest);
		if(bling.guest > CoopScriptVar(3503)) BlingSwap();
	}
	return false;
}

static int8 raceMission;
// III's odd jobs are side missions (7-14) or plain missions; the two races run their own way for two (and every launch drops a race's
// leftovers)
bool
GameOddJob(int n)
{
	RaceEnd();
	memset(&bling, 0, sizeof(bling));
	raceMission = n;
	return (n == 40 || n == 63) && GameScriptKnown();
}
bool
GameOddJobCommand(CRunningScript *s, const CommandStart &at, int32 cmd, int8 *r)
{
	return raceMission == 63 ? RunBlingCommand(s, at, r) : RunRaceCommand(s, at, cmd, r);
}
// III's two Ammu-Nations (I_AMMU in Portland, C_AMMU in Staunton): walking into the shop's area fades out, makes the keeper, puts the
// player inside on a fixed camera and gives the controls back while it buys (the guns are pickups); leaving the area fades out again and
// puts it outside. $819 / $820 is 1 for the whole visit. Linked, the guest walking in would move the host into the shop and take the host's
// camera: the visit is the guest's alone (RunShopCommand)
static int
ShopVisitVar(CRunningScript *s)
{
	if(!GameScriptKnown()) return -1;
	return strcmp(s->m_abScriptName, "i_ammu") == 0 ? 819 : strcmp(s->m_abScriptName, "c_ammu") == 0 ? 820 : -1;
}
bool
GameShopScript(CRunningScript *s, int16 *charVar)
{
	*charVar = -1;
	return ShopVisitVar(s) >= 0;
}
bool
GameShopEntry(CRunningScript *s, int32 cmd)
{
	int v = ShopVisitVar(s);
	return cmd == COMMAND_IS_PLAYER_IN_AREA_3D && v >= 0 && CoopScriptVar(v) == 0;
}
// per shop: 0 none, 1 the guest's controls held (walked in), 2 its visit variable set (the guest walks the shop); back to 0 when it is
// cleared
static int8 shopVisitStage[2];
bool
GameShopVisitOn(CRunningScript *s)
{
	int v = ShopVisitVar(s);
	if(v < 0) return false;
	int8 &st = shopVisitStage[v - 819];
	if(CCoop::guestOnlyHold){
		if(!st) st = 1;
		return true;
	}
	if(!st) return false;
	if(CoopScriptVar(v) == 1) st = 2;
	// put outside again: the visit is over
	else if(st == 2){
		st = 0;
		return false;
	}
	return true;	// (between the controls given back and the variable set: still the visit)
}
void GameShopCommand(CRunningScript *s, bool begin){}
void GameShopReset(void){ shopVisitStage[0] = shopVisitStage[1] = 0; }

bool
GameSideCommand(CRunningScript *s, const CommandStart &at, int32 cmd, int8 *r)
{
	if(host.sideNum != 11) return false;
	*r = RunParamedicCommand(s, at, cmd);
	return true;
}

bool CCoop::SideFareCentre(CVector *pos){ return host.inSide && host.sideNum == 14; }
// the off-road missions (7-10: Patriot Playground, A Ride in the Park, Gripped!, Multistorey Mayhem) collect every checkpoint with
// LOCATE_PLAYER_IN_CAR_3D: one the owner did not reach counts for the partner in a car too. The paramedic shares its patients instead
// (RunParamedicCommand), the taxi runs a second job
bool
CCoop::SideTryPartner(int cmd)
{
	return host.sideNum >= 7 && host.sideNum <= 10 && cmd == COMMAND_LOCATE_PLAYER_IN_CAR_3D && GuestCheckFailed() && IsHostLinked() && host.sensor
		&& !remote.guestDead;
}
// the job stays the owner's
void
CCoop::SideSwitchOwner(void)
{
	printf("[COOP] side mission %d: a checkpoint taken by the %s, not its owner\n", host.sideNum, host.sideOwnerGuest ? "host" : "guest");
}
bool CCoop::DoorScript(void){ return false; }	// no interiors

// the extra taxi destinations, 20 an island (TaxiDestination in coop_standin.cpp): drop-off boxes 20 x 6 m in the kerb lane
static const TaxiDest taxiDests[COOP_TAXI_REGIONS][COOP_TAXI_EXTRAS] = {
	{	// island 1
		{ 1192.5f, -577.0f, 17.8f, 21.4f, 3.0f, 10.0f, "Sweeney General Hospital", "in Portland View" },
		{ 1130.3f, -668.8f, 12.8f, 16.4f, 3.0f, 10.0f, "The Police Station", "in Portland View" },
		{ 850.8f, -449.3f, 12.8f, 16.4f, 10.0f, 3.0f, "Luigi's Sex Club 7", "in Red Light District" },
		{ 1085.7f, -120.3f, 5.5f, 11.4f, 10.0f, 3.0f, "The Fire Station", "in Saint Mark's" },
		{ 925.8f, -343.3f, 7.8f, 11.4f, 10.0f, 3.0f, "Pay 'n' Spray", "in Red Light District" },
		{ 1047.3f, -48.8f, 4.5f, 9.6f, 3.0f, 10.0f, "Head Radio", "in Harwood" },
		{ 1426.8f, -180.2f, 48.5f, 52.1f, 6.0f, 3.0f, "Salvatore's Mansion", "in Portland Beach" },
		{ 1208.1f, -833.5f, 12.7f, 16.3f, 7.0f, 7.0f, "Bitch'n' Dog Food Factory", "in Trenton" },
		{ 1302.1f, -1045.3f, 12.6f, 18.2f, 7.0f, 7.0f, "The Bus Depot", "in Trenton" },
		{ 1174.4f, -1055.2f, 12.6f, 16.3f, 10.0f, 3.0f, "The Sawmill", "in Trenton" },
		{ 1158.6f, -882.9f, 12.8f, 16.4f, 7.0f, 7.0f, "Joey's Garage", "in Trenton" },
		{ 1236.2f, -762.7f, 12.8f, 16.6f, 7.0f, 7.0f, "The Taxi Garage", "in Trenton" },
		{ 870.8f, -565.8f, 12.8f, 16.4f, 10.0f, 3.0f, "The Fish Market", "in Chinatown" },
		{ 940.8f, -823.4f, 12.8f, 16.4f, 10.0f, 3.0f, "The Basketball Court", "in Chinatown" },
		{ 1130.3f, -71.3f, 5.3f, 8.9f, 3.0f, 10.0f, "The Petrol Station", "in Harwood" },
		{ 1054.3f, -268.8f, 4.5f, 9.6f, 3.0f, 10.0f, "The Hepburn Heights Projects", "in Hepburn Heights" },
		{ 1224.5f, -1104.0f, 9.7f, 13.3f, 10.0f, 3.0f, "The Warehouses", "in Atlantic Quays" },
		{ 1103.6f, 0.1f, 2.3f, 7.3f, 10.0f, 3.0f, "The Harwood Junkyard", "in Harwood" },
		{ 1509.6f, -817.4f, 9.8f, 13.3f, 10.0f, 3.0f, "The Shipyard", "in Portland Harbor" },
		{ 1032.2f, -1051.9f, 12.6f, 16.2f, 7.0f, 7.0f, "The Fish Factory", "in Callahan Point" },
	},
	{	// island 2
		{ 196.8f, 75.6f, 14.0f, 17.6f, 10.0f, 3.0f, "Carson General Hospital", "in Rockford" },
		{ 311.5f, -1126.5f, 24.0f, 27.6f, 3.0f, 10.0f, "The Police Headquarters", "in Torrington" },
		{ -63.2f, -410.9f, 14.0f, 17.6f, 10.0f, 3.0f, "The Fire Station", "in Aspatria" },
		{ 217.7f, -771.9f, 24.0f, 27.6f, 7.0f, 7.0f, "The City Hall", "in Newport" },
		{ 111.8f, -1466.9f, 24.0f, 27.6f, 10.0f, 3.0f, "The Courthouse", "in Bedford Point" },
		{ -119.9f, -1153.0f, 24.0f, 27.6f, 3.0f, 10.0f, "The Opera House", "in Bedford Point" },
		{ -12.7f, -1250.0f, 24.0f, 27.6f, 7.0f, 7.0f, "The Art Gallery", "in Bedford Point" },
		{ 182.2f, -1256.4f, 24.0f, 27.6f, 3.0f, 10.0f, "The Boutique", "in Bedford Point" },
		{ 152.9f, 205.0f, 9.5f, 13.0f, 7.0f, 7.0f, "Phil's Army Surplus", "in Rockford" },
		{ 268.7f, -1591.5f, 24.0f, 27.6f, 10.0f, 3.0f, "The Morning Star Building", "in Torrington" },
		{ 402.5f, -586.4f, 24.0f, 27.6f, 3.0f, 10.0f, "The Bomb Shop", "in Newport" },
		{ 371.8f, -704.4f, 24.0f, 27.6f, 10.0f, 3.0f, "AmmuNation", "in Newport" },
		{ 259.8f, -536.4f, 24.0f, 27.6f, 3.0f, 10.0f, "The Multi-storey Car Park", "in Newport" },
		{ -33.3f, -806.1f, 24.0f, 27.7f, 10.0f, 3.0f, "The Park Hotel", "in Belleville Park" },
		{ -95.2f, -491.4f, 14.0f, 17.6f, 3.0f, 10.0f, "The Corner Store", "in Belleville Park" },
		{ 13.5f, -537.9f, 17.6f, 22.6f, 10.0f, 3.0f, "Adam's Diner", "in Belleville Park" },
		{ 438.3f, -126.9f, 19.1f, 22.6f, 10.0f, 3.0f, "The Old Tenements", "in Fort Staunton" },
		{ 431.1f, -836.4f, 24.0f, 27.6f, 3.0f, 10.0f, "The Newport Docks", "in Newport" },
		{ 191.8f, -1603.4f, 24.0f, 27.6f, 10.0f, 3.0f, "The Subway Station", "in Bedford Point" },
		{ 141.9f, -1358.1f, 24.0f, 27.6f, 3.0f, 10.0f, "The Empire Building", "in Bedford Point" },
	},
	{	// island 3
		{ -1273.8f, -24.0f, 58.4f, 63.3f, 3.0f, 10.0f, "The Police Station", "in Pike Creek" },
		{ -1092.5f, 89.4f, 47.8f, 54.5f, 10.0f, 3.0f, "8-Ball's Bomb Shop", "in Cochrane Dam" },
		{ -1145.0f, 16.9f, 56.7f, 60.3f, 10.0f, 3.0f, "Pay 'n' Spray", "in Pike Creek" },
		{ -1166.8f, 397.8f, 21.6f, 25.1f, 7.0f, 7.0f, "The Pump House", "in Cochrane Dam" },
		{ -390.4f, 352.3f, 86.4f, 91.2f, 10.0f, 3.0f, "The Colombian Mansion", "in Cedar Grove" },
		{ -730.0f, 235.4f, 48.4f, 53.6f, 10.0f, 3.0f, "The Cliffside Houses", "in Cedar Grove" },
		{ -730.0f, 165.4f, 26.7f, 30.6f, 10.0f, 3.0f, "The Scenic Car Park", "in Cedar Grove" },
		{ -831.1f, -431.5f, 9.1f, 13.6f, 10.0f, 3.0f, "The Airport Car Park", "at Francis Intl. Airport" },
		{ -992.5f, -422.1f, 9.1f, 12.6f, 10.0f, 3.0f, "The Control Tower", "at Francis Intl. Airport" },
		{ -1257.6f, -551.6f, 9.1f, 12.6f, 10.0f, 3.0f, "The Cargo Hangars", "at Francis Intl. Airport" },
		{ -1581.9f, -897.9f, 9.1f, 12.6f, 3.0f, 10.0f, "The Police Helipad", "at Francis Intl. Airport" },
		{ -694.1f, -726.1f, 6.7f, 10.3f, 3.0f, 10.0f, "The Subway Station", "at Francis Intl. Airport" },
		{ -470.0f, -88.1f, 1.7f, 5.3f, 10.0f, 3.0f, "The Projects Garages", "in Wichita Gardens" },
		{ -1015.0f, -132.2f, 35.1f, 41.9f, 10.0f, 3.0f, "The Pike Creek Warehouses", "in Pike Creek" },
		{ -1260.4f, 72.4f, 65.9f, 70.3f, 3.0f, 10.0f, "The Fuel Depot", "in Pike Creek" },
		{ -1119.3f, 442.8f, 21.6f, 25.1f, 7.0f, 7.0f, "The Dam", "in Cochrane Dam" },
		{ -471.8f, 8.4f, 1.8f, 8.4f, 7.0f, 7.0f, "The Projects Car Park", "in Wichita Gardens" },
		{ -370.2f, 235.4f, 58.4f, 63.6f, 10.0f, 3.0f, "The Security Gate", "in Cedar Grove" },
		{ -676.1f, -136.7f, 1.7f, 6.4f, 7.0f, 7.0f, "The Broken Bridge", "in Wichita Gardens" },
		{ -1361.3f, -796.5f, 9.1f, 12.6f, 3.0f, 10.0f, "The Heliport", "at Francis Intl. Airport" },
	},
};
static const float taxiVanillaCentre[26][2] = {	// the vanilla boxes' centres (FARE1-26), to keep two jobs off the same one
	{ 925.0f, -459.3f },
	{ 1278.4f, -622.0f },
	{ 1002.1f, -876.9f },
	{ 859.3f, -996.3f },
	{ 1061.6f, -401.5f },
	{ 1215.5f, -115.0f },
	{ 916.2f, -410.1f },
	{ 1340.2f, -454.4f },
	{ 1480.1f, -676.8f },
	{ 1041.5f, -654.0f },
	{ 444.6f, -197.4f },
	{ -19.3f, -274.2f },
	{ 25.5f, -1131.3f },
	{ 418.4f, -1396.0f },
	{ 175.2f, -218.3f },
	{ 187.3f, -621.3f },
	{ 321.2f, -1007.0f },
	{ 251.4f, -1188.4f },
	{ 31.4f, -1072.8f },
	{ 33.1f, -770.7f },
	{ -748.2f, -607.9f }, { -1106.1f, 519.8f }, { -1111.6f, 159.5f }, { -1256.6f, -142.5f }, { -225.1f, 317.0f }, { -677.8f, 91.8f } };
void
GameSwapStoredCar(int32 &handle, bool &wasTraffic)
{
	int32 &index = *(int32 *)ADDR_CTheScripts_StoreVehicleIndex;
	bool &random = *(bool *)ADDR_CTheScripts_StoreVehicleWasRandom;
	int32 h = index;
	bool was = random;
	index = handle;
	random = wasTraffic;
	handle = h;
	wasTraffic = was;
}
int32 GameGuestCounter(uint32 off, int32 value){ return value; }	// no job counts for each player alone
void GameTextsSwapped(void){}	// a text's owner is noted as it is added (iii/hooks.cpp MsgAddHook), not by comparing the queues
bool GameTaxiDestOpen(int region, int k){ return true; }	// a region is an island, and the script draws from the player's own
const TaxiDest &GameTaxiDest(int region, int k){ return taxiDests[region][k]; }
// 1-10 / 11-20 / 21-26 into $398, an island each
int
GameTaxiRegion(int lo, int hi)
{
	if(!GameScriptKnown()) return -1;
	return lo == 1 && hi == 11 ? 0 : lo == 11 && hi == 21 ? 1 : lo == 21 && hi == 27 ? 2 : -1;
}
const float *GameTaxiVanilla(int region, int lo, int r){ return taxiVanillaCentre[lo - 1 + r]; }
void
GameTaxiSetArea(const TaxiDest &d)	// the box $1461-$1466: x1 y1 z1 x2 y2 z2
{
	float v[6] = { d.x - d.hx, d.y - d.hy, d.zlo, d.x + d.hx, d.y + d.hy, d.zhi };
	for(int k = 0; k < 6; k++) memcpy(CTheScripts::GetPointerToScriptVariable((1461 + k)*4), &v[k], 4);
}
void
CCoop::TaxiDropArea(float *box)	// the drop-off box the taxi job set
{
	for(int k = 0; k < 6; k++) memcpy(&box[k], CTheScripts::GetPointerToScriptVariable((1461 + k)*4), 4);
}

// The car park script (C_CARP, Staunton's multistorey) asks "the player" in and out of the car park; asked of either player, the positive
// checks passed for a guest there and the NOT check for a host elsewhere: it would fill the car park and clear it again
// every pass (its cars changing every second) and set the car density to 0 (no traffic, the whole world's: the host's streets too). Here
// every player check asks the player nearer the car park alone; with the guest the car park's player, its density change is not made.
bool
GameOnePlayerCommand(CRunningScript *s, const CommandStart &at, int32 cmd, int8 *r)
{
	// another main.scm: its side jobs run with the host as the player only, so the guest's car starts none (a job the guest started would
	// find the host in no such car and fail at once, again and again)
	if(!GameScriptKnown()){
		if(cmd != COMMAND_IS_PLAYER_IN_MODEL) return false;
		*r = s->ProcessOneCommandInner();
		return true;
	}
	if(strcmp(s->m_abScriptName, "c_carp") != 0) return false;	// (SCRIPT_NAME is kept in lower case)
	CVector g, c(300.0f, -545.0f, 30.0f);
	if(!host.sensor || !GuestWorldPos(&g)) return false;
	bool asGuest = (g - c).Magnitude2D() < (FindPlayerCoors() - c).Magnitude2D();
	if(cmd == COMMAND_SET_CAR_DENSITY_MULTIPLIER && asGuest){
		float was = CCarCtrl::CarDensityMultiplier;
		*r = s->ProcessOneCommandInner();
		// always on
		if(CCarCtrl::CarDensityMultiplier != was){
			static uint32 said;
			if(CoopEvery(said, 10000)){
				printf("[COOP] C_CARP: car density %.1f not set, the guest is the car park's player\n", CCarCtrl::CarDensityMultiplier);
			}
		}
		CCarCtrl::CarDensityMultiplier = was;
		return true;
	}
	if(!IsPlayerCheckCommand(cmd)) return false;
	if(asGuest && !CCoop::SensorSwap(true)) return false;
	CCoop::CompareBegin();
	*r = s->ProcessOneCommandInner();	// the nearer player's alone: no retry as the other
	if(asGuest) CCoop::SensorSwap(false);
	if(CCoop::GuestCheckPassed()) CCoop::ScriptPlayer(s, asGuest ? 1 : 0);
	return true;
}
