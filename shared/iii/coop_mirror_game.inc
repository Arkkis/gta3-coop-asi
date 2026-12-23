// GTA III's part of coop_mirror.cpp, included by coop_mirror_game.cpp

// RC cars, one per player (RC Toyz' four missions RC1..RC4, Toyminator HOOD2). The host's script gives the host an RC Bandit
// (GIVE_REMOTE_CONTROLLED_CAR_TO_PLAYER -> CRemote::GivePlayerRemoteControlledCar -> RcGive): the host makes a second one 4 m beside it and tells
// the guest (CutEvent 80), which takes it as its own: owned (RequestOwnVeh), STATUS_PLAYER_REMOTE, its own pad, its own fire button and wheel check
// (CAutomobile::ProcessControl). The host's copy is placed from the guest's state as any owned car; its blast reaches the host as the guest's
// explosion (OnExplosion) and its wreck through the owned car's flags, so what it blows up counts for the script (GET_NUM_OF_MODELS_KILLED_BY_PLAYER
// reads CDarkel::RegisteredKills, which every blown-up car adds to). The host's own RC car ending (its fire button, a wheel) leaves the guest's
// alone; the script's BLOW_UP_RC_BUGGY (RcTake, event 81) ends both. In RC1..RC4 the script hands the host a new one 2 s after each blast, with no
// limit: the guest gets a new one the same way (RcFrame). In Toyminator, which counts the host's five, the guest gets one with each of the host's;
// one given while it still drives its own waits until that is gone (rcOwed), so each player has five.
bool
CCoop::IsGuestRc(CVehicle *v)
{
	return isHost && host.game.rcRef && v && CPools::GetVehicleRef(v) == host.game.rcRef;
}

bool
CoopGuestRcAt(CVector *at)
{
	CVehicle *v = isHost && host.game.rcRef ? CPools::GetVehicle(host.game.rcRef) : nil;
	if(v) *at = v->GetPosition();
	return v != nil;
}

// III's RC ending only clears m_pRemoteVehicle (0x4A06C5) and never touches the car: a mirror goes as any other
bool
CoopRcEndHolds(CVehicle *v)
{
	return false;
}

// the running mission hands out RC cars without a limit (RC1..RC4); COOP_RCREGEN: a test says so
static bool
RcUnlimited(void)
{
	if(TestEnv("COOP_RCREGEN")) return true;
	if(!GameScriptKnown()) return false;
	for(CRunningScript *s = CTheScripts::pActiveScripts; s; s = s->GetNext()){
		const char *n = s->m_abScriptName;
		if(s->m_bMissionFlag && (n[0] == 'r' || n[0] == 'R') && (n[1] == 'c' || n[1] == 'C') && n[2] >= '1' && n[2] <= '4' && !n[3])
			return true;
	}
	return false;
}

static void
RcDropHost(const char *why)
{
	if(!host.game.rcRef) return;
	CVehicle *v = CPools::GetVehicle(host.game.rcRef);
	if(v) v->bRemoveFromWorld = true;
	printf("[COOP] RC car %d made for the guest: removed (%s)\n", host.game.rcRef, why);	// always on
	host.game.rcRef = 0;
	host.game.rcDropAt = 0;
	host.game.rcGoneAt = NowMs();
}

static void
RcMake(void)
{
	if(!CStreaming::HasModelLoaded(MI_RCBANDIT)) return;	// (the script holds it while it hands them out)
	CAutomobile *car = CRemote::MakeRemoteCar(host.game.rcX, host.game.rcY, host.game.rcZ, host.game.rcHeading, MI_RCBANDIT);
	car->SetStatus(STATUS_ABANDONED);
	host.game.rcRef = CPools::GetVehicleRef(car);
	host.game.rcMadeAt = NowMs();
	host.game.rcDropAt = 0;
	CCoop::CutEvent(CUT_RC_GIVEN, MI_RCBANDIT, host.game.rcRef);
	// always on
	printf("[COOP] RC car %d made for the guest at %.1f %.1f %.1f\n",
		host.game.rcRef, car->GetPosition().x, car->GetPosition().y, car->GetPosition().z);
}

void
CCoop::RcGive(CAutomobile *rc)
{
	if(!IsHostLinked()) return;
	CVehicle *van = FindPlayerVehicle();
	// 4 m to its right, or to its left when the host's van stands on the right (RC1 with the van by the script's camera: the guest's was
	// made against the van)
	float side = van && DotProduct(van->GetPosition() - rc->GetPosition(), rc->GetRight()) > 0.0f ? -4.0f : 4.0f;
	CVector p = rc->GetPosition() + rc->GetRight()*side;
	host.game.rcX = p.x;
	host.game.rcY = p.y;
	host.game.rcZ = p.z;
	host.game.rcHeading = rc->GetForward().Heading();
	host.game.rcSession = true;
	host.game.rcHostAt = NowMs();
	CVehicle *v = host.game.rcRef ? CPools::GetVehicle(host.game.rcRef) : nil;
	// the guest still drives its own: it gets this one when that is gone
	if(v && v->GetStatus() != STATUS_WRECKED && !host.game.rcDropAt){
		if(host.game.rcOwed < 255) host.game.rcOwed++;
		// always on
		printf("[COOP] the host has a new RC car: the guest still drives its own (%d), %d more to come\n",
			host.game.rcRef, host.game.rcOwed);
		return;
	}
	RcDropHost("a new one is made");
	RcMake();
}

// the script's BLOW_UP_RC_BUGGY (or the host left without an RC car for 5 s): no more RC cars, the guest's blows up on its game
void
CCoop::RcTake(bool blowUp)
{
	if(!isHost || (!host.game.rcRef && !host.game.rcSession)) return;
	host.game.rcSession = false;
	host.game.rcOwed = 0;
	CCoop::CutEvent(CUT_RC_ENDED, blowUp ? 1 : 0);
	if(host.game.rcRef && !host.game.rcDropAt) host.game.rcDropAt = NowMs() + 3000;	// (its wreck and blast come from the guest before that)
	printf("[COOP] the script's RC cars are over: the guest's goes too\n");	// always on
}

// (Vice City's workers with hammers: an owned car's damage is the guest's here as any)
void CCoop::GuestRcHit(CVehicle *v, CEntity *by, float damage){}
bool CCoop::GuestRcDead(CVehicle *v){ return false; }	// (no script here asks whether the RC car is dead)
// (no script here points the camera at the RC car: the engine does, on each game)
bool
CCoop::GuestRcCamera(CVehicle *target, int16 mode, int16 sw)
{
	return false;
}

// guest: my RC car is the mirror of the car the host made for me, owned and driven here
static void
RcGuestFrame(void)
{
	CPlayerInfo &pl = CWorld::Players[0];
	uint32 now = NowMs();
	CVehicle *rc = pl.m_pRemoteVehicle;
	if(guest.game.rcEnd){
		guest.game.rcEnd = 0;
		guest.game.rcId = 0;
		guest.game.rcOn = false;
		// always on
		if(rc && !pl.m_bInRemoteMode){
			printf("[COOP] the script's RC cars are over: mine blows up\n");
			pl.BlowUpRCBuggy();
		}
		return;
	}
	if(pl.m_bInRemoteMode) return;	// the engine's 2 s after an RC car (the fade, the camera back): the next one waits for it
	MirrorVeh *m = guest.game.rcId ? FindMirrorVehById(guest.game.rcId) : nil;
	if(!guest.game.rcOn){
		// always on (the host made a new one while I drove the last)
		if(rc){
			printf("[COOP] my RC car is no longer the host's: out of it\n");
			CRemote::TakeRemoteControlledCarFromPlayer();
			return;
		}
		if(!guest.game.rcId) return;
		if(!m || !m->veh){
			if((int32)(now - guest.game.rcSince) > 10000){
				printf("[COOP] RC car %d never came: no RC car for me\n", guest.game.rcId);
				guest.game.rcId = 0;
			}
			return;
		}
		if(m->veh->GetStatus() == STATUS_WRECKED || !m->veh->IsCar()){
			guest.game.rcId = 0;
			return;
		}
		if(!m->owned && !RequestOwnVeh(m)) return;
		CVehicle *v = m->veh;
		v->SetStatus(STATUS_PLAYER_REMOTE);
		v->bIsLocked = true;
		CRemote::PutPlayerInRemoteCar((CAutomobile*)v);
		guest.game.rcOn = true;
		printf("[COOP] my RC car: %d (model %d)\n", guest.game.rcId, v->GetModelIndex());	// always on
		return;
	}
	if(!rc || !m || m->veh != rc || !m->owned || rc->GetStatus() == STATUS_WRECKED){
		// always on
		printf("[COOP] my RC car %d is gone (%s)\n",
			guest.game.rcId,
			!rc ? "blown up" : !m || m->veh != rc ? "the host dropped it" : !m->owned ? "the host took it back" : "wrecked");
		if(rc) CRemote::TakeRemoteControlledCarFromPlayer();
		guest.game.rcId = 0;
		guest.game.rcOn = false;
		return;
	}
	rc->SetStatus(STATUS_PLAYER_REMOTE);
}

void
CCoop::RcFrame(void)
{
	if(!isHost){
		if(guest.guestActive) RcGuestFrame();
		return;
	}
	if(!host.game.rcRef && !host.game.rcSession) return;
	uint32 now = NowMs();
	if(!IsHostLinked()){
		RcDropHost("no guest");
		host.game.rcSession = false;
		host.game.rcOwed = 0;
		return;
	}
	CPlayerInfo &pl = CWorld::Players[0];
	if(pl.m_pRemoteVehicle || pl.m_bInRemoteMode) host.game.rcHostAt = now;
	// always on (a script that ended without BLOW_UP_RC_BUGGY)
	else if(host.game.rcSession && (int32)(now - host.game.rcHostAt) > 5000){
		printf("[COOP] the host has had no RC car for 5 s\n");
		RcTake(true);
	}
	if(host.game.rcRef){
		CVehicle *v = CPools::GetVehicle(host.game.rcRef);
		if(!v) RcDropHost("deleted");
		else if(host.game.rcDropAt && (int32)(now - host.game.rcDropAt) > 0)
			RcDropHost(v->GetStatus() == STATUS_WRECKED ? "blown up" : "the script's end");
		// blown up on the guest: the host's own is removed at once too
		else if(v->GetStatus() == STATUS_WRECKED && !host.game.rcDropAt) host.game.rcDropAt = now + 500;
		return;
	}
	// 2 s: the guest's own time between two (CPlayerInfo::Process)
	if(!host.game.rcSession || !haveRemote || GuestOutOfPlay() || (int32)(now - host.game.rcGoneAt) < 2300) return;
	if(RcUnlimited()) RcMake();
	else if(host.game.rcOwed){
		RcMake();
		if(host.game.rcRef) host.game.rcOwed--;
	}
}
