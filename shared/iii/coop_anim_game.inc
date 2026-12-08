// GTA III's part of coop_anim.cpp, included at its end (it sees that file's statics; prototypes in its prototype block)

static int GameWeaponAnimGroup(int weapon){ return -1; }	// (III's weapon anims are standard ones)
static int GameAssocGroup(CAnimBlendAssociation *a){ return ASSOCGRP_STD; }
static bool GameGroupHasAnim(int group, int id){ return false; }
static int GameSceneAnimGroup(int id){ return -1; }
