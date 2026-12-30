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

// For the sheet over the palm (gesture_sheet.cpp): the gestures that the game
// asks for in a fight. special gets the gesture of the special move, and
// seeds and gestures the miracles that your Creature has learned, each
// gesture one time. The count of the miracles, or -1 with no fight mode.
int FightViewGestures(int* special, int seeds[], int gestures[], int most);

// For the spell book in a fight (spell_book.cpp): the fight mode is on and
// your Creature has a foe. *full: its queue of moves has no room.
bool FightViewOwnFight(bool* full);
// The game's own test of a gesture of a fight: a ray from the body of your
// Creature to the body of the other one hits its mesh.
bool FightViewLineFree();
