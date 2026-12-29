// A fight of Creatures: what the other files need of fight_view.cpp. See
// docs/creature.md, "A fight of Creatures".

#pragma once

#include <stdint.h>

#include "fight_math.h"

struct FarDraw;

// The fight mode of the player's camera mode is on.
bool FightModeOn();
// And the presses of the grip and the trigger are the fight's from a distance
// (fight_far=1).
bool FightTakesPress();
// The God view is the player's in a fight (fight_move=1).
bool FightMoves();

// The target of the aim, once a frame after the first eye pass.
void FightViewSelect();
bool FightViewHasTarget();
// Put the target in the pick record. False with no target.
bool FightViewKeepRecord();
bool FightViewHalo(FarDraw* out);
// The rays of a press on the target. The count, 0 when object is not it.
int FightViewRays(const void* object,
                  float origins[fight_math::kPressRays][3],
                  float directions[fight_math::kPressRays][3]);
void FightViewRayResult(int hit);
