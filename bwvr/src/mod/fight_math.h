// A fight of Creatures: the pure rules. See docs/creature.md, "A fight of
// Creatures". hand_direct.cpp (fight_grip) and fight_marks.cpp
// (fight_mark_depth) use them, and test/controller_math checks them
// (fight_checks.h). It has no game and no headset in it.

#pragma once

#include <math.h>

namespace fight_math {

const float kTiny = 1e-4f;

// THE RAY OF A PRESS ON A CREATURE (fight_grip=1). In a fight the game casts
// a ray from its camera through the pointer against the mesh of the Creature
// (fn_005D3EF0), and the place that the ray hits is the place of the attack
// or the block. The mod casts the ray from the Hand's point to the axis of the
// body. So the press hits the place of the body that is nearest to the Hand.
//
// The body is a vertical capsule: an axis that goes up height units from base,
// with radius. The ray goes to the point of the axis that is nearest to the
// Hand. It starts at the Hand's point, or at two radii from the axis when the
// Hand is nearer than that, so that it starts outside the body. When the
// Hand's point is on the axis, the ray goes across from the side of the
// camera. direction gets a vector of length 1, as the game gives. False when
// the body has no size.
inline bool BodyRay(const float base[3], float height, float radius,
                    const float hand[3], const float camera[3],
                    float origin[3], float direction[3]) {
  if (!(height > 0.0f) || !(radius >= 0.0f)) return false;
  float y = hand[1];
  if (y < base[1]) y = base[1];
  if (y > base[1] + height) y = base[1] + height;
  const float axis[3] = {base[0], y, base[2]};
  float v[3] = {axis[0] - hand[0], axis[1] - hand[1], axis[2] - hand[2]};
  float length = sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
  if (length < kTiny) {
    // The Hand's point is on the axis: across the body, from the camera.
    v[0] = axis[0] - camera[0];
    v[1] = 0.0f;
    v[2] = axis[2] - camera[2];
    const float across = sqrtf(v[0] * v[0] + v[2] * v[2]);
    if (across < kTiny) {
      v[0] = 0.0f;
      v[2] = 1.0f;
    } else {
      v[0] /= across;
      v[2] /= across;
    }
    length = 0.0f;
  } else {
    for (int i = 0; i < 3; ++i) v[i] /= length;
  }
  float back = length;
  if (back < 2.0f * radius) back = 2.0f * radius;
  if (!(back > kTiny)) return false;
  for (int i = 0; i < 3; ++i) {
    direction[i] = v[i];
    origin[i] = axis[i] - v[i] * back;
  }
  return true;
}

// The part of the height of the body where the Hand's point is, 0 at the base
// and 1 at the top, for the log. The game makes the height of the attack from
// the place that its ray hits: below 0.33 low, above 0.66 high
// (0x005D40A7 to 0x005D40C6).
inline float BodyLevel(const float base[3], float height,
                       const float hand[3]) {
  if (!(height > 0.0f)) return 0.0f;
  return (hand[1] - base[1]) / height;
}

// THE MARKS OF A FIGHT (fight_mark_depth=1). LH3DCreature::DrawFightSparkles
// 0x0048DD70 draws each mark at the middle between the camera and its place
// (the factor 0.5 at 0x0048E118 to 0x0048E169), with a size of its own. On a
// flat screen the mark then shows on its place, in front of the body. In a
// headset it floats half way between the eye and the body.
//
// MarkPlace gets the camera, the middle that the game gives and the size that
// the game gives. It puts the mark back on its place, moved toward the camera
// by one size of the mark, so that the body does not cut the mark. It also
// makes the size larger, so that the mark has the size on the screen that
// the game gives. It never puts the mark nearer to the camera than the
// middle. False when the camera and the middle are at one point.
inline bool MarkPlace(const float camera[3], const float middle[3],
                      float size, float place[3], float* size_out) {
  float place_far[3], to_camera[3];
  for (int i = 0; i < 3; ++i) {
    place_far[i] = 2.0f * middle[i] - camera[i];
    to_camera[i] = camera[i] - place_far[i];
  }
  const float d = sqrtf(to_camera[0] * to_camera[0] +
                        to_camera[1] * to_camera[1] +
                        to_camera[2] * to_camera[2]);
  if (!(d > kTiny) || !(size >= 0.0f)) return false;
  // The game's mark at d / 2 has the size on the screen of a mark of two
  // sizes at d.
  const float size_at_place = 2.0f * size;
  float lift = size_at_place;
  if (lift > 0.5f * d) lift = 0.5f * d;
  for (int i = 0; i < 3; ++i) {
    place[i] = place_far[i] + to_camera[i] / d * lift;
  }
  *size_out = size_at_place * (d - lift) / d;
  return true;
}

// The distance on the map: x and z only, as the game measures it.
inline float MapDistance(const float a[3], const float b[3]) {
  const float dx = b[0] - a[0], dz = b[2] - a[2];
  return sqrtf(dx * dx + dz * dz);
}

// THE REACH OF A FIGHT. CameraModeNew3::WantToQuitFight 0x0045A390 ends or
// refuses the fight mode when the camera is more than 6 radii of the arena
// away. It also does so past 4.2 radii, when the camera looks at a place more
// than 3.2 radii away. The place of the player has no look point of its own,
// so only the first limit counts. scale is the factor of the game: 1 at the
// start, and 0.75 while a press of the left button lasts.
const float kReachRadii = 6.0f;
const float kPressScale = 0.75f;

inline bool InReach(float distance, float radius, float scale = 1.0f) {
  return !(distance > kReachRadii * radius * scale);
}

// THE ANSWER TO THE GAME (fight_near=1): whether the player left the fight.
// The game asks with the factor 1 at the start and with 0.75 in each update,
// and a yes in an update ends the fight mode when the left button is down. The
// trigger is that button, and it is a move of the fight. So a press on the
// target of the aim never ends the fight, and each other press ends it only
// past the full reach.
inline bool LeftFight(float distance, float radius, float scale,
                      bool on_target) {
  if (scale < 1.0f && on_target) return false;
  return !InReach(distance, radius);
}

// The direction on the map across the line from the camera to a place, with
// the length 1: x and z. Along x when the camera is straight over the place.
inline void Across(const float camera[3], const float place[3],
                   float across[2]) {
  const float d = MapDistance(camera, place);
  across[0] = 1.0f;
  across[1] = 0.0f;
  if (!(d > kTiny)) return;
  across[0] = (place[2] - camera[2]) / d;
  across[1] = -(place[0] - camera[0]) / d;
}

// THE AIM AT A FIGHTER FROM A DISTANCE (fight_far=1). The body is the capsule
// of BodyRay. off_deg is the angle from the ray to the body, 0 when the ray
// goes through it. share is the angle from the ray to the axis of the body,
// in parts of the angle of its radius: 0 through the middle and 1 at the side.
// nearest is the point of the axis that is nearest to the ray. False when the
// body has no size.
struct BodyAim {
  float off_deg;
  float share;
  float nearest[3];
};

inline bool AimAtBody(const float origin[3], const float direction[3],
                      const float base[3], float height, float radius,
                      BodyAim* aim) {
  if (!(height > 0.0f) || !(radius >= 0.0f)) return false;
  const float kDegree = 57.29578f;
  const int kSteps = 32;
  float best = 1e30f;
  for (int k = 0; k <= kSteps; ++k) {
    const float p[3] = {base[0], base[1] + height * k / kSteps, base[2]};
    const float v[3] = {p[0] - origin[0], p[1] - origin[1], p[2] - origin[2]};
    const float d = sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
    float angle = 0.0f, body = 90.0f;
    if (d > kTiny) {
      float c = (v[0] * direction[0] + v[1] * direction[1] +
                 v[2] * direction[2]) / d;
      if (c > 1.0f) c = 1.0f;
      if (c < -1.0f) c = -1.0f;
      angle = acosf(c) * kDegree;
      if (radius < d) body = asinf(radius / d) * kDegree;
    }
    if (angle >= best) continue;
    best = angle;
    aim->off_deg = angle > body ? angle - body : 0.0f;
    aim->share = angle / (body > 0.1f ? body : 0.1f);
    for (int i = 0; i < 3; ++i) aim->nearest[i] = p[i];
  }
  return true;
}

// The Creature that the aim selects: 0, 1 or -1. A Creature needs the aim
// within kTakeDeg of its body, and the target of now stays to kKeepDeg. In a
// fight the two bodies are often one behind the other. So the one whose
// middle is nearer to the ray wins, and the target of now has a small lead.
const float kTakeDeg = 3.0f;
const float kKeepDeg = 5.0f;
const float kKeepLead = 0.3f;

inline int PickFighter(const bool have[2], const BodyAim aim[2], int current) {
  int pick = -1;
  float best = 0.0f;
  for (int i = 0; i < 2; ++i) {
    if (!have[i] || aim[i].off_deg > (i == current ? kKeepDeg : kTakeDeg)) {
      continue;
    }
    const float cost = aim[i].share - (i == current ? kKeepLead : 0.0f);
    if (pick < 0 || cost < best) {
      pick = i;
      best = cost;
    }
  }
  return pick;
}

// THE RAYS OF A PRESS FROM A DISTANCE. The game needs a ray that hits the mesh
// of the Creature, and a mesh has gaps: the ray can go between two legs. So
// the first ray is the aim, and the next ones go to the axis of the body: at
// the height of the aim, a little over and under it, and at the middle. Then
// comes the ray of a press at the Hand (BodyRay), for an aim that starts in
// the body. The capsule stands upright, but a Creature in a fight bends, jumps
// and lies on the land. So the last rays go low, and to the two sides of the
// axis at 0.7 of the radius. The first ray that hits is the press. The count
// is the answer.
const int kPressRays = 14;

inline int PressRays(const float origin[3], const float direction[3],
                     const float base[3], float height, float radius,
                     const float nearest[3], float origins[kPressRays][3],
                     float directions[kPressRays][3]) {
  if (!(height > 0.0f)) return 0;
  int count = 0;
  for (int i = 0; i < 3; ++i) {
    origins[count][i] = origin[i];
    directions[count][i] = direction[i];
  }
  ++count;
  const float heights[4] = {nearest[1], nearest[1] + 0.12f * height,
                            nearest[1] - 0.12f * height,
                            base[1] + 0.5f * height};
  for (int k = 0; k < 4; ++k) {
    float y = heights[k];
    if (y < base[1]) y = base[1];
    if (y > base[1] + height) y = base[1] + height;
    const float v[3] = {base[0] - origin[0], y - origin[1],
                        base[2] - origin[2]};
    const float d = sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
    if (!(d > kTiny)) continue;
    for (int i = 0; i < 3; ++i) {
      origins[count][i] = origin[i];
      directions[count][i] = v[i] / d;
    }
    ++count;
  }
  if (BodyRay(base, height, radius, origin, origin, origins[count],
              directions[count])) {
    ++count;
  }
  // The direction on the map across the line from the hand to the body.
  float across[2];
  Across(origin, base, across);
  const float low[3] = {nearest[1], base[1] + 0.3f * height,
                        base[1] + 0.12f * height};
  for (int k = 0; k < 3; ++k) {
    for (int side = 0; side < 3; ++side) {
      // The axis at the height of the aim has its ray above.
      if (k == 0 && side == 0) continue;
      const float shift =
          side == 0 ? 0.0f : (side == 1 ? 0.7f : -0.7f) * radius;
      const float v[3] = {base[0] + across[0] * shift - origin[0],
                          low[k] - origin[1],
                          base[2] + across[1] * shift - origin[2]};
      const float d = sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
      if (!(d > kTiny)) continue;
      for (int i = 0; i < 3; ++i) {
        origins[count][i] = origin[i];
        directions[count][i] = v[i] / d;
      }
      ++count;
    }
  }
  return count;
}

// A MOVE WITH NO DRAWING (spell_book_fight=1). The game asks once a frame for
// each gesture of a fight (fn_005CFDE0), and it sends the move of the first
// one that fits the path. A press on the book gives the game that answer with
// no path (GestureAirForce in gesture_air.cpp). The game asks only
// while the player can give a move: its queue has room, the action of the
// interface is the fight, and its left button is up. So the answer waits for
// the question for kForceSeconds at most.
//
// The line between the two Creatures must be free. For a miracle the game
// tests it after the match and keeps the gesture. For the special move the
// game takes the gesture first, so a line that is not free loses the move. So
// the answer waits for a free line too.
//
// A match that sends a move starts the pause of the gestures
// (GInterface+0x378), in the same step. That shows that the game took the
// answer. With no pause the game sent nothing, so the answer waits again.
//
// An answer that comes from the shape of a draw waits in the same way
// (gesture_assist=1), also outside a fight.
const double kForceSeconds = 1.0;

enum ForceState {
  kForceNone,
  kForceWaits,  // the game did not take it yet
  kForceGiven,  // the game got the answer in this step
  kForceTaken,  // and the pause of the gestures started
  kForceLate    // the game did not take it in kForceSeconds
};

struct Force {
  int state;
  int type;      // the gesture type
  double until;
  bool asked;    // the game asked for this type
  bool blocked;  // and the line was not free at the last question
};

inline void ForceStart(Force* f, int type, double now) {
  f->state = type > 0 ? kForceWaits : kForceNone;
  f->type = type;
  f->until = now + kForceSeconds;
  f->asked = false;
  f->blocked = false;
}

// The game asks for the gesture `type`. fight: the step of the fight asks,
// and not one of the other readers of a gesture.
inline bool ForceAsked(const Force& f, int type, bool fight, double now) {
  return f.state == kForceWaits && fight && type == f.type && now < f.until;
}

// The answer to that question: true gives the game the match, one time.
inline bool ForceGive(Force* f, bool line_free) {
  f->asked = true;
  f->blocked = !line_free;
  if (!line_free) return false;
  f->state = kForceGiven;
  return true;
}

inline bool ForceWaiting(const Force& f) {
  return f.state == kForceWaits || f.state == kForceGiven;
}

// After each gesture step of the game. went: the pause of the gestures
// started in this step. took: it started for the type of the answer. A
// different gesture that went ends the wait.
inline void ForceStep(Force* f, bool went, bool took, double now) {
  if (!ForceWaiting(*f)) return;
  if (went) {
    f->state = took ? kForceTaken : kForceLate;
  } else {
    f->state = now >= f->until ? kForceLate : kForceWaits;
  }
}

}  // namespace fight_math
