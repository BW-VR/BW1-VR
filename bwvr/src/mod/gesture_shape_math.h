// The shape of a drawn gesture: the pure math. See docs/miracles.md, "The
// shape of a draw". gesture_air.cpp uses it, and test/controller_math checks
// it (gesture_shape_checks.h).
//
// THE MEASURE. A path becomes kPoints points at even steps along it. Each
// point has a place and the line of the path there, with no sign. Two shapes
// are near when each point of the one has a point of the other near it with
// the same line, and the other way round. So the measure does not know where
// the draw started, which way it went, how large it was, how fast it was or
// how many samples it had. A part that the hand draws two times counts one
// time.
//
// The place is from the middle of the points, and the size is the root mean
// square of the distance to the middle. Both change little with a hook at the
// start or a gap at the end. Before the compare the path takes a small turn
// (kTurns) and a small stretch (kMostStretch), because no hand draws upright
// and with the exact width. A quarter turn is a different gesture (the four
// forks), and a thin shape stays thin.
//
// THE LENGTH. The points of a line up and down three times are those of one
// line. So the length of the path for its size must also fit the template.

#pragma once

#include <math.h>

namespace gesture_shape_math {

// The gesture types of the game that have a rule of their own here.
const int kSpiral = 1, kInverseSpiral = 2, kCircle = 4, kScribble = 5;
const int kStar = 8, kHeart = 13, kSquareSpiral = 15;
const int kInverseSquareSpiral = 22, kSquareWave = 23;

const int kPoints = 48;
// The weight of a line at a right angle, in sizes of the shape.
const float kLineWeight = 0.60f;
// A point never counts more than this, so one hook does not decide.
const float kMostPoint = 0.90f;
// The largest stretch of the width for the height, each way.
const float kMostStretch = 1.60f;
const int kTurns = 5;
const float kTurnStep = 0.16f;  // radians between two turns, about 9 degrees
// The length of the path for the length of the template.
const float kLeastLength = 0.55f;
const float kMostLength = 1.80f;
// A path whose ends are nearer than this share of its length also counts as a
// closed one, with a line from the end to the start.
const float kMostGap = 0.30f;
const float kNoFit = 9.0f;      // the score of a path that cannot be the type

struct Shape {
  bool ok;
  float x[kPoints], y[kPoints];    // the middle is 0, the size is 1
  float dx[kPoints], dy[kPoints];  // the line of the path, length 1
  float length;                    // of the path, in sizes
  float turn;                      // all turns of the path, radians
};

// The place and the size of the points.
inline bool Normalize(Shape* s) {
  float mx = 0.0f, my = 0.0f;
  for (int i = 0; i < kPoints; ++i) {
    mx += s->x[i];
    my += s->y[i];
  }
  mx /= kPoints;
  my /= kPoints;
  float sum = 0.0f;
  for (int i = 0; i < kPoints; ++i) {
    s->x[i] -= mx;
    s->y[i] -= my;
    sum += s->x[i] * s->x[i] + s->y[i] * s->y[i];
  }
  const float size = sqrtf(sum / kPoints);
  if (!(size > 1e-6f)) return false;
  for (int i = 0; i < kPoints; ++i) {
    s->x[i] /= size;
    s->y[i] /= size;
  }
  s->length /= size;
  return true;
}

// The shape of a path of `count` points (x to the right, y down). `stride`
// is the number of floats from one point to the next, and `y_at` the place of
// y after x. `close` adds the line from the end to the start. `wide` is a
// factor for x. False for a path with no length.
inline bool Make(const float* points, int count, int stride, int y_at,
                 float wide, bool close, Shape* out,
                 float most_gap = 1.0f) {
  out->ok = false;
  out->length = out->turn = 0.0f;
  if (points == nullptr || count < 2) return false;
  const int total = close ? count + 1 : count;
  const auto px = [&](int i) { return points[(i % count) * stride] * wide; };
  const auto py = [&](int i) { return points[(i % count) * stride + y_at]; };
  float all = 0.0f;
  float ax = 0.0f, ay = 0.0f;
  bool have = false;
  for (int i = 1; i < total; ++i) {
    const float dx = px(i) - px(i - 1), dy = py(i) - py(i - 1);
    const float d = sqrtf(dx * dx + dy * dy);
    if (!(d > 1e-6f)) continue;
    if (i == count && d > most_gap * all) return false;
    all += d;
    if (have) out->turn += atan2f(ax * dy - ay * dx, ax * dx + ay * dy);
    ax = dx;
    ay = dy;
    have = true;
  }
  if (!(all > 1e-5f)) return false;
  // The points are in the middle of kPoints equal parts of the path.
  const float step = all / kPoints;
  float at = 0.5f * step, gone = 0.0f;
  int n = 0;
  for (int i = 1; i < total && n < kPoints; ++i) {
    const float dx = px(i) - px(i - 1), dy = py(i) - py(i - 1);
    const float d = sqrtf(dx * dx + dy * dy);
    if (!(d > 1e-6f)) continue;
    while (n < kPoints && at <= gone + d) {
      const float t = (at - gone) / d;
      out->x[n] = px(i - 1) + dx * t;
      out->y[n] = py(i - 1) + dy * t;
      ++n;
      at += step;
    }
    gone += d;
  }
  for (; n < kPoints; ++n) {
    out->x[n] = px(total - 1);
    out->y[n] = py(total - 1);
  }
  // The line at a point is from the point before it to the point after it.
  for (int i = 0; i < kPoints; ++i) {
    const int a = i > 0 ? i - 1 : 0, b = i < kPoints - 1 ? i + 1 : i;
    float dx = out->x[b] - out->x[a], dy = out->y[b] - out->y[a];
    float d = sqrtf(dx * dx + dy * dy);
    if (!(d > 1e-3f * step)) {
      dx = out->x[i] - out->x[a];
      dy = out->y[i] - out->y[a];
      d = sqrtf(dx * dx + dy * dy);
    }
    out->dx[i] = d > 1e-9f ? dx / d : 1.0f;
    out->dy[i] = d > 1e-9f ? dy / d : 0.0f;
  }
  out->length = all;
  out->ok = Normalize(out);
  return out->ok;
}

// The shape of a closed path with a piece left out: the part that starts at
// `from` (a share of the length, 0 to 1) and is `share` of the length. The
// arguments are those of Make, and the path gets its line from the end to the
// start. False for a path with more than kMostCorners points.
const int kMostCorners = 80;

inline bool MakePart(const float* points, int count, int stride, int y_at,
                     float wide, float from, float share, Shape* out) {
  out->ok = false;
  if (points == nullptr || count < 3 || count > kMostCorners) return false;
  float all = 0.0f;
  const auto px = [&](int i) { return points[(i % count) * stride] * wide; };
  const auto py = [&](int i) { return points[(i % count) * stride + y_at]; };
  const auto part = [&](int i) {
    const float dx = px(i + 1) - px(i), dy = py(i + 1) - py(i);
    return sqrtf(dx * dx + dy * dy);
  };
  for (int i = 0; i < count; ++i) all += part(i);
  const float start = from * all, end = start + share * all;
  float line[2 * kMostCorners + 4][2];
  int n = 0;
  float at = 0.0f;
  for (int i = 0; i < 2 * count && at < end; ++i) {
    const float d = part(i);
    if (d > 1e-6f && at + d > start) {
      const float a = start > at ? (start - at) / d : 0.0f;
      const float b = end < at + d ? (end - at) / d : 1.0f;
      const float dx = px(i + 1) - px(i), dy = py(i + 1) - py(i);
      if (n == 0) {
        line[n][0] = px(i) + dx * a;
        line[n++][1] = py(i) + dy * a;
      }
      line[n][0] = px(i) + dx * b;
      line[n++][1] = py(i) + dy * b;
    }
    at += d;
  }
  return Make(&line[0][0], n, 2, 1, 1.0f, false, out);
}

// The spread of the points across and along.
inline void Spread(const Shape& s, float* wide, float* high) {
  float x = 0.0f, y = 0.0f;
  for (int i = 0; i < kPoints; ++i) {
    x += s.x[i] * s.x[i];
    y += s.y[i] * s.y[i];
  }
  *wide = sqrtf(x / kPoints);
  *high = sqrtf(y / kPoints);
}

// The path with a turn, and then with the width for the height of the
// template as far as kMostStretch lets it.
inline void Pose(const Shape& path, const Shape& to, float angle, Shape* out) {
  *out = path;
  const float c = cosf(angle), s = sinf(angle);
  for (int i = 0; i < kPoints; ++i) {
    out->x[i] = path.x[i] * c - path.y[i] * s;
    out->y[i] = path.x[i] * s + path.y[i] * c;
    out->dx[i] = path.dx[i] * c - path.dy[i] * s;
    out->dy[i] = path.dx[i] * s + path.dy[i] * c;
  }
  float pw, ph, tw, th;
  Spread(*out, &pw, &ph);
  Spread(to, &tw, &th);
  const float least = 1e-3f;
  if (pw < least) pw = least;
  if (ph < least) ph = least;
  if (tw < least) tw = least;
  if (th < least) th = least;
  float stretch = (tw / th) / (pw / ph);
  if (stretch > kMostStretch) stretch = kMostStretch;
  if (stretch < 1.0f / kMostStretch) stretch = 1.0f / kMostStretch;
  float sum = 0.0f;
  for (int i = 0; i < kPoints; ++i) {
    out->x[i] *= stretch;
    out->dx[i] *= stretch;
    const float d =
        sqrtf(out->dx[i] * out->dx[i] + out->dy[i] * out->dy[i]);
    if (d > 1e-9f) {
      out->dx[i] /= d;
      out->dy[i] /= d;
    }
    sum += out->x[i] * out->x[i] + out->y[i] * out->y[i];
  }
  const float size = sqrtf(sum / kPoints);
  if (!(size > 1e-6f)) return;
  for (int i = 0; i < kPoints; ++i) {
    out->x[i] /= size;
    out->y[i] /= size;
  }
}

// The mean distance from the points of each shape to the nearest point of the
// other one. The larger of the two ways counts more.
inline float Apart(const Shape& a, const Shape& b) {
  float near_a[kPoints], near_b[kPoints];
  for (int i = 0; i < kPoints; ++i) near_a[i] = near_b[i] = 1e9f;
  const float w = kLineWeight * kLineWeight;
  for (int i = 0; i < kPoints; ++i) {
    for (int j = 0; j < kPoints; ++j) {
      const float x = a.x[i] - b.x[j], y = a.y[i] - b.y[j];
      const float cross = a.dx[i] * b.dy[j] - a.dy[i] * b.dx[j];
      const float d = x * x + y * y + w * cross * cross;
      if (d < near_a[i]) near_a[i] = d;
      if (d < near_b[j]) near_b[j] = d;
    }
  }
  float one = 0.0f, two = 0.0f;
  for (int i = 0; i < kPoints; ++i) {
    const float p = sqrtf(near_a[i]), q = sqrtf(near_b[i]);
    one += p < kMostPoint ? p : kMostPoint;
    two += q < kMostPoint ? q : kMostPoint;
  }
  one /= kPoints;
  two /= kPoints;
  const float more = one > two ? one : two, less = one > two ? two : one;
  return 0.7f * more + 0.3f * less;
}

// The score of a path for a template: 0 is the same shape. kNoFit when the
// length cannot be that of the template.
inline float Score(const Shape& path, const Shape& to) {
  if (!path.ok || !to.ok) return kNoFit;
  const float length = path.length / to.length;
  if (!(length >= kLeastLength && length <= kMostLength)) return kNoFit;
  float best = kNoFit;
  Shape posed;
  for (int i = 0; i < kTurns; ++i) {
    Pose(path, to, (i - kTurns / 2) * kTurnStep, &posed);
    const float score = Apart(posed, to);
    if (score < best) best = score;
  }
  return best;
}

// THE LIBRARY: the shapes of the templates of the game, made one time from
// the list that the game loaded.
const int kMostShapes = 192;
const int kMostTypes = 32;

// The spirals come in pairs that differ only in the way they wind. 0 for each
// other type.
inline int MirrorOf(int type) {
  switch (type) {
    case kSpiral: return kInverseSpiral;
    case kInverseSpiral: return kSpiral;
    case kSquareSpiral: return kInverseSquareSpiral;
    case kInverseSquareSpiral: return kSquareSpiral;
    default: return 0;
  }
}

struct Library {
  int count;
  Shape shapes[kMostShapes];
  int type[kMostShapes];
  int source[kMostShapes];  // the number of the template
  bool closed[kMostShapes];  // the shape comes back to its start
};

struct Choice {
  int type;       // the best type, or 0
  int source;     // its template
  float score;
  int second;     // the next type, or 0
  float second_score;
};

// One shape into the library.
inline void Put(Library* library, const Shape& shape, int type, int source,
                bool closed) {
  if (!shape.ok || library->count >= kMostShapes) return;
  const int i = library->count++;
  library->shapes[i] = shape;
  library->type[i] = type;
  library->source[i] = source;
  library->closed[i] = closed;
}

// THE HEART. The templates of the game are open: they start at the tip and
// stop on the way down the other side. A player draws a closed heart from any
// point, or stops a little before the end. So the library has each heart as
// it is, closed, and closed with a quarter left out at kParts places.
const int kParts = 8;
const float kPartShare = 0.75f;

inline void AddTemplate(Library* library, const float* points, int count,
                        int stride, int y_at, float wide, int type,
                        int source) {
  Shape shape;
  if (Make(points, count, stride, y_at, wide, false, &shape)) {
    Put(library, shape, type, source, type == kStar);
  }
  if (type != kHeart) return;
  if (Make(points, count, stride, y_at, wide, true, &shape)) {
    Put(library, shape, type, source, true);
  }
  for (int i = 0; i < kParts; ++i) {
    if (MakePart(points, count, stride, y_at, wide,
                 static_cast<float>(i) / kParts, kPartShare, &shape)) {
      Put(library, shape, type, source, false);
    }
  }
}

// The best and the next type for a path, of the types in the mask `asked`.
// The circle takes part in each compare, also when the game does not ask for
// it: a plain circle is near a heart and near a spiral, and with no circle in
// the compare it is one of them.
// `closed` is the path with a line from its end to its start, or a shape that
// is not ok. `skip` is a template that takes no part (for a test), or -1.
inline Choice Choose(const Library& library, const Shape& path,
                     const Shape& closed, unsigned asked, int skip = -1) {
  if (asked != 0) asked |= 1u << kCircle;
  float score[kMostTypes];
  int source[kMostTypes];
  for (int i = 0; i < kMostTypes; ++i) {
    score[i] = kNoFit;
    source[i] = -1;
  }
  for (int i = 0; i < library.count; ++i) {
    const int type = library.type[i];
    if (type <= 0 || type >= kMostTypes || (asked & (1u << type)) == 0 ||
        library.source[i] == skip) {
      continue;
    }
    // With both of a pair asked, the way that the path winds decides, as it
    // does in the game.
    const int mirror = MirrorOf(type);
    if (mirror != 0 && (asked & (1u << mirror)) != 0 &&
        path.turn * library.shapes[i].turn <= 0.0f) {
      continue;
    }
    float s = Score(path, library.shapes[i]);
    if (library.closed[i] && closed.ok) {
      const float c = Score(closed, library.shapes[i]);
      if (c < s) s = c;
    }
    if (s < score[type]) {
      score[type] = s;
      source[type] = library.source[i];
    }
  }
  Choice out = {0, -1, kNoFit, 0, kNoFit};
  for (int type = 1; type < kMostTypes; ++type) {
    if (score[type] >= kNoFit) continue;
    if (score[type] < out.score) {
      out.second = out.type;
      out.second_score = out.score;
      out.type = type;
      out.source = source[type];
      out.score = score[type];
    } else if (score[type] < out.second_score) {
      out.second = type;
      out.second_score = score[type];
    }
  }
  return out;
}

// THE ANSWER. The best type gets the answer when its score is under the limit
// of the type and the next type is kClear behind. The limit is the score that
// 95 to 99 of 100 draws of the type stay under, with a turn, a wrong width,
// a hook and a shaking hand. A type with straight lines has a low limit, and
// a type that people draw in different ways has a high one.
const float kClear = 0.04f;

inline float MostScore(int type) {
  static const float kMost[kMostTypes] = {
      0.00f, 0.30f, 0.30f, 0.27f, 0.20f, 0.20f, 0.28f, 0.15f,   // 0 to 7
      0.245f, 0.21f, 0.21f, 0.21f, 0.21f, 0.24f, 0.23f, 0.17f,  // 8 to 15
      0.26f, 0.29f, 0.27f, 0.26f, 0.27f, 0.18f, 0.17f, 0.20f};  // 16 to 23
  return type > 0 && type < kMostTypes ? kMost[type] : 0.0f;
}

// The scribble ends a chain or drops a miracle, the circle needs the real
// path, and the square wave starts a story of the game. These three take part
// in the compare, but only the match of the game gives them.
inline bool MayGive(int type) {
  return type > 0 && type < kMostTypes && type != kCircle &&
         type != kScribble && type != kSquareWave;
}

// After a match in the same draw, the rest of the drawn gesture can look like
// a new one. So the limits are harder then.
const float kAfterMatchScore = 0.80f;
const float kAfterMatchClear = 2.0f;

inline bool Clear(const Choice& choice, bool after_match) {
  if (!MayGive(choice.type)) return false;
  const float most =
      MostScore(choice.type) * (after_match ? kAfterMatchScore : 1.0f);
  const float clear = kClear * (after_match ? kAfterMatchClear : 1.0f);
  return choice.score <= most &&
         choice.second_score - choice.score >= clear;
}

// A draw has a box of at least kLeastBox and a path of at least kLeastPath,
// in thirds of the height of the view (gesture_size_cm of the hand). A
// shorter path is a tap.
const float kLeastBox = 0.20f;
const float kLeastPath = 0.50f;

inline bool LongEnough(const float (*points)[2], int count, float third) {
  if (count < 2 || !(third > 0.0f)) return false;
  float path = 0.0f;
  float x0 = points[0][0], x1 = x0, y0 = points[0][1], y1 = y0;
  for (int i = 1; i < count; ++i) {
    const float x = points[i][0], y = points[i][1];
    const float dx = x - points[i - 1][0], dy = y - points[i - 1][1];
    path += sqrtf(dx * dx + dy * dy);
    if (x < x0) x0 = x;
    if (x > x1) x1 = x;
    if (y < y0) y0 = y;
    if (y > y1) y1 = y;
  }
  const float box = x1 - x0 > y1 - y0 ? x1 - x0 : y1 - y0;
  return box >= kLeastBox * third && path >= kLeastPath * third;
}

struct Reading {
  bool real;       // the path is long enough to be a draw
  bool whole;      // the choice is of the path with the points of the wait
  Choice choice;
  int type;        // the type that gets the answer, or 0
};

// The answer for the points since the start of the draw or since the last
// match of the game. The first `waited` points came in the wait after that
// match. The end of the last gesture can be in them, and so can the start of
// the next one, so the path counts with them and without them. After a match
// the path must be long enough without them.
inline Reading Read(const Library& library, const float (*points)[2],
                    int count, int waited, unsigned asked, bool after_match,
                    float third, int skip = -1) {
  Reading out = {false, true, {0, -1, kNoFit, 0, kNoFit}, 0};
  if (waited < 0) waited = 0;
  if (waited > count) waited = count;
  const int from = after_match ? waited : 0;
  if (!LongEnough(points + from, count - from, third)) return out;
  out.real = true;
  for (int i = 0; i < (from > 0 ? 2 : 1); ++i) {
    const float* start = &points[i == 0 ? 0 : from][0];
    const int n = count - (i == 0 ? 0 : from);
    Shape path, closed;
    if (!Make(start, n, 2, 1, 1.0f, false, &path)) continue;
    Make(start, n, 2, 1, 1.0f, true, &closed, kMostGap);
    const Choice choice = Choose(library, path, closed, asked, skip);
    if (choice.type != 0 && choice.score < out.choice.score) {
      out.choice = choice;
      out.whole = i == 0;
    }
  }
  if (Clear(out.choice, after_match)) out.type = out.choice.type;
  return out;
}

// For the log: the path as kLogPoints points on a square of 100, y down.
const int kLogPoints = 32;

inline bool OnSquare(const float (*points)[2], int count,
                     int out[kLogPoints][2]) {
  if (count < 2) return false;
  float all = 0.0f;
  float x0 = points[0][0], x1 = x0, y0 = points[0][1], y1 = y0;
  for (int i = 1; i < count; ++i) {
    const float x = points[i][0], y = points[i][1];
    const float dx = x - points[i - 1][0], dy = y - points[i - 1][1];
    all += sqrtf(dx * dx + dy * dy);
    if (x < x0) x0 = x;
    if (x > x1) x1 = x;
    if (y < y0) y0 = y;
    if (y > y1) y1 = y;
  }
  const float box = x1 - x0 > y1 - y0 ? x1 - x0 : y1 - y0;
  if (!(box > 0.0f) || !(all > 0.0f)) return false;
  int n = 0;
  float gone = 0.0f;
  const auto put = [&](float x, float y) {
    out[n][0] = static_cast<int>((x - x0) / box * 100.0f + 0.5f);
    out[n][1] = static_cast<int>((y - y0) / box * 100.0f + 0.5f);
    ++n;
  };
  for (int i = 1; i < count && n < kLogPoints; ++i) {
    const float dx = points[i][0] - points[i - 1][0];
    const float dy = points[i][1] - points[i - 1][1];
    const float d = sqrtf(dx * dx + dy * dy);
    if (!(d > 0.0f)) continue;
    while (n < kLogPoints && all * n / (kLogPoints - 1) <= gone + d) {
      const float t = (all * n / (kLogPoints - 1) - gone) / d;
      put(points[i - 1][0] + dx * t, points[i - 1][1] + dy * t);
    }
    gone += d;
  }
  while (n < kLogPoints) put(points[count - 1][0], points[count - 1][1]);
  return true;
}

}  // namespace gesture_shape_math
