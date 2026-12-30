// A FIGHT OF CREATURES (docs/creature.md, "A fight of Creatures").
// main.cpp includes this file after Check and Near, just before main.
#pragma once

#include "../../src/mod/fight_math.h"

namespace fight_checks {

inline float Length(const float v[3]) {
  return sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
}

inline void FightChecks() {
  using namespace fight_math;
  printf("\nA fight of Creatures\n");

  // A body as in the fight of the log: a radius of 1.2 units and a height of
  // 4.2 units, at 19.8 units a meter.
  const float base[3] = {100.0f, 0.0f, 200.0f};
  const float height = 4.2f, radius = 1.2f;
  const float camera[3] = {100.0f, 10.0f, 190.0f};
  float origin[3], direction[3];

  // THE RAY OF A PRESS (fight_grip=1).
  {
    // The Hand 3 units to the side of the axis, at the middle of the body.
    const float hand[3] = {103.0f, 2.0f, 200.0f};
    const bool ok = BodyRay(base, height, radius, hand, camera, origin,
                            direction);
    Check(ok, "a Hand at the side of the body gives a ray", ok ? 1 : 0, 1);
    Near("the ray starts at the Hand's point, x", origin[0], 103.0, 1e-4);
    Near("and y", origin[1], 2.0, 1e-4);
    Near("it goes straight to the axis, x", direction[0], -1.0, 1e-5);
    Near("with no part up or down", direction[1], 0.0, 1e-5);
    Near("the direction has the length 1, as the game gives",
         Length(direction), 1.0, 1e-5);
    // The ray meets the side of the body at the height of the Hand. That
    // place is the place of the body that is nearest to the Hand.
    const float hit_x = origin[0] + direction[0] * (3.0f - radius);
    Near("it meets the body 1.8 units from the Hand, at the side", hit_x,
         101.2, 1e-4);
    Near("the Hand is at the middle part of the height (0.33 to 0.66)",
         BodyLevel(base, height, hand), 2.0 / 4.2, 1e-4);
  }
  {
    // The Hand low at the legs: the game makes a low attack from that place.
    const float hand[3] = {100.0f, 0.5f, 203.0f};
    BodyRay(base, height, radius, hand, camera, origin, direction);
    Near("a Hand at the legs: the ray stays at the height of the Hand",
         origin[1], 0.5, 1e-4);
    Check(BodyLevel(base, height, hand) < 0.33f,
          "and that height is the low part of the body",
          BodyLevel(base, height, hand), 0.33);
  }
  {
    // The Hand over the head: the ray goes down to the top of the axis.
    const float hand[3] = {100.5f, 7.0f, 200.0f};
    BodyRay(base, height, radius, hand, camera, origin, direction);
    Check(direction[1] < -0.9f,
          "a Hand over the head: the ray goes down to the top of the head",
          direction[1], -1.0);
    const float top[3] = {100.0f - origin[0], 4.2f - origin[1],
                          200.0f - origin[2]};
    const float to_top = Length(top);
    Near("and it starts at the Hand's point, past the radius of the body",
         to_top, sqrtf(0.25f + 2.8f * 2.8f), 1e-4);
  }
  {
    // The Hand's point in the body: the ray starts two radii from the axis,
    // on the side of the Hand, so that it starts outside the body.
    const float hand[3] = {100.3f, 3.0f, 200.0f};
    BodyRay(base, height, radius, hand, camera, origin, direction);
    Near("a Hand in the body: the ray starts two radii from the axis",
         origin[0], 100.0 + 2.0 * 1.2, 1e-4);
    Near("on the side of the Hand, and it goes to the axis", direction[0],
         -1.0, 1e-5);
  }
  {
    // The Hand's point on the axis: the ray comes from the side of the
    // camera.
    const float hand[3] = {100.0f, 2.0f, 200.0f};
    const bool ok = BodyRay(base, height, radius, hand, camera, origin,
                            direction);
    Check(ok, "a Hand on the axis gives a ray", ok ? 1 : 0, 1);
    Near("it goes across the body, away from the camera", direction[2], 1.0,
         1e-5);
    Near("from two radii in front of the axis", origin[2], 200.0 - 2.4,
         1e-4);
  }
  {
    const float hand[3] = {103.0f, 2.0f, 200.0f};
    const bool ok = BodyRay(base, 0.0f, radius, hand, camera, origin,
                            direction);
    Check(!ok, "a body with no height gives no ray: the game's ray stays",
          ok ? 1 : 0, 0);
  }

  // THE MARKS (fight_mark_depth=1).
  {
    // The camera at 0, the place of the mark 10 units away. The game draws
    // the mark at 5 units with the size 0.2.
    const float eye[3] = {0.0f, 0.0f, 0.0f};
    const float middle[3] = {0.0f, 0.0f, 5.0f};
    float place[3], size = 0.0f;
    const bool ok = MarkPlace(eye, middle, 0.2f, place, &size);
    Check(ok, "a mark of the game gives a place", ok ? 1 : 0, 1);
    Near("the mark goes back to its place, less one size of the mark (0.4)",
         place[2], 9.6, 1e-4);
    Near("its size is larger", size, 0.4 * 9.6 / 10.0, 1e-5);
    Near("so its size on the screen is the size that the game gives",
         size / place[2], 0.2 / 5.0, 1e-6);
  }
  {
    // A large mark: it never comes nearer to the camera than the game's
    // middle.
    const float eye[3] = {0.0f, 0.0f, 0.0f};
    const float middle[3] = {0.0f, 0.0f, 5.0f};
    float place[3], size = 0.0f;
    MarkPlace(eye, middle, 4.0f, place, &size);
    Near("a mark of size 4 at 10 units stays at the middle", place[2], 5.0,
         1e-4);
    Near("with the size of the game", size, 4.0, 1e-4);
  }
  {
    // A camera and a mark at a slant: the place stays on the line from the
    // camera to the mark.
    const float eye[3] = {1.0f, 2.0f, 3.0f};
    const float mark[3] = {11.0f, -3.0f, 23.0f};
    const float middle[3] = {6.0f, -0.5f, 13.0f};
    float place[3], size = 0.0f;
    MarkPlace(eye, middle, 0.25f, place, &size);
    const float a[3] = {mark[0] - eye[0], mark[1] - eye[1], mark[2] - eye[2]};
    const float b[3] = {place[0] - eye[0], place[1] - eye[1],
                        place[2] - eye[2]};
    const float cross[3] = {a[1] * b[2] - a[2] * b[1],
                            a[2] * b[0] - a[0] * b[2],
                            a[0] * b[1] - a[1] * b[0]};
    Near("a slant: the place is on the line from the camera to the mark",
         Length(cross), 0.0, 1e-3);
    const float gap[3] = {mark[0] - place[0], mark[1] - place[1],
                          mark[2] - place[2]};
    Near("one size of the mark (0.5) in front of the mark", Length(gap), 0.5,
         1e-4);
    Near("its size on the screen is the size that the game gives",
         size / Length(b), 0.25 / (0.5 * Length(a)), 1e-6);
  }
  {
    const float eye[3] = {4.0f, 5.0f, 6.0f};
    float place[3], size = 0.0f;
    const bool ok = MarkPlace(eye, eye, 0.2f, place, &size);
    Check(!ok, "a mark at the camera: the game's place stays", ok ? 1 : 0,
          0);
  }

  // THE PLACE OF THE SECOND CREATURE OF THE TEST FIGHT (fight_test).
  {
    const float eye[3] = {10.0f, 50.0f, 20.0f};
    const float creature[3] = {40.0f, 0.0f, 60.0f};
    float across[2];
    Across(eye, creature, across);
    Near("the second Creature is across the line from the camera",
         across[0] * 30.0f + across[1] * 40.0f, 0.0, 1e-4);
    Near("with a direction of the length 1",
         across[0] * across[0] + across[1] * across[1], 1.0, 1e-5);
    Across(creature, creature, across);
    Near("a camera straight over the Creature: along x", across[0], 1.0,
         1e-6);
  }

  // THE AIM FROM A DISTANCE (fight_far=1): the hand 100 units in front of the
  // body of the first checks, at the height 2.
  {
    const float hand[3] = {100.0f, 2.0f, 100.0f};
    const float ahead[3] = {0.0f, 0.0f, 1.0f};
    BodyAim aim[2];
    AimAtBody(hand, ahead, base, height, radius, &aim[0]);
    Near("a ray through the body is 0 degrees from it", aim[0].off_deg, 0.0,
         1e-5);
    Near("the nearest point of the axis has the height of the ray",
         aim[0].nearest[1], 2.0, height / 64.0 + 1e-4);
    // 5 degrees to the side: the radius of 1.2 at 100 units is 0.69 degrees.
    const float side[3] = {sinf(0.0872665f), 0.0f, cosf(0.0872665f)};
    AimAtBody(hand, side, base, height, radius, &aim[1]);
    Near("a ray 5 degrees to the side is 4.3 degrees from the body",
         aim[1].off_deg, 5.0 - 0.6876, 0.01);
    bool have[2] = {true, true};
    Check(PickFighter(have, aim, -1) == 0, "the aim takes the one in the ray",
          PickFighter(have, aim, -1), 0);
    have[0] = false;
    Check(PickFighter(have, aim, -1) == -1,
          "4.3 degrees off the body is no new target",
          PickFighter(have, aim, -1), -1);
    Check(PickFighter(have, aim, 1) == 1, "and it keeps the target of now",
          PickFighter(have, aim, 1), 1);
    // Two bodies in the ray: the one with its middle nearer to the ray wins.
    have[0] = true;
    aim[0].off_deg = aim[1].off_deg = 0.0f;
    aim[0].share = 0.8f;
    aim[1].share = 0.3f;
    Check(PickFighter(have, aim, -1) == 1,
          "two bodies in the ray: the one nearer to its middle wins",
          PickFighter(have, aim, -1), 1);
    aim[1].share = 0.6f;
    Check(PickFighter(have, aim, 0) == 0,
          "with a small difference the target stays",
          PickFighter(have, aim, 0), 0);
    float origins[kPressRays][3], directions[kPressRays][3];
    BodyAim at;
    AimAtBody(hand, ahead, base, height, radius, &at);
    const int rays = PressRays(hand, ahead, base, height, radius, at.nearest,
                               origins, directions);
    Check(rays == kPressRays, "a press from a distance has 14 rays", rays,
          kPressRays);
    Near("the first one is the aim", directions[0][2], 1.0, 1e-6);
    float worst = 0.0f;
    for (int i = 0; i < rays; ++i) {
      const float off = fabsf(Length(directions[i]) - 1.0f);
      if (off > worst) worst = off;
    }
    Near("each has the length 1", worst, 0.0, 1e-5);
    // A Creature that lies on the land: a ray passes the axis under 0.15 of
    // the height, and the rays of the sides pass it at 0.7 of the radius.
    float lowest = 1e30f, widest = 0.0f;
    for (int i = 0; i < rays; ++i) {
      if (i == 5) continue;  // the ray of a press at the Hand
      const float t = (base[2] - origins[i][2]) / directions[i][2];
      const float y = origins[i][1] + t * directions[i][1];
      const float x = fabsf(origins[i][0] + t * directions[i][0] - base[0]);
      if (y < lowest) lowest = y;
      if (x > widest) widest = x;
    }
    Near("the lowest ray is at 0.12 of the height", (lowest - base[1]) / height,
         0.12, 0.01);
    Near("the side rays pass at 0.7 of the radius", widest / radius, 0.7, 0.02);
    Check(PressRays(hand, ahead, base, 0.0f, radius, at.nearest, origins,
                    directions) == 0,
          "a body with no height gives no ray", 0, 0);
  }

  // THE REACH OF A FIGHT (fight_move, fight_near), with an arena of 39 units.
  {
    Check(InReach(230.0f, 39.0f), "230 units is in reach of 6 radii (234)", 1,
          1);
    Check(!InReach(240.0f, 39.0f), "240 units is out of reach", 0, 0);
    Check(!InReach(180.0f, 39.0f, 0.75f),
          "with a button of the fight down, 180 units is out of reach (175.5)",
          0, 0);
    Check(!LeftFight(180.0f, 39.0f, 0.75f, false),
          "a trigger on the land at 180 units does not end the fight", 0, 0);
    Check(LeftFight(240.0f, 39.0f, 0.75f, false),
          "a trigger on the land at 240 units ends the fight", 1, 1);
    Check(!LeftFight(240.0f, 39.0f, 0.75f, true),
          "a trigger on the target of the aim never ends the fight", 0, 0);
    Check(LeftFight(240.0f, 39.0f, 1.0f, true),
          "no fight mode starts at 240 units", 1, 1);
  }

  // A MOVE WITH NO DRAWING (spell_book_fight).
  {
    Force f = {};
    ForceStart(&f, 9, 10.0);
    Check(!ForceAsked(f, 4, true, 10.1), "a different gesture gets no match",
          0, 0);
    Check(!ForceAsked(f, 9, false, 10.1),
          "a question from outside the step of the fight gets no match", 0, 0);
    Check(ForceAsked(f, 9, true, 10.1), "the gesture of the press is asked", 1,
          1);
    Check(!ForceGive(&f, false) && f.state == kForceWaits && f.blocked,
          "with no free line the answer waits", f.state, kForceWaits);
    ForceStep(&f, false, false, 10.2);
    Check(f.state == kForceWaits, "it waits for the next question", f.state,
          kForceWaits);
    Check(ForceGive(&f, true) && f.state == kForceGiven && !f.blocked,
          "with a free line the game gets the match", f.state, kForceGiven);
    Check(!ForceAsked(f, 9, true, 10.2), "and it gets it one time in a step", 0, 0);
    ForceStep(&f, false, false, 10.2);
    Check(f.state == kForceWaits, "with no pause the answer waits again",
          f.state, kForceWaits);
    ForceGive(&f, true);
    ForceStep(&f, true, true, 10.3);
    Check(f.state == kForceTaken, "the pause of the gestures shows the take",
          f.state, kForceTaken);
    ForceStart(&f, 9, 20.0);
    ForceStep(&f, true, false, 20.5);
    Check(f.state == kForceLate, "a different gesture ends the wait", f.state,
          kForceLate);
    ForceStep(&f, true, true, 20.6);
    Check(f.state == kForceLate, "and the end stays", f.state, kForceLate);
    ForceStart(&f, 9, 20.0);
    Check(!ForceAsked(f, 9, true, 21.0), "after 1 s the game gets no match", 0,
          0);
    ForceStep(&f, false, false, 21.0);
    Check(f.state == kForceLate, "after 1 s the press is late", f.state,
          kForceLate);
    ForceStart(&f, 0, 30.0);
    Check(f.state == kForceNone && !ForceAsked(f, 0, true, 30.0),
          "the type 0 stops a press that waits", f.state, kForceNone);
  }
}

}  // namespace fight_checks
