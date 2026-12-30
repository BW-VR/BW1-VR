// The hint cards. See docs/controller-hints.md, "The hint card" and "Two
// cards".
//
// WHY. The game draws the hint beside the Hand as flat interface, in screen
// pixels. In stereo a flat hint needs a place in each eye picture, and each
// rule that gave it one had a case where the two pictures did not agree: a
// hint with no disparity while the eyes look at the hand, a hint at the Hand
// in one state and at the edge of the view in the next, a hint behind the
// Hand's mesh. The player sees the hint double in each of those cases.
//
// WHAT. While a controller owns the pointer, no hint of the game draws in an
// eye picture. draw_hooks.cpp gives each hint to this file as words. This
// file draws the words into a small picture with GDI, and the picture goes
// to the headset as a quad layer in the room (xr_screen.cpp). The runtime
// shows a quad at one place in the room to both eyes. So there is one hint,
// with the right depth, in every state of the Hand. Nothing here needs the
// interface panel (ui_panel=0 is fine).
//
// ONE CARD FOR EACH CONTROLLER. A line names a control of one controller, so
// it shows at the hand that holds that controller. The card of the hand that
// points has the hints of the game and the prompts of the trigger, the grip,
// the stick and the face buttons of that hand. The card of the other hand has
// the prompts of its controls: the grip that moves the land, and the button
// of the game menu. Both cards can show in one frame.
//
// WHERE. Beside the wrist of the real hand, as the head sees it
// (hint_card_math.h, CardPose): right of the right wrist, left of the left
// wrist, at the height of the wrist and at its distance from the head. The
// card faces the head. It starts kGap from the outline of the hand, so it is
// not in the hand and not on it in the view, and it is not on the place where
// the fingers work. The runtime draws it over the eye pictures, so the Hand
// cannot hide it. A card that would hide the other hand does not show. A card
// goes with its hand, one to one. It changes side only when the fingers point
// far to its side, and it never moves by itself.
//
// TRUE HINTS ONLY. The game makes its hints for the mouse. Two of them say a
// thing that the controller does not do (hint_card_math.h, GameHintTrue):
// "Move" for the trigger while the trigger does not move the land, and the
// tooltip of the leash for the grip while the trigger sends the Creature.
// They do not show. The prompt of the mod for that place says what is true.
// One hint of the left button is true in each view: the prompt "Continue" of
// a text that waits for a click (text_click.cpp). It is the first line of
// the card of the hand that points, and no prompt of the mod takes its place.
//
// THE PROMPTS. A card shows what the controller can do now, as a button word
// and a short order: "Grip Take", "Grip Pull to fetch". The context comes
// from the mod's own state: the Hand's mode (as the glow reads it), the far
// target, the teleport and a dialog. The prompt of a target shows in the frame
// in which the target comes and stays while it is there. The other prompts
// show after the context held for a moment, for a few seconds, and only the
// first times (hint_card_math.h, PromptStep, TargetRule). A hint of the game for the same button
// takes the place of the prompt.
//
// THE KEYS of bwvr.ini:
//
//   hint_card=1          0 keeps the hints in the eye pictures
//   prompts=1            0 no prompts, 1 the first times, 2 always
//   hint_card_size_pct   the size of the cards, 50 to 200, 100 by default
//   prompt_timing=1      0 each prompt has a dwell, a hold and a count (it waits
//                        for its dwell, goes after its hold and after its
//                        count), 1 the prompt of a target shows in the frame
//                        in which the target comes, stays while it is there,
//                        and shows each time (hint_card_math.h, TargetRule).
//                        Ctrl and End switch it, with test_keys=1
//   hint_words=3         1 a target has one text: while the prompt of a target
//                        shows, it owns its button and the hint of the game for
//                        that button does not take its place. A hint of the
//                        game with no words (only "," or ".") never shows. 2
//                        is 1, and the prompt of a take also keeps the grip
//                        from the close of the grip until the Hand holds the
//                        object (hint_card_math.h, TakeKeepStep). 3 is 2, and
//                        the prompt of a fetch keeps the grip in the same way
//                        (FetchKeepStep), and a hint that a prompt owned does
//                        not show for 0.25 s after the prompt went
//                        (OwnedStale). 0 the hint of the game takes the place
//                        of the prompt. Ctrl and Home change it, with
//                        test_keys=1
//   hint_held_latch=1    1 the card keeps one text for one object in the
//                        Hand: a fetch in work ends in the frame in which
//                        the Hand holds the object, and the card has the
//                        words of the mod for that object until the game
//                        gives its hint for it. A far target that is not
//                        locked is no context while the Hand holds an
//                        object, and a frame with no words for the same
//                        object in the Hand keeps the words of the frame
//                        before, for kHeldGapSeconds at most. 0 each frame
//                        has the words of its own context, and a fetch in
//                        work waits for the hint of the game
//   text_click=1         0 gives the prompt "Continue" the rule of each other
//                        hint of the left button (text_click.cpp)
//   prompt_moves=1       1 the prompt of the land has the line of the walk
//                        with the stick while a push moves the player, and
//                        the line of A shows only while a press of A can move
//                        the player. 0 no line for the walk, and the line of A
//                        shows in each case. Ctrl, Shift and the period key
//                        change it, with test_keys=1
//   hint_learn=1         1 a line of a prompt that teaches an action goes
//                        away after the player did the action 3 times, and
//                        comes back after 10 minutes of play with no use of
//                        it. Each line shows in a lesson of the tutorial
//                        (hint_learn_math.h). The counts are in the file
//                        bwvr-hint-counts.ini beside bwvr.ini. 0 each line
//                        shows always, and the mod writes no counts
//   hint_counts_test_file  a desktop test puts the file of the counts at
//                        this full path, in the folder of its run
//   hint_card_style=1    1 the card is a parchment scroll with dark ink and a
//                        wax seal for each button word (card_scroll.h). 0 the
//                        plain dark card with white Segoe UI letters
//   hint_card_pictures=1  1 a line of a button has a small picture of the
//                        controller with that button lit, before the button
//                        word (hint_picture_math.h). 0 the button word only.
//                        The default comes from hint_controller (1 gives 1,
//                        0 gives 0, hint_model_math.h)
//   hint_card_save_test=0  1 saves each new picture of a card as
//                        bwvr-hintcard-draw-NNN-NNNNN.bmp (40 at most)
//   hint_card_fonts_test_dir  a desktop test loads the fonts of the scroll
//                        from this folder, not from bwvr-fonts
//
// With no headset (the desktop test) the route runs too. A capture frame
// saves each card as bwvr-hintcard-right-NNNNN.bmp or
// bwvr-hintcard-left-NNNNN.bmp, and the log gives its place.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "bookmark_aim.h"
#include "../vr/xr_screen.h"
#include "card_scroll.h"
#include "controller_hints.h"
#include "controllers.h"
#include "creature_command.h"
#include "creature_command_math.h"
#include "debug_menu.h"
#include "far_grab.h"
#include "forest_take.h"
#include "hint_card.h"
#include "hint_card_math.h"
#include "hint_learn_math.h"
#include "hint_model.h"
#include "hint_model_math.h"
#include "hint_picture_math.h"
#include "miracle.h"
#include "near_math.h"
#include "radial_menu.h"
#include "spell_book.h"
#include "temple.h"
#include "teleport.h"
#include "text_click.h"
#include "text_fit.h"
#include "tree_plant_math.h"
#include "village.h"

extern void ModLog(const char* format, ...);

// controllers.cpp: the grip pose of one hand (0 the hand that points, 1 the
// other hand) and the head center in the LOCAL space, and the length of the
// real hand.
bool ControllersCardPose(int which, float grip_position[3],
                         float grip_orientation[4], float head[3], bool* left);
// The orientation of the drawn hand of the same hand (hand_angle).
bool ControllersHandOrientation(int which, float out[4]);
int ControllersHandCm();
int ControllersHandScalePct();
void ControllersGesturePulse(float amplitude, float seconds);
// controllers.cpp: the grip of the pointing hand is closed, as the pump last
// saw it.
bool ControllersGripClosed();
// The press of the open hand on the Creature (creature_stroke_open), and
// whether the open hand slaps too (creature_open_slap).
bool ControllersOpenStrokeOn();
bool ControllersOpenSlap();
// controllers.cpp: a push of the stick of the other hand moves the player now.
bool ControllersWalkPossible();
// hand_direct.cpp: the Hand's point and what a press does there.
bool HandDirectGlowFacts(float point[3], float* length, int32_t* mode,
                         bool* holding, int* eye, uint64_t* frame);
// hand_direct.cpp: the CHand that the controller places.
void* HandDirectHand(bool* active);
// hand_direct.cpp: what the opening of the grip does with a tree in the Hand
// (tree_plant_math.h), or -1. And the A/B key of that text.
int HandDirectTreeVerdict();
bool HandDirectPalmOff();
// hand_direct.cpp, one target (docs/grab.md): the object that a press of the
// grip acts on at the Hand's point, or null. acts is false when the influence
// stops the press. And what a press of the grip does there, as a
// near_math::Kind.
void* HandDirectNearTargetObject(bool* acts);
int HandDirectPressKind();
void HandDirectTreeHintToggle();
void HandDirectRootsToggle();
// tabletop.cpp: the God view or the table makes the picture.
bool TabletopOwnsView();
// eye_capture.cpp
void EyeCaptureSaveUi(const char* name, uint64_t frame, int style,
                      const void* pixels, int pitch, uint32_t width,
                      uint32_t height);

namespace {

using bwvr::kHintCardHeight;
using bwvr::kHintCardWidth;

// --- the settings --------------------------------------------------------------

bool g_read = false;
bool g_on = true;        // hint_card
int g_prompts = 1;       // prompts
int g_size_pct = 100;    // hint_card_size_pct
bool g_toggled_off = false;  // the test key
bool g_test_keys = false;    // test_keys
int g_timing = 1;            // prompt_timing, and its test key
int g_words = 3;             // hint_words, and its test key
int g_held_latch = 1;        // hint_held_latch
int g_moves = 1;             // prompt_moves, and its test key
int g_learn = 1;             // hint_learn, or the game's ToolTips option
bool g_learn_game = true;    // hints_follow_game
int g_learn_level = -1;      // the ToolTips option that g_learn follows
bool g_palm_check = true;    // hint_palm_check (GameHintTrue, palm_off)
int g_style = 1;             // hint_card_style
int g_pictures = 1;          // hint_card_pictures
bool g_save_test = false;    // hint_card_save_test
bool g_saving = true;        // hint_card_saving
// A hint of the game that a prompt owned does not show for this long after
// the prompt went (hint_words=3, hint_card_math.h, OwnedStale).
const double kOwnedSeconds = 0.25;

// A file in the folder of the game, beside runblack.exe and bwvr.ini.
bool GameFile(const char* name, char* out, size_t size) {
  char path[MAX_PATH];
  const DWORD length = GetModuleFileNameA(nullptr, path, MAX_PATH);
  if (length == 0 || length >= MAX_PATH) return false;
  char* slash = strrchr(path, '\\');
  if (slash == nullptr) return false;
  slash[1] = 0;
  if (strlen(path) + strlen(name) >= size) return false;
  strcpy_s(out, size, path);
  strcat_s(out, size, name);
  return true;
}

int IniKey(const char* key, int fallback) {
  char path[MAX_PATH];
  if (!GameFile("bwvr.ini", path, sizeof(path))) return fallback;
  return static_cast<int>(GetPrivateProfileIntA("bwvr", key, fallback, path));
}

// --- the lines that the player knows (hint_learn=1, hint_learn_math.h) ---------

using hint_learn_math::kNoSkill;
using hint_learn_math::kSkills;

// The counts, and the play clock. They are in a small file of the mod beside
// bwvr.ini, never in the profile of the player and never in the registry. To
// show each line again, the player deletes the file.
const char kCountsFile[] = "bwvr-hint-counts.ini";
const char kCountsSection[] = "hint_counts";
char g_counts_path[MAX_PATH] = "";
hint_learn_math::Entry g_entries[kSkills];
double g_play = 0.0;          // seconds of play with a controller
double g_saved_play = 0.0;    // the play clock in the file
bool g_counts_dirty = false;  // a count changed since the last write
double g_last_write = 0.0;
bool g_write_failed = false;
// The file is written at most once in this many seconds, and when the play
// clock went this much past the file.
const double kWriteGapSeconds = 10.0;
const double kPlayWriteSeconds = 60.0;

void LoadCounts() {
  char path[MAX_PATH] = "";
  char ini[MAX_PATH];
  if (GameFile("bwvr.ini", ini, sizeof(ini))) {
    GetPrivateProfileStringA("bwvr", "hint_counts_test_file", "", path,
                             sizeof(path), ini);
  }
  if (path[0] == 0 && !GameFile(kCountsFile, path, sizeof(path))) return;
  strcpy_s(g_counts_path, path);
  char text[64];
  GetPrivateProfileStringA(kCountsSection, "play_seconds", "", text,
                           sizeof(text), g_counts_path);
  g_play = hint_learn_math::ParsePlay(text);
  g_saved_play = g_play;
  for (int s = 0; s < kSkills; ++s) {
    GetPrivateProfileStringA(kCountsSection, hint_learn_math::kSkillKey[s], "",
                             text, sizeof(text), g_counts_path);
    hint_learn_math::ParseEntry(text, g_play, &g_entries[s]);
  }
}

// Writes the whole file again: first to a file beside it, then in its place.
void SaveCounts() {
  if (g_counts_path[0] == 0 || g_write_failed) return;
  char next[MAX_PATH + 8];
  _snprintf_s(next, _TRUNCATE, "%s.new", g_counts_path);
  FILE* file = nullptr;
  bool ok = fopen_s(&file, next, "w") == 0 && file != nullptr;
  if (ok) {
    fprintf(file,
            "; The hint cards of the Black & White VR Mod: how many times you "
            "did the\n"
            "; action of each line, and the play time of the last time, in "
            "seconds.\n"
            "; Delete this file to show each line of the cards again.\n"
            "[%s]\nplay_seconds=%.0f\n",
            kCountsSection, g_play);
    for (int s = 0; s < kSkills; ++s) {
      fprintf(file, "%s=%d,%.0f\n", hint_learn_math::kSkillKey[s],
              g_entries[s].count, g_entries[s].last);
    }
    ok = fclose(file) == 0;
  }
  if (ok) {
    ok = MoveFileExA(next, g_counts_path,
                     MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH) != 0;
  }
  if (!ok) {
    g_write_failed = true;
    DeleteFileA(next);
    ModLog("hint card    : the mod cannot write the counts of the lines to %s "
           "(error %lu). The counts of this session are not kept",
           g_counts_path, GetLastError());
    return;
  }
  g_saved_play = g_play;
  g_counts_dirty = false;
}

void ReadSettings() {
  if (g_read) return;
  g_read = true;
  g_on = IniKey("hint_card", 1) != 0;
  g_prompts = IniKey("prompts", 1);
  if (g_prompts < 0 || g_prompts > 2) g_prompts = 1;
  g_test_keys = IniKey("test_keys", 0) != 0;
  g_timing = IniKey("prompt_timing", 1) != 0 ? 1 : 0;
  g_words = IniKey("hint_words", 3);
  if (g_words < 0 || g_words > 3) g_words = 3;
  g_held_latch = IniKey("hint_held_latch", 1) != 0 ? 1 : 0;
  ModLog("hint card    : hint_held_latch=%d, %s", g_held_latch,
         g_held_latch != 0
             ? "the card keeps one text for one object in the Hand: no "
               "prompt of a fetch for the object in the Hand, and a frame "
               "with no words keeps the words of the frame before for 0.10 s"
             : "each frame has the words of its own context");
  g_moves = IniKey("prompt_moves", 1) != 0 ? 1 : 0;
  g_learn_game = IniKey("hints_follow_game", 1) != 0;
  // With hints_follow_game=1 the game's ToolTips option chooses the rule
  // (HintCardFollowTooltips). Until the game has its options, a line goes
  // away when the player knows it, as with the default option of the game.
  g_learn = g_learn_game ? 1 : (IniKey("hint_learn", 1) != 0 ? 1 : 0);
  g_size_pct = IniKey("hint_card_size_pct", 100);
  g_palm_check = IniKey("hint_palm_check", 1) != 0;
  ModLog("hint card    : hint_palm_check=%d, %s", g_palm_check ? 1 : 0,
         g_palm_check ? "a grip hint of the game over the land does not show "
                        "while a press there acts on no object"
                      : "a grip hint of the game over the land shows");
  g_style = IniKey("hint_card_style", 1) != 0 ? 1 : 0;
  // The switch of the launcher gives the default (hint_model_math.h,
  // PicturesOfSwitch). hint_card_pictures itself still acts, for a test.
  g_pictures = IniKey("hint_card_pictures",
                      hint_model::PicturesOfSwitch(
                          IniKey("hint_controller", 1))) != 0
                   ? 1
                   : 0;
  ModLog("hint card    : hint_card_pictures=%d, %s", g_pictures,
         g_pictures != 0 ? "a line of a button has a small picture of the "
                           "controller with that button lit, before the "
                           "button word"
                         : "the lines have the button words only");
  g_save_test = IniKey("hint_card_save_test", 0) != 0;
  g_saving = IniKey("hint_card_saving", 1) != 0;
  ModLog("hint card    : hint_card_saving=%d, %s", g_saving ? 1 : 0,
         g_saving ? "while the game saves, the card of the pointing hand says "
                    "\"Saving...\""
                  : "the cards say nothing while the game saves");
  ModLog("hint card    : hint_card_style=%d, %s%s", g_style,
         g_style != 0 ? "the card is a parchment scroll with dark ink and a wax "
                        "seal for each button word"
                      : "the card is dark with white letters",
         g_save_test ? ". hint_card_save_test=1 saves each new picture of a "
                       "card"
                     : "");
  if (g_size_pct < 50) g_size_pct = 50;
  if (g_size_pct > 200) g_size_pct = 200;
  ModLog("hint card    : hint_card=%d, %s. prompts=%d, %s. The size is %d "
         "percent", g_on ? 1 : 0,
         g_on ? "with a controller the hints show on a card beside the wrist "
                "of each hand"
              : "the hints stay in the eye pictures",
         g_prompts,
         g_prompts == 0 ? "no controller prompts"
                        : (g_prompts == 1 ? "the prompts show the first times"
                                          : "the prompts always show"),
         g_size_pct);
  ModLog("hint card    : prompt_timing=%d, %s", g_timing,
         g_timing != 0 ? "the prompt of a target shows at once, stays while "
                         "the target is there, and shows each time"
                       : "each prompt waits for its dwell and goes after its "
                         "hold and its count");
  char owned[256] = "";
  if (g_words >= 3) {
    _snprintf_s(owned, _TRUNCATE,
                ". The prompt of a fetch keeps the grip from the end of the "
                "far target until the Hand holds the object. A hint that a "
                "prompt owned does not show for %.2f s after the prompt went",
                kOwnedSeconds);
  }
  ModLog("hint card    : hint_words=%d, %s%s%s", g_words,
         g_words != 0 ? "a target has one text: the prompt of the mod owns its "
                        "button, and a hint of the game with no words does not "
                        "show"
                      : "a hint of the game takes the place of the prompt for "
                        "the same button, and a hint with no words can show",
         g_words >= 2 ? ". The prompt of a take keeps the grip from the close "
                        "of the grip until the Hand holds the object"
                      : "",
         owned);
  ModLog("hint card    : prompt_moves=%d, %s", g_moves,
         g_moves != 0 ? "the prompt of the land has the line of the walk with "
                        "the stick while a push moves the player, and the line "
                        "of A shows only while a press of A can move the player"
                      : "the prompt of the land has no line for the walk with "
                        "the stick, and the line of A shows in each case");
  if (g_learn_game) {
    ModLog("hint card    : hints_follow_game=1, the ToolTips option of the "
           "game chooses whether a line goes away when the player knows it. "
           "All ToolTips: each line shows always. The other options: a line "
           "goes away. hint_learn does not act");
  }
  if (g_learn == 0) {
    ModLog("hint card    : hint_learn=0, each line of the cards shows always. "
           "The mod counts no actions and writes no file of the counts");
    return;
  }
  LoadCounts();
  char counts[320] = "";
  for (int s = 0; s < kSkills; ++s) {
    char one[48];
    _snprintf_s(one, _TRUNCATE, "%s%s %d", s > 0 ? ", " : "",
                hint_learn_math::kSkillKey[s], g_entries[s].count);
    strncat_s(counts, one, _TRUNCATE);
  }
  ModLog("hint card    : hint_learn=1, a line that teaches an action goes away "
         "after the player did the action %d times, and comes back after %.0f "
         "s of play with no use of it. In a lesson of the tutorial each line "
         "shows. The counts are in %s: %.0f s of play, %s",
         hint_learn_math::kUses, hint_learn_math::kComebackSeconds,
         g_counts_path[0] != 0 ? g_counts_path : "no file", g_play, counts);
}

// --- the words -----------------------------------------------------------------

// The two cards: the hand that points, and the other hand.
enum { kPointing = 0, kOther = 1, kHands = 2 };

// The tone of a button word: the color of its badge. The trigger is green and
// the grip is gold, as the glow at the Hand's point (hand_glow.cpp).
enum Tone { kToneNone, kToneAction, kToneGrab, kToneOther };

const int kMaxLines = 4;
const int kMaxGameLines = 3;
struct Line {
  wchar_t button[24];  // empty for a line with no button
  wchar_t text[96];
  int tone;
  uint32_t code;       // the mouse button code of a hint of the game, or 0
  bool click;          // the prompt of a text that waits for a click
  int skill;           // the action that a prompt teaches, or kNoSkill
  int picture;         // the picture of the button (PictureOf), or 0
};
struct Content {
  int count;
  Line line[kMaxLines];
};

void SetLine(Line* line, const wchar_t* button, const wchar_t* text, int tone,
             uint32_t code) {
  memset(line, 0, sizeof(*line));
  if (button != nullptr) wcsncpy_s(line->button, button, _TRUNCATE);
  if (text != nullptr) wcsncpy_s(line->text, text, _TRUNCATE);
  line->tone = line->button[0] != 0 ? tone : kToneNone;
  line->code = code;
  line->skill = kNoSkill;
}

bool SameContent(const Content& a, const Content& b) {
  if (a.count != b.count) return false;
  for (int i = 0; i < a.count; ++i) {
    if (a.line[i].tone != b.line[i].tone ||
        a.line[i].picture != b.line[i].picture ||
        wcscmp(a.line[i].button, b.line[i].button) != 0 ||
        wcscmp(a.line[i].text, b.line[i].text) != 0) {
      return false;
    }
  }
  return true;
}

// --- the frame ------------------------------------------------------------------

uint64_t g_frame = 0;
bool g_to_headset = false;
bool g_projection = false;
bool g_capture = false;
bool g_route = false;        // the hints of this frame go to the cards
uint64_t g_route_frame = 0;

// The hints of the game in this frame. The first eye pass that gives one is
// the only one that counts, so each hint is taken once.
Content g_noted = {};
int g_noted_eye = -1;
// The game's hints stay this many frames after the last one came, so a frame
// with no draw of the tooltip does not blink the card.
const int kHoldFrames = 4;
Content g_game = {};
int g_game_age = 0;

// What the Hand can do now, latched inside the left eye pass.
bool g_have_facts = false;
uint64_t g_facts_frame = 0;
int32_t g_facts_mode = 0;
bool g_facts_holding = false;
void* g_facts_held = nullptr;  // the object in the Hand at that time

// ONE TEXT FOR ONE OBJECT IN THE HAND (hint_held_latch). The context of a
// frame comes from the facts of that frame. The game gives its hint for the
// object in the Hand 0 to 6 frames after the Hand has it, and while the aim
// turns it can give no hint for the grip for a frame or two. So:
//   - THE OBJECT OF A FETCH. A fetch in work ends in the frame in which the
//     Hand holds the object: it does not wait for the hint of the game, and
//     it does not start again while the Hand holds an object. From that
//     frame until the game gives a new hint for the grip (kTakeKeepSeconds
//     at most), the line of the grip has the words of the mod for the object
//     in the Hand (HoldWords): the words of a tree that the opening does not
//     plant, as the card gives them to the hint of the game, the line of a
//     take from a forest, or the line of the object in the Hand. The hint
//     of the take that the prompt owned does not show (OwnedStale).
//   - A far target that is not locked is no context while the Hand holds an
//     object: the far grab is not ready then, and its state is one frame
//     old.
//   - A frame with no words on the pointing card, with the same object in
//     the Hand as the last frame with words, keeps those words for
//     kHeldGapSeconds at most. A card with no words between two hints of
//     the game for the same object is a blink.
const int kHandHeldObject = 0x4904;  // CHand: the object in the Hand
const double kHeldGapSeconds = 0.10;
void* g_hold_object = nullptr;    // the object of the fetch, in the Hand
double g_hold_since = 0.0;
uint64_t g_hold_frame = 0;
uint64_t g_hold_frames = 0;       // frames with the words of the mod
uint64_t g_holds = 0;
Content g_held_words = {};
void* g_held_words_object = nullptr;
double g_held_words_time = 0.0;
bool g_held_gap = false;          // the card keeps the words in this gap
uint64_t g_held_gap_start = 0;
uint64_t g_held_gaps = 0;         // gaps that the card kept words in
uint64_t g_held_gap_frames = 0;
uint64_t g_far_held_frames = 0;   // frames with a far target and an object
int g_held_logs = 0;
const int kMaxHeldLogs = 60;

// --- the prompts -----------------------------------------------------------------

enum Context {
  kCtxNone,
  kCtxDialog,    // a dialog box is up, and the controller points at it
  kCtxTeleport,  // the player aims the teleport
  kCtxFar,       // a far object is the target
  kCtxCollect,   // the Hand is on a pile, a field or a fish farm
  kCtxTake,      // the Hand is on an object that the grip can take
  kCtxHolding,   // the Hand holds an object
  kCtxCreature,  // the Hand touches the Creature
  kCtxLand,      // the Hand is over the land, empty
  // The Creature commands (creature_command.cpp), while the leash is on.
  kCtxCommand,      // the aim is on an object the Creature can act on
  kCtxLeashOff,     // the aim is on the player's own Creature
  kCtxCommandAim,   // the trigger is held, and the arc shows the land
  kCtxLeashedLand,  // the Hand is over the land, empty, with the leash on
  kCtxLeashBack,    // the leash is tied, and the aim is on its object or on
                    // the Creature
  // A miracle, or a one-off seed, is in the Hand (miracle.cpp). Its lines
  // show for as long as it is there: a player with a miracle in the Hand
  // must always see how to cast it and how to cancel it.
  kCtxMiracle,
  // The Hand's point is at the totem of the Village Centre or at a miracle
  // icon of a Worship Site, or the Hand moves the totem (village.cpp). The
  // lines stay while the Hand is there: the card shows the value of the
  // totem, as the tooltip of the game does.
  kCtxVillage,
  // The pointing hand points with a ray in a room of the Temple (temple.cpp).
  kCtxTemple,
  // The Hand's point is at the door of the Temple or at a leash post, on the
  // land (temple.cpp).
  kCtxTempleLand,
  // The spell book is open at the other hand (spell_book.cpp), or the game
  // refused a miracle of the book a moment ago. Its lines name the miracle
  // under the pointing hand.
  kCtxBook,
  // The seal with the plus of the sheet of the places waits for the grip at
  // the aim of the pointing hand (bookmark_aim.cpp).
  kCtxMark,
  // A fight of Creatures: a tap of B opens the book of the moves
  // (spell_book_fight=1). The game gives the lines of the attack and the
  // block.
  kCtxFight,
  kContexts
};
// PromptStep counts the shows of each context, and it takes a context past
// its table for no context.
static_assert(kContexts <= hint_card_math::kMaxContexts,
              "each context has a place in the table of PromptStep");

const char* const kContextName[kContexts] = {
    "none",   "a dialog box",  "the teleport aim", "a far target",
    "a bulk source", "an object to take", "an object in the Hand",
    "the Creature", "the land", "a target of the Creature",
    "the leashed Creature", "the aim of a Creature command",
    "the land, with the leash on", "a leash that is tied to an object",
    "a miracle in the Hand", "the totem or a miracle icon",
    "a room of the Temple", "the door of the Temple or a leash post",
    "the spell book", "the aim of a new bookmark", "a fight of Creatures"};

// The dwell, the hold and the count of each context (PromptStep).
const hint_card_math::PromptRule kRules[kContexts] = {
    {0.0f, 0.0f, 0},   // none
    {0.5f, 6.0f, 2},   // dialog
    {0.3f, 5.0f, 3},   // teleport
    {0.3f, 5.0f, 4},   // far
    {0.3f, 5.0f, 3},   // collect
    {0.3f, 4.0f, 4},   // take
    {0.6f, 4.0f, 3},   // holding
    {0.3f, 5.0f, 3},   // creature
    {1.5f, 6.0f, 3},   // land
    {0.3f, 5.0f, 4},   // command
    {0.3f, 5.0f, 3},   // leash off
    {0.3f, 5.0f, 3},   // command aim
    {1.0f, 6.0f, 4},   // leashed land
    {0.3f, 5.0f, 4},   // leash back
    {0.0f, 5.0f, 4},   // miracle: it always shows (HintCardEndFrame)
    {0.0f, 5.0f, 4},   // village: it always shows too
    {0.5f, 6.0f, 3},   // a room of the Temple
    {0.3f, 5.0f, 4},   // the door of the Temple or a leash post
    {0.0f, 5.0f, 4},   // the spell book: it always shows too
    {0.0f, 5.0f, 4},   // the aim of a new bookmark: it always shows too
    {1.0f, 6.0f, 4},   // a fight of Creatures
};

// True for a context about a thing that the Hand or the aim is on. The
// prompts of the others (the empty land, an object in the Hand, a dialog box,
// the teleport aim) keep their dwell, their hold and their count, so they do
// not stay in the way (hint_card_math.h, TargetRule).
bool IsTargetContext(int context) {
  switch (context) {
    case kCtxFar:
    case kCtxCollect:
    case kCtxTake:
    case kCtxCreature:
    case kCtxCommand:
    case kCtxLeashOff:
    case kCtxCommandAim:
    case kCtxLeashBack:
    case kCtxMiracle:
    case kCtxVillage:
    case kCtxTempleLand:
    case kCtxBook:
    case kCtxMark:
      return true;
    default:
      return false;
  }
}

// The words of the last target, and the time of the last frame that had them
// (hint_card_math.h, LingerOpen). The Hand at the edge of a target leaves it
// and comes back: for this long the card keeps the words.
const double kLingerSeconds = 0.15;
const float kFadeInTargetSeconds = 0.10f;
double g_target_time = 0.0;
Content g_target_words[2] = {};  // the cards of kPointing and kOther

// The timing log: one line when the context of the Hand changes, and one when
// the words of the pointing card change (the frames between them are the wait
// of the player).
int g_raw_context = -1;
uint64_t g_raw_frame = 0;
double g_raw_time = 0.0;
Content g_timing_words = {};
int g_timing_logs = 0;
const int kMaxTimingLogs = 400;

// THE TAKE IN WORK (hint_card_math.h, TakeKeepStep): the context of the take
// stays from the close of the grip until the Hand holds the object, for this
// long at most.
const double kTakeKeepSeconds = 1.0;
hint_card_math::TakeKeep g_take_keep;
uint64_t g_take_keep_frame = 0;  // the frame of the close
uint64_t g_take_keep_frames = 0;
uint64_t g_take_keeps = 0;
int g_take_keep_logs = 0;
const int kMaxTakeKeepLogs = 60;

// THE FETCH IN WORK (hint_card_math.h, FetchKeepStep): the context of the
// fetch stays from the end of the far target until the Hand holds the object,
// for kTakeKeepSeconds at most.
hint_card_math::TakeKeep g_fetch_keep;
bool g_fetch_prompt = false;  // the prompt of the last frame was "Pull to fetch"
bool g_fetch_kept = false;    // the context of this frame is a fetch in work
uint64_t g_fetch_keep_frame = 0;  // the frame in which the far target went
uint64_t g_fetch_keep_frames = 0;
uint64_t g_fetch_keeps = 0;

// THE HINTS THAT A PROMPT OWNED (hint_card_math.h, OwnedStale): the lines of
// the game for a button of the prompt of a target ("Pick Up" for the prompt
// "Take"). The game still gives such a line in the first frames with the
// object in the Hand, and for some frames after the target went. A line stays
// here while the game gives it with no break, for kOwnedSeconds at most after
// the prompt went.
struct OwnedLine {
  Line line;
  bool owned;           // a prompt owned it in the last frame
  bool touched;         // the frame before this one had the line
  double went;          // the first frame with no prompt that owns it
  uint64_t went_frame;
  int hidden;           // frames on which it did not show after the prompt
};
OwnedLine g_owned[kMaxGameLines] = {};
int g_owned_count = 0;
uint64_t g_stale_hints = 0;
int g_stale_logs = 0;
const int kMaxStaleLogs = 60;

hint_card_math::PromptState g_prompt_state;
int g_prompt_shown = kCtxNone;
uint64_t g_prompt_shows[kContexts] = {0};

// The interface hand modes that the glow reads (hand_glow.cpp).
const int32_t kModeLand = hint_card_math::kHandModeLand;
const int32_t kModeTake = 9;
const int32_t kModeBulk = 0x0D;
const int32_t kModeCreature = hint_card_math::kHandModeCreature;

double NowSeconds() {
  static LARGE_INTEGER frequency = {};
  if (frequency.QuadPart == 0) QueryPerformanceFrequency(&frequency);
  LARGE_INTEGER count;
  QueryPerformanceCounter(&count);
  return static_cast<double>(count.QuadPart) /
         static_cast<double>(frequency.QuadPart);
}

// The game's land drag moves the view now: not in the God view, not on the
// table, and not while the trigger commands the leashed Creature.
bool TriggerDragsLand() {
  return !TabletopOwnsView() && !CreatureCommandLeashOn();
}

int ContextNow() {
  float from[3], to[3], units = 0.0f;
  // The aim of a new bookmark has the ray of a menu, and its own lines.
  {
    MiracleLine lines[kMiracleLines];
    if (BookmarkAimHint(lines) > 0) return kCtxMark;
  }
  // The ray of a dialog box, or of a room of the Temple. A dialog box in the
  // Temple keeps the lines of a dialog box. The ray of the circle of a Storm
  // or a shield keeps the lines of the miracle.
  if (ControllersMenuRay(from, to, &units) && !ControllersRayIsMiracleAim()) {
    return TempleCardRoom() >= 0 ? kCtxTemple : kCtxDialog;
  }
  if (TeleportAiming()) return kCtxTeleport;
  {
    MiracleLine lines[kMiracleLines];
    if (SpellBookHint(lines) > 0) return kCtxBook;
    if (MiracleHint(lines) > 0) return kCtxMiracle;
    if (VillageHint(lines) > 0) return kCtxVillage;
    if (TempleLandHint(lines) > 0) return kCtxTempleLand;
  }
  const int command = CreatureCommandHint();
  if (command == kCommandHintAim) return kCtxCommandAim;
  FarDraw far_draw = {};
  if (FarGrabDrawState(&far_draw) && far_draw.active && far_draw.valid) {
    const bool held = g_have_facts && g_facts_frame == g_frame &&
                      g_facts_holding;
    if (!(g_held_latch != 0 && held && !far_draw.locked)) return kCtxFar;
    ++g_far_held_frames;
    if (g_held_logs < kMaxHeldLogs) {
      ++g_held_logs;
      ModLog("hint card    : frame %llu, the far target %p is no context: the "
             "Hand holds %p, and the far grab has no lock (hint_held_latch=1)",
             g_frame, far_draw.target, g_facts_held);
    }
  }
  if (command == kCommandHintObject) return kCtxCommand;
  if (command == kCommandHintCreature) return kCtxLeashOff;
  if (command == kCommandHintTied || command == kCommandHintTiedCreature) {
    return kCtxLeashBack;
  }
  if (!g_have_facts || g_facts_frame != g_frame) return kCtxNone;
  if (g_facts_holding) return kCtxHolding;
  if (SpellBookFightNow()) return kCtxFight;
  switch (g_facts_mode) {
    case kModeTake:
      return kCtxTake;
    case kModeBulk:
      return kCtxCollect;
    case kModeCreature:
      return kCtxCreature;
    case kModeLand:
      return command == kCommandHintLeashed ? kCtxLeashedLand : kCtxLand;
    default:
      return kCtxNone;
  }
}

// The card of a control: the button of the game menu, the grip that moves the
// land, the stick of the walk and the control of the ring are on the
// controller of the other hand. The menu button of the left controller is on
// the pointing hand of a left handed player.
int WordHand(int word) {
  if (word == kWordMenu && ControllerHintMenuOnPointing()) return kPointing;
  return word == kWordMenu || word == kWordWorld || word == kWordRing ||
                 word == kWordWalk || word == kWordBook
             ? kOther
             : kPointing;
}

// The lines of a prompt. The texts are short orders, in Simplified Technical
// English. A line for a button that the controller does not have is left out.
// skill: the action that the line teaches, for hint_learn (hint_learn_math.h).
void AddPrompt(Content cards[kHands], int word, const wchar_t* text, int tone,
               int skill = kNoSkill) {
  Content* out = &cards[WordHand(word)];
  if (out->count >= kMaxLines) return;
  const wchar_t* button = ControllerHintWord(word);
  if (button == nullptr) return;
  // A hint of the game for the same button says what the button does now.
  for (int i = 0; i < out->count; ++i) {
    if (wcscmp(out->line[i].button, button) == 0) return;
  }
  Line* line = &out->line[out->count++];
  SetLine(line, button, text, tone, 0);
  line->skill = skill;
}

// The line of A on the land: the teleport, or the old jump of the game with
// teleport=0. With prompt_moves=1 it shows only while a press of A can move
// the player (TeleportPossible).
void AddJumpPrompt(Content cards[kHands]) {
  if (g_moves != 0 && !TeleportPossible()) return;
  const bool teleport = TeleportOwnsA();
  AddPrompt(cards, kWordJump, teleport ? L"Teleport" : L"Jump", kToneOther,
            teleport ? hint_learn_math::kSkillTeleport : kNoSkill);
}

// A line for two presses of a button, one soon after the other: the word of
// the button with "x2". It has its own line beside the line of one press.
void AddPromptTwice(Content cards[kHands], int word, const wchar_t* text,
                    int tone) {
  Content* out = &cards[WordHand(word)];
  if (out->count >= kMaxLines) return;
  const wchar_t* button = ControllerHintWord(word);
  if (button == nullptr) return;
  wchar_t twice[24];
  swprintf_s(twice, L"%.18s x2", button);
  for (int i = 0; i < out->count; ++i) {
    if (wcscmp(out->line[i].button, twice) == 0) return;
  }
  SetLine(&out->line[out->count++], twice, text, tone, 0);
}

// A line for a button that stays down: the word of the button with "hold".
// It has its own line beside the line of a short press.
void AddPromptHold(Content cards[kHands], int word, const wchar_t* text,
                   int tone) {
  Content* out = &cards[WordHand(word)];
  if (out->count >= kMaxLines) return;
  const wchar_t* button = ControllerHintWord(word);
  if (button == nullptr) return;
  wchar_t hold[24];
  swprintf_s(hold, L"%.18s hold", button);
  for (int i = 0; i < out->count; ++i) {
    if (wcscmp(out->line[i].button, hold) == 0) return;
  }
  SetLine(&out->line[out->count++], hold, text, tone, 0);
}

// The lines of the trigger on a target of a command: one press sends the
// Creature, and two presses tie the leash when the leash can go on it.
void AddCommandPrompts(Content cards[kHands]) {
  AddPrompt(cards, kWordAction, L"Send the Creature", kToneAction,
            hint_learn_math::kSkillSend);
  if (CreatureCommandCanTie()) {
    AddPromptTwice(cards, kWordAction, L"Tie the leash", kToneAction);
  }
}

// The lines of the trigger while the leash is tied to an object.
void AddLeashBackPrompts(Content cards[kHands]) {
  if (CreatureCommandHint() == kCommandHintTiedCreature) {
    AddPrompt(cards, kWordAction, L"Take the leash back", kToneAction);
  } else {
    AddPromptTwice(cards, kWordAction, L"Take the leash back", kToneAction);
  }
}

// THE LINE OF THE GRIP AT A TARGET OF A COMMAND (command_look=1). The grip
// has no far target here. So the line of the grip says what the grip does at
// the Hand's point, or why it does nothing at the target of the trigger: the
// target is past the range of the grab from a distance (far_grab_max_m), or
// the Hand cannot take it (the object that holds the tied leash, a house,
// a target outside the influence). The line of nothing has the tone of the
// other buttons, not the gold of the grip.
void AddCommandGripPrompt(Content cards[kHands]) {
  if (!CreatureCommandLookOn()) return;
  bool acts = false;
  if (HandDirectNearTargetObject(&acts) != nullptr && acts) {
    switch (HandDirectPressKind()) {
      case near_math::kHold:
        AddPrompt(cards, kWordGrab, L"Take", kToneGrab,
                  hint_learn_math::kSkillTake);
        return;
      case near_math::kTake:
        AddPrompt(cards, kWordGrab, L"Hold to collect", kToneGrab,
                  hint_learn_math::kSkillCollect);
        return;
      case near_math::kTap:
        AddPrompt(cards, kWordGrab, L"Activate", kToneGrab);
        return;
      default:
        break;
    }
  }
  AddPrompt(cards, kWordGrab,
            CreatureCommandGripAt() == command_math::kGripTooFar
                ? L"Too far to take"
                : L"Cannot take",
            kToneOther);
}

// THE WORDS OF THE MOD for the object in the Hand (hint_held_latch), while
// the game has no hint for it yet: the words of a tree that the opening does
// not plant (the card gives them to the hint of the game too), the line of a
// take from a forest, or the line of the object in the Hand.
const wchar_t* HoldWords() {
  const int verdict = HandDirectTreeVerdict();
  const wchar_t* tree =
      verdict > 0 ? tree_plant_math::VerdictText(verdict) : nullptr;
  if (tree != nullptr) return tree;
  const wchar_t* forest = ForestTakeHint();
  if (forest != nullptr) return forest;
  if (verdict == tree_plant_math::kPlants) return L"Open to plant";
  return L"Open to drop";
}

// The hand mode of the game says that the Hand is on an object to take or on
// a bulk source, but the press of the grip is a tap or a click: a bell of a
// quest, or a house that only a script watches. So the press decides the line
// of the grip.
bool GripTapsHere() {
  bool acts = false;
  return HandDirectNearTargetObject(&acts) != nullptr && acts &&
         HandDirectPressKind() == near_math::kTap;
}

void AddPrompts(Content cards[kHands], int context, bool first_show) {
  if ((context == kCtxCollect || context == kCtxTake) && GripTapsHere()) {
    AddPrompt(cards, kWordGrab, L"Activate", kToneGrab);
    return;
  }
  switch (context) {
    case kCtxDialog:
      AddPrompt(cards, kWordAction, L"Select", kToneAction);
      break;
    case kCtxTemple:
      // With temple_click=1 the trigger and the grip both click. With the
      // plain buttons the grip is the Action button of the game.
      AddPrompt(cards, TempleClick() != 0 ? kWordAction : kWordGrab, L"Select",
                kToneAction);
      AddPrompt(cards, kWordRing, L"Rooms", kToneOther);
      AddPrompt(cards, kWordMenu,
                TempleCardRoom() == 0 ? L"Leave the Temple"
                                      : L"Back to the hall",
                kToneOther);
      break;
    case kCtxTeleport:
      AddPrompt(cards, kWordJump, L"Release to go", kToneOther,
                hint_learn_math::kSkillTeleport);
      break;
    case kCtxFar: {
      // THE FETCH IN WORK: the far target is gone, and the object comes to
      // the Hand. The line of the fetch stays.
      if (g_fetch_kept) {
        AddPrompt(cards, kWordGrab, L"Pull to fetch", kToneGrab,
                  hint_learn_math::kSkillFetch);
        break;
      }
      // A scroll in the aim takes a closed grip with no pull, and so does a
      // bulk source. All other far targets come to the Hand with a pull.
      FarDraw far_draw = {};
      FarGrabDrawState(&far_draw);
      // THE STAY: the grip holds the Creature, and the opening lets it go.
      if (far_draw.stay) {
        AddPrompt(cards, kWordGrab, L"Open to let it go", kToneGrab);
        break;
      }
      // The player's own Creature in the aim: the grip changes the leash, as
      // a click on the Creature does in the plain game.
      AddPrompt(cards, kWordGrab,
                far_draw.leash == 1 ? L"Put the leash on"
                : far_draw.leash == 2 ? L"Take the leash off"
                : far_draw.leash == 3 ? L"Take the leash back"
                : far_draw.touch ? L"Activate"
                // The totem is a source of a take too, but the grip sets
                // its value (totem_take, village.cpp).
                : far_draw.bulk && VillageIsTotem(far_draw.target)
                    ? L"Hold, then move up or down"
                : far_draw.bulk ? L"Hold to collect"
                                : L"Pull to fetch",
                kToneGrab,
                far_draw.leash != 0 || far_draw.touch ? kNoSkill
                : far_draw.bulk ? hint_learn_math::kSkillCollect
                                : hint_learn_math::kSkillFetch);
      // A grip that stays closed on the Creature makes it stay
      // (creature_hold_stay=1).
      if (far_draw.hold) {
        AddPromptHold(cards, kWordGrab, L"Make it stay", kToneGrab);
      }
      // With the leash on the Hand, a short press of the trigger on the
      // Creature takes the leash off too.
      if (CreatureCommandHint() == kCommandHintCreature) {
        AddPrompt(cards, kWordAction, L"Take the leash off", kToneAction);
      }
      // With the leash on, the trigger sends the Creature to the same object.
      if (CreatureCommandHint() == kCommandHintObject) {
        AddCommandPrompts(cards);
      }
      // With the leash tied to an object, the trigger takes it back.
      if (CreatureCommandHint() == kCommandHintTied ||
          CreatureCommandHint() == kCommandHintTiedCreature) {
        AddLeashBackPrompts(cards);
      }
      break;
    }
    case kCtxCollect:
      AddPrompt(cards, kWordGrab, L"Hold to collect", kToneGrab,
                hint_learn_math::kSkillCollect);
      break;
    case kCtxTake:
      AddPrompt(cards, kWordGrab, L"Take", kToneGrab,
                hint_learn_math::kSkillTake);
      break;
    case kCtxHolding: {
      // A tree in a forest, or the bundle of a take from a forest: the grip
      // collects, and the opening stops the take (forest_take.cpp).
      const wchar_t* forest = ForestTakeHint();
      AddPrompt(cards, kWordGrab, forest != nullptr ? forest : L"Open to drop",
                kToneGrab,
                forest != nullptr ? kNoSkill : hint_learn_math::kSkillDrop);
      break;
    }
    case kCtxCreature:
      // THE STROKE WITH THE OPEN HAND (creature_stroke_open): the mod holds
      // the press, so the open hand strokes with no button. With
      // creature_open_slap=1 a fast hit of the open hand slaps. With 0 a slap
      // needs the grip.
      if (ControllersOpenStrokeOn()) {
        Content* out = &cards[kPointing];
        const bool open_slap = ControllersOpenSlap();
        if (out->count < kMaxLines) {
          SetLine(&out->line[out->count++], nullptr,
                  open_slap ? L"Move slowly to stroke"
                            : L"Move the hand to stroke",
                  kToneNone, 0);
        }
        if (open_slap) {
          if (out->count < kMaxLines) {
            SetLine(&out->line[out->count++], nullptr, L"Hit fast to slap",
                    kToneNone, 0);
          }
        } else {
          AddPrompt(cards, kWordGrab, L"Close and swing to slap", kToneGrab);
        }
        break;
      }
      // The touch of the Creature is the game's right press, so it is the
      // grip. The game's own hint there is "Interact" for that button.
      AddPrompt(cards, kWordGrab, L"Stroke or slap", kToneGrab);
      break;
    case kCtxLand:
      // The control that moves the land: the trigger in the immersive
      // view, and the grip of the other hand in the God view and on the
      // table.
      if (TriggerDragsLand()) {
        AddPrompt(cards, kWordAction, L"Move the land", kToneAction);
      } else {
        AddPrompt(cards, kWordWorld, L"Move the land", kToneGrab,
                  hint_learn_math::kSkillWorld);
      }
      // The walk with the stick of the other hand (move_stick), while a push
      // of the stick moves the player.
      if (g_moves != 0 && ControllersWalkPossible()) {
        AddPrompt(cards, kWordWalk, L"Move", kToneOther,
                  hint_learn_math::kSkillWalk);
      }
      AddJumpPrompt(cards);
      // The two menus of the other hand: the ring (the Temple, the Creature,
      // the leashes and more) and the menu of the game.
      AddPrompt(cards, kWordRing, L"Ring menu", kToneOther,
                hint_learn_math::kSkillRing);
      // The spell book (spell_book.cpp), while a press can open it: a tap of
      // B on the pointing hand, and the first face button of the other hand.
      if (SpellBookTapCanOpen()) {
        AddPrompt(cards, kWordGesture, L"Tap for spells", kToneOther);
      }
      if (SpellBookCanOpen()) {
        AddPrompt(cards, kWordBook, L"Spells", kToneOther);
      }
      if (first_show) AddPrompt(cards, kWordMenu, L"Game menu", kToneOther);
      break;
    case kCtxCommand:
      AddCommandPrompts(cards);
      AddCommandGripPrompt(cards);
      break;
    case kCtxLeashBack:
      AddLeashBackPrompts(cards);
      // A grip on your Creature changes the leash when the grab from a
      // distance has it as its target. So only the object that holds the
      // leash gets the line of the grip.
      if (CreatureCommandHint() == kCommandHintTied) {
        AddCommandGripPrompt(cards);
      }
      break;
    case kCtxLeashOff:
      AddPrompt(cards, kWordAction, L"Take the leash off", kToneAction);
      break;
    case kCtxCommandAim:
      AddPrompt(cards, kWordAction, L"Release to send", kToneAction,
                hint_learn_math::kSkillSend);
      break;
    case kCtxMiracle:
    case kCtxTempleLand:
    case kCtxVillage:
    case kCtxBook:
    case kCtxMark: {
      // The lines come from miracle.cpp: what the grip does with this
      // miracle now, why the game refused the last cast, and the cancel. Or
      // from village.cpp: what the grip does at the totem or at a miracle
      // icon.
      MiracleLine lines[kMiracleLines];
      // Or from temple.cpp: the door of the Temple or a leash post.
      // Or from spell_book.cpp: the miracle under the pointing hand.
      // Or from bookmark_aim.cpp: the grip sets a bookmark, and B stops.
      const int count = context == kCtxMiracle      ? MiracleHint(lines)
                        : context == kCtxTempleLand ? TempleLandHint(lines)
                        : context == kCtxBook       ? SpellBookHint(lines)
                        : context == kCtxMark       ? BookmarkAimHint(lines)
                                                    : VillageHint(lines);
      for (int i = 0; i < count; ++i) {
        if (lines[i].word >= 0) {
          AddPrompt(cards, lines[i].word, lines[i].text,
                    lines[i].word == kWordGrab     ? kToneGrab
                    : lines[i].word == kWordAction ? kToneAction
                                                   : kToneOther);
        } else {
          Content* out = &cards[kPointing];
          if (out->count < kMaxLines) {
            SetLine(&out->line[out->count++], L"", lines[i].text, kToneNone, 0);
          }
        }
      }
      break;
    }
    case kCtxFight:
      if (SpellBookTapCanOpen()) {
        AddPrompt(cards, kWordGesture, L"Tap for the moves", kToneOther);
      }
      break;
    case kCtxLeashedLand:
      // A tap sends the Creature to the aim, and a hold shows the arc.
      AddPrompt(cards, kWordAction, L"Send the Creature", kToneAction,
                hint_learn_math::kSkillSend);
      AddJumpPrompt(cards);
      break;
    default:
      break;
  }
}

// --- the picture -----------------------------------------------------------------

// The layout, in pixels of the card. kPixelsPerMeter makes a capital letter
// about 8 mm high in the room at 100 percent: 0.8 degrees at arm's length.
const float kPixelsPerMeter = 4000.0f;
const float kMostWidth = 0.19f;   // meters, at 100 percent
const float kGap = 0.03f;         // meters from the outline of the hand
const float kSideExcess = 0.04f;  // meters of extent before a change of side
const float kMinEyeDistance = 0.15f;
// A card this near to a point of the other hand in the view does not show.
const float kOtherHandMargin = 0.01f;
const int kPad = 18;
const int kRow = 66;
const int kBadgeHeight = 50;
const int kBadgePad = 16;
const int kBadgeGap = 16;
const int kTextEm = 44;
const int kBadgeEm = 34;
const float kCardRadius = 24.0f;
const float kBadgeRadius = 16.0f;
const float kCardAlpha = 0.86f;
// The scroll (hint_card_style=1) keeps the grid above: the row, the height of
// a seal (kBadgeHeight) and the pad. Its capital letter has the height of the
// capital letter of Segoe UI at kTextEm, and the seal word that of kBadgeEm.
// The rolls and the shadow add the margins of card_scroll.h. The paper is
// opaque.
const int kScrollTextCap = 31;
const int kScrollSealCap = 23;
const int kScrollSealMin = kBadgeHeight + 12;  // the narrowest seal
const int kScrollSealPad = 22;  // from the end of a seal to its word
// THE PICTURES OF THE BUTTONS (hint_card_pictures=1, hint_picture_math.h).
// A line of a button has a picture of hint_picture::kSize px before its
// badge or seal, in the middle of the row. While one line of a card has a
// picture, each line of a button has the place of a picture, so the badges
// and the seals stay in one column.
// A soft fade: the card comes in 0.25 s and goes in 0.35 s, in place.
const float kFadeInSeconds = 0.25f;
const float kFadeOutSeconds = 0.35f;

HDC g_dc = nullptr;
HBITMAP g_dib = nullptr;
uint32_t* g_bits = nullptr;  // the GDI picture: white letters on black
HFONT g_text_font = nullptr;
HFONT g_badge_font = nullptr;
bool g_raster_failed = false;
HFONT g_scroll_text_font = nullptr;
HFONT g_scroll_seal_font = nullptr;
int g_scroll_text_ascent = 0;
int g_scroll_seal_ascent = 0;
int g_scroll_text_height = 0;
int g_scroll_seal_height = 0;
bool g_scroll_failed = false;
// The cost of a redraw of a card picture, for the log and the report.
int g_draw_logs = 0;
const int kMaxDrawLogs = 24;
uint64_t g_draws = 0;
double g_draw_ms = 0.0;
double g_draw_most_ms = 0.0;
int g_saved_draws = 0;
const int kMaxSavedDraws = 40;

// One card. base is the picture, color multiplied by alpha, BGRA, at full
// strength. staged is the picture as it goes to the headset, with the fade.
struct CardState {
  uint8_t base[kHintCardWidth * kHintCardHeight * 4];
  uint8_t staged[kHintCardWidth * kHintCardHeight * 4];
  Content drawn;
  Content logged;
  int rect_w;
  int rect_h;
  float fade;
  float staged_fade;
  // The number of the staged picture (CardLayer::serial): a new one at each
  // new picture in `staged`, so the view for videos copies the card only
  // after a change.
  uint32_t serial;
  bool visible;
  // Right in the view, from the last frame that had one, and the side of the
  // wrist that the card is on (CardPose). 0 is no side yet.
  float last_right[3];
  int side;
  bool side_left_hand;
  // For the report.
  uint64_t frames_shown;
  uint64_t frames_no_hand;
  uint64_t frames_hidden;  // the card would hide the other hand or card
  uint64_t side_changes;
};
// The cards: kPointing and kOther are the cards at the wrists. With
// hint_style=2 they and the other slots are the cards of the lit buttons
// (ModelCards).
const int kSlots = 2 + bwvr::kHintButtonCards;
CardState g_cards[kSlots] = {};
bool g_cards_ready = false;

// The card of the headset of each slot.
int CardOfSlot(int slot) {
  return slot == kPointing ? bwvr::kCardHintPointing
         : slot == kOther  ? bwvr::kCardHintOther
                           : bwvr::kCardHintButton0 + slot - 2;
}

void CardsStart() {
  if (g_cards_ready) return;
  g_cards_ready = true;
  for (int h = 0; h < kSlots; ++h) {
    g_cards[h].staged_fade = -1.0f;
    g_cards[h].last_right[0] = 1.0f;
  }
}

bool RasterStart() {
  if (g_dc != nullptr) return true;
  if (g_raster_failed) return false;
  g_dc = CreateCompatibleDC(nullptr);
  BITMAPINFO info;
  memset(&info, 0, sizeof(info));
  info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
  info.bmiHeader.biWidth = static_cast<LONG>(kHintCardWidth);
  info.bmiHeader.biHeight = -static_cast<LONG>(kHintCardHeight);  // top first
  info.bmiHeader.biPlanes = 1;
  info.bmiHeader.biBitCount = 32;
  info.bmiHeader.biCompression = BI_RGB;
  void* bits = nullptr;
  if (g_dc != nullptr) {
    g_dib = CreateDIBSection(g_dc, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
  }
  const auto font = [](int em, int weight) {
    return CreateFontW(-em, 0, 0, 0, weight, FALSE, FALSE, FALSE,
                       DEFAULT_CHARSET, OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS,
                       ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS,
                       L"Segoe UI");
  };
  g_text_font = font(kTextEm, FW_SEMIBOLD);
  g_badge_font = font(kBadgeEm, FW_BOLD);
  if (g_dc == nullptr || g_dib == nullptr || bits == nullptr ||
      g_text_font == nullptr || g_badge_font == nullptr) {
    g_raster_failed = true;
    ModLog("hint card    : GDI gave no picture for the card, so the hints stay "
           "in the eye pictures");
    return false;
  }
  g_bits = static_cast<uint32_t*>(bits);
  SelectObject(g_dc, g_dib);
  SetBkMode(g_dc, TRANSPARENT);
  SetTextColor(g_dc, RGB(255, 255, 255));
  return true;
}

int TextWidth(HFONT font, const wchar_t* text) {
  SelectObject(g_dc, font);
  SIZE size = {0, 0};
  GetTextExtentPoint32W(g_dc, text, static_cast<int>(wcslen(text)), &size);
  return size.cx;
}

// How much of the pixel at px, py is inside a rect with round corners.
float RoundCover(float px, float py, float x0, float y0, float x1, float y1,
                 float radius) {
  const float cx = 0.5f * (x0 + x1), cy = 0.5f * (y0 + y1);
  const float qx = fabsf(px - cx) - (0.5f * (x1 - x0) - radius);
  const float qy = fabsf(py - cy) - (0.5f * (y1 - y0) - radius);
  const float ox = qx > 0.0f ? qx : 0.0f;
  const float oy = qy > 0.0f ? qy : 0.0f;
  const float inside = (qx > qy ? qx : qy) < 0.0f ? (qx > qy ? qx : qy) : 0.0f;
  const float d = sqrtf(ox * ox + oy * oy) + inside - radius;
  const float cover = 0.5f - d;
  return cover < 0.0f ? 0.0f : (cover > 1.0f ? 1.0f : cover);
}

struct Rgb {
  float r, g, b;
};
const Rgb kCardColor = {18.0f, 22.0f, 30.0f};
const Rgb kTextColor = {255.0f, 255.0f, 255.0f};
const Rgb kBadgeTextColor = {16.0f, 18.0f, 22.0f};
const Rgb kBadgeColor[4] = {
    {0.0f, 0.0f, 0.0f},        // none
    {90.0f, 235.0f, 150.0f},   // the trigger: green, as the glow of a touch
    {255.0f, 196.0f, 60.0f},   // the grip: gold, as the glow of a take
    {232.0f, 236.0f, 242.0f},  // any other button
};

// --- the pictures of the buttons -------------------------------------------------

// The picture of a line: 1 + the kind, the side and the control of the
// drawing, or 0 for no picture. `left` is the controller of the card.
int PictureOf(const Line& line, int kind, bool left) {
  if (g_pictures == 0 || line.button[0] == 0) return 0;
  const int control = hint_picture::ControlOfWord(kind, left, line.button);
  if (control < 0) return 0;
  return 1 + (kind * 2 + (left ? 1 : 0)) * controller_art::kControls + control;
}

// The kind of the controller of a side (0 left, 1 right): the kind of the
// test key hint_profile, as the page Controls draws it, or of the profile
// that the runtime reports.
int KindOfSide(int side) {
  const char* forced = ControllerHintsForcedProfile();
  if (forced != nullptr && forced[0] != 0) {
    return button_map::KindOfProfile(forced);
  }
  return ControllersKindOf(side);
}

void SetPictures(Content* content, bool left) {
  const int kind = KindOfSide(left ? 0 : 1);
  for (int i = 0; i < content->count; ++i) {
    content->line[i].picture = PictureOf(content->line[i], kind, left);
  }
}

// THE BAKE. A picture is made one time for each look and tone, and each new
// picture of a card copies it. The cards of a play need few of them.
struct Baked {
  int key;  // the picture, the look and the tone, or 0
  uint8_t bgra[hint_picture::kSize * hint_picture::kSize * 4];
};
const int kBakes = 24;
Baked g_baked[kBakes] = {};
int g_bake_next = 0;
uint64_t g_bakes = 0;
int g_bake_logs = 0;
const int kMaxBakeLogs = 24;

const char* const kKindWord[button_map::kKinds] = {"Touch", "Index", "wand",
                                                   "Mixed Reality", "simple"};
const char* const kControlWord[controller_art::kControls] = {
    "first face button", "second face button", "stick click", "menu button",
    "trigger", "grip", "stick", "pad"};

// The baked picture of a line, or null.
const uint8_t* Picture(const Line& line, bool scroll) {
  if (line.picture <= 0) return nullptr;
  const int key = (line.picture * 2 + (scroll ? 1 : 0)) * 4 + (line.tone & 3);
  for (int i = 0; i < kBakes; ++i) {
    if (g_baked[i].key == key) return g_baked[i].bgra;
  }
  const int at = (line.picture - 1) % controller_art::kControls;
  const int rest = (line.picture - 1) / controller_art::kControls;
  const int kind = rest / 2;
  const bool left = (rest % 2) != 0;
  Baked& b = g_baked[g_bake_next];
  g_bake_next = (g_bake_next + 1) % kBakes;
  LARGE_INTEGER t0, t1, frequency;
  QueryPerformanceFrequency(&frequency);
  QueryPerformanceCounter(&t0);
  const bool ok = hint_picture::Bake(kind, left, at,
                                     hint_picture::LookOf(scroll, line.tone),
                                     b.bgra);
  QueryPerformanceCounter(&t1);
  b.key = ok ? key : 0;
  if (!ok) return nullptr;
  ++g_bakes;
  if (g_bake_logs < kMaxBakeLogs) {
    ++g_bake_logs;
    ModLog("hint card    : frame %llu, the picture of the %s %s %s for \"%ls\" "
           "(%s view) in the %s look, %d by %d px, took %.2f ms", g_frame,
           left ? "left" : "right", kKindWord[kind % button_map::kKinds],
           kControlWord[at], line.button,
           hint_picture::SideView(kind, at) ? "side" : "top",
           scroll ? "scroll" : "plain",
           hint_picture::kSize, hint_picture::kSize,
           (t1.QuadPart - t0.QuadPart) * 1000.0 /
               static_cast<double>(frequency.QuadPart));
  }
  return b.bgra;
}

// True when a line of the content has a picture.
bool HasPictures(const Content& content) {
  for (int i = 0; i < content.count; ++i) {
    if (content.line[i].picture > 0) return true;
  }
  return false;
}

// THE FIT OF THE LINES (text_fit.h). A text that is too wide for the card
// gets a smaller font, down to the floor, and then a second row. A card has
// at most kMostRows rows. When the second rows do not fit, each line keeps
// one row, and a text that is still too wide is cut (and logged).
const int kMostRows = 4;

struct LineFit {
  int rows;   // 1 or 2
  int width;  // the widest row of the text, in pixels
  int step;   // the step of the font (text_fit_math::kStepPercent)
};

// The height of a line of `rows` rows: the badge height for one row.
int BlockHeight(int rows) { return rows * kRow - (kRow - kBadgeHeight); }

// The fit of each line with the font of its text. x0[i] is the left of the
// text of line i, and `right` the right end of the words on a card of the
// widest size. Returns the count of rows.
int FitLines(const Content& content, HFONT font, const int* x0, int right,
             LineFit* out) {
  text_fit_math::Fit fit[kMaxLines] = {};
  int rows = 0;
  SelectObject(g_dc, font);
  for (int pass = 0; pass < 2; ++pass) {
    rows = 0;
    const int most = pass == 0 ? 2 : 1;
    for (int i = 0; i < content.count; ++i) {
      fit[i] = text_fit::Measure(g_dc, content.line[i].text, right - x0[i],
                                 BlockHeight(most), most);
      out[i].rows = fit[i].lines > 1 ? 2 : 1;
      out[i].step = fit[i].step;
      rows += out[i].rows;
    }
    if (rows <= kMostRows) break;
  }
  for (int i = 0; i < content.count; ++i) {
    out[i].width = 0;
    SelectObject(g_dc, text_fit::StepFont(g_dc, font, fit[i].step));
    for (int k = 0; k < fit[i].lines; ++k) {
      SIZE size = {0, 0};
      GetTextExtentPoint32W(g_dc, content.line[i].text + fit[i].start[k],
                            fit[i].length[k], &size);
      if (size.cx > out[i].width) out[i].width = size.cx;
    }
  }
  SelectObject(g_dc, font);
  return rows;
}

// The top of each line, from the top of the first row.
void LineTops(const Content& content, const LineFit* fits, int top0,
              int* top) {
  int at = top0;
  for (int i = 0; i < content.count; ++i) {
    top[i] = at;
    at += fits[i].rows * kRow;
  }
}

// The pictures of the lines into the base picture of a card. x is the left
// of the column of the pictures, and top[i] the top of line i.
void PutPictures(const Content& content, CardState* card, bool scroll, int x,
                 const int* top, const LineFit* fits, int card_w,
                 int card_h) {
  for (int i = 0; i < content.count; ++i) {
    const uint8_t* picture = Picture(content.line[i], scroll);
    if (picture == nullptr) continue;
    const int y =
        top[i] + (BlockHeight(fits[i].rows) - hint_picture::kSize) / 2;
    hint_picture::Put(picture, card->base, static_cast<int>(kHintCardWidth),
                      card_w, card_h, x, y);
  }
}

// Draws the content into the base picture of the card in the plain look
// (hint_card_style=0). The used part starts at 0, 0 and is rect_w by rect_h.
bool RasterPlain(const Content& content, CardState* card) {
  if (!RasterStart()) return false;
  const int width = static_cast<int>(kHintCardWidth);
  const int height = static_cast<int>(kHintCardHeight);
  int badge_x0[kMaxLines], badge_x1[kMaxLines], text_x0[kMaxLines];
  int top[kMaxLines], badge_top[kMaxLines];
  LineFit fits[kMaxLines] = {};
  const bool pictures = HasPictures(content);
  for (int i = 0; i < content.count; ++i) {
    const Line& line = content.line[i];
    int x = kPad;
    if (pictures && line.button[0] != 0) {
      x += hint_picture::kSize + hint_picture::kGap;
    }
    badge_x0[i] = badge_x1[i] = x;
    if (line.button[0] != 0) {
      int w = TextWidth(g_badge_font, line.button) + 2 * kBadgePad;
      if (w < kBadgeHeight) w = kBadgeHeight;
      badge_x1[i] = x + w;
      x = badge_x1[i] + kBadgeGap;
    }
    text_x0[i] = x;
  }
  const int rows =
      FitLines(content, g_text_font, text_x0, width - kPad - 4, fits);
  LineTops(content, fits, kPad, top);
  int most = 0;
  for (int i = 0; i < content.count; ++i) {
    const Line& line = content.line[i];
    badge_top[i] = top[i] + (BlockHeight(fits[i].rows) - kBadgeHeight) / 2;
    int end = text_x0[i] + fits[i].width;
    if (line.text[0] == 0 && line.button[0] != 0) end = badge_x1[i];
    if (end > most) most = end;
  }
  int card_w = most + kPad + 4;
  if (card_w > width) card_w = width;
  int card_h = 2 * kPad + rows * kRow - (kRow - kBadgeHeight);
  if (card_h > height) card_h = height;

  // The letters, white on black. The green of a pixel is its cover.
  for (int y = 0; y < card_h; ++y) {
    memset(g_bits + y * width, 0, static_cast<size_t>(card_w) * 4);
  }
  for (int i = 0; i < content.count; ++i) {
    const Line& line = content.line[i];
    if (line.button[0] != 0) {
      RECT r = {badge_x0[i], badge_top[i], badge_x1[i],
                badge_top[i] + kBadgeHeight};
      SelectObject(g_dc, g_badge_font);
      DrawTextW(g_dc, line.button, -1, &r,
                DT_SINGLELINE | DT_NOPREFIX | DT_CENTER | DT_VCENTER |
                    DT_NOCLIP);
    }
    if (line.text[0] != 0) {
      RECT r = {text_x0[i], top[i], card_w - kPad,
                top[i] + BlockHeight(fits[i].rows)};
      if (r.right > r.left) {
        SelectObject(g_dc, g_text_font);
        text_fit::Draw(g_dc, line.text, r, DT_LEFT | DT_VCENTER | DT_NOCLIP,
                       fits[i].rows, "hint card");
      }
    }
  }
  GdiFlush();

  for (int y = 0; y < card_h; ++y) {
    const float py = static_cast<float>(y) + 0.5f;
    int row = -1;
    for (int i = 0; i < content.count; ++i) {
      if (y >= badge_top[i] && y < badge_top[i] + kBadgeHeight) row = i;
    }
    const bool badge_row = row >= 0 && content.line[row].button[0] != 0;
    uint8_t* out = card->base + (y * width) * 4;
    const uint32_t* letters = g_bits + y * width;
    for (int x = 0; x < card_w; ++x, out += 4) {
      const float px = static_cast<float>(x) + 0.5f;
      const float cover = RoundCover(px, py, 0.0f, 0.0f,
                                     static_cast<float>(card_w),
                                     static_cast<float>(card_h), kCardRadius);
      if (cover <= 0.0f) {
        out[0] = out[1] = out[2] = out[3] = 0;
        continue;
      }
      Rgb color = kCardColor;
      float alpha = kCardAlpha;
      Rgb ink = kTextColor;
      if (badge_row && x >= badge_x0[row] - 1 && x <= badge_x1[row]) {
        const float btop = static_cast<float>(badge_top[row]);
        const float badge_cover = RoundCover(
            px, py, static_cast<float>(badge_x0[row]), btop,
            static_cast<float>(badge_x1[row]), btop + kBadgeHeight,
            kBadgeRadius);
        const Rgb& badge = kBadgeColor[content.line[row].tone & 3];
        color.r += (badge.r - color.r) * badge_cover;
        color.g += (badge.g - color.g) * badge_cover;
        color.b += (badge.b - color.b) * badge_cover;
        alpha += (1.0f - alpha) * badge_cover;
        ink = kBadgeTextColor;
      }
      const float letter =
          static_cast<float>((letters[x] >> 8) & 0xFF) * (1.0f / 255.0f);
      if (letter > 0.0f) {
        color.r += (ink.r - color.r) * letter;
        color.g += (ink.g - color.g) * letter;
        color.b += (ink.b - color.b) * letter;
        alpha += (1.0f - alpha) * letter;
      }
      alpha *= cover;
      out[0] = static_cast<uint8_t>(color.b * alpha + 0.5f);
      out[1] = static_cast<uint8_t>(color.g * alpha + 0.5f);
      out[2] = static_cast<uint8_t>(color.r * alpha + 0.5f);
      out[3] = static_cast<uint8_t>(255.0f * alpha + 0.5f);
    }
  }
  if (pictures) {
    PutPictures(content, card, false, kPad, top, fits, card_w, card_h);
  }
  card->rect_w = card_w;
  card->rect_h = card_h;
  card->drawn = content;
  card->staged_fade = -1.0f;
  return true;
}

// The fonts of the scroll, one time. False keeps the plain look.
bool ScrollStart() {
  if (g_scroll_text_font != nullptr) return true;
  if (g_scroll_failed) return false;
  if (!card_scroll::Start(g_dc)) {
    g_scroll_failed = true;
    return false;
  }
  g_scroll_text_font = card_scroll::WordsFont(g_dc, kScrollTextCap);
  g_scroll_seal_font = card_scroll::SealFont(g_dc, kScrollSealCap);
  if (g_scroll_text_font == nullptr || g_scroll_seal_font == nullptr) {
    g_scroll_failed = true;
    ModLog("hint card    : GDI gave no font for the scroll, so the cards have "
           "the plain look");
    return false;
  }
  TEXTMETRICW metrics;
  SelectObject(g_dc, g_scroll_text_font);
  GetTextMetricsW(g_dc, &metrics);
  g_scroll_text_ascent = metrics.tmAscent;
  g_scroll_text_height = metrics.tmHeight;
  SelectObject(g_dc, g_scroll_seal_font);
  GetTextMetricsW(g_dc, &metrics);
  g_scroll_seal_ascent = metrics.tmAscent;
  g_scroll_seal_height = metrics.tmHeight;
  return true;
}

// Draws the content into the base picture of the card as a scroll
// (hint_card_style=1, card_scroll.h). The used part starts at 0, 0 and is
// rect_w by rect_h. The grid of the rows is that of the plain look, inside
// the margins of the rolls and the shadow.
bool RasterScroll(const Content& content, CardState* card, int seed) {
  const int width = static_cast<int>(kHintCardWidth);
  const int height = static_cast<int>(kHintCardHeight);
  int seal_x0[kMaxLines], seal_x1[kMaxLines], text_x0[kMaxLines];
  int top[kMaxLines], seal_top[kMaxLines];
  wchar_t seal_word[kMaxLines][24];
  LineFit fits[kMaxLines] = {};
  const bool pictures = HasPictures(content);
  for (int i = 0; i < content.count; ++i) {
    const Line& line = content.line[i];
    int x = card_scroll::kWordsLeft;
    if (pictures && line.button[0] != 0) {
      x += hint_picture::kSize + hint_picture::kGap;
    }
    seal_x0[i] = seal_x1[i] = x;
    seal_word[i][0] = 0;
    if (line.button[0] != 0) {
      wcsncpy_s(seal_word[i], line.button, _TRUNCATE);
      CharUpperW(seal_word[i]);
      int w = TextWidth(g_scroll_seal_font, seal_word[i]) + 2 * kScrollSealPad;
      if (w < kScrollSealMin) w = kScrollSealMin;
      seal_x1[i] = x + w;
      x = seal_x1[i] + kBadgeGap;
    }
    text_x0[i] = x;
  }
  const int rows = FitLines(content, g_scroll_text_font, text_x0,
                            width - card_scroll::kWordsRight, fits);
  LineTops(content, fits, card_scroll::kPaperTop + kPad, top);
  int most = 0;
  for (int i = 0; i < content.count; ++i) {
    const Line& line = content.line[i];
    seal_top[i] = top[i] + (BlockHeight(fits[i].rows) - kBadgeHeight) / 2;
    int end = text_x0[i] + fits[i].width;
    if (line.text[0] == 0 && line.button[0] != 0) end = seal_x1[i];
    if (end > most) most = end;
  }
  int card_w = most + card_scroll::kWordsRight;
  if (card_w > width) card_w = width;
  const int body_h = 2 * kPad + rows * kRow - (kRow - kBadgeHeight);
  int card_h = card_scroll::kPaperTop + body_h + card_scroll::kPaperBottom;
  if (card_h > height) card_h = height;
  const int text_right = card_w - card_scroll::kWordsRight;

  // The paper, the rolls and the seals.
  const card_scroll::Picture picture = {card->base, width, card_w, card_h};
  card_scroll::Paper(picture, card_scroll::kEdgeLeft, card_scroll::kPaperTop,
                     card_w - card_scroll::kEdgeRight,
                     card_scroll::kPaperTop + body_h, seed);
  for (int i = 0; i < content.count; ++i) {
    if (seal_word[i][0] == 0) continue;
    card_scroll::Seal(picture, seal_x0[i], seal_top[i], seal_x1[i],
                      seal_top[i] + kBadgeHeight, content.line[i].tone & 3,
                      seed + 50 + i * 7);
  }

  // The words, white on black, with the capital letter in the middle of the
  // row (or of the two rows). Then the ink.
  for (int y = 0; y < card_h; ++y) {
    memset(g_bits + y * width, 0, static_cast<size_t>(card_w) * 4);
  }
  SelectObject(g_dc, g_scroll_text_font);
  for (int i = 0; i < content.count; ++i) {
    const Line& line = content.line[i];
    if (line.text[0] == 0 || text_right <= text_x0[i]) continue;
    // The baseline of the first line of the text. One line has its capital
    // letter in the middle of the row. Two lines, one pitch apart, have
    // their middle in the middle of the two rows.
    const int block = BlockHeight(fits[i].rows);
    int baseline = top[i] + (kBadgeHeight + kScrollTextCap) / 2;
    if (fits[i].rows > 1) {
      const int pitch =
          text_fit::LinePitch(g_dc, g_scroll_text_font, fits[i].step);
      const int cap =
          kScrollTextCap * text_fit_math::kStepPercent[fits[i].step] / 100;
      baseline = top[i] + (block - pitch + cap) / 2;
    }
    const int box_h = fits[i].rows > 1 ? block : g_scroll_text_height;
    RECT r = {text_x0[i], baseline - g_scroll_text_ascent, text_right,
              baseline - g_scroll_text_ascent + box_h};
    text_fit::Draw(g_dc, line.text, r, DT_LEFT | DT_TOP | DT_NOCLIP,
                   fits[i].rows, "hint card");
  }
  GdiFlush();
  card_scroll::Ink(picture, g_bits, 0, 0, card_w, card_h, seed);

  // The seal words, each in the box of its seal.
  SelectObject(g_dc, g_scroll_seal_font);
  for (int i = 0; i < content.count; ++i) {
    if (seal_word[i][0] == 0) continue;
    const int stop = seal_top[i];
    for (int y = stop; y < stop + kBadgeHeight && y < card_h; ++y) {
      memset(g_bits + y * width + seal_x0[i], 0,
             static_cast<size_t>(seal_x1[i] - seal_x0[i]) * 4);
    }
    const int baseline = stop + (kBadgeHeight + kScrollSealCap) / 2;
    RECT r = {seal_x0[i], baseline - g_scroll_seal_ascent, seal_x1[i],
              baseline - g_scroll_seal_ascent + g_scroll_seal_height};
    DrawTextW(g_dc, seal_word[i], -1, &r,
              DT_SINGLELINE | DT_NOPREFIX | DT_CENTER | DT_TOP | DT_NOCLIP);
  }
  GdiFlush();
  for (int i = 0; i < content.count; ++i) {
    if (seal_word[i][0] == 0) continue;
    card_scroll::SealInk(picture, g_bits, seal_x0[i], seal_top[i],
                         seal_x1[i], seal_top[i] + kBadgeHeight,
                         content.line[i].tone & 3);
  }
  if (pictures) {
    PutPictures(content, card, true, card_scroll::kWordsLeft, top, fits,
                card_w, card_h);
  }

  card->rect_w = card_w;
  card->rect_h = card_h;
  card->drawn = content;
  card->staged_fade = -1.0f;
  return true;
}

// Draws the content into the base picture of the card, in the look of
// hint_card_style. It measures the time of each redraw, and with
// hint_card_save_test=1 it saves the new picture.
bool Raster(const Content& content, CardState* card) {
  if (!RasterStart()) return false;
  LARGE_INTEGER t0, t1, frequency;
  QueryPerformanceFrequency(&frequency);
  QueryPerformanceCounter(&t0);
  const int hand = static_cast<int>(card - g_cards);
  const bool scroll = g_style != 0 && ScrollStart();
  const bool ok = scroll ? RasterScroll(content, card, hand * 17 + 3)
                         : RasterPlain(content, card);
  QueryPerformanceCounter(&t1);
  if (!ok) return false;
  const double ms =
      (t1.QuadPart - t0.QuadPart) * 1000.0 / static_cast<double>(frequency.QuadPart);
  ++g_draws;
  g_draw_ms += ms;
  if (ms > g_draw_most_ms) g_draw_most_ms = ms;
  if (g_draw_logs < kMaxDrawLogs) {
    ++g_draw_logs;
    int pictures = 0;
    for (int i = 0; i < content.count; ++i) {
      if (content.line[i].picture > 0) ++pictures;
    }
    ModLog("hint card    : frame %llu, a new picture of the card of the %s "
           "in the %s look, %d by %d px, with %d pictures of buttons, "
           "took %.2f ms", g_frame,
           hand == kPointing ? "pointing hand"
           : hand == kOther  ? "other hand"
                             : "a button",
           scroll ? "scroll" : "plain", card->rect_w, card->rect_h, pictures,
           ms);
  }
  if (g_save_test && g_saved_draws < kMaxSavedDraws) {
    char name[48];
    _snprintf_s(name, _TRUNCATE, "hintcard-draw-%03d", g_saved_draws++);
    EyeCaptureSaveUi(name, g_frame, 1, card->base,
                     static_cast<int>(kHintCardWidth) * 4,
                     static_cast<uint32_t>(card->rect_w),
                     static_cast<uint32_t>(card->rect_h));
  }
  return true;
}

// The staged picture is the base picture at the fade of this frame.
void Stage(CardState* card) {
  if (card->staged_fade == card->fade) return;
  card->staged_fade = card->fade;
  card->serial = bwvr::XrScreen::NewCardSerial();
  const int width = static_cast<int>(kHintCardWidth);
  const int scale = static_cast<int>(card->fade * 256.0f + 0.5f);
  for (int y = 0; y < card->rect_h; ++y) {
    const uint8_t* in = card->base + (y * width) * 4;
    uint8_t* out = card->staged + (y * width) * 4;
    if (scale >= 256) {
      memcpy(out, in, static_cast<size_t>(card->rect_w) * 4);
      continue;
    }
    for (int i = 0; i < card->rect_w * 4; ++i) {
      out[i] = static_cast<uint8_t>((in[i] * scale) >> 8);
    }
  }
}

// --- the log ---------------------------------------------------------------------

int g_logs = 0;
const int kMaxLogs = 160;
uint64_t g_game_hints = 0;
uint64_t g_empty_hints = 0;  // hints of the game with no words, not shown
uint64_t g_owned_hints = 0;  // hints of the game that a prompt of a target owns
uint64_t g_frames_routed = 0;
// Frames with a hint of the game that did not show, because it is false with
// the controllers (GameHintTrue): for the trigger, and for the grip.
uint64_t g_false_trigger = 0;
uint64_t g_false_grip = 0;
bool g_said_false[2] = {false, false};
// THE CLICK PROMPT (text_click.cpp): the frames in which it showed, and the
// frames in which it did not show with text_click=0. The log has one line
// for each wait: the prompt was away for more than kHoldFrames before it.
uint64_t g_click_shown = 0;
uint64_t g_click_hidden = 0;
uint64_t g_click_frame = 0;  // the last frame that had the prompt
bool g_click_had = false;
int g_click_logs = 0;
const int kMaxClickLogs = 80;
bool g_said_route = false;

void Narrow(const wchar_t* in, char* out, size_t size) {
  size_t n = 0;
  for (; n + 1 < size && in[n] != 0; ++n) {
    out[n] = (in[n] >= 32 && in[n] < 127) ? static_cast<char>(in[n]) : '?';
  }
  out[n] = 0;
}

void Describe(const Content& content, char* out, size_t size) {
  out[0] = 0;
  for (int i = 0; i < content.count; ++i) {
    char line[160];
    char button[32], text[64];
    Narrow(content.line[i].button, button, sizeof(button));
    Narrow(content.line[i].text, text, sizeof(text));
    if (button[0] != 0) {
      _snprintf_s(line, _TRUNCATE, "%s[%s] %s", i > 0 ? ", " : "", button,
                  text);
    } else {
      _snprintf_s(line, _TRUNCATE, "%s%s", i > 0 ? ", " : "", text);
    }
    strncat_s(out, size, line, _TRUNCATE);
  }
}

// The hints of the game of this frame that are true with the controllers.
void KeepTrueHints(const Content& noted, Content* out) {
  out->count = 0;
  const bool have_mode = g_have_facts && g_facts_frame == g_frame;
  const bool drags = TriggerDragsLand();
  const bool leash = CreatureCommandLeashOn();
  const bool palm_off = g_palm_check && HandDirectPalmOff();
  bool false_trigger = false, false_grip = false;
  const bool click_on = TextClickOn();
  for (int i = 0; i < noted.count; ++i) {
    const Line& line = noted.line[i];
    const bool is_true = hint_card_math::GameHintTrue(
        line.code, have_mode, g_facts_mode, drags, leash,
        line.click && click_on, palm_off);
    if (line.click) {
      // One line of the log for each wait.
      const bool fresh =
          !g_click_had ||
          g_frame - g_click_frame > static_cast<uint64_t>(kHoldFrames);
      g_click_had = true;
      g_click_frame = g_frame;
      if (is_true) {
        ++g_click_shown;
      } else {
        ++g_click_hidden;
      }
      if (fresh && g_click_logs < kMaxClickLogs) {
        ++g_click_logs;
        char button[32], text[64];
        Narrow(line.button, button, sizeof(button));
        Narrow(line.text, text, sizeof(text));
        ModLog("hint card    : frame %llu, the game gives its prompt for a "
               "text that waits for a click, \"[%s] %s\". %s (text_click=%d)",
               g_frame, button, text,
               is_true ? (drags ? "It shows on the card of the pointing hand"
                                : "It shows on the card of the pointing hand, "
                                  "also here, where the trigger does not move "
                                  "the land")
                       : "It does not show: the trigger does not move the "
                         "land here, and the prompt has the rule of each "
                         "other hint of the left button",
               click_on ? 1 : 0);
      }
      if (!is_true) {
        false_trigger = true;
        continue;
      }
      // The first line of the card: the text of the game waits for it.
      if (out->count < kMaxGameLines) {
        for (int j = out->count; j > 0; --j) out->line[j] = out->line[j - 1];
        out->line[0] = line;
        ++out->count;
      } else {
        for (int j = kMaxGameLines - 1; j > 0; --j) {
          out->line[j] = out->line[j - 1];
        }
        out->line[0] = line;
      }
      continue;
    }
    if (!is_true) {
      const int which = line.code == 1 ? 0 : 1;
      if (which == 0) {
        false_trigger = true;
      } else {
        false_grip = true;
      }
      if (!g_said_false[which]) {
        g_said_false[which] = true;
        char button[32], text[64];
        Narrow(line.button, button, sizeof(button));
        Narrow(line.text, text, sizeof(text));
        ModLog("hint card    : the hint \"[%s] %s\" of the game does not show: "
               "%s, frame %llu", button, text,
               which == 0
                   ? "the trigger does not move the land here. The grip of "
                     "the other hand moves it"
                   : leash ? "with the leash on, the grip on the land does "
                             "not send the Creature. The trigger sends it"
                           : "the grip over the land acts on no object here, "
                             "because the search at the palm is off "
                             "(hint_palm_check=1)",
               g_frame);
      }
      continue;
    }
    // A tree in the Hand: the game says "Plant" for each release. When the
    // opening of the grip will not plant it, the card says what it does.
    Line shown = line;
    if (line.code == 2) {
      const int verdict = HandDirectTreeVerdict();
      const wchar_t* words =
          verdict > 0 ? tree_plant_math::VerdictText(verdict) : nullptr;
      if (words != nullptr) wcsncpy_s(shown.text, words, _TRUNCATE);
    }
    if (out->count < kMaxGameLines) out->line[out->count++] = shown;
  }
  if (false_trigger) ++g_false_trigger;
  if (false_grip) ++g_false_grip;
}

// --- the hints that a prompt owned -------------------------------------------------

bool SameLine(const Line& a, const Line& b) {
  return wcscmp(a.button, b.button) == 0 && wcscmp(a.text, b.text) == 0;
}

int OwnedFind(const Line& line) {
  for (int i = 0; i < g_owned_count; ++i) {
    if (SameLine(g_owned[i].line, line)) return i;
  }
  return -1;
}

// Takes a line out of the list. The log has one line for each hint that did
// not show after its prompt went, with the number of frames.
void OwnedForget(int at, const char* why) {
  const OwnedLine& e = g_owned[at];
  if (e.hidden > 0 && g_stale_logs < kMaxStaleLogs) {
    ++g_stale_logs;
    char button[32], text[64];
    Narrow(e.line.button, button, sizeof(button));
    Narrow(e.line.text, text, sizeof(text));
    ModLog("hint card    : frame %llu, the hint \"[%s] %s\" of the game did not "
           "show on %d frames after its prompt went at frame %llu: %s "
           "(hint_words=%d)", g_frame, button, text, e.hidden, e.went_frame,
           why, g_words);
  }
  g_owned[at] = g_owned[--g_owned_count];
}

// Once a frame, before the context. A line that the game does not give now,
// or that the card of the frame before this one did not have, is not the hint
// that a prompt owned.
void OwnedStart() {
  for (int i = g_owned_count - 1; i >= 0; --i) {
    bool given = false;
    for (int j = 0; j < g_game.count && !given; ++j) {
      given = SameLine(g_game.line[j], g_owned[i].line);
    }
    if (!given || !g_owned[i].touched) {
      OwnedForget(i, given ? "the card had no line for it"
                           : "the game gives it no more");
    } else {
      g_owned[i].touched = false;
    }
  }
}

// True when the game gives a line that a prompt owned.
bool OwnedGiven() {
  for (int i = 0; i < g_game.count; ++i) {
    if (OwnedFind(g_game.line[i]) >= 0) return true;
  }
  return false;
}

// True when the game gives a hint for the grip (code 2) that no prompt owned:
// a new hint.
bool NewGripHint() {
  for (int i = 0; i < g_game.count; ++i) {
    if (g_game.line[i].code == 2 && OwnedFind(g_game.line[i]) < 0) return true;
  }
  return false;
}

// One line of the game on the card of this frame. owned: the prompt of this
// frame has its button. True when no prompt owns the line and it must not
// show: it is the hint that a prompt owned (hint_words=3).
bool OwnedStep(const Line& line, bool owned, double now) {
  int at = OwnedFind(line);
  if (owned) {
    if (at >= 0 && !g_owned[at].owned) {
      OwnedForget(at, "a prompt owns it again");
      at = -1;
    }
    if (at < 0 && g_owned_count < kMaxGameLines) {
      at = g_owned_count++;
      memset(&g_owned[at], 0, sizeof(g_owned[at]));
      g_owned[at].line = line;
    }
    if (at >= 0) {
      g_owned[at].owned = true;
      g_owned[at].touched = true;
    }
    return false;
  }
  if (at < 0) return false;
  OwnedLine& e = g_owned[at];
  if (e.owned) {
    e.owned = false;
    e.went = now;
    e.went_frame = g_frame;
  }
  // In a frame with no hint of the game, the line is here from an earlier
  // frame (kHoldFrames).
  if (g_words >= 3 &&
      hint_card_math::OwnedStale(e.went, g_noted.count == 0, now,
                                 kOwnedSeconds)) {
    e.touched = true;
    ++e.hidden;
    ++g_stale_hints;
    return true;
  }
  OwnedForget(at, g_words >= 3 ? "the time limit passed, so it shows now"
                               : "hint_words is less than 3 now");
  return false;
}

// The far target is one that the Hand fetches with a pull: not a scroll, not
// a bulk source and not the player's Creature.
bool FarTargetIsFetch() {
  FarDraw far_draw = {};
  return FarGrabDrawState(&far_draw) && far_draw.active && far_draw.valid &&
         far_draw.leash == 0 && !far_draw.touch && !far_draw.bulk;
}

// What one card needs for its place in this frame.
struct Plan {
  bool have_hand;
  bool left;
  float grip_position[3];
  float grip_orientation[4];
  hint_card_math::Hand hand;
  float outline[hint_card_math::kOutlinePoints][3];
  bool placed;
  hint_card_math::Card card;
  float width;
  float height;
  float eye_distance;
  bool show;
};

// --- the cards of the buttons (hint_style=2, hint_model.cpp) ---------------------

// THE CONTROLLER IN THE HAND. A hand with a model of its controller has one
// small card for each lit button, beside the controller, in place of the card
// at the wrist. The words of a card are the lines of that button. The lit
// button shows which button it is, so the seal of a line goes when the word
// is only the name of the button. A word with " x2" or " hold" keeps its
// seal, so the player sees the double press or the hold. The lines with no
// button, and the lines of a button that the model has no node for (the menu
// button of a Touch controller), are one card with no line of ink, with
// their seals. The cards have no drawn pictures of the buttons.
//
// THE SLOTS. The hand that points takes its own slot (kPointing) and then the
// slots of the buttons. The other hand takes kOther and then the slots that
// are left. A hand keeps its last cards while they fade out.
struct ModelHand {
  int count;
  Content group[kHintModelCards];
  int control[kHintModelCards];
  int slot[kHintModelCards];
  bool visible;
  Content logged[kHintModelCards];
  int logged_count;
};
ModelHand g_model_hand[kHands] = {};
uint64_t g_model_frames[kHands] = {0, 0};
uint64_t g_model_hidden[kHands] = {0, 0};

// The groups of a content: the card with no button first, then one card for
// each control, in the order of the lines.
int ModelGroups(const Content& content, bool left, Content group[],
                int control[]) {
  const int side = left ? 0 : 1;
  const int kind = KindOfSide(side);
  int count = 0;
  int free_group = -1;
  for (int i = 0; i < content.count; ++i) {
    Line line = content.line[i];
    line.picture = 0;
    bool plain = false;
    int c = hint_model::ControlOfWord(kind, left, line.button, &plain);
    if (c >= 0 && !HintModelHasControl(side, c)) c = -1;
    int at = -1;
    for (int g = 0; g < count; ++g) {
      if (control[g] == c) at = g;
    }
    if (at < 0) {
      if (count >= kHintModelCards) {
        // More groups than cards: the line goes to the card with no button.
        if (free_group < 0) continue;
        at = free_group;
        c = -1;
      } else {
        at = count++;
        control[at] = c;
        group[at].count = 0;
        if (c < 0) free_group = at;
      }
    }
    if (c >= 0 && plain) line.button[0] = 0;
    if (line.button[0] == 0) line.tone = kToneNone;
    if (line.button[0] == 0 && line.text[0] == 0) continue;
    Content& g = group[at];
    if (g.count < kMaxLines) g.line[g.count++] = line;
  }
  // The card with no button goes first.
  if (free_group > 0) {
    const Content keep = group[free_group];
    for (int g = free_group; g > 0; --g) {
      group[g] = group[g - 1];
      control[g] = control[g - 1];
    }
    group[0] = keep;
    control[0] = -1;
  }
  int kept = 0;
  for (int g = 0; g < count; ++g) {
    if (group[g].count == 0) continue;
    group[kept] = group[g];
    control[kept] = control[g];
    ++kept;
  }
  return kept;
}

void ModelCardsOff() {
  for (int h = 0; h < kHands; ++h) {
    HintModelPlaced placed;
    HintModelPlace(h, nullptr, 0, false, 1.0f, &placed);
    g_model_hand[h].count = 0;
    g_model_hand[h].visible = false;
  }
}

void ModelCards(Content content[kHands], Plan plan[kHands],
                const bool use_model[kHands], const float head[3], float dt,
                int shown) {
  const float size = g_size_pct * 0.01f;
  bool slot_used[kSlots] = {};
  for (int h = 0; h < kHands; ++h) {
    if (!use_model[h]) slot_used[h] = true;  // the card at the wrist
  }
  struct Placed {
    bool have;
    int count;
    hint_card_math::Card card[kHintModelCards];
    float width[kHintModelCards];
    float height[kHintModelCards];
  };
  Placed placed_cards[kHands] = {};
  bool show_hand[kHands] = {false, false};
  for (int h = 0; h < kHands; ++h) {
    if (!use_model[h]) continue;
    Plan& p = plan[h];
    ModelHand& mh = g_model_hand[h];
    const bool show = content[h].count > 0;
    show_hand[h] = show;
    if (show) {
      Content group[kHintModelCards];
      int control[kHintModelCards];
      const int count = ModelGroups(content[h], p.left, group, control);
      mh.count = count;
      for (int i = 0; i < count; ++i) {
        mh.group[i] = group[i];
        mh.control[i] = control[i];
      }
    }
    // The slots: the own slot of the hand first.
    for (int i = 0; i < mh.count; ++i) {
      int slot = -1;
      if (!slot_used[h]) {
        slot = h;
      } else {
        for (int s = 2; s < kSlots && slot < 0; ++s) {
          if (!slot_used[s]) slot = s;
        }
      }
      mh.slot[i] = slot;
      if (slot >= 0) slot_used[slot] = true;
    }
    // A new picture for each card with new words. A card that does not
    // raster, or that has no slot, drops out.
    {
      int kept = 0;
      for (int i = 0; i < mh.count; ++i) {
        if (mh.slot[i] < 0) continue;
        CardState& c = g_cards[mh.slot[i]];
        if (!SameContent(mh.group[i], c.drawn) && !Raster(mh.group[i], &c)) {
          continue;
        }
        mh.group[kept] = mh.group[i];
        mh.control[kept] = mh.control[i];
        mh.slot[kept] = mh.slot[i];
        ++kept;
      }
      mh.count = kept;
    }
    HintModelCard cards[kHintModelCards];
    for (int i = 0; i < mh.count; ++i) {
      const CardState& c = g_cards[mh.slot[i]];
      cards[i].control = mh.control[i];
      hint_card_math::CardSize(c.rect_w, c.rect_h, kPixelsPerMeter / size,
                               kMostWidth * size, &cards[i].width,
                               &cards[i].height);
    }
    HintModelPlaced where;
    const bool have = mh.count > 0 &&
                      HintModelPlace(h, cards, mh.count, show, dt, &where);
    if (!have) {
      if (mh.count == 0) HintModelPlace(h, nullptr, 0, false, dt, &where);
      for (int i = 0; i < mh.count; ++i) {
        g_cards[mh.slot[i]].fade = 0.0f;
        g_cards[mh.slot[i]].visible = false;
      }
      mh.visible = false;
      continue;
    }
    Placed& pc = placed_cards[h];
    pc.have = true;
    pc.count = mh.count;
    for (int i = 0; i < mh.count; ++i) {
      for (int k = 0; k < 3; ++k) pc.card[i].center[k] = where.center[i][k];
      for (int k = 0; k < 4; ++k) {
        pc.card[i].orientation[k] = where.orientation[i][k];
      }
      pc.width[i] = cards[i].width;
      pc.height[i] = cards[i].height;
    }
  }
  // A card must not hide the other hand. The cards of the other hand do not
  // show where they overlap a card of the hand that points.
  bool hide[kHands][kHintModelCards] = {};
  for (int h = 0; h < kHands; ++h) {
    const Placed& pc = placed_cards[h];
    if (!pc.have) continue;
    const Plan& other = plan[1 - h];
    for (int i = 0; i < pc.count; ++i) {
      if (other.have_hand &&
          hint_card_math::CardCoversAny(pc.card[i], pc.width[i], pc.height[i],
                                        kOtherHandMargin, head, other.outline,
                                        hint_card_math::kOutlinePoints)) {
        hide[h][i] = true;
      }
      if (h != kOther || !placed_cards[kPointing].have) continue;
      const Placed& mine = placed_cards[kPointing];
      for (int j = 0; j < mine.count; ++j) {
        if (hint_card_math::CardsOverlap(mine.card[j], mine.width[j],
                                         mine.height[j], pc.card[i],
                                         pc.width[i], pc.height[i], head)) {
          hide[h][i] = true;
        }
      }
    }
  }
  for (int h = 0; h < kHands; ++h) {
    const Placed& pc = placed_cards[h];
    ModelHand& mh = g_model_hand[h];
    if (!pc.have) continue;
    bool any = false;
    for (int i = 0; i < pc.count; ++i) {
      CardState& c = g_cards[mh.slot[i]];
      const bool show = show_hand[h] && !hide[h][i];
      if (hide[h][i] && show_hand[h]) ++g_model_hidden[h];
      c.fade = hint_card_math::FadeStep(
          c.fade, show, dt,
          show ? (g_timing != 0 ? kFadeInTargetSeconds : kFadeInSeconds)
               : kFadeOutSeconds);
      if (c.fade <= 0.0f) {
        c.visible = false;
        c.fade = 0.0f;
        continue;
      }
      any = true;
      Stage(&c);
      bwvr::CardLayer layer = {};
      layer.visible = true;
      layer.pixels = c.staged;
      layer.texture_width = kHintCardWidth;
      layer.texture_height = kHintCardHeight;
      layer.rect[2] = c.rect_w;
      layer.rect[3] = c.rect_h;
      for (int k = 0; k < 3; ++k) layer.position[k] = pc.card[i].center[k];
      for (int k = 0; k < 4; ++k) {
        layer.orientation[k] = pc.card[i].orientation[k];
      }
      layer.width = pc.width[i];
      layer.height = pc.height[i];
      layer.serial = c.serial;
      bwvr::XrScreen::StageCard(CardOfSlot(mh.slot[i]), layer);
      ++c.frames_shown;
      c.visible = true;
      if (g_capture) {
        char name[48];
        _snprintf_s(name, _TRUNCATE, "hintcard-%s-button%d",
                    plan[h].left ? "left" : "right", i);
        EyeCaptureSaveUi(name, g_frame, 1, c.staged,
                         static_cast<int>(kHintCardWidth) * 4,
                         static_cast<uint32_t>(c.rect_w),
                         static_cast<uint32_t>(c.rect_h));
      }
    }
    if (any) ++g_model_frames[h];
    // The last cards of a hint that ended free their slots when they are
    // gone.
    if (!any && !show_hand[h]) {
      mh.count = 0;
      mh.visible = false;
      continue;
    }
    // The log: one line each time the cards of a hand change.
    bool changed = !mh.visible || mh.logged_count != mh.count;
    for (int i = 0; i < mh.count && !changed; ++i) {
      changed = !SameContent(mh.logged[i], mh.group[i]);
    }
    mh.visible = any;
    if (any && show_hand[h] && (changed || g_capture) &&
        (g_logs < kMaxLogs || g_capture)) {
      ++g_logs;
      mh.logged_count = mh.count;
      char all[900] = "";
      for (int i = 0; i < mh.count; ++i) {
        mh.logged[i] = mh.group[i];
        char words[320];
        Describe(mh.group[i], words, sizeof(words));
        char one[480];
        _snprintf_s(one, _TRUNCATE, "%s%s (%s, %.1f by %.1f cm, at %.3f %.3f "
                    "%.3f m%s)", i > 0 ? "; " : "", words,
                    mh.control[i] >= 0 ? kControlWord[mh.control[i]]
                                       : "no button",
                    pc.width[i] * 100.0f, pc.height[i] * 100.0f,
                    pc.card[i].center[0], pc.card[i].center[1],
                    pc.card[i].center[2],
                    hide[h][i] ? ", hidden: it would cover the other hand"
                               : "");
        strncat_s(all, one, _TRUNCATE);
      }
      ModLog("hint card    : frame %llu, the controller of the %s hand has %d "
             "cards: %s%s%s", g_frame, plan[h].left ? "left" : "right",
             mh.count, all, shown != kCtxNone ? ". The prompt is for " : "",
             shown != kCtxNone ? kContextName[shown] : "");
    }
  }
  // A slot that no card uses now is gone at once.
  for (int s = 0; s < kSlots; ++s) {
    if (slot_used[s]) continue;
    g_cards[s].fade = 0.0f;
    g_cards[s].visible = false;
  }
}

// --- the lines that the player knows: the frame ------------------------------------

// CameraHelp::EnabledFeatures: the camera controls of the game that a script
// lets the player use (docs/god-view.md, "The interface levels").
const uintptr_t kEnabledFeatures = 0x009CDD6C;
// The watch of a take ends this long after the close of the grip.
const double kTakeWatchSeconds = 1.0;

bool g_lesson = false;
bool g_lesson_said = false;
hint_learn_math::TakeWatch g_take_watch;
hint_learn_math::DropWatch g_drop_watch;
bool g_ring_was_open = false;
// The log said that the line of this action does not show.
bool g_known_said[kSkills] = {};
uint64_t g_known_frames = 0;  // frames with a line that did not show
int g_learn_logs = 0;
const int kMaxLearnLogs = 200;

bool LearnLog() {
  if (g_learn_logs >= kMaxLearnLogs) return false;
  ++g_learn_logs;
  return true;
}

bool KnownNow(int skill) {
  return hint_learn_math::Known(g_entries[skill], g_play,
                                hint_learn_math::kUses,
                                hint_learn_math::kComebackSeconds);
}

// The player did an action, and it worked. One line of the log for each use.
void LearnDone(int skill, const char* how) {
  if (g_learn == 0 || skill < 0 || skill >= kSkills) return;
  hint_learn_math::Entry& e = g_entries[skill];
  const bool was_known = KnownNow(skill);
  const double gap = g_play - e.last;
  hint_learn_math::Done(&e, g_play);
  g_counts_dirty = true;
  if (!LearnLog()) return;
  char then[160] = "";
  if (KnownNow(skill) && !was_known) {
    if (e.count == hint_learn_math::kUses) {
      _snprintf_s(then, _TRUNCATE,
                  ", so its line goes away. It comes back after %.0f s of "
                  "play with no use of it",
                  hint_learn_math::kComebackSeconds);
    } else {
      _snprintf_s(then, _TRUNCATE,
                  ". Its line goes away again: this use came %.0f s of play "
                  "after the last one",
                  gap);
    }
  }
  ModLog("hint card    : frame %llu, the player did the action \"%s\": %s. "
         "Its count is %d now%s (hint_learn=1)",
         g_frame, hint_learn_math::kSkillKey[skill], how, e.count, then);
}

// Once a frame while the hints go to the cards: the play clock, the lesson
// of the tutorial, the actions that the facts of the Hand show, and the file.
void LearnFrame(double now, float dt, int context) {
  if (g_learn == 0) return;
  g_play = hint_learn_math::PlayStep(g_play, dt);
  const uint32_t features =
      *reinterpret_cast<const uint32_t*>(kEnabledFeatures);
  const bool lesson = hint_learn_math::LessonNow(features);
  if (!g_lesson_said || lesson != g_lesson) {
    g_lesson_said = true;
    if (LearnLog()) {
      ModLog("hint card    : frame %llu, the camera controls of the game are "
             "0x%X. %s (hint_learn=1)",
             g_frame, features,
             lesson ? "A lesson of the tutorial runs, so each line of the "
                      "cards shows, whatever its count"
                    : "No lesson of the tutorial runs, so a line that the "
                      "player knows does not show");
    }
  }
  g_lesson = lesson;
  // THE TAKE and THE DROP, from the facts of the Hand of this frame.
  const bool known = g_have_facts && g_facts_frame == g_frame;
  const bool holding = known && g_facts_holding;
  const bool grip = ControllersGripClosed();
  const int on = GripTapsHere()           ? kNoSkill
                 : context == kCtxTake    ? hint_learn_math::kSkillTake
                 : context == kCtxCollect ? hint_learn_math::kSkillCollect
                                          : kNoSkill;
  const int took = hint_learn_math::TakeStep(&g_take_watch, on, grip, holding,
                                             now, kTakeWatchSeconds);
  if (took == hint_learn_math::kSkillTake) {
    LearnDone(took, "the Hand holds the object that the grip closed on");
  } else if (took == hint_learn_math::kSkillCollect) {
    LearnDone(took, "the Hand holds what the grip took from the bulk source");
  }
  if (hint_learn_math::DropStep(&g_drop_watch, known, holding,
                                context == kCtxHolding, grip)) {
    LearnDone(hint_learn_math::kSkillDrop,
              "the grip opened, and the object left the Hand");
  }
  if (hint_learn_math::Rose(&g_ring_was_open, RadialMenuOpen())) {
    LearnDone(hint_learn_math::kSkillRing, "the ring opened");
  }
  // THE FILE: at most once in kWriteGapSeconds.
  const bool due =
      g_counts_dirty || g_play - g_saved_play >= kPlayWriteSeconds;
  if (due && (g_last_write == 0.0 || now - g_last_write >= kWriteGapSeconds)) {
    g_last_write = now;
    SaveCounts();
  }
}

// THE LINES THAT THE PLAYER KNOWS do not show (hint_learn_math.h, LineShows).
// A prompt that the filter takes away still owns its button, so the hint of
// the game for that button does not take its place. The log has one line
// when the line of an action goes, and one when it comes back.
void LearnFilter(Content cards[kHands]) {
  if (g_learn == 0) return;
  bool hidden = false;
  for (int h = 0; h < kHands; ++h) {
    Content& card = cards[h];
    int kept = 0;
    for (int i = 0; i < card.count; ++i) {
      const Line& line = card.line[i];
      const int s = line.skill;
      if (s >= 0 && s < kSkills) {
        char button[32], text[64];
        const bool shows = hint_learn_math::LineShows(g_learn, s, g_entries,
                                                      g_play, g_lesson);
        if (shows == g_known_said[s]) {
          Narrow(line.button, button, sizeof(button));
          Narrow(line.text, text, sizeof(text));
        }
        if (!shows) {
          hidden = true;
          if (!g_known_said[s]) {
            g_known_said[s] = true;
            if (LearnLog()) {
              ModLog("hint card    : frame %llu, the line \"[%s] %s\" does "
                     "not show: the player did its action \"%s\" %d times, "
                     "the last %.0f s of play ago (hint_learn=1)",
                     g_frame, button, text, hint_learn_math::kSkillKey[s],
                     g_entries[s].count, g_play - g_entries[s].last);
            }
          }
          continue;
        }
        if (g_known_said[s]) {
          g_known_said[s] = false;
          if (LearnLog()) {
            ModLog("hint card    : frame %llu, the line \"[%s] %s\" shows "
                   "again: %s (hint_learn=1)",
                   g_frame, button, text,
                   g_lesson ? "a lesson of the tutorial runs"
                            : "the player did not use its action for a long "
                              "time");
          }
        }
      }
      card.line[kept++] = line;
    }
    card.count = kept;
  }
  if (hidden) ++g_known_frames;
}

}  // namespace

void HintCardBeginFrame(bool to_headset, bool projection, uint64_t frame,
                        bool capture) {
  ReadSettings();
  CardsStart();
  g_frame = frame;
  g_to_headset = to_headset;
  g_projection = projection;
  g_capture = capture;
  g_route = false;
  g_noted.count = 0;
  g_noted_eye = -1;
}

bool HintCardRoute() {
  ReadSettings();
  g_route = false;
  if (!g_on || g_toggled_off || g_raster_failed) return false;
  if (!ControllerHintsActive()) return false;
  // In a headset the cards need the projection layer. The stereoscopic window
  // is a quad, and its hints stay in its picture. With no headset this is the
  // desktop test.
  if (g_to_headset &&
      (!g_projection ||
       bwvr::XrScreen::CardFailed(bwvr::kCardHintPointing) ||
       bwvr::XrScreen::CardFailed(bwvr::kCardHintOther))) {
    return false;
  }
  g_route = true;
  g_route_frame = g_frame;
  ++g_frames_routed;
  if (!g_said_route) {
    g_said_route = true;
    ModLog("hint card    : the hints of the game now go to the cards, and none "
           "draws in an eye picture, frame %llu", g_frame);
  }
  return true;
}

void HintCardGameHint(int eye, const wchar_t* button, uint32_t button_code,
                      const wchar_t* text) {
  if (!g_route || g_route_frame != g_frame) return;
  if (g_noted_eye < 0) g_noted_eye = eye;
  if (eye != g_noted_eye) return;
  // The prompt of a text that waits for a click: the hint of the left button
  // that the HelpSystem makes for it (text_click.cpp).
  const bool click = button_code == 1 && TextClickIsPrompt(text);
  if (text == nullptr) text = L"";
  if ((button == nullptr || button[0] == 0) && text[0] == 0) return;
  // A text of only spaces or punctuation says nothing. It does not show.
  if (g_words != 0 && !hint_card_math::HintTextHasWords(text)) {
    ++g_empty_hints;
    return;
  }
  ++g_game_hints;
  Line line;
  // Code 1 is the game's left button, the trigger. Code 2 is the grip.
  const int tone = button_code == 1 ? kToneAction
                                    : (button_code == 2 ? kToneGrab
                                                        : kToneOther);
  SetLine(&line, button, text, tone, button_code);
  line.click = click;
  for (int i = 0; i < g_noted.count; ++i) {
    if (wcscmp(g_noted.line[i].button, line.button) == 0 &&
        wcscmp(g_noted.line[i].text, line.text) == 0) {
      return;
    }
  }
  if (g_noted.count < kMaxLines) g_noted.line[g_noted.count++] = line;
}

void HintCardLatchContext(int eye) {
  if (eye != 0 || g_facts_frame == g_frame) return;
  float point[3], length = 0.0f;
  int now_eye = -1;
  uint64_t frame = 0;
  g_facts_frame = g_frame;
  g_have_facts = HandDirectGlowFacts(point, &length, &g_facts_mode,
                                     &g_facts_holding, &now_eye, &frame);
  g_facts_held = nullptr;
  bool active = false;
  const uint8_t* hand =
      static_cast<const uint8_t*>(HandDirectHand(&active));
  if (g_have_facts && g_facts_holding && hand != nullptr &&
      !IsBadReadPtr(hand + kHandHeldObject, sizeof(void*))) {
    g_facts_held = *reinterpret_cast<void* const*>(hand + kHandHeldObject);
  }
}

static void PollTimingKey();
static void PollWordsKey();
static void PollTreeKey();
static void PollMovesKey();
static void PlayWordsPulses(double now);

void HintCardEndFrame() {
  CardsStart();
  const double now = NowSeconds();
  PlayWordsPulses(now);
  static double last_time = 0.0;
  float dt = static_cast<float>(now - last_time);
  if (last_time == 0.0 || dt > 0.25f) dt = 0.25f;
  last_time = now;
  if (!g_route || g_route_frame != g_frame) {
    // The hints are in the eye pictures, or no controller points. The cards
    // are gone at once, so a hint never shows at two places.
    for (int h = 0; h < kSlots; ++h) {
      g_cards[h].fade = 0.0f;
      g_cards[h].visible = false;
    }
    ModelCardsOff();
    g_game.count = 0;
    g_game_age = 0;
    hint_card_math::PromptStep(&g_prompt_state, kCtxNone, now,
                               kRules[kCtxNone], false);
    g_prompt_shown = kCtxNone;
    g_take_keep = hint_card_math::TakeKeep();
    g_fetch_keep = hint_card_math::TakeKeep();
    g_fetch_prompt = false;
    g_fetch_kept = false;
    g_owned_count = 0;
    g_hold_object = nullptr;
    g_held_words_object = nullptr;
    g_held_gap = false;
    return;
  }

  // The hints of the game that are true with the controllers.
  if (g_noted.count > 0) {
    KeepTrueHints(g_noted, &g_game);
    g_game_age = 0;
  } else if (g_game.count > 0 && ++g_game_age > kHoldFrames) {
    g_game.count = 0;
  }

  PollTimingKey();
  PollWordsKey();
  PollTreeKey();
  PollMovesKey();

  // The context of the Hand in this frame, and the actions that worked
  // (hint_learn).
  const int context_now = ContextNow();
  LearnFrame(now, dt, context_now);

  // The prompt of the context.
  int shown = kCtxNone;
  bool first_show = false;
  int raw_context = kCtxNone;
  bool fetch = false;
  OwnedStart();
  g_fetch_kept = false;
  if (g_prompts != 0) {
    int context = context_now;
    raw_context = context;
    // THE TAKE IN WORK. After the grip closes on an object to take, the Hand
    // is on no target until it holds the object, and the game gives its hint
    // of the take ("Pick Up") some frames longer. The context of the take
    // stays for those frames, so the prompt keeps the grip and that hint does
    // not take its place.
    const bool stale = context == kCtxHolding && OwnedGiven();
    const bool empty = context == kCtxNone || context == kCtxLand ||
                       context == kCtxLeashedLand;
    const bool grip = ControllersGripClosed();
    const hint_card_math::TakeKeepOut keep = hint_card_math::TakeKeepStep(
        &g_take_keep, context == kCtxTake, empty, stale,
        g_prompt_shown == kCtxTake, grip, now, kLingerSeconds,
        kTakeKeepSeconds);
    // THE FETCH IN WORK. The far target goes when the game puts the object in
    // the Hand, and the mod then draws the object on its way to the Hand
    // (far_grab.cpp, the glide). The context of the fetch stays until the
    // game has a new hint for the object in the Hand.
    void* coming_object = nullptr;
    float coming_from[3];
    bool coming = FarGrabGlideOrigin(&coming_object, coming_from);
    fetch = context == kCtxFar && FarTargetIsFetch();
    // THE OBJECT OF A FETCH (hint_held_latch): the fetch in work ends in
    // the frame in which the Hand holds the object, and it does not start
    // while the Hand holds one. The words of the mod for the object start in
    // that frame (HoldWords).
    void* held = g_have_facts && g_facts_frame == g_frame && g_facts_holding
                     ? g_facts_held
                     : nullptr;
    const bool fetch_before =
        g_fetch_keep.on || (g_prompt_shown == kCtxFar && g_fetch_prompt);
    const bool waits =
        g_held_latch == 0 && context == kCtxHolding &&
        hint_card_math::FetchWaits(stale, NewGripHint(), coming);
    const hint_card_math::TakeKeepOut fetch_keep =
        hint_card_math::FetchKeepStep(
            &g_fetch_keep, fetch, empty, waits, coming,
            g_prompt_shown == kCtxFar && g_fetch_prompt, grip, now,
            kLingerSeconds, kTakeKeepSeconds);
    if (g_hold_object != nullptr &&
        (held != g_hold_object || NewGripHint() ||
         now - g_hold_since > kTakeKeepSeconds)) {
      if (g_held_logs < kMaxHeldLogs) {
        ++g_held_logs;
        ModLog("hint card    : frame %llu, the words of the mod for %p end "
               "after %llu frames: %s (hint_held_latch=1)", g_frame,
               g_hold_object, g_frame - g_hold_frame,
               held != g_hold_object ? "the Hand does not hold it now"
               : NewGripHint()       ? "the game gives its hint for the grip"
                                     : "the time limit passed");
      }
      g_hold_object = nullptr;
    }
    if (g_held_latch != 0 && held != nullptr && fetch_before &&
        context == kCtxHolding && !NewGripHint() && g_hold_object != held) {
      g_hold_object = held;
      g_hold_since = now;
      g_hold_frame = g_frame;
      ++g_holds;
      if (g_held_logs < kMaxHeldLogs) {
        ++g_held_logs;
        ModLog("hint card    : frame %llu, the Hand holds %p, the object of "
               "the fetch, and the game gives no new hint for the grip yet. "
               "The prompt of the fetch goes now, and the card has the words "
               "of the mod for the object (hint_held_latch=1)", g_frame, held);
      }
    }
    if (g_words >= 3) {
      if (fetch_keep.started) {
        g_fetch_keep_frame = g_frame;
        ++g_fetch_keeps;
      }
      if (fetch_keep.keep && context != kCtxFar) {
        context = kCtxFar;
        g_fetch_kept = true;
        ++g_fetch_keep_frames;
      }
      if ((fetch_keep.started ||
           fetch_keep.ended != hint_card_math::kTakeKeepNoEnd) &&
          g_take_keep_logs < kMaxTakeKeepLogs) {
        ++g_take_keep_logs;
        if (fetch_keep.started) {
          ModLog("hint card    : frame %llu, the far target went with the grip "
                 "closed, and the object comes to the Hand. The prompt of the "
                 "fetch keeps the grip until the Hand holds the object and "
                 "the game has a new hint for it, for %.1f s at most "
                 "(hint_words=%d)",
                 g_frame, kTakeKeepSeconds, g_words);
        } else {
          ModLog("hint card    : frame %llu, the prompt of the fetch let the "
                 "grip go %lld frames after the far target went: %s%s",
                 g_frame, static_cast<long long>(g_frame - g_fetch_keep_frame),
                 fetch_keep.ended == hint_card_math::kTakeKeepContext
                     ? "the context of the Hand is now "
                     : fetch_keep.ended == hint_card_math::kTakeKeepOpened
                           ? "the grip opened"
                           : "the time limit passed",
                 fetch_keep.ended == hint_card_math::kTakeKeepContext
                     ? kContextName[raw_context]
                     : "");
        }
      }
    }
    if (g_words >= 2) {
      if (keep.started) {
        g_take_keep_frame = g_frame;
        ++g_take_keeps;
      }
      if (keep.keep && context != kCtxTake) {
        context = kCtxTake;
        ++g_take_keep_frames;
      }
      if ((keep.started || keep.ended != hint_card_math::kTakeKeepNoEnd) &&
          g_take_keep_logs < kMaxTakeKeepLogs) {
        ++g_take_keep_logs;
        if (keep.started) {
          ModLog("hint card    : frame %llu, the grip closed on an object to "
                 "take. The prompt of the take keeps the grip until the Hand "
                 "holds the object and the game has a new hint for it, for "
                 "%.1f s at most (hint_words=%d)",
                 g_frame, kTakeKeepSeconds, g_words);
        } else {
          ModLog("hint card    : frame %llu, the prompt of the take let the "
                 "grip go %lld frames after the close: %s%s", g_frame,
                 static_cast<long long>(g_frame - g_take_keep_frame),
                 keep.ended == hint_card_math::kTakeKeepContext
                     ? "the context of the Hand is now "
                     : keep.ended == hint_card_math::kTakeKeepOpened
                           ? "the grip opened"
                           : "the time limit passed",
                 keep.ended == hint_card_math::kTakeKeepContext
                     ? kContextName[raw_context]
                     : "");
        }
      }
    }
    // A hint of the game for the same button says it already. Then the
    // prompt adds no line, and that must not count as one of its shows.
    // With hint_words 1 or more the prompt of a target owns its button: the
    // hint of the game, which comes a few frames later, must not change the
    // words.
    if (context != kCtxNone && context != kCtxMiracle &&
        context != kCtxVillage && context != kCtxBook && context != kCtxMark &&
        !(g_words != 0 && IsTargetContext(context))) {
      Content probe[kHands] = {g_game, {}};
      AddPrompts(probe, context, false);
      if (probe[kPointing].count == g_game.count &&
          probe[kOther].count == 0) {
        context = kCtxNone;
      }
    }
    // The lines of a miracle in the Hand do not go after 5 s or after 4
    // shows: they stay while the miracle is there.
    const bool target = IsTargetContext(context);
    const bool at_once = g_timing != 0;
    shown = hint_card_math::PromptStep(
        &g_prompt_state, context, now,
        hint_card_math::TargetRule(kRules[context], target, at_once),
        hint_card_math::PromptAlways(target, at_once, g_prompts == 2) ||
            context == kCtxMiracle || context == kCtxVillage ||
            context == kCtxBook || context == kCtxMark);
    if (shown != kCtxNone && shown != g_prompt_shown) {
      ++g_prompt_shows[shown];
    }
    first_show = shown != kCtxNone && g_prompt_state.shows[shown] <= 1;
  }
  const bool prompt_changed = shown != g_prompt_shown;
  g_prompt_shown = shown;
  g_fetch_prompt = shown == kCtxFar && (fetch || g_fetch_kept);
  if (raw_context != g_raw_context) {
    g_raw_context = raw_context;
    g_raw_frame = g_frame;
    g_raw_time = now;
  }

  // The hints of the game are for the hand that points. Each prompt goes to
  // the card of the hand that holds its control.
  Content content[kHands] = {g_game, {}};
  if (shown == kCtxMiracle || shown == kCtxVillage || shown == kCtxBook ||
      shown == kCtxMark) {
    // A MIRACLE IN THE HAND: the lines of the mod say what the controls do,
    // so the hints of the game for a button go, and one line of its text
    // stays (the name of the miracle). Then the three lines of the mod fit.
    // The click prompt stays in the place of that line: the trigger is the
    // click while a text waits. The open spell book has its own words for
    // the item under the hand, so no text of the game stays: a name of the
    // game that the card holds for a few frames (kHoldFrames) would join
    // the words of the book.
    Content& game = content[kPointing];
    int kept = 0;
    for (int i = 0; i < game.count && kept < 1; ++i) {
      if (game.line[i].click) game.line[kept++] = game.line[i];
    }
    for (int i = 0; i < game.count && kept < 1 && shown != kCtxBook; ++i) {
      if (game.line[i].button[0] != 0) continue;
      game.line[kept++] = game.line[i];
    }
    game.count = kept;
  }
  if (g_words != 0) {
    // The prompt of a target owns its buttons. The hint of the game for the
    // same button goes, so the words stay the same while the target stays.
    // With hint_words=3 that hint also stays away for kOwnedSeconds after the
    // prompt went, while the game gives it with no break (OwnedStep).
    Content probe[kHands] = {};
    if (IsTargetContext(shown)) AddPrompts(probe, shown, first_show);
    Content& game = content[kPointing];
    int kept = 0;
    for (int i = 0; i < game.count; ++i) {
      // No prompt owns the click prompt.
      if (game.line[i].click) {
        game.line[kept++] = game.line[i];
        continue;
      }
      bool owned = false;
      for (int j = 0; j < probe[kPointing].count && !owned; ++j) {
        owned = game.line[i].button[0] != 0 &&
                wcscmp(game.line[i].button, probe[kPointing].line[j].button) ==
                    0;
      }
      if (owned) ++g_owned_hints;
      if (!OwnedStep(game.line[i], owned, now) && !owned) {
        game.line[kept++] = game.line[i];
      }
    }
    game.count = kept;
  }
  AddPrompts(content, shown, first_show);
  // THE OBJECT OF A FETCH (hint_held_latch): the line of the grip for the
  // object in the Hand, until the game gives its hint for it.
  if (g_hold_object != nullptr) {
    AddPrompt(content, kWordGrab, HoldWords(), kToneGrab);
    ++g_hold_frames;
  }
  // THE CLICK PROMPT (text_click.cpp): while it shows, each press of its
  // button is the click. AddPrompt adds no line for the same button. A line
  // for two presses or for a hold of that button ("Trigger x2") goes too.
  {
    Content& card = content[kPointing];
    int click = -1;
    for (int i = 0; i < card.count && click < 0; ++i) {
      if (card.line[i].click) click = i;
    }
    if (click >= 0) {
      wchar_t word[24];
      wcsncpy_s(word, card.line[click].button, _TRUNCATE);
      const size_t length = wcslen(word);
      int kept = 0;
      for (int i = 0; i < card.count; ++i) {
        const Line& line = card.line[i];
        if (!line.click && line.code == 0 && length > 0 &&
            wcsncmp(line.button, word, length) == 0 &&
            line.button[length] == L' ') {
          continue;
        }
        card.line[kept++] = line;
      }
      card.count = kept;
    }
  }
  // The lines that the player knows (hint_learn=1).
  LearnFilter(content);
  // The ring is open at the other hand, and its picture is there. The card
  // of that hand comes back when the ring closes.
  if (RadialMenuOpen()) content[kOther].count = 0;
  // The same for the spell book over that hand.
  if (SpellBookOpen()) content[kOther].count = 0;
  // AGAINST A FLICKER: the words of a target stay a moment after it goes,
  // when nothing else shows.
  if (g_timing != 0) {
    if (IsTargetContext(shown)) {
      for (int h = 0; h < kHands; ++h) g_target_words[h] = content[h];
      g_target_time = now;
    } else if (content[kPointing].count == 0 && content[kOther].count == 0 &&
               hint_card_math::LingerOpen(g_target_time, now,
                                          kLingerSeconds)) {
      for (int h = 0; h < kHands; ++h) content[h] = g_target_words[h];
    }
  }
  // THE SAME OBJECT IN THE HAND (hint_held_latch): a frame with no words on
  // the pointing card keeps the words of the last frame with words for the
  // same object, for kHeldGapSeconds at most.
  {
    void* held = g_have_facts && g_facts_frame == g_frame && g_facts_holding
                     ? g_facts_held
                     : nullptr;
    if (held != nullptr && content[kPointing].count > 0) {
      g_held_words = content[kPointing];
      g_held_words_object = held;
      g_held_words_time = now;
      g_held_gap = false;
    } else if (g_held_latch != 0 && held != nullptr &&
               held == g_held_words_object &&
               content[kPointing].count == 0 &&
               now - g_held_words_time < kHeldGapSeconds) {
      content[kPointing] = g_held_words;
      ++g_held_gap_frames;
      if (!g_held_gap) {
        g_held_gap = true;
        g_held_gap_start = g_frame;
        ++g_held_gaps;
        if (g_held_logs < kMaxHeldLogs) {
          ++g_held_logs;
          char words[320];
          Describe(g_held_words, words, sizeof(words));
          ModLog("hint card    : frame %llu, the pointing card keeps \"%s\": "
                 "the Hand holds the same object %p, and this frame has no "
                 "words for it. The context is %s, the prompt is %s, and the "
                 "game gives %d lines, %d of them on the card "
                 "(hint_held_latch=1)",
                 g_frame, words, held, kContextName[raw_context],
                 kContextName[shown], g_noted.count, g_game.count);
        }
      }
    } else {
      if (held == nullptr) g_held_words_object = nullptr;
      g_held_gap = false;
    }
  }
  if ((!SameContent(content[kPointing], g_timing_words) &&
       g_timing_logs < kMaxTimingLogs) ||
      g_capture) {
    if (!SameContent(content[kPointing], g_timing_words)) {
      ++g_timing_logs;
      char words[320];
      Describe(content[kPointing], words, sizeof(words));
      ModLog("hint card    : frame %llu, the pointing card now says: %s. The "
             "context of the Hand is %s since frame %llu, so the card is %lld "
             "frames and %.0f ms behind it (prompt_timing=%d)", g_frame,
             content[kPointing].count > 0 ? words : "nothing",
             kContextName[raw_context], g_raw_frame,
             static_cast<long long>(g_frame - g_raw_frame),
             (now - g_raw_time) * 1000.0, g_timing);
      g_timing_words = content[kPointing];
    }
  }

  // THE PLACE of each card: the wrist of its hand.
  const float hand_length = ControllersHandCm() * 0.01f *
                            (ControllersHandScalePct() * 0.01f);
  const float hand_m = hand_length > 0.05f ? hand_length : 0.19f;
  const float size = g_size_pct * 0.01f;
  Plan plan[kHands] = {};
  float head[3] = {0.0f, 0.0f, 0.0f};
  bool use_model[kHands] = {false, false};
  HintModelPollKey();
  for (int h = 0; h < kHands; ++h) {
    Plan& p = plan[h];
    CardState& c = g_cards[h];
    float head_now[3];
    p.have_hand = ControllersCardPose(h, p.grip_position, p.grip_orientation,
                                      head_now, &p.left);
    if (p.have_hand) {
      for (int i = 0; i < 3; ++i) head[i] = head_now[i];
      // The hand has its own angle on the controller (hand_angle).
      float turn[4];
      if (!ControllersHandOrientation(h, turn)) {
        for (int i = 0; i < 4; ++i) turn[i] = p.grip_orientation[i];
      }
      hint_card_math::HandFromGrip(p.grip_position, turn, p.left, hand_m,
                                   &p.hand);
      hint_card_math::HandOutline(p.grip_position, turn, p.left, hand_m,
                                  p.outline);
    }
    // THE CONTROLLER IN THE HAND (hint_style=2): a hand with a model has
    // the cards of its buttons (ModelCards), and no card at the wrist. The
    // model loads at the first routed frame, before the first hint.
    use_model[h] = false;
    if (p.have_hand && HintModelStyle() == 2 &&
        HintModelReady(p.left ? 0 : 1)) {
      use_model[h] = true;
      continue;
    }
    if (content[h].count > 0 && !p.have_hand) ++c.frames_no_hand;
    p.show = content[h].count > 0 && p.have_hand;
    if (p.show) SetPictures(&content[h], p.left);
    if (p.show && !SameContent(content[h], c.drawn)) {
      if (!Raster(content[h], &c)) return;
    }
    if (!p.have_hand || c.rect_w <= 0 || c.rect_h <= 0) continue;
    hint_card_math::CardSize(c.rect_w, c.rect_h, kPixelsPerMeter / size,
                             kMostWidth * size, &p.width, &p.height);
    // The side starts again when the card comes, and when the hand of the
    // card changes.
    if (!c.visible || p.left != c.side_left_hand) c.side = 0;
    c.side_left_hand = p.left;
    p.placed = hint_card_math::CardPose(
        p.hand, p.outline, hint_card_math::kOutlinePoints, head, p.width, kGap,
        kSideExcess, c.last_right, c.side, p.left ? -1 : 1, &p.card);
    if (!p.placed) continue;
    for (int i = 0; i < 3; ++i) c.last_right[i] = p.card.right[i];
    c.side = p.card.side;
    if (p.card.changed && c.visible) ++c.side_changes;
    p.eye_distance = controller_math::Distance(p.card.center, head);
    // A card at the face is not readable, and it hides the view.
    if (p.eye_distance < kMinEyeDistance) p.placed = false;
  }
  ModelCards(content, plan, use_model, head, dt, shown);
  // A card must not hide the other hand, and the two cards must not overlap.
  // The card of the hand that points wins.
  for (int h = 0; h < kHands; ++h) {
    Plan& p = plan[h];
    const Plan& other = plan[1 - h];
    if (use_model[h] || !p.show || !p.placed) continue;
    bool hides = other.have_hand &&
                 hint_card_math::CardCoversAny(
                     p.card, p.width, p.height, kOtherHandMargin, head,
                     other.outline, hint_card_math::kOutlinePoints);
    if (!hides && h == kOther && other.show && other.placed) {
      hides = hint_card_math::CardsOverlap(other.card, other.width,
                                           other.height, p.card, p.width,
                                           p.height, head);
    }
    if (hides) {
      p.show = false;
      ++g_cards[h].frames_hidden;
    }
  }

  for (int h = 0; h < kHands; ++h) {
    Plan& p = plan[h];
    CardState& c = g_cards[h];
    if (use_model[h]) continue;
    const bool show = p.show && p.placed;
    c.fade = hint_card_math::FadeStep(
        c.fade, show, dt,
        show ? (g_timing != 0 ? kFadeInTargetSeconds : kFadeInSeconds)
             : kFadeOutSeconds);
    if (!p.placed || c.fade <= 0.0f) {
      c.visible = false;
      c.fade = 0.0f;
      continue;
    }
    Stage(&c);
    bwvr::CardLayer layer = {};
    layer.visible = true;
    layer.pixels = c.staged;
    layer.texture_width = kHintCardWidth;
    layer.texture_height = kHintCardHeight;
    layer.rect[0] = 0;
    layer.rect[1] = 0;
    layer.rect[2] = c.rect_w;
    layer.rect[3] = c.rect_h;
    for (int i = 0; i < 3; ++i) layer.position[i] = p.card.center[i];
    for (int i = 0; i < 4; ++i) layer.orientation[i] = p.card.orientation[i];
    layer.width = p.width;
    layer.height = p.height;
    layer.serial = c.serial;
    bwvr::XrScreen::StageCard(
        h == kPointing ? bwvr::kCardHintPointing : bwvr::kCardHintOther,
        layer);
    ++c.frames_shown;

    const bool fresh = !c.visible;
    c.visible = true;
    const bool new_words = !SameContent(c.logged, c.drawn);
    const char* name = p.left ? "left" : "right";
    if (show &&
        (fresh || new_words || (prompt_changed && h == kPointing) ||
         p.card.changed || g_capture) &&
        (g_logs < kMaxLogs || g_capture)) {
      ++g_logs;
      c.logged = c.drawn;
      char words[320];
      Describe(c.drawn, words, sizeof(words));
      ModLog("hint card    : frame %llu, the card of the %s hand: %s. %.1f by "
             "%.1f cm, %d by %d px, at %.3f %.3f %.3f m, %.1f cm to the %s of "
             "the wrist in the view and %.0f cm from the head%s%s", g_frame,
             name, words, p.width * 100.0f, p.height * 100.0f, c.rect_w,
             c.rect_h, p.card.center[0], p.card.center[1], p.card.center[2],
             p.card.reach * 100.0f, p.card.side < 0 ? "left" : "right",
             p.eye_distance * 100.0f,
             shown != kCtxNone ? ". The prompt is for " : "",
             shown != kCtxNone ? kContextName[shown] : "");
    }
    if (g_capture) {
      ModLog("hint card    : frame %llu, the pose of the card of the %s hand: "
             "turn %.4f %.4f %.4f %.4f, the wrist at %.3f %.3f %.3f, the "
             "finger tips at %.3f %.3f %.3f, the grip at %.3f %.3f %.3f, the "
             "head at %.3f %.3f %.3f, the hand goes %.1f cm to the side of "
             "the card and %.1f cm to the other side, fade %.2f",
             g_frame, name, p.card.orientation[0], p.card.orientation[1],
             p.card.orientation[2], p.card.orientation[3], p.hand.wrist[0],
             p.hand.wrist[1], p.hand.wrist[2], p.hand.tip[0], p.hand.tip[1],
             p.hand.tip[2], p.grip_position[0], p.grip_position[1],
             p.grip_position[2], head[0], head[1], head[2],
             p.card.extent * 100.0f, p.card.other * 100.0f, c.fade);
      const int pitch = static_cast<int>(kHintCardWidth) * 4;
      EyeCaptureSaveUi(p.left ? "hintcard-left" : "hintcard-right", g_frame, 0,
                       c.staged, pitch, static_cast<uint32_t>(c.rect_w),
                       static_cast<uint32_t>(c.rect_h));
      EyeCaptureSaveUi(p.left ? "hintcard-left-over" : "hintcard-right-over",
                       g_frame, 1, c.staged, pitch,
                       static_cast<uint32_t>(c.rect_w),
                       static_cast<uint32_t>(c.rect_h));
    }
  }
}

// THE SAVE OF THE GAME (hint_card_saving, docs/controller-hints.md, "The
// card of a save"). The game writes a save on its own thread and gives no
// frame until the save is over, so no card can change in that time.
// mod_main.cpp asks for this card at the start of the save, and
// XrScreen::HoldCard puts it into the layers of the last frame, which the
// hold sends again until the game gives a frame. The card of the pointing
// hand has one line, "Saving...", at the place of the card of the last
// frame. False when the cards did not show in the last frame.
bool HintCardSavingLayer(bwvr::CardLayer* out) {
  ReadSettings();
  CardsStart();
  if (!g_saving || !g_on || g_toggled_off || g_raster_failed) return false;
  if (!g_route || g_route_frame != g_frame) return false;
  CardState& c = g_cards[kPointing];
  Content content = {};
  SetLine(&content.line[0], nullptr, L"Saving...", kToneNone, 0);
  content.count = 1;
  if (!SameContent(content, c.drawn) && !Raster(content, &c)) return false;
  Plan p = {};
  float head[3] = {0.0f, 0.0f, 0.0f};
  p.have_hand = ControllersCardPose(kPointing, p.grip_position,
                                    p.grip_orientation, head, &p.left);
  if (!p.have_hand || c.rect_w <= 0 || c.rect_h <= 0) return false;
  const float hand_length = ControllersHandCm() * 0.01f *
                            (ControllersHandScalePct() * 0.01f);
  const float hand_m = hand_length > 0.05f ? hand_length : 0.19f;
  const float size = g_size_pct * 0.01f;
  float turn[4];
  if (!ControllersHandOrientation(kPointing, turn)) {
    for (int i = 0; i < 4; ++i) turn[i] = p.grip_orientation[i];
  }
  hint_card_math::HandFromGrip(p.grip_position, turn, p.left, hand_m,
                               &p.hand);
  hint_card_math::HandOutline(p.grip_position, turn, p.left, hand_m,
                              p.outline);
  hint_card_math::CardSize(c.rect_w, c.rect_h, kPixelsPerMeter / size,
                           kMostWidth * size, &p.width, &p.height);
  if (!c.visible || p.left != c.side_left_hand) c.side = 0;
  c.side_left_hand = p.left;
  if (!hint_card_math::CardPose(p.hand, p.outline,
                                hint_card_math::kOutlinePoints, head, p.width,
                                kGap, kSideExcess, c.last_right, c.side,
                                p.left ? -1 : 1, &p.card)) {
    return false;
  }
  for (int i = 0; i < 3; ++i) c.last_right[i] = p.card.right[i];
  c.side = p.card.side;
  c.fade = 1.0f;
  Stage(&c);
  c.visible = true;
  bwvr::CardLayer layer = {};
  layer.visible = true;
  layer.pixels = c.staged;
  layer.texture_width = kHintCardWidth;
  layer.texture_height = kHintCardHeight;
  layer.rect[2] = c.rect_w;
  layer.rect[3] = c.rect_h;
  for (int i = 0; i < 3; ++i) layer.position[i] = p.card.center[i];
  for (int i = 0; i < 4; ++i) layer.orientation[i] = p.card.orientation[i];
  layer.width = p.width;
  layer.height = p.height;
  layer.serial = c.serial;
  *out = layer;
  ModLog("hint card    : frame %llu, the game saves: the card of the %s hand "
         "says \"Saving...\", %.1f by %.1f cm at %.3f %.3f %.3f m, until the "
         "game gives a frame again (hint_card_saving=1)", g_frame,
         p.left ? "left" : "right", p.width * 100.0f, p.height * 100.0f,
         p.card.center[0], p.card.center[1], p.card.center[2]);
  return true;
}

// The switches of the debug page (debug_menu.h) can change only while the
// cards can show. The test keys act only then too.
static bool CardsCanShow() {
  ReadSettings();
  return g_on && !g_toggled_off && !g_raster_failed;
}

void HintCardTimingChange(const char* by) {
  if (!CardsCanShow()) return;
  g_timing = g_timing != 0 ? 0 : 1;
  ControllersGesturePulse(0.5f, g_timing != 0 ? 0.24f : 0.08f);
  ModLog("test key     : %s: prompt_timing is %d now (%s)", by, g_timing,
         g_timing != 0 ? "a prompt of a target shows at once"
                       : "each prompt waits for its dwell, its hold and its "
                         "count");
}

int HintCardTimingValue() {
  if (!CardsCanShow()) return kDebugCannot;
  return g_timing;
}

// THE A/B KEY (test_keys=1): Ctrl with End switches prompt_timing between 1
// and 0. The pointing controller gives a long pulse for 1 and a short pulse
// for 0. Read once a frame, and only while a window of the game is in front.
static void PollTimingKey() {
  static bool was = false;
  if (!g_test_keys) return;
  // Shift must be up: Ctrl, Shift and End is the key of hand_pinch.
  const bool down = (GetAsyncKeyState(VK_END) & 0x8000) != 0 &&
                    (GetAsyncKeyState(VK_CONTROL) & 0x8000) != 0 &&
                    (GetAsyncKeyState(VK_SHIFT) & 0x8000) == 0;
  const bool pressed = down && !was;
  was = down;
  if (!pressed) return;
  DWORD process = 0;
  const HWND window = GetForegroundWindow();
  if (window != nullptr) GetWindowThreadProcessId(window, &process);
  if (process != GetCurrentProcessId()) return;
  HintCardTimingChange("Ctrl and End");
}

// THE A/B KEY (test_keys=1): Ctrl with Home changes hint_words from 3 to 2 to
// 1 to 0 and back. The pointing controller gives one short pulse for each
// unit of the value: three for 3, two for 2 and one for 1. It gives one long
// pulse for 0. A hand can count pulses, and it cannot tell four lengths
// apart.
const float kWordsPulseSeconds = 0.08f;
const float kWordsLongPulseSeconds = 0.40f;
const double kWordsPulseStep = 0.25;  // from the start of a pulse to the next
static int g_words_pulses = 0;
static double g_words_pulse_at = 0.0;

// The change starts the train of pulses, and HintCardEndFrame plays it each
// frame.
void HintCardWordsChange(const char* by) {
  if (!CardsCanShow()) return;
  g_words = g_words <= 0 ? 3 : g_words - 1;
  g_words_pulses = g_words;
  g_words_pulse_at = NowSeconds();
  if (g_words == 0) ControllersGesturePulse(0.5f, kWordsLongPulseSeconds);
  ModLog("test key     : %s: hint_words is %d now (%s)", by, g_words,
         g_words >= 3   ? "a target has one text, the prompt of a take or of "
                          "a fetch keeps the grip until the Hand holds the "
                          "object, and a hint that a prompt owned does not "
                          "show after the prompt went"
         : g_words == 2 ? "a target has one text, and the prompt of a take "
                          "keeps the grip until the Hand holds the object"
         : g_words == 1 ? "a target has one text, and the hint of the game "
                          "shows after the close of the grip on a take"
                        : "a hint of the game takes the place of the prompt");
  PlayWordsPulses(NowSeconds());
}

int HintCardWordsValue() {
  if (!CardsCanShow()) return kDebugCannot;
  return g_words;
}

static void PlayWordsPulses(double now) {
  if (g_words_pulses > 0 && now >= g_words_pulse_at) {
    --g_words_pulses;
    g_words_pulse_at = now + kWordsPulseStep;
    ControllersGesturePulse(0.5f, kWordsPulseSeconds);
  }
}

static void PollWordsKey() {
  static bool was = false;
  if (!g_test_keys) return;
  // Shift must be up: Ctrl, Shift and Home is the key of grip_press_guard.
  const bool down = (GetAsyncKeyState(VK_HOME) & 0x8000) != 0 &&
                    (GetAsyncKeyState(VK_CONTROL) & 0x8000) != 0 &&
                    (GetAsyncKeyState(VK_SHIFT) & 0x8000) == 0;
  const bool pressed = down && !was;
  was = down;
  if (pressed) {
    DWORD process = 0;
    const HWND window = GetForegroundWindow();
    if (window != nullptr) GetWindowThreadProcessId(window, &process);
    if (process != GetCurrentProcessId()) return;
    HintCardWordsChange("Ctrl and Home");
  }
}

// THE A/B KEYS (test_keys=1): Ctrl with Page Down switches tree_plant_hint
// between 1 and 0, and Ctrl with Shift and Page Down switches
// far_roots_at_tree (hand_direct.cpp). The pointing controller gives a long
// pulse for 1 and a short pulse for 0.
static void PollTreeKey() {
  static bool was = false;
  if (!g_test_keys) return;
  const bool down = (GetAsyncKeyState(VK_NEXT) & 0x8000) != 0 &&
                    (GetAsyncKeyState(VK_CONTROL) & 0x8000) != 0;
  const bool pressed = down && !was;
  was = down;
  if (!pressed) return;
  DWORD process = 0;
  const HWND window = GetForegroundWindow();
  if (window != nullptr) GetWindowThreadProcessId(window, &process);
  if (process != GetCurrentProcessId()) return;
  if ((GetAsyncKeyState(VK_SHIFT) & 0x8000) != 0) {
    HandDirectRootsToggle();
  } else {
    HandDirectTreeHintToggle();
  }
}

// THE A/B KEY (test_keys=1): Ctrl and Shift with the period key switch
// prompt_moves between 1 and 0. The pointing controller gives a long pulse
// for 1 and a short pulse for 0. Read once a frame, and only while a window
// of the game is in front.
static void PollMovesKey() {
  static bool was = false;
  if (!g_test_keys) return;
  const bool down = (GetAsyncKeyState(VK_OEM_PERIOD) & 0x8000) != 0 &&
                    (GetAsyncKeyState(VK_CONTROL) & 0x8000) != 0 &&
                    (GetAsyncKeyState(VK_SHIFT) & 0x8000) != 0;
  const bool pressed = down && !was;
  was = down;
  if (!pressed) return;
  DWORD process = 0;
  const HWND window = GetForegroundWindow();
  if (window != nullptr) GetWindowThreadProcessId(window, &process);
  if (process != GetCurrentProcessId()) return;
  HintCardMovesToggle("Ctrl, Shift and the period key");
}

void HintCardMovesToggle(const char* by) {
  ReadSettings();
  if (!TestSwitchesOn()) return;
  g_moves = g_moves != 0 ? 0 : 1;
  ControllersGesturePulse(0.5f, g_moves != 0 ? 0.30f : 0.08f);
  ModLog("test key     : %s: prompt_moves is %d now (%s)", by, g_moves,
         g_moves != 0 ? "the lines of the walk and of A show only while they "
                        "can move the player"
                      : "no line for the walk, and the line of A shows in each "
                        "case");
}

int HintCardMovesValue() {
  if (!CardsCanShow()) return kDebugCannot;
  return g_moves;
}

// The switch "Card look" of the debug page: hint_card_style between the
// scroll (1) and the plain card (0). Each card draws its picture again in
// the next frame.
void HintCardStyleToggle(const char* by) {
  ReadSettings();
  if (!CardsCanShow()) return;
  g_style = g_style != 0 ? 0 : 1;
  for (int h = 0; h < kSlots; ++h) g_cards[h].drawn.count = -1;
  ControllersGesturePulse(0.5f, g_style != 0 ? 0.30f : 0.08f);
  ModLog("test key     : %s: hint_card_style is %d now (%s)", by, g_style,
         g_style != 0 ? "the cards are scrolls" : "the cards are plain");
}

// The debug page: hint_card_pictures changes between 1 and 0. Each card
// draws its picture again in the next frame.
void HintCardPicturesToggle(const char* by) {
  ReadSettings();
  if (!CardsCanShow()) return;
  g_pictures = g_pictures != 0 ? 0 : 1;
  for (int h = 0; h < kSlots; ++h) g_cards[h].drawn.count = -1;
  ControllersGesturePulse(0.5f, g_pictures != 0 ? 0.30f : 0.08f);
  ModLog("test key     : %s: hint_card_pictures is %d now (%s)", by,
         g_pictures,
         g_pictures != 0 ? "a line of a button has a picture of the button"
                         : "the lines have the button words only");
}

int HintCardPicturesValue() {
  if (!CardsCanShow()) return kDebugCannot;
  return g_pictures;
}

// The settings window (settings_panel.cpp): hint_learn and
// hint_card_style at once. Each card draws its picture again in the next
// frame.
void HintCardSetLearn(int learn, const char* by) {
  ReadSettings();
  g_learn = learn != 0 ? 1 : 0;
  for (int h = 0; h < kSlots; ++h) g_cards[h].drawn.count = -1;
  ModLog("hint card    : %s: hint_learn is %d now (%s)", by, g_learn,
         g_learn != 0 ? "a line goes away after its action 3 times"
                      : "each line always shows");
}

void HintCardFollowTooltips(int tooltip_level) {
  ReadSettings();
  if (!g_learn_game || tooltip_level == g_learn_level) return;
  g_learn_level = tooltip_level;
  const int learn = hint_learn_math::LearnOfTooltips(tooltip_level);
  if (learn != g_learn) {
    g_learn = learn;
    for (int h = 0; h < kSlots; ++h) g_cards[h].drawn.count = -1;
  }
  ModLog("hint card    : the ToolTips option of the game is %d, so %s",
         tooltip_level,
         g_learn != 0 ? "a line goes away after its action 3 times"
                      : "each line always shows (All ToolTips)");
}

void HintCardSetStyle(int style, const char* by) {
  ReadSettings();
  g_style = style != 0 ? 1 : 0;
  for (int h = 0; h < kSlots; ++h) g_cards[h].drawn.count = -1;
  ModLog("hint card    : %s: hint_card_style is %d now (%s)", by, g_style,
         g_style != 0 ? "the cards are scrolls" : "the cards are plain");
}

int HintCardStyleValue() {
  if (!CardsCanShow()) return kDebugCannot;
  return g_style;
}

void HintCardToggle() {
  ReadSettings();
  if (!g_on) {
    ModLog("test key     : hint_card is 0 in bwvr.ini, so there is no hint "
           "card to switch to");
    return;
  }
  g_toggled_off = !g_toggled_off;
  ModLog("test key     : %s",
         g_toggled_off ? "the hints draw in the eye pictures"
                       : "the hints show on the cards beside the wrists");
}

int HintCardCardsValue() {
  ReadSettings();
  if (!g_on) return kDebugCannot;
  return g_toggled_off ? 0 : 1;
}

void HintCardLearnDone(int skill, const char* how) {
  ReadSettings();
  LearnDone(skill, how);
}

void HintCardReport() {
  HintModelReport();
  if (g_frames_routed == 0) return;
  if (g_model_frames[0] + g_model_frames[1] > 0) {
    ModLog("hint card    : the cards of the buttons showed in %llu frames of "
           "the pointing hand and %llu of the other hand. %llu cards of the "
           "pointing hand and %llu of the other hand did not show, because "
           "they would cover the other hand or a card of the pointing hand",
           g_model_frames[0], g_model_frames[1], g_model_hidden[0],
           g_model_hidden[1]);
    g_model_frames[0] = g_model_frames[1] = 0;
    g_model_hidden[0] = g_model_hidden[1] = 0;
  }
  const CardState& a = g_cards[kPointing];
  const CardState& b = g_cards[kOther];
  if (g_learn != 0) {
    char counts[320] = "";
    for (int s = 0; s < kSkills; ++s) {
      char one[48];
      _snprintf_s(one, _TRUNCATE, "%s%s %d", s > 0 ? ", " : "",
                  hint_learn_math::kSkillKey[s], g_entries[s].count);
      strncat_s(counts, one, _TRUNCATE);
    }
    ModLog("hint card    : hint_learn=1: on %llu frames a line that the "
           "player knows did not show. %s. The play clock is %.0f s, and the "
           "counts are %s",
           g_known_frames,
           g_lesson ? "A lesson of the tutorial runs now"
                    : "No lesson of the tutorial runs now",
           g_play, counts);
    g_known_frames = 0;
  }
  ModLog("hint card    : %llu frames with the hints on the cards. The card of "
         "the pointing hand showed on %llu and the card of the other hand on "
         "%llu. %llu hints of the game went to the cards and none drew in an "
         "eye picture. Hints that are false with the controllers did not "
         "show on %llu frames (the trigger and the land) and on %llu (the "
         "grip over the land)",
         g_frames_routed, a.frames_shown, b.frames_shown, g_game_hints,
         g_false_trigger, g_false_grip);
  ModLog("hint card    : hint_words=%d: %llu hints of the game with no words "
         "did not show, and %llu hints of the game for a button of the prompt "
         "of a target did not show. The grip closed on a take %llu times, and "
         "the prompt of the take kept the grip on %llu frames with no target. "
         "A far target went with the object on its way to the Hand %llu "
         "times, and the prompt of the fetch kept the grip on %llu frames. "
         "%llu hints that a prompt owned did not show after the prompt went",
         g_words, g_empty_hints, g_owned_hints, g_take_keeps,
         g_take_keep_frames, g_fetch_keeps, g_fetch_keep_frames,
         g_stale_hints);
  ModLog("hint card    : hint_held_latch=%d: the card kept its words for the "
         "same object in the Hand in %llu gaps (%llu frames), the card had the "
         "words of the mod for the object of a fetch %llu times (%llu "
         "frames), and a far target with no lock was no context on %llu "
         "frames with an object in the Hand", g_held_latch, g_held_gaps,
         g_held_gap_frames, g_holds, g_hold_frames, g_far_held_frames);
  ModLog("hint card    : %llu and %llu frames had words and no tracked hand. "
         "%llu and %llu frames a card did not show, because it was on the "
         "other hand or on the other card. The cards changed side %llu and "
         "%llu times (the pointing hand first)",
         a.frames_no_hand, b.frames_no_hand, a.frames_hidden, b.frames_hidden,
         a.side_changes, b.side_changes);
  if (g_draws > 0) {
    ModLog("hint card    : %llu new pictures of the cards in the %s look, %.2f "
           "ms each on average and %.2f ms at the most. %llu new pictures of "
           "buttons (hint_card_pictures=%d)",
           g_draws, g_style != 0 && !g_scroll_failed ? "scroll" : "plain",
           g_draw_ms / static_cast<double>(g_draws), g_draw_most_ms, g_bakes,
           g_pictures);
    g_draws = 0;
    g_bakes = 0;
    g_draw_ms = g_draw_most_ms = 0.0;
  }
  if (g_click_shown != 0 || g_click_hidden != 0) {
    ModLog("hint card    : the prompt of a text that waits for a click showed "
           "on %llu frames and did not show on %llu (text_click=%d)",
           g_click_shown, g_click_hidden, TextClickOn() ? 1 : 0);
    g_click_shown = g_click_hidden = 0;
  }
  uint64_t prompts = 0;
  for (int i = 1; i < kContexts; ++i) prompts += g_prompt_shows[i];
  if (prompts > 0) {
    ModLog("hint card    : prompts shown: %llu dialog, %llu teleport, %llu far "
           "target, %llu collect, %llu take, %llu holding, %llu Creature, "
           "%llu land, %llu send to an object, %llu leash off, %llu aim of a "
           "command, %llu land with the leash on, %llu leash back, %llu "
           "miracle, %llu totem or miracle icon, %llu room of the Temple, "
           "%llu door of the Temple or leash post",
           g_prompt_shows[kCtxDialog], g_prompt_shows[kCtxTeleport],
           g_prompt_shows[kCtxFar], g_prompt_shows[kCtxCollect],
           g_prompt_shows[kCtxTake], g_prompt_shows[kCtxHolding],
           g_prompt_shows[kCtxCreature], g_prompt_shows[kCtxLand],
           g_prompt_shows[kCtxCommand], g_prompt_shows[kCtxLeashOff],
           g_prompt_shows[kCtxCommandAim], g_prompt_shows[kCtxLeashedLand],
           g_prompt_shows[kCtxLeashBack],
           g_prompt_shows[kCtxMiracle], g_prompt_shows[kCtxVillage],
           g_prompt_shows[kCtxTemple], g_prompt_shows[kCtxTempleLand]);
  }
  g_frames_routed = 0;
  g_game_hints = 0;
  g_empty_hints = g_owned_hints = 0;
  g_take_keeps = g_take_keep_frames = 0;
  g_fetch_keeps = g_fetch_keep_frames = 0;
  g_stale_hints = 0;
  g_false_trigger = g_false_grip = 0;
  for (int h = 0; h < kHands; ++h) {
    g_cards[h].frames_shown = 0;
    g_cards[h].frames_no_hand = 0;
    g_cards[h].frames_hidden = 0;
    g_cards[h].side_changes = 0;
  }
  for (int i = 0; i < kContexts; ++i) g_prompt_shows[i] = 0;
}

// THE CHECK of the words (text_fit_test=1): a line of text in the box of a
// line of a card, in each look, with the badge of a button before it, as
// RasterPlain and RasterScroll place it. See text_fit.h.
void HintCardCheckLine(const wchar_t* text) {
  if (!RasterStart()) return;
  const int width = static_cast<int>(kHintCardWidth);
  for (int look = 0; look < 2; ++look) {
    if (look == 1 && !ScrollStart()) break;
    int x0, right;
    HFONT font;
    if (look == 0) {
      x0 = kPad + TextWidth(g_badge_font, L"Grip") + 2 * kBadgePad + kBadgeGap;
      right = width - kPad - 4;
      font = g_text_font;
    } else {
      int seal = TextWidth(g_scroll_seal_font, L"GRIP") + 2 * kScrollSealPad;
      if (seal < kScrollSealMin) seal = kScrollSealMin;
      x0 = card_scroll::kWordsLeft + seal + kBadgeGap;
      right = width - card_scroll::kWordsRight;
      font = g_scroll_text_font;
    }
    text_fit::Check(g_dc, font, text, right - x0, BlockHeight(2), 2,
                    look == 0 ? "hint card (plain)" : "hint card (scroll)");
  }
}

void HintCardTextFitTest() {
  // The lines of the mod that are longest, and a long line of the length of
  // a long tooltip of the game.
  const wchar_t* const kTexts[] = {
      L"Close and swing to slap",
      L"Put the leash on",
      L"Open to stop",
      L"Tap to cancel, or shake",
      L"Use the miracle",
      L"Hold to collect",
      L"Pull farther to take it",
      L"Open to put it back",
      L"Put your hand on a miracle",
      L"No miracle to ask for now",
      L"Your Creature learns from what you do and from what you let it do",
  };
  for (const wchar_t* text : kTexts) HintCardCheckLine(text);
}
