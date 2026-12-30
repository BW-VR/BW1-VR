// THE SHAPE OF A DRAW (docs/miracles.md, "The shape of a draw"). main.cpp
// includes this file after Check and Near, just before main. Each shape here
// comes from a formula, not from a file of the game.
#pragma once

#include "../../src/mod/gesture_shape_math.h"

namespace gesture_shape_checks {

const int kZigzag = 7, kForkLeft = 9, kForkRight = 10, kForkUp = 11;
const int kForkDown = 12;
const float kPi = 3.14159265f;

struct Line {
  int count;
  float at[400][2];
};

inline void Put(Line* line, float x, float y) {
  line->at[line->count][0] = x;
  line->at[line->count++][1] = y;
}

// A heart, y down. `from` 0 is the dip and 0.5 the tip. `part` is the share
// of the way round. The curve goes down the right side first.
inline Line Heart(float from, float part, bool back, int count) {
  Line line = {};
  for (int i = 0; i < count; ++i) {
    const float gone = part * static_cast<float>(i) / (count - 1);
    const float t = 2.0f * kPi * (from + (back ? -gone : gone));
    const float s = sinf(t);
    Put(&line, 16.0f * s * s * s,
        -(13.0f * cosf(t) - 5.0f * cosf(2.0f * t) - 2.0f * cosf(3.0f * t) -
          cosf(4.0f * t)));
  }
  return line;
}

inline Line Star(int start, bool back) {
  Line line = {};
  for (int i = 0; i <= 5; ++i) {
    const float a = 2.0f * kPi * (start + (back ? -2 : 2) * i) / 5.0f;
    Put(&line, 10.0f * sinf(a), -10.0f * cosf(a));
  }
  return line;
}

// A trident in one line, with `turns` quarter turns.
inline Line Fork(int turns, bool back) {
  static const float kAt[7][2] = {{-1, -1}, {-1, 0}, {0, 0}, {0, 1},
                                  {0, 0},   {1, 0},  {1, -1}};
  Line line = {};
  for (int i = 0; i < 7; ++i) {
    float x = kAt[back ? 6 - i : i][0], y = kAt[back ? 6 - i : i][1];
    for (int k = 0; k < turns; ++k) {
      const float old = x;
      x = -y;
      y = old;
    }
    Put(&line, x, y);
  }
  return line;
}

inline Line Spiral(bool mirror, float rounds) {
  Line line = {};
  for (int i = 0; i < 100; ++i) {
    const float t = i / 99.0f;
    const float a = 2.0f * kPi * rounds * t, r = 1.0f - 0.85f * t;
    Put(&line, (mirror ? -r : r) * sinf(a), -r * cosf(a));
  }
  return line;
}

// A circle, `wide` times as wide as high. `rounds` under 0 goes back.
inline Line Circle(float from, float rounds, float wide) {
  Line line = {};
  for (int i = 0; i < 61; ++i) {
    const float a = 2.0f * kPi * (from + rounds * i / 60.0f);
    Put(&line, wide * sinf(a), -cosf(a));
  }
  return line;
}

inline Line UpAndDown(int lines) {
  Line line = {};
  for (int i = 0; i <= lines; ++i) {
    Put(&line, 0.05f * i, i % 2 == 0 ? 0.0f : 1.0f);
  }
  return line;
}

// The draw of a hand: the line in small steps, with a turn, a width and a
// slow shake, `size` pixels high.
inline Line Drawn(const Line& from, float turn, float wide, float shake,
                  float size, float x, float y) {
  float x0 = 1e9f, x1 = -1e9f, y0 = 1e9f, y1 = -1e9f;
  for (int i = 0; i < from.count; ++i) {
    x0 = fminf(x0, from.at[i][0]);
    x1 = fmaxf(x1, from.at[i][0]);
    y0 = fminf(y0, from.at[i][1]);
    y1 = fmaxf(y1, from.at[i][1]);
  }
  const float box = fmaxf(x1 - x0, y1 - y0);
  const int parts = 300 / (from.count - 1);
  Line line = {};
  for (int i = 0; i + 1 < from.count; ++i) {
    for (int k = 0; k < parts; ++k) {
      const float t = static_cast<float>(k) / parts;
      float px = from.at[i][0] + (from.at[i + 1][0] - from.at[i][0]) * t;
      float py = from.at[i][1] + (from.at[i + 1][1] - from.at[i][1]) * t;
      px = ((px - x0) / box - 0.5f) * wide;
      py = (py - y0) / box - 0.5f;
      const float s = line.count * 0.055f;
      px += shake * sinf(s * 1.3f);
      py += shake * sinf(s + 1.0f);
      Put(&line, x + size * (px * cosf(turn) - py * sinf(turn)),
          y + size * (px * sinf(turn) + py * cosf(turn)));
    }
  }
  return line;
}

inline void Add(gesture_shape_math::Library* library, const Line& line,
                int type, int source) {
  gesture_shape_math::AddTemplate(library, &line.at[0][0], line.count, 2, 1,
                                  1.0f, type, source);
}

inline void GestureShapeChecks() {
  using namespace gesture_shape_math;
  printf("\nThe shape of a draw\n");

  // The templates. The heart is open as in the game: from the tip up the left
  // side, over the dip, and half of the way down the right side.
  static Library library;
  library.count = 0;
  Add(&library, Heart(0.5f, 0.78f, false, 24), kHeart, 1);
  Check(library.count == 2 + kParts,
        "a heart gives an open shape, a closed one and the parts",
        library.count, 2 + kParts);
  Add(&library, Star(0, false), kStar, 2);
  Add(&library, UpAndDown(4), kZigzag, 3);
  Add(&library, Fork(0, false), kForkUp, 4);
  Add(&library, Fork(1, false), kForkRight, 5);
  Add(&library, Fork(2, false), kForkDown, 6);
  Add(&library, Fork(3, false), kForkLeft, 7);
  Add(&library, Spiral(false, 2.5f), kSpiral, 8);
  Add(&library, Spiral(true, 2.5f), kInverseSpiral, 9);
  Add(&library, Circle(0.0f, 1.0f, 1.0f), kCircle, 10);
  Check(library.count == 11 + kParts, "each other type gives one shape",
        library.count, 11 + kParts);

  const unsigned fight = 1u << kHeart | 1u << kStar | 1u << kZigzag |
                         1u << kForkUp | 1u << kForkRight | 1u << kForkLeft;
  const float third = 480.0f;
  const auto read = [&](const Line& line, unsigned asked, int waited = 0,
                        bool after = false) {
    return Read(library, line.at, line.count, waited, asked, after, third);
  };

  // THE HEART: closed and open, from 8 points, both ways, with a turn and a
  // wrong width.
  {
    int closed = 0, open = 0, all = 0;
    float worst = 0.0f;
    for (int start = 0; start < 8; ++start) {
      for (int back = 0; back < 2; ++back) {
        for (int pose = 0; pose < 3; ++pose) {
          const float turn = (pose - 1) * 0.2f;
          const float wide = pose == 1 ? 1.0f : pose == 0 ? 1.3f : 0.8f;
          const Reading whole = read(
              Drawn(Heart(start / 8.0f, 1.0f, back != 0, 61), turn, wide,
                    0.01f, 400.0f, 900.0f, 700.0f), fight);
          const Reading part = read(
              Drawn(Heart(start / 8.0f, 0.8f, back != 0, 61), turn, wide,
                    0.01f, 400.0f, 900.0f, 700.0f), fight);
          closed += whole.type == kHeart;
          open += part.type == kHeart;
          worst = fmaxf(worst, whole.choice.score);
          ++all;
        }
      }
    }
    Check(closed == all,
          "a closed heart is a heart from each start and in both directions",
          closed, all);
    Check(open == all,
          "a heart with a fifth left out is one from each start, both ways",
          open, all);
    Check(worst < MostScore(kHeart), "the worst closed heart is in the limit",
          worst, MostScore(kHeart));
  }

  // THE STAR: from each of its corners, both ways.
  {
    int stars = 0;
    for (int start = 0; start < 5; ++start) {
      for (int back = 0; back < 2; ++back) {
        stars += read(Drawn(Star(start, back != 0), 0.1f, 1.15f, 0.01f,
                            400.0f, 900.0f, 700.0f), fight).type == kStar;
      }
    }
    Check(stars == 10, "a star starts at any corner and goes both ways", stars,
          10);
  }

  // THE FORKS: a quarter turn is a different gesture.
  {
    const unsigned forks = 1u << kForkUp | 1u << kForkRight |
                           1u << kForkDown | 1u << kForkLeft;
    const int want[4] = {kForkUp, kForkRight, kForkDown, kForkLeft};
    int right = 0;
    for (int turns = 0; turns < 4; ++turns) {
      for (int back = 0; back < 2; ++back) {
        right += read(Drawn(Fork(turns, back != 0), 0.12f, 1.1f, 0.008f,
                            400.0f, 900.0f, 700.0f), forks).type ==
                 want[turns];
      }
    }
    Check(right == 8, "each of the four forks is itself, both ways", right, 8);
    const Reading down = read(Drawn(Fork(2, false), 0.0f, 1.0f, 0.0f, 400.0f,
                                    900.0f, 700.0f), fight);
    Check(down.real && down.type == 0,
          "a fork down gives nothing when the game does not ask for it",
          down.type, 0);
  }

  // ONLY THE TYPES THAT THE GAME ASKS FOR.
  {
    const Line heart = Drawn(Heart(0.0f, 1.0f, false, 61), 0.0f, 1.0f, 0.0f,
                             400.0f, 900.0f, 700.0f);
    const Reading other = read(heart, fight & ~(1u << kHeart));
    Check(other.type == 0, "a heart gives nothing when no heart is asked for",
          other.type, 0);
    const Reading none = read(heart, 0);
    Check(none.real && none.type == 0 && none.choice.type == 0,
          "with no type asked for there is no answer", none.type, 0);
    const Choice skip = [&] {
      Shape path, closed;
      Make(&heart.at[0][0], heart.count, 2, 1, 1.0f, false, &path);
      Make(&heart.at[0][0], heart.count, 2, 1, 1.0f, true, &closed);
      return Choose(library, path, closed, 1u << kHeart, 1);
    }();
    Check(skip.type != kHeart && skip.second != kHeart,
          "a template that takes no part gives no score", skip.type, 0);
  }

  // A PLAIN CIRCLE, which the game does not ask for, is no heart in a fight
  // and no spiral at rest.
  {
    const unsigned spirals = 1u << kSpiral | 1u << kInverseSpiral;
    int all = 0, none = 0, near_one = 0;
    for (int start = 0; start < 4; ++start) {
      for (int pose = 0; pose < 6; ++pose) {
        const float rounds = (pose % 2 == 0 ? 1.0f : -1.0f) *
                             (pose < 2 ? 0.92f : pose < 4 ? 1.0f : 1.15f);
        const Line circle = Drawn(Circle(start / 4.0f, rounds, 1.0f), 0.1f,
                                  pose < 3 ? 1.1f : 0.85f, 0.012f, 400.0f,
                                  900.0f, 700.0f);
        const Reading in_fight = read(circle, fight);
        const Reading at_rest = read(circle, spirals);
        none += in_fight.type == 0;
        none += at_rest.type == 0;
        near_one += in_fight.choice.type == kCircle;
        near_one += at_rest.choice.type == kCircle;
        all += 2;
      }
    }
    Check(none == all, "a circle that the game does not ask for gives nothing",
          none, all);
    Check(near_one == all, "the best type of a circle is the circle", near_one,
          all);
  }

  // THE SPIRALS: the way that the path winds decides between the two.
  {
    const unsigned both = 1u << kSpiral | 1u << kInverseSpiral;
    const Line one = Drawn(Spiral(false, 2.2f), 0.1f, 1.1f, 0.005f, 400.0f,
                           900.0f, 700.0f);
    const Line two = Drawn(Spiral(true, 2.2f), 0.1f, 1.1f, 0.005f, 400.0f,
                           900.0f, 700.0f);
    Check(read(one, both).type == kSpiral, "the spiral is the spiral",
          read(one, both).type, kSpiral);
    Check(read(two, both).type == kInverseSpiral,
          "the mirror of it is the inverse spiral", read(two, both).type,
          kInverseSpiral);
    Check(MirrorOf(kSquareSpiral) == kInverseSquareSpiral &&
              MirrorOf(kInverseSquareSpiral) == kSquareSpiral &&
              MirrorOf(kHeart) == 0,
          "only the spirals come in pairs", MirrorOf(kHeart), 0);
  }

  // THE LENGTH: one line is not a line up and down four times.
  {
    const Reading four = read(Drawn(UpAndDown(4), 0.05f, 1.0f, 0.0f, 400.0f,
                                    900.0f, 700.0f), fight);
    const Reading one = read(Drawn(UpAndDown(1), 0.0f, 1.0f, 0.0f, 400.0f,
                                   900.0f, 700.0f), fight);
    Check(four.type == kZigzag, "up and down four times is the vertical one",
          four.type, kZigzag);
    Check(one.real && one.type == 0, "one line is no gesture", one.type, 0);
    // The ends of a V are far apart, so it does not close to a heart.
    Line v = {};
    Put(&v, -1.0f, -1.2f);
    Put(&v, 0.0f, 1.0f);
    Put(&v, 1.0f, -1.2f);
    const Reading open = read(Drawn(v, 0.0f, 1.0f, 0.0f, 400.0f, 900.0f,
                                    700.0f), fight);
    Check(open.real && open.type == 0, "a V is not a heart", open.type, 0);
  }

  // THE ANSWER: under the limit of the type, and clear of the next type.
  {
    Choice c = {kHeart, 1, MostScore(kHeart) - 0.001f, kStar, kNoFit};
    Check(Clear(c, false), "a score under the limit gets the answer", c.score,
          MostScore(kHeart));
    Check(!Clear(c, true), "after a match the limit is harder", c.score,
          MostScore(kHeart) * kAfterMatchScore);
    c.score = MostScore(kHeart) + 0.001f;
    Check(!Clear(c, false), "a score over the limit gets none", c.score,
          MostScore(kHeart));
    c.score = 0.10f;
    c.second_score = 0.10f + 0.5f * kClear;
    Check(!Clear(c, false), "two types that are near give no answer",
          c.second_score - c.score, kClear);
    c.second_score = 0.10f + 1.5f * kClear;
    Check(Clear(c, false) && !Clear(c, true),
          "after a match the next type must be farther behind",
          c.second_score - c.score, kClear * kAfterMatchClear);
    Check(!MayGive(kCircle) && !MayGive(kScribble) && !MayGive(kSquareWave) &&
              !MayGive(0) && !MayGive(kMostTypes) && MayGive(kHeart),
          "the circle, the scribble and the square wave are for the game",
          MayGive(kCircle), 0);
  }

  // A TAP is no draw, and the size does not count in a draw that is one.
  {
    const Reading tap = read(Drawn(Heart(0.0f, 1.0f, false, 61), 0.0f, 1.0f,
                                   0.0f, 60.0f, 900.0f, 700.0f), fight);
    Check(!tap.real && tap.type == 0, "a small path is a tap", tap.type, 0);
    const Reading small = read(Drawn(Heart(0.0f, 1.0f, false, 61), 0.0f, 1.0f,
                                     0.0f, 110.0f, 100.0f, 80.0f), fight);
    const Reading large = read(Drawn(Heart(0.0f, 1.0f, false, 61), 0.0f, 1.0f,
                                     0.0f, 1300.0f, 900.0f, 700.0f), fight);
    Check(small.type == kHeart && large.type == kHeart,
          "a small heart and a large heart are hearts", small.type, kHeart);
    Near("the two have the same score", small.choice.score,
         large.choice.score, 0.01);
    Check(!LongEnough(nullptr, 0, third) && !LongEnough(nullptr, 5, 0.0f),
          "no points and no view are no draw", 0, 0);
  }

  // THE POINTS OF THE WAIT after a match count, or they do not: the better
  // of the two decides.
  {
    const Line heart = Drawn(Heart(0.0f, 1.0f, false, 61), 0.0f, 1.0f, 0.0f,
                             400.0f, 900.0f, 700.0f);
    Line tail = {};
    for (int i = 0; i < 60; ++i) Put(&tail, 300.0f + 5.0f * i, 1300.0f);
    const int waited = tail.count;
    for (int i = 0; i < heart.count; ++i) {
      Put(&tail, heart.at[i][0], heart.at[i][1]);
    }
    const Reading without = read(tail, fight, waited, true);
    Check(without.type == kHeart && !without.whole,
          "the end of the last gesture does not spoil the next one",
          without.type, kHeart);
    const Reading with = read(heart, fight, heart.count / 4, true);
    Check(with.type == kHeart && with.whole,
          "a gesture that starts in the wait counts from its start",
          with.type, kHeart);
    const Reading wait = read(heart, fight, heart.count, true);
    Check(!wait.real, "a path that is only the wait is no draw", wait.real, 0);
  }

  // THE LOG: 32 points on a square of 100.
  {
    int square[kLogPoints][2];
    const Line heart = Drawn(Heart(0.0f, 1.0f, false, 61), 0.0f, 1.0f, 0.0f,
                             400.0f, 900.0f, 700.0f);
    const bool ok = OnSquare(heart.at, heart.count, square);
    int least = 1000, most = -1000;
    for (int i = 0; ok && i < kLogPoints; ++i) {
      for (int k = 0; k < 2; ++k) {
        if (square[i][k] < least) least = square[i][k];
        if (square[i][k] > most) most = square[i][k];
      }
    }
    Check(ok && least >= 0 && least <= 3 && most <= 100 && most >= 97,
          "the path of the log fills a square of 100", most, 100);
    const float still[2][2] = {{5.0f, 5.0f}, {5.0f, 5.0f}};
    Check(!OnSquare(still, 2, square), "a point has no path for the log", 0,
          0);
  }

  // A PATH WITH NO LENGTH gives no shape and no score.
  {
    Shape shape = {};
    const float still[4] = {1.0f, 1.0f, 1.0f, 1.0f};
    Check(!Make(still, 2, 2, 1, 1.0f, false, &shape) && !shape.ok,
          "a point has no shape", shape.ok, 0);
    Check(Score(shape, library.shapes[0]) == kNoFit,
          "no shape has no score", Score(shape, library.shapes[0]), kNoFit);
  }
}

}  // namespace gesture_shape_checks
