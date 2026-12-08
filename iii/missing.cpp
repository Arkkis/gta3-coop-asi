// missing.cpp -- what the shared co-op files call and this tree has not built yet: engine functions the co-op code needs that
// the original exe has none of and exe functions whose address is not in the tables yet. Each says so once in the log
// and does nothing. A line leaves this file when the real thing exists; an empty file is the goal.
#include "engine.h"
#include "../core/src/game.h"
#include "coop_missing.inc"
// engine additions the shared files call; none is in the exe
bool gbFastTime;	// own: the exe's (0x95CDBB) is another variable, so the fast-time cheat does not carry over to the other player
