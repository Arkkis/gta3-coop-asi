// GTA III's part of coop_npclist.cpp, included at its end (it sees that file's statics; prototypes in its prototype block)

// a mirror ped riding a train on the host rides this game's copy of the nearest carriage (trains run on the shared clock, so it is there); true: placed
static bool
GameMirrorPedRide(MirrorPed *m, const NpcPed &np, CPed *ped, const CVector &pos)
{
	if(!(np.flags & NPF_RIDER)) return false;
	CVehicle *in = ped->bInVehicle && ped->m_pMyVehicle && ped->m_pMyVehicle->IsTrain() ? ped->m_pMyVehicle : nil;
	CVehicle *best = nil;
	float bd = 40.0f;
	CPool<CVehicle,CAutomobile> *vp = CPools::GetVehiclePool();
	for(int k = 0; k < vp->GetSize(); k++){
		CVehicle *v = vp->GetSlot(k);
		if(v && v->IsTrain() && (v->GetPosition() - pos).Magnitude() < bd){
			bd = (v->GetPosition() - pos).Magnitude();
			best = v;
		}
	}
	if(best && in != best){
		if(ped->bInVehicle && ped->m_pMyVehicle) SeatRemove(ped->m_pMyVehicle, ped);
		CVector door;
		ped->GetNearestTrainPedPosition(best, door);
		CWorld::Remove(ped);
		ped->SetPosition(door);
		CWorld::Add(ped);
		ped->m_pVehicleAnim = nil;
		ped->m_pMyVehicle = best;
		ped->m_pMyVehicle->RegisterReference((CEntity**)&ped->m_pMyVehicle);
		ped->bInVehicle = true;
		ped->SetPedState(PED_DRIVING);
		ped->bUsesCollision = false;
		ped->SetMoveState(PEDMOVE_STILL);
		((CTrain*)best)->AddPassenger(ped);
		if(TestEnv("COOP_TRAINLOG") || coopAudit)
			printf("[COOP] mirror ped %d rides train %d (%.1f m from the host's position)\n", m->id, vp->GetIndex(best), bd);
	}
	if(ped->bInVehicle && ped->m_pMyVehicle && ped->m_pMyVehicle->IsTrain()){
		if(ped->m_pVehicleAnim) ped->m_pVehicleAnim = nil;
		if(!ped->m_movingListNode) ped->SetPedPositionInTrain();
		ApplyPedAnims(m, np);
		return true;
	}
	return false;
}
