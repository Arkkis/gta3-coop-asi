// GTA III's rows of the shared test tables and all of its test code: cooptest_hooks.cpp includes this, so III's cooptest_game.inc is
// compiled in that object (its contract functions, coop_contract.h, are extern; III keeps the file as it was).
#pragma once
namespace CoopTest {
#include "cooptest_game.inc"
}	// namespace CoopTest
