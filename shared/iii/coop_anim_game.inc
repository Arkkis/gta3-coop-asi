// GTA III's part of coop_anim.cpp, included by coop_anim_game.cpp

int GameWeaponAnimGroup(int weapon){ return -1; }	// (III's weapon anims are standard ones)
int GameAssocGroup(CAnimBlendAssociation *a){ return ASSOCGRP_STD; }
bool GameGroupHasAnim(int group, int id){ return false; }
int GameSceneAnimGroup(int id){ return -1; }
