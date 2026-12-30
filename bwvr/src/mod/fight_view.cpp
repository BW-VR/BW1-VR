// A FIGHT OF CREATURES IN THE GOD VIEW (docs/creature.md, "A fight of
// Creatures").
//
// The camera mode of the player, CameraModeNew3, has a fight mode: +0x44 is
// the flag and +0x48 the arena. Only in that mode are the presses and the
// gestures of the fight those of the game. This file reads the mode once in
// each of its updates (comfort_camera.cpp calls FightViewBeforeUpdate and
// FightViewAfterUpdate), and it has the test fight.
//
// THE TEST FIGHT (fight_test, off by default, for desktop runs only). At a
// frame of its own, the mod makes a second Creature near the Creature of the
// player, as the script word CREATURE_CREATE_RELATIVE_TO_CREATURE does
// (0x006F3790 calls 0x004F6610). Some frames later it calls the function of
// the game that makes a Creature fight the nearest other Creature
// (0x0047B010). That function teaches both Creatures each action and each
// miracle, and gives the Creature of the player the order to fight. The rest
// is the game: the Creatures meet, the arena, the start of the fight mode.
// Nothing goes to a file.
//
// THE PLAYER MOVES IN A FIGHT (fight_move=1). The God view does not take its
// picture from the game camera, so the player walks, holds the world, zooms,
// turns and teleports in a fight as before it. The camera of the game stays
// where the game puts it for the fight: the camera mode reads it to end the
// fight. comfort_camera.cpp has the rule (FightHoldsView). A fight that
// starts out of the reach of the game takes the view there one time.
//
// THE FIGHT MODE NEAR THE PLAYER (fight_near=1). StartFight refuses the mode
// and Update ends it when the camera is far from the arena
// (WantToQuitFight). In the God view the game camera is about 257 units on
// the map behind the player's place, so a fight at the player's feet can have
// no fight mode. The hook gives the function the place of the player. The
// second start of the game needs its camera in the arena, so the mod makes
// that start when the player is near a fight for one second.
//
// THE ATTACK FROM A DISTANCE (fight_far=1). While the fight mode is on and no
// fighter is at the Hand, the aim of the pointing hand selects your Creature
// or the other one by its body. The Creature goes into the pick record, so a
// press of the grip or of the trigger is the attack or the block of the game,
// and the ray of the press is the ray of the aim (FightMeshRay in
// hand_direct.cpp). The target has the halo of a far target. With the aim on
// no fighter, the record holds no Creature and a press is the move of the
// game to the land. The trigger is then the button of the fight, so it is no
// command of the leash.
//
// THE LOG OF A FIGHT. One line for each event: the start of the fight mode
// with the distances and the limits of the game, a refused start, the state
// of the end, each action of the interface, and each press with its result
// or with the reason why the game takes no move from it.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "../common/bw_addresses.h"
#include "MinHook.h"
#include "controller_math.h"
#include "far_grab.h"
#include "fight_math.h"
#include "fight_view.h"
#include "near_math.h"

extern void ModLog(const char* format, ...);
// hand_direct.cpp: the capsule of a Creature.
bool HandDirectCreatureBody(void* creature, controller_math::Capsule* body);
// hand_direct.cpp: the head and the hands of the player in the world, the
// units in one meter of the room, and the GInterface.
bool HandDirectPlayer(near_math::PlayerPoints* points);
float HandDirectUnits();
uint8_t* HandDirectInterface();
bool HandDirectHandEmpty();
bool HandDirectNearObject(void** object, float position[3]);
bool HandDirectRealPoint(float out[3]);
bool HandDirectRecordTarget(void* object, const float position[3]);
bool HandDirectSeenFrom(const float eye[3], float units, const float at[3],
                        float radius);
bool TabletopGodOwnsView();
// spell_book.cpp: the pointing hand is on the open book of the fight.
bool SpellBookOnFightPage();
void ControllersGesturePulse(float amplitude, float seconds);
// controllers.cpp: the ray of the aim, and whether the hand may aim now.
bool ControllersFarRay(float origin[3], float direction[3], float* units,
                       float eye[3]);
bool ControllersAimAllowed(const char** why);
uint64_t ControllersFrameCount();
void ControllersFightTraces(const int types[], int count);
uint64_t ControllersTestFrame(uint64_t key_frame, uint64_t frame);

namespace {

// The game (docs/creature.md, section 6.1).
const uintptr_t kGame = 0x00D0195C;
const int kGamePlayers = 0x18;        // GGame: the first GPlayer
const int kPlayerBytes = 0xA60;       // the size of a GPlayer
const int kPlayerCount = 7;           // up to GGame+0x48B8
const int kGameLocalPlayer = 0x205A59;
const int kPlayerKind = 0x8E0;
const int kPlayerCitadel = 0xA48;     // GPlayer: its Citadel
const int kCitadelHeart = 0x30;       // Citadel: the place of a new Creature
const int kPlayerCreature = 0xA4C;    // GPlayer: its Creature
const int kThingFlags = 0x24;         // GameThingWithPos: the flags, a word
const int kThingFlagScript = 0x400;   // a script controls it
const int kThingPlace = 0x14;         // MapCoords: x and z, and the altitude
const int kCreaturePhysical = 0x160;
const int kPhysicalModel = 0x58;      // CreaturePhysical: the LH3DCreature
const int kModelPlace = 0x78;         // LH3DCreature: its place, 3 floats
const int kModelSize = 0x90;
const int kModelFoe = 0x528C;         // the LH3DCreature of the other one
const int kModeFight = 0x44;          // CameraModeNew3: the fight mode
const int kModeArena = 0x48;
const int kModeFightStatus = 0x64;    // 0 on, 1 it ends in 3 s, 2 off
const int kModeInputOff = 0x2EC;      // nonzero: a script holds the camera
const int kModeFocus = 0xF0;          // the land under the middle of the view
const int kArenaRadius = 0x30;        // GArena: a float
const int kArenaCreatures = 0x38;     // GArena: the two Creatures
const int kCreatureArena = 0x10A0;    // Creature: its GArena
const int kModelQueue = 0x4B30;       // LH3DCreature: the moves in the queue
const int kMaxQueue = 12;             // fn_005D3EF0 takes no move past these
const int kFaceButtons = 0x39;        // GInterface: 1 left, 2 right
const int kFaceAction = 0x44;
const int kFaceNextLand = 0x3F0;      // the land point of the pick record
const int kFaceHandMode = 0x3AC;
const int kFaceNextObject = 0x400;    // the object of the pick record
const int kFaceBlock = 0x444;         // nonzero: fn_005D3EF0 takes no move
const float kMapUnits = 6553.6f;      // map units in one unit of the world

// The list of all Creatures: a node has the next node and the Creature.
const uintptr_t kCreatureList = 0x00C5FCF8;

// Creature::ScriptCreateCreatureRelativeToCreature: cdecl (Creature*, the
// share of its size and strength, const MapCoords*, the kind of Creature). It
// gives the new Creature to the first player that has none.
const uintptr_t kCreateRelative = 0x004F6610;
const uint8_t kCreateRelativeBytes[10] = {0x8B, 0x0D, 0x5C, 0x19, 0xD0,
                                          0x00, 0x56, 0x57, 0x33, 0xFF};
typedef void*(__cdecl* CreateRelativeFn)(void* creature, float share,
                                         const void* place, int kind);
// The function that makes a Creature fight: thiscall, no argument, ret. In a
// fight the same call stops the fight.
const uintptr_t kMakeFight = 0x0047B010;
const uint8_t kMakeFightBytes[8] = {0x51, 0x53, 0x56, 0x8B,
                                    0xF1, 0x8B, 0x06, 0x57};
typedef void(__fastcall* MakeFightFn)(void* self, void* unused);

// CameraModeNew3::StartFight: thiscall (GArena*), ret 4.
const uintptr_t kStartFight = 0x0045A4D0;
const uint8_t kStartFightBytes[8] = {0x83, 0xEC, 0x48, 0x53,
                                     0x55, 0x56, 0x57, 0x8B};
typedef void(__fastcall* StartFightFn)(void* self, void* unused, void* arena);
StartFightFn o_StartFight = nullptr;
// CameraModeNew3::WantToQuitFight: thiscall (LHPoint camera, LHPoint focus,
// float scale), ret 0x1C, a bool in al.
const uintptr_t kWantToQuit = 0x0045A390;
const uint8_t kWantToQuitBytes[9] = {0x83, 0xEC, 0x18, 0x56, 0x8B,
                                     0xF1, 0x8B, 0x46, 0x44};
typedef bool(__fastcall* WantToQuitFn)(void* self, void* unused, float x,
                                       float y, float z, float focus_x,
                                       float focus_y, float focus_z,
                                       float scale);
WantToQuitFn o_WantToQuit = nullptr;
// The gestures of a fight, fn_005CFDE0 (docs/creature.md, section 6.10).
const uintptr_t kSpecialGesture = 0x00DA0588;
const uintptr_t kSeedInfoTable = 0x00D9D678;  // GSpellSeedInfo: 30 of them
const int kSeedInfoSize = 0x190;
const int kSeedTypes = 30;
const int kInfoGesture = 0x104;       // the gesture of the miracle
const int kInfoMagic = 0x124;
const int kInfoFight = 0x18C;         // not 0: a Creature casts it in a fight
const int kCreatureMind = 0x164;
const int kMindKnows = 0x1A9FC;       // CreatureActionsKnownAbout
const int kMindFoe = 0x1BE8;          // the other Creature of the fight
// The line between the Creatures, as fn_005CFDE0 and fn_005D3DD0 test it.
// fn_004813D0, thiscall on an LH3DCreature, no argument: the place of its
// body. fn_00865020, thiscall on a result of 0x28 bytes (the mesh, its bones,
// a place, a direction, 0, 0, 0, 0), ret 0x20: 1 for a hit.
const uintptr_t kBodyPlace = 0x004813D0;
const uint8_t kBodyPlaceBytes[4] = {0x56, 0x8B, 0xF1, 0xE8};
const uintptr_t kMeshRay = 0x00865020;
const uintptr_t kMeshRayCall = 0x005CFF98;  // the call in fn_005CFDE0
const uint8_t kMeshRayCallBytes[5] = {0xE8, 0x83, 0x50, 0x29, 0x00};
const int kModelDetail = 0x98;        // LH3DCreature: the mesh in use
const int kModelMeshes = 0xB4;
const int kModelBones = 0x47F0;
typedef const float*(__fastcall* BodyPlaceFn)(const void* self, void* unused);
typedef int(__fastcall* MeshRayFn)(void* self, void* unused, const void* mesh,
                                   const void* bones, const float* place,
                                   const float* direction, int a, int b,
                                   int c, int d);
// CreatureActionsKnownAbout::KnowsAction: thiscall (int, int), ret 8.
const uintptr_t kKnowsAction = 0x004E2890;
const uint8_t kKnowsActionBytes[8] = {0x8B, 0x44, 0x24, 0x04,
                                      0x8B, 0x44, 0xC1, 0x08};
typedef int(__fastcall* KnowsActionFn)(void* self, void* unused, int group,
                                       int action);
// The step of the interface action of a fight: thiscall on GInterface, no
// argument, ret (docs/creature.md, section 6.1).
const uintptr_t kFightStep = 0x005D4AC0;
const uint8_t kFightStepBytes[8] = {0x53, 0x55, 0x56, 0x8B,
                                    0xF1, 0x8B, 0x0D, 0x5C};
typedef int(__fastcall* FightStepFn)(void* self, void* unused);
FightStepFn o_FightStep = nullptr;

struct TestFight {
  uint64_t frame;     // fight_test: the frame of the second Creature, 0 off
  bool script;        // fight_test_script: the second Creature has the flag
  int kind;           // fight_test_kind
  int percent;        // fight_test_percent: its size, of the first one
  int distance;       // fight_test_distance, in units
  int stage;          // 0 waits, 1 the Creature is there, 2 the order went
  uint64_t at;        // the frame of the last stage
  void* creature;     // the second Creature
  bool said_meet;
  int waits;
};
TestFight g_test = {};
// The time between the second Creature and the order, in frames.
const uint64_t kTestWait = 60;

struct Settings {
  bool move;      // fight_move: the player moves the God view in a fight
  bool by_place;  // fight_near: the player stands for the camera
  bool by_aim;    // fight_far: the aim selects a fighter from a distance
};
Settings g_settings = {true, true, true};

// The time of a start out of reach, for the one cut to the fight. 0 for none.
ULONGLONG g_go_at = 0;
// The game puts the focus on the land in the update after a jump, so the cut
// waits for this time (kWatchLandedRestMs in comfort_camera.cpp).
const ULONGLONG kGoMs = 100;

// The second start: how long the player is near a fight with no fight mode,
// and the fight that the game ended by itself, which does not start again.
ULONGLONG g_near_since = 0;
const ULONGLONG kNearStartMs = 1000;
const void* g_ended_arena = nullptr;
uint64_t g_quit_asks = 0;     // the calls that got the place of the player
uint64_t g_quit_other = 0;    // the calls where the camera had another answer

// The target of the aim. A frame has it from its first eye pass, and the game
// reads it in the next frame.
struct AimTarget {
  void* creature;
  void* table;                    // the first word of the Creature
  uint64_t frame;
  bool mine;
  controller_math::Capsule body;
  float origin[3];
  float direction[3];
  float nearest[3];
  float hand[3];
  float units;
};
AimTarget g_aim = {};
int g_aim_lines = 0;
const int kMaxAimLines = 200;
uint64_t g_ray_hits = 0;
uint64_t g_ray_misses = 0;

bool g_was_fight = false;
uint64_t g_fight_frame = 0;

// The state of the log of a fight.
struct FightLog {
  int status;           // CameraModeNew3+0x64, as the last line has it
  int action;           // GInterface+0x44
  int buttons;          // the buttons of the last step
  const char* result;   // the result of the last step
  uint64_t step_frame;  // the frame of the last step
  bool foe;             // your Creature had a foe
  uint64_t foe_frame;
  bool said_no_mode;
  int no_mode_buttons;
  int queue;            // the moves in the queue after the last frame
};
FightLog g_log = {-1, -1, 0, nullptr, 0, false, 0, false, 0, 0};
int g_event_lines = 0;
const int kMaxEventLines = 400;
int g_place_lines = 0;
const int kMaxPlaceLines = 60;
const uint64_t kPlaceFrames = 600;
// The steps with a button down, and the moves that they made, for the report.
uint64_t g_steps = 0;
uint64_t g_moves = 0;

bool AimLive() {
  return g_aim.creature != nullptr &&
         ControllersFrameCount() <= g_aim.frame + 1 &&
         !IsBadReadPtr(g_aim.creature, sizeof(void*)) &&
         *static_cast<void* const*>(g_aim.creature) == g_aim.table;
}

bool EventRoom() {
  if (g_event_lines >= kMaxEventLines) return false;
  ++g_event_lines;
  return true;
}

template <typename T>
T Read(const void* base, int offset) {
  return *reinterpret_cast<const T*>(static_cast<const uint8_t*>(base) +
                                     offset);
}

uint8_t* Game() { return *reinterpret_cast<uint8_t* const*>(kGame); }

uint8_t* PlayerAt(int index) {
  uint8_t* game = Game();
  if (game == nullptr || index < 0 || index >= kPlayerCount) return nullptr;
  return game + kGamePlayers + index * kPlayerBytes;
}

void* OwnCreature() {
  const uint8_t* game = Game();
  if (game == nullptr) return nullptr;
  const uint8_t* player = PlayerAt(game[kGameLocalPlayer]);
  return player != nullptr ? Read<void*>(player, kPlayerCreature) : nullptr;
}

// The LH3DCreature of a Creature, or null.
const uint8_t* Model(const void* creature) {
  if (creature == nullptr ||
      IsBadReadPtr(static_cast<const uint8_t*>(creature) + kCreaturePhysical,
                   sizeof(void*))) {
    return nullptr;
  }
  const uint8_t* physical = Read<uint8_t*>(creature, kCreaturePhysical);
  if (physical == nullptr ||
      IsBadReadPtr(physical + kPhysicalModel, sizeof(void*))) {
    return nullptr;
  }
  const uint8_t* model = Read<uint8_t*>(physical, kPhysicalModel);
  if (model == nullptr || IsBadReadPtr(model + kModelFoe, sizeof(void*))) {
    return nullptr;
  }
  return model;
}

const uint8_t* Foe(const uint8_t* model) {
  return model != nullptr ? Read<const uint8_t*>(model, kModelFoe) : nullptr;
}

const float* ModelPlace(const uint8_t* model) {
  return reinterpret_cast<const float*>(model + kModelPlace);
}

float ModelSize(const uint8_t* model) {
  return Read<float>(model, kModelSize);
}

bool SameBytes(uintptr_t address, const uint8_t* bytes, size_t count) {
  const void* target = reinterpret_cast<const void*>(address);
  return !IsBadReadPtr(target, count) && memcmp(target, bytes, count) == 0;
}

int IniInt(const char* path, const char* key, int value) {
  return static_cast<int>(GetPrivateProfileIntA("bwvr", key, value, path));
}

void Load() {
  char path[MAX_PATH];
  const DWORD length = GetModuleFileNameA(nullptr, path, MAX_PATH);
  char* slash =
      length > 0 && length < MAX_PATH ? strrchr(path, '\\') : nullptr;
  if (slash == nullptr) return;
  slash[1] = 0;
  if (strlen(path) + 9 >= MAX_PATH) return;
  strcat_s(path, MAX_PATH, "bwvr.ini");
  g_settings.move = IniInt(path, "fight_move", 1) != 0;
  g_settings.by_place = IniInt(path, "fight_near", 1) != 0;
  g_settings.by_aim = IniInt(path, "fight_far", 1) != 0;
  const int frame = IniInt(path, "fight_test", 0);
  g_test.frame = frame > 0 ? static_cast<uint64_t>(frame) : 0;
  g_test.script = IniInt(path, "fight_test_script", 0) != 0;
  // The script of the ogre in Land 4 makes a Creature of the kind 13.
  g_test.kind = IniInt(path, "fight_test_kind", 13);
  if (g_test.kind < 0 || g_test.kind > 16) g_test.kind = 13;
  g_test.percent = IniInt(path, "fight_test_percent", 100);
  if (g_test.percent < 10 || g_test.percent > 1000) g_test.percent = 100;
  g_test.distance = IniInt(path, "fight_test_distance", 30);
  if (g_test.distance < 5 || g_test.distance > 400) g_test.distance = 30;
}

// The first player with no Creature gets the second Creature. The function
// of the game reads the heart of the Citadel of that player, so a Citadel
// with no heart would stop the game.
bool RoomForCreature() {
  for (int i = 0; i < kPlayerCount; ++i) {
    const uint8_t* player = PlayerAt(i);
    if (player == nullptr) return false;
    // GGame::GetNextPlayer 0x005508A0 passes over a player of the kind 3,
    // but not over the first player.
    if (i > 0 && Read<int32_t>(player, kPlayerKind) == 3) continue;
    if (Read<void*>(player, kPlayerCreature) != nullptr) continue;
    const uint8_t* citadel = Read<uint8_t*>(player, kPlayerCitadel);
    return citadel == nullptr ||
           Read<void*>(citadel, kCitadelHeart) != nullptr;
  }
  return true;  // no player: the Creature has none
}

void* NearestOther(const void* creature, float* distance) {
  const uint8_t* own = Model(creature);
  void* best = nullptr;
  if (own == nullptr) return nullptr;
  const uint8_t* node = *reinterpret_cast<uint8_t* const*>(kCreatureList);
  for (int i = 0; node != nullptr && i < 64; ++i) {
    if (IsBadReadPtr(node, 8)) break;
    void* other = Read<void*>(node, 4);
    node = Read<const uint8_t*>(node, 0);
    const uint8_t* model = other != creature ? Model(other) : nullptr;
    if (model == nullptr) continue;
    const float d = fight_math::MapDistance(ModelPlace(own), ModelPlace(model));
    if (best == nullptr || d < *distance) {
      best = other;
      *distance = d;
    }
  }
  return best;
}

// The other Creature of the fight of your Creature, or null.
void* Partner() {
  const uint8_t* foe = Foe(Model(OwnCreature()));
  if (foe == nullptr) return nullptr;
  const uint8_t* node = *reinterpret_cast<uint8_t* const*>(kCreatureList);
  for (int i = 0; node != nullptr && i < 64; ++i) {
    if (IsBadReadPtr(node, 8)) return nullptr;
    void* other = Read<void*>(node, 4);
    if (Model(other) == foe) return other;
    node = Read<const uint8_t*>(node, 0);
  }
  return nullptr;
}

// The place and the radius of an arena, in units.
bool ArenaFacts(const void* arena, float place[3], float* radius) {
  if (arena == nullptr || IsBadReadPtr(arena, kArenaCreatures + 8)) {
    return false;
  }
  place[0] = Read<int32_t>(arena, kThingPlace) / kMapUnits;
  place[1] = Read<float>(arena, kThingPlace + 8);
  place[2] = Read<int32_t>(arena, kThingPlace + 4) / kMapUnits;
  *radius = Read<float>(arena, kArenaRadius);
  return true;
}

const char* const kPlayerParts[4] = {"head", "Hand", "left hand",
                                     "right hand"};

// The distance on the map from the player to a place: the nearest of the head
// and the hands. -1 when the God view does not own the picture.
int PlayerFrom(const float place[3], float* distance) {
  near_math::PlayerPoints points;
  if (!HandDirectPlayer(&points)) return -1;
  return near_math::PlayerDistance(points, place, distance);
}

// The player in a line of the log.
void PlayerText(const float place[3], char* text, size_t bytes) {
  float d = 0.0f;
  const int part = PlayerFrom(place, &d);
  if (part < 0) {
    strcpy_s(text, bytes, "The God view does not own the picture now");
    return;
  }
  const float units = HandDirectUnits();
  sprintf_s(text, bytes, "Your %s is %.1f units (%.2f m of the room) from it",
            kPlayerParts[part], d, units > 0.0f ? d / units : 0.0f);
}

// Whether the camera is so far from the fight that the mode ends or does not
// start. The place of the player stands for the camera and the arena for its
// look point, so only the limit of 6 radii counts (fight_math::InReach).
bool __fastcall h_WantToQuit(void* self, void* unused, float x, float y,
                             float z, float focus_x, float focus_y,
                             float focus_z, float scale) {
  const bool game = o_WantToQuit(self, unused, x, y, z, focus_x, focus_y,
                                 focus_z, scale);
  if (!g_settings.by_place) return game;
  float place[3], radius = 0.0f, distance = 0.0f;
  if (Read<int32_t>(self, kModeFight) == 0 ||
      !ArenaFacts(Read<void*>(self, kModeArena), place, &radius) ||
      PlayerFrom(place, &distance) < 0) {
    return game;
  }
  const bool quit =
      fight_math::LeftFight(distance, radius, scale, AimLive());
  ++g_quit_asks;
  if (quit != game) ++g_quit_other;
  // The game asks in each update, so a line comes only with a new answer.
  static int said = 0;
  static int said_answer = -1;
  const int answer = (quit ? 1 : 0) + (game ? 2 : 0) + (scale < 1.0f ? 4 : 0);
  const bool news = answer != said_answer;
  said_answer = answer;
  if (news && (quit || quit != game) && said < 40) {
    ++said;
    ModLog("fight view   : the game asks if the camera left the fight. The "
           "camera of the game gives %s, and you at %.1f units (the limit is "
           "%.1f) give %s (fight_near=1), frame %llu", game ? "yes" : "no",
           distance, fight_math::kReachRadii * radius,
           quit ? "yes" : "no", ControllersFrameCount());
  }
  return quit;
}

// fight_test_script=1: the second Creature gets the flag of a Creature that a
// script controls. It gets it at the start of the fight, because a Creature
// with the flag and no script does not go to the fight.
void TestScriptFlag(const void* arena) {
  if (!g_test.script || g_test.creature == nullptr || arena == nullptr) return;
  for (int i = 0; i < 2; ++i) {
    if (Read<void*>(arena, kArenaCreatures + 4 * i) != g_test.creature) {
      continue;
    }
    uint16_t* flags = reinterpret_cast<uint16_t*>(
        static_cast<uint8_t*>(g_test.creature) + kThingFlags);
    if ((*flags & kThingFlagScript) != 0) return;
    *flags |= kThingFlagScript;
    ModLog("fight test   : the second Creature %p has the script flag now "
           "(fight_test_script=1), frame %llu", g_test.creature,
           ControllersFrameCount());
    return;
  }
}

// The game starts the fight mode, or its camera is too far away and it does
// not start it.
void __fastcall h_StartFight(void* self, void* unused, void* arena) {
  const bool before = Read<int32_t>(self, kModeFight) != 0;
  float camera[3], focus[3];
  memcpy(camera, reinterpret_cast<const void*>(bw::tech::kCameraPos),
         sizeof(camera));
  memcpy(focus, static_cast<const uint8_t*>(self) + kModeFocus,
         sizeof(focus));
  TestScriptFlag(arena);
  o_StartFight(self, unused, arena);
  const bool now = Read<int32_t>(self, kModeFight) != 0;
  float place[3], radius = 0.0f;
  if (!ArenaFacts(arena, place, &radius)) return;
  float distance = 0.0f;
  const bool far_away = now && !before && FightMoves() &&
                        PlayerFrom(place, &distance) >= 0 &&
                        !fight_math::InReach(distance, radius);
  g_go_at = far_away ? GetTickCount64() : 0;
  if (!EventRoom()) return;
  char player[160];
  PlayerText(place, player, sizeof(player));
  bool script = false;
  for (int i = 0; i < 2; ++i) {
    const void* creature = Read<void*>(arena, kArenaCreatures + 4 * i);
    script = script || (creature != nullptr &&
                        (Read<uint16_t>(creature, kThingFlags) &
                         kThingFlagScript) != 0);
  }
  ModLog("fight view   : the game %s the fight mode%s for the arena %p at "
         "%.1f %.1f with the radius %.1f. The game camera is %.1f units from "
         "it and looks at a place %.1f units from it. The game refuses past "
         "%.1f units, and past %.1f units when that place is past %.1f. %s. A "
         "script controls %s, frame %llu", now ? "starts" : "REFUSES",
         before ? " (it was on)" : "", arena, place[0], place[2], radius,
         fight_math::MapDistance(camera, place),
         fight_math::MapDistance(focus, place), 6.0f * radius, 4.2f * radius,
         3.2f * radius, player,
         script ? "one of the Creatures, so the game starts it at each distance"
                : "none of the Creatures", ControllersFrameCount());
}

// THE STEP OF A FIGHT. It reads the pick record and the buttons, and it sends
// a move. The log says what came of a press, once for each press and once
// more when the result changes: the step runs on each frame while the button
// is down.
int __fastcall h_FightStep(void* self, void* unused) {
  uint8_t* face = static_cast<uint8_t*>(self);
  const int buttons = face[kFaceButtons] & 3;
  // The draw and the game can change the record after the mod wrote it.
  FightViewKeepRecord();
  if (buttons == 0) {
    g_log.buttons = 0;
    return o_FightStep(self, unused);
  }
  const uint64_t frame = ControllersFrameCount();
  void* own = OwnCreature();
  void* partner = Partner();
  void* object = Read<void*>(face, kFaceNextObject);
  const uint8_t* model = Model(own);
  const int queue = model != nullptr ? Read<int32_t>(model, kModelQueue) : -1;
  const bool blocked = Read<int32_t>(face, kFaceBlock) != 0;
  const int answer = o_FightStep(self, unused);
  const int queue_after =
      model != nullptr ? Read<int32_t>(model, kModelQueue) : -1;
  ++g_steps;
  const char* result = nullptr;
  if (!g_was_fight) {
    result = "nothing: the fight mode of the camera is off";
  } else if (object == nullptr) {
    result = "a move of your Creature to the land point";
    ++g_moves;
  } else if (queue_after > queue) {
    result = object == own ? "a block" : "an attack";
    ++g_moves;
  } else if (object != own && object != partner) {
    result = "nothing: the object is no Creature of this fight";
  } else if (queue >= kMaxQueue) {
    result = "nothing: the queue has 12 moves";
  } else if (blocked) {
    result = "nothing: the interface takes no move now (+0x444)";
  } else {
    result = "nothing: no ray hits the mesh of the Creature";
  }
  const bool press = buttons != g_log.buttons || frame > g_log.step_frame + 2;
  if ((press || result != g_log.result) && EventRoom()) {
    const int32_t* land = reinterpret_cast<const int32_t*>(face + kFaceNextLand);
    ModLog("fight view   : a press of the %s button in the fight on %s %p "
           "makes %s. The land point is %.1f %.1f, the queue has %d moves "
           "(%d before), the interface action is 0x%X, frame %llu",
           (buttons & 1) != 0 ? "left" : "right",
           object == nullptr   ? "the land"
           : object == own     ? "your Creature"
           : object == partner ? "the other Creature"
                               : "another object",
           object, result, land[0] / kMapUnits, land[1] / kMapUnits,
           queue_after, queue, Read<int32_t>(face, kFaceAction), frame);
  }
  g_log.buttons = buttons;
  g_log.result = result;
  g_log.step_frame = frame;
  g_log.queue = queue_after;
  return answer;
}

int GesturesOf(const void* own, int* special, int seeds[], int gestures[],
               int most);

// A test: the scripted hand gets the gestures of this fight for the word
// "trace", with the special move first (fake_controller_gestures=fight).
void GiveTestGestures() {
  int types[8], seeds[7];
  const int learned = GesturesOf(OwnCreature(), &types[0], seeds, &types[1], 7);
  if (learned >= 0) ControllersFightTraces(types, 1 + learned);
}

// The lines of a fight with no fight mode: the Creatures fight, and the game
// takes no press and no gesture for the fight.
void LogNoMode(const uint8_t* mode, uint64_t frame) {
  const bool foe = Foe(Model(OwnCreature())) != nullptr;
  if (foe != g_log.foe) {
    g_log.foe = foe;
    g_log.foe_frame = frame;
    g_log.said_no_mode = false;
    if (EventRoom()) {
      ModLog("fight view   : %s, frame %llu",
             foe ? "your Creature is in a fight"
                 : "your Creature is in no fight now", frame);
    }
    if (foe) GiveTestGestures();
  }
  if (!foe || g_was_fight) return;
  if (!g_log.said_no_mode && frame > g_log.foe_frame + 60) {
    g_log.said_no_mode = true;
    float place[3], radius = 0.0f;
    char player[160] = "Its arena is not known";
    if (ArenaFacts(Read<void*>(OwnCreature(), kCreatureArena), place,
                   &radius)) {
      PlayerText(place, player, sizeof(player));
    }
    if (EventRoom()) {
      ModLog("fight view   : your Creature fights and the fight mode is off "
             "(state %d), so no press and no gesture is a move of the fight. "
             "%s, the radius of the arena is %.1f units, frame %llu",
             Read<int32_t>(mode, kModeFightStatus), player, radius, frame);
    }
  }
  const uint8_t* face = HandDirectInterface();
  const int buttons = face != nullptr ? face[kFaceButtons] & 3 : 0;
  if (buttons != 0 && g_log.no_mode_buttons == 0 && EventRoom()) {
    ModLog("fight view   : a press of the %s button is no move of the fight: "
           "the fight mode is off. The interface action is 0x%X, frame %llu",
           (buttons & 1) != 0 ? "left" : "right",
           Read<int32_t>(face, kFaceAction), frame);
  }
  g_log.no_mode_buttons = buttons;
}

// The lines while the fight mode is on.
void LogMode(const uint8_t* mode, uint64_t frame) {
  const int status = Read<int32_t>(mode, kModeFightStatus);
  if (status != g_log.status) {
    g_log.status = status;
    if (status != 0 && EventRoom()) {
      ModLog("fight view   : the game ends the fight %s, frame %llu",
             status == 1 ? "in 3 seconds (state 1)" : "now (state 2)", frame);
    }
  }
  const uint8_t* face = HandDirectInterface();
  if (face != nullptr) {
    const int action = Read<int32_t>(face, kFaceAction);
    if (action != g_log.action) {
      g_log.action = action;
      if (EventRoom()) {
        ModLog("fight view   : the interface action is 0x%X, the hand mode is "
               "0x%X, frame %llu", action, Read<int32_t>(face, kFaceHandMode),
               frame);
      }
    }
  }
  // A drawn gesture puts its move in the queue outside of the step.
  const uint8_t* model = Model(OwnCreature());
  const int queue = model != nullptr ? Read<int32_t>(model, kModelQueue) : 0;
  if (queue > g_log.queue && EventRoom()) {
    ModLog("fight view   : the queue got a move outside of a press on a "
           "Creature (a gesture, a move to the land, or the Creature by "
           "itself). It has %d moves, frame %llu", queue, frame);
  }
  g_log.queue = queue;
  if ((frame - g_fight_frame) % kPlaceFrames == kPlaceFrames - 1 &&
      g_place_lines < kMaxPlaceLines) {
    ++g_place_lines;
    float place[3], radius = 0.0f;
    if (ArenaFacts(Read<void*>(mode, kModeArena), place, &radius)) {
      char player[160];
      PlayerText(place, player, sizeof(player));
      ModLog("fight view   : the fight goes on. %s, and the game camera is "
             "%.1f units from it, frame %llu", player,
             fight_math::MapDistance(reinterpret_cast<const float*>(
                                         bw::tech::kCameraPos), place),
             frame);
    }
  }
}

// THE SECOND START (fight_near=1). The game starts the fight mode of a fight
// that goes on when its camera and its look point are in the arena for one
// second. The player stands for both, within the reach that also keeps the
// mode on while a press of the left button lasts. A fight that the game ended
// by itself does not start again.
void StartNear(uint8_t* mode) {
  const void* own = OwnCreature();
  const uint8_t* foe = Foe(Model(own));
  const void* arena = foe != nullptr ? Read<void*>(own, kCreatureArena)
                                     : nullptr;
  if (foe == nullptr) g_ended_arena = nullptr;
  if (Read<int32_t>(mode, kModeFight) != 0) {
    if (Read<int32_t>(mode, kModeFightStatus) == 1) {
      g_ended_arena = Read<void*>(mode, kModeArena);
    }
    g_near_since = 0;
    return;
  }
  float place[3], radius = 0.0f, distance = 0.0f;
  if (!g_settings.by_place || o_StartFight == nullptr || arena == nullptr ||
      arena == g_ended_arena || Read<int32_t>(mode, kModeInputOff) != 0 ||
      !ArenaFacts(arena, place, &radius) ||
      Read<void*>(arena, kArenaCreatures) == nullptr ||
      Read<void*>(arena, kArenaCreatures + 4) == nullptr ||
      PlayerFrom(place, &distance) < 0 ||
      !fight_math::InReach(distance, radius, fight_math::kPressScale)) {
    g_near_since = 0;
    return;
  }
  const ULONGLONG now = GetTickCount64();
  if (g_near_since == 0) g_near_since = now;
  if (now - g_near_since < kNearStartMs) return;
  g_near_since = now;
  if (EventRoom()) {
    ModLog("fight view   : you are near a fight with no fight mode for 1 s, "
           "%.1f units from its arena, so the mod asks the game to start the "
           "mode (fight_near=1), frame %llu", distance,
           ControllersFrameCount());
  }
  h_StartFight(mode, nullptr, const_cast<void*>(arena));
}

bool Hook(uintptr_t address, const uint8_t* bytes, size_t count,
          void* replacement, void** original, const char* name) {
  void* target = reinterpret_cast<void*>(address);
  if (!SameBytes(address, bytes, count)) {
    ModLog("hooks        : %s at 0x%08X does not have the bytes of the "
           "disassembly, so it has no hook", name,
           static_cast<unsigned>(address));
    return false;
  }
  MH_STATUS status = MH_CreateHook(target, replacement, original);
  if (status == MH_OK) status = MH_EnableHook(target);
  ModLog("hooks        : %s at 0x%08X %s", name,
         static_cast<unsigned>(address), status == MH_OK ? "ok" : "FAILED");
  return status == MH_OK;
}

void TestStop(const char* why, uint64_t frame) {
  ModLog("fight test   : %s, so the test makes no fight, frame %llu", why,
         frame);
  g_test.stage = 3;
}

// The test makes its Creature and gives the order. It runs before the update
// of the camera mode, so between two turns of the game.
void TestStep(uint64_t frame) {
  if (g_test.frame == 0 || g_test.stage >= 3) return;
  void* own = OwnCreature();
  const uint8_t* model = Model(own);
  if (g_test.stage == 0) {
    if (ControllersTestFrame(g_test.frame, frame) != g_test.frame) return;
    if (model == nullptr) {
      TestStop("the player has no Creature", frame);
      return;
    }
    if (Foe(model) != nullptr) {
      TestStop("your Creature is in a fight", frame);
      return;
    }
    if (!SameBytes(kCreateRelative, kCreateRelativeBytes,
                   sizeof(kCreateRelativeBytes)) ||
        !SameBytes(kMakeFight, kMakeFightBytes, sizeof(kMakeFightBytes))) {
      TestStop("a function of the game does not have the bytes of the "
               "disassembly", frame);
      return;
    }
    if (!RoomForCreature()) {
      TestStop("the player that gets the second Creature has a Citadel with "
               "no heart", frame);
      return;
    }
    // At the side of your Creature, across the line from the camera of the
    // game, so both are in the view.
    const float* camera =
        reinterpret_cast<const float*>(bw::tech::kCameraPos);
    float across[2];
    fight_math::Across(camera, ModelPlace(model), across);
    struct {
      int32_t x, z;
      float altitude;
    } place;
    const int32_t* from = reinterpret_cast<const int32_t*>(
        static_cast<const uint8_t*>(own) + kThingPlace);
    place.x = from[0] + static_cast<int32_t>(across[0] * g_test.distance *
                                             kMapUnits);
    place.z = from[1] + static_cast<int32_t>(across[1] * g_test.distance *
                                             kMapUnits);
    place.altitude = 0.0f;
    g_test.creature = reinterpret_cast<CreateRelativeFn>(kCreateRelative)(
        own, g_test.percent / 100.0f, &place, g_test.kind);
    const uint8_t* second = Model(g_test.creature);
    if (second == nullptr) {
      TestStop("the game made no second Creature", frame);
      return;
    }
    ModLog("fight test   : the game made a second Creature %p of the kind %d "
           "at %.1f %.1f, %d units from your Creature %p at %.1f %.1f. The "
           "sizes are %.3f and %.3f (fight_test_script=%d), frame %llu",
           g_test.creature, g_test.kind, place.x / kMapUnits,
           place.z / kMapUnits, g_test.distance, own, from[0] / kMapUnits,
           from[1] / kMapUnits, ModelSize(second), ModelSize(model),
           g_test.script ? 1 : 0, frame);
    g_test.stage = 1;
    g_test.at = frame;
    return;
  }
  if (g_test.stage == 1) {
    if (frame < g_test.at + kTestWait) return;
    if (model == nullptr || Foe(model) != nullptr) {
      TestStop("your Creature cannot start a fight now", frame);
      return;
    }
    float distance = 0.0f;
    void* other = NearestOther(own, &distance);
    if (other == nullptr) {
      TestStop("there is no second Creature now", frame);
      return;
    }
    reinterpret_cast<MakeFightFn>(kMakeFight)(own, nullptr);
    ModLog("fight test   : the game gives your Creature the order to fight "
           "the nearest Creature %p%s, %.1f units away, frame %llu", other,
           other == g_test.creature ? "" : " (not the Creature of the test)",
           distance, frame);
    g_test.stage = 2;
    g_test.at = frame;
    return;
  }
  // The order went: one line when the Creatures fight, and one line each 600
  // frames until then.
  if (model != nullptr && Foe(model) != nullptr) {
    ModLog("fight test   : your Creature is in the fight, %llu frames after "
           "the order, frame %llu", frame - g_test.at, frame);
    g_test.stage = 3;
    return;
  }
  if (g_test.waits < 4 && frame >= g_test.at + 600ull * (g_test.waits + 1)) {
    ++g_test.waits;
    float distance = 0.0f;
    const void* other = NearestOther(own, &distance);
    ModLog("fight test   : your Creature is not in a fight %llu frames after "
           "the order. The nearest Creature %p is %.1f units away, frame %llu",
           frame - g_test.at, other, distance, frame);
  }
}

}  // namespace

// Around each update of the player's camera mode (comfort_camera.cpp).
void FightViewBeforeUpdate(uint8_t* mode) {
  TestStep(ControllersFrameCount());
  StartNear(mode);
}

void FightViewAfterUpdate(uint8_t* mode) {
  const bool fight = Read<int32_t>(mode, kModeFight) != 0;
  const uint64_t frame = ControllersFrameCount();
  if (fight != g_was_fight) {
    g_was_fight = fight;
    if (fight) {
      g_fight_frame = frame;
      g_log.status = 0;
      g_log.action = -1;
      g_log.queue = 0;
      float place[3] = {0.0f, 0.0f, 0.0f}, radius = 0.0f;
      const void* arena = Read<void*>(mode, kModeArena);
      char player[160] = "";
      if (ArenaFacts(arena, place, &radius)) {
        PlayerText(place, player, sizeof(player));
      }
      ModLog("fight view   : the fight mode is on, the arena is %p at %.1f "
             "%.1f with the radius %.1f. %s, and the game camera is %.1f units "
             "from it, frame %llu", arena, place[0], place[2], radius, player,
             fight_math::MapDistance(reinterpret_cast<const float*>(
                                         bw::tech::kCameraPos), place),
             frame);
    } else {
      ModLog("fight view   : the fight mode is off after %llu frames, frame "
             "%llu", frame - g_fight_frame, frame);
    }
  }
  if (fight) LogMode(mode, frame);
  LogNoMode(mode, frame);
}

// After the first eye pass of a frame (HandDirectPassDone): the fighter that
// the aim selects.
void FightViewSelect() {
  void* before = AimLive() ? g_aim.creature : nullptr;
  g_aim.creature = nullptr;
  const char* why = "";
  AimTarget t = {};
  float eye[3];
  void* fighters[2] = {OwnCreature(), Partner()};
  void* near_object = nullptr;
  float near_at[3];
  const bool ready =
      FightTakesPress() && fighters[0] != nullptr && fighters[1] != nullptr &&
      !SpellBookOnFightPage() && ControllersAimAllowed(&why) &&
      HandDirectHandEmpty() &&
      !FarGrabLocked() &&
      HandDirectRealPoint(t.hand) &&
      ControllersFarRay(t.origin, t.direction, &t.units, eye);
  const bool at_hand = ready && HandDirectNearObject(&near_object, near_at) &&
                       (near_object == fighters[0] ||
                        near_object == fighters[1]);
  int pick = -1;
  fight_math::BodyAim aim[2] = {};
  controller_math::Capsule body[2] = {};
  if (ready && !at_hand) {
    bool have[2];
    int current = -1;
    for (int i = 0; i < 2; ++i) {
      have[i] = HandDirectCreatureBody(fighters[i], &body[i]) &&
                fight_math::AimAtBody(t.origin, t.direction, body[i].base,
                                      body[i].height, body[i].radius, &aim[i]);
      if (fighters[i] == before) current = i;
    }
    pick = fight_math::PickFighter(have, aim, current);
    if (pick >= 0) {
      const float middle[3] = {body[pick].base[0],
                               body[pick].base[1] + 0.5f * body[pick].height,
                               body[pick].base[2]};
      // A hill between the head and the Creature hides it.
      if (!HandDirectSeenFrom(eye, t.units, middle, body[pick].height)) {
        pick = -1;
      }
    }
  }
  if (pick >= 0) {
    t.creature = fighters[pick];
    t.table = *static_cast<void**>(t.creature);
    t.frame = ControllersFrameCount();
    t.mine = pick == 0;
    t.body = body[pick];
    for (int i = 0; i < 3; ++i) t.nearest[i] = aim[pick].nearest[i];
    g_aim = t;
  }
  if (g_aim.creature == before || g_aim_lines >= kMaxAimLines) return;
  ++g_aim_lines;
  if (g_aim.creature == nullptr) {
    ModLog("fight aim    : the aim is on no fighter%s%s, frame %llu",
           at_hand ? ": a fighter is at the Hand" : why[0] != 0 ? ": " : "",
           at_hand ? "" : why, ControllersFrameCount());
    return;
  }
  const float d = fight_math::MapDistance(g_aim.hand, g_aim.body.base);
  ModLog("fight aim    : the aim is on %s %p, %.2f m of the room from the "
         "Hand's point, at %.0f%% of its height. A press is %s (fight_far=1), "
         "frame %llu", g_aim.mine ? "your Creature" : "the other Creature",
         g_aim.creature, g_aim.units > 0.0f ? d / g_aim.units : 0.0f,
         100.0f * fight_math::BodyLevel(g_aim.body.base, g_aim.body.height,
                                        g_aim.nearest),
         g_aim.mine ? "a block" : "an attack", g_aim.frame);
}

// True while the aim has a fighter. Then the pick record holds it.
bool FightViewKeepRecord() {
  if (!AimLive()) return false;
  const uint8_t* face = HandDirectInterface();
  if (face == nullptr) return false;
  if (Read<void*>(face, kFaceNextObject) != g_aim.creature) {
    HandDirectRecordTarget(g_aim.creature, g_aim.nearest);
  }
  return true;
}

bool FightViewHasTarget() { return AimLive(); }

bool FightModeOn() { return g_was_fight; }

bool FightTakesPress() { return g_was_fight && g_settings.by_aim; }

// The rays of a press on the target of the aim, for FightMeshRay.
int FightViewRays(const void* object,
                  float origins[fight_math::kPressRays][3],
                  float directions[fight_math::kPressRays][3]) {
  if (!AimLive() || object != g_aim.creature) return 0;
  return fight_math::PressRays(g_aim.origin, g_aim.direction, g_aim.body.base,
                               g_aim.body.height, g_aim.body.radius,
                               g_aim.nearest, origins, directions);
}

// The result of these rays: the number of the ray that hit, or -1.
void FightViewRayResult(int hit) {
  static uint64_t said_frame = 0;
  static int said_hit = -2;
  const uint64_t frame = ControllersFrameCount();
  if (hit >= 0) {
    ++g_ray_hits;
  } else {
    ++g_ray_misses;
  }
  if ((frame > said_frame + 1 || hit != said_hit) &&
      g_aim_lines < kMaxAimLines) {
    ++g_aim_lines;
    const float d = fight_math::MapDistance(g_aim.hand, g_aim.body.base);
    char ray[96];
    if (hit < 0) {
      strcpy_s(ray, "no ray of the aim hits its mesh");
    } else {
      sprintf_s(ray, "%s its mesh (ray %d of %d)",
                hit == 0 ? "the ray of the aim hits"
                         : "a ray beside the aim hits",
                hit + 1, fight_math::kPressRays);
    }
    ModLog("fight aim    : a press on %s %p from %.2f m of the room: %s, "
           "frame %llu",
           g_aim.mine ? "your Creature (a block)"
                      : "the other Creature (an attack)",
           g_aim.creature, g_aim.units > 0.0f ? d / g_aim.units : 0.0f, ray,
           frame);
  }
  said_frame = frame;
  said_hit = hit;
}

// The halo of the target (hand_glow.cpp), as for a far target of the grip.
bool FightViewHalo(FarDraw* out) {
  memset(out, 0, sizeof(*out));
  if (!AimLive()) return false;
  out->active = true;
  out->valid = true;
  for (int i = 0; i < 3; ++i) {
    out->object[i] = g_aim.body.base[i];
    out->hand[i] = g_aim.hand[i];
  }
  out->radius = 0.5f * g_aim.body.height;
  out->units_per_meter = g_aim.units;
  out->target = g_aim.creature;
  return true;
}

namespace {

// The gestures of a fight of this Creature: see FightViewGestures.
int GesturesOf(const void* own, int* special, int seeds[], int gestures[],
               int most) {
  static const bool known =
      SameBytes(kKnowsAction, kKnowsActionBytes, sizeof(kKnowsActionBytes));
  *special = 0;
  if (own == nullptr || Model(own) == nullptr) return -1;
  *special = *reinterpret_cast<const int32_t*>(kSpecialGesture);
  uint8_t* mind = Read<uint8_t*>(own, kCreatureMind);
  if (!known || mind == nullptr || IsBadReadPtr(mind + kMindKnows, 0x20)) {
    return 0;
  }
  int count = 0;
  for (int seed = 0; seed < kSeedTypes && count < most; ++seed) {
    const uint8_t* info = reinterpret_cast<const uint8_t*>(
        kSeedInfoTable + seed * kSeedInfoSize);
    const int gesture = Read<int32_t>(info, kInfoGesture);
    if (Read<int32_t>(info, kInfoFight) == 0 || gesture <= 0 ||
        gesture == *special) {
      continue;
    }
    // The game takes the first miracle with the gesture.
    bool seen = false;
    for (int i = 0; i < count; ++i) seen = seen || gestures[i] == gesture;
    if (seen || reinterpret_cast<KnowsActionFn>(kKnowsAction)(
                    mind + kMindKnows, nullptr, 1,
                    Read<int32_t>(info, kInfoMagic)) == 0) {
      continue;
    }
    seeds[count] = seed;
    gestures[count++] = gesture;
  }
  return count;
}

}  // namespace

int FightViewGestures(int* special, int seeds[], int gestures[], int most) {
  return GesturesOf(g_was_fight ? OwnCreature() : nullptr, special, seeds,
                    gestures, most);
}

bool FightViewOwnFight(bool* full) {
  *full = false;
  if (!g_was_fight) return false;
  const void* own = OwnCreature();
  const uint8_t* model = Model(own);
  const uint8_t* mind =
      model != nullptr ? Read<const uint8_t*>(own, kCreatureMind) : nullptr;
  if (mind == nullptr || IsBadReadPtr(mind + kMindFoe, sizeof(void*)) ||
      Model(Read<void*>(mind, kMindFoe)) == nullptr) {
    return false;
  }
  *full = Read<int32_t>(model, kModelQueue) >= kMaxQueue;
  return true;
}

bool FightViewLineFree() {
  static const bool known =
      SameBytes(kBodyPlace, kBodyPlaceBytes, sizeof(kBodyPlaceBytes)) &&
      SameBytes(kMeshRayCall, kMeshRayCallBytes, sizeof(kMeshRayCallBytes));
  bool full = false;
  // With other code there is no answer here, and the game makes the test.
  if (!known) return true;
  if (!FightViewOwnFight(&full)) return false;
  const void* own = OwnCreature();
  const uint8_t* foe =
      Model(Read<void*>(Read<const uint8_t*>(own, kCreatureMind), kMindFoe));
  const int detail = Read<int32_t>(foe, kModelDetail);
  if (detail < 0 || detail > 7) return true;
  const BodyPlaceFn body = reinterpret_cast<BodyPlaceFn>(kBodyPlace);
  float from[3], direction[3];
  // The place is in a buffer of the game, so each one is copied.
  const float* at = body(Model(own), nullptr);
  for (int i = 0; i < 3; ++i) from[i] = at[i];
  at = body(foe, nullptr);
  for (int i = 0; i < 3; ++i) direction[i] = at[i] - from[i];
  uint8_t result[0x40] = {};
  return reinterpret_cast<MeshRayFn>(kMeshRay)(
             result, nullptr, Read<void*>(foe, kModelMeshes + 4 * detail),
             Read<void*>(foe, kModelBones), from, direction, 0, 0, 0, 0) != 0;
}

// One line in each report window with a press in a fight.
void FightViewReport() {
  if (g_ray_hits != 0 || g_ray_misses != 0) {
    ModLog("fight aim    : %llu presses from a distance hit the mesh and %llu "
           "did not (fight_far=1), this window", g_ray_hits, g_ray_misses);
    g_ray_hits = g_ray_misses = 0;
  }
  if (g_quit_asks != 0) {
    ModLog("fight view   : %llu times the game asked if the camera left the "
           "fight, and you stood for the camera. %llu times the camera of the "
           "game gives another answer (fight_near=1), this window",
           g_quit_asks, g_quit_other);
    g_quit_asks = g_quit_other = 0;
  }
  if (g_steps == 0) return;
  ModLog("fight view   : %llu interface steps with a button down in a fight, "
         "%llu of them made a move, this window", g_steps, g_moves);
  g_steps = g_moves = 0;
}

// comfort_camera.cpp and teleport.cpp: whether the God view is the player's in
// a fight.
bool FightMoves() { return g_settings.move && TabletopGodOwnsView(); }

// True once, when a fight started out of reach and its camera is at rest.
bool FightViewGoNow() {
  if (g_go_at == 0 || GetTickCount64() - g_go_at < kGoMs) return false;
  g_go_at = 0;
  return true;
}

// For the debug page.
int FightMoveValue() { return g_settings.move ? 1 : 0; }

void FightMoveChange(const char* by) {
  g_settings.move = !g_settings.move;
  ControllersGesturePulse(0.5f, g_settings.move ? 0.24f : 0.08f);
  ModLog("test key     : %s: fight_move is %d now, frame %llu. %s", by,
         g_settings.move ? 1 : 0, ControllersFrameCount(),
         g_settings.move
             ? "In a fight you walk, zoom, turn, teleport and hold the world"
             : "In a fight the view is at the camera of the game");
}

int FightFarValue() { return g_settings.by_aim ? 1 : 0; }

void FightFarChange(const char* by) {
  g_settings.by_aim = !g_settings.by_aim;
  ControllersGesturePulse(0.5f, g_settings.by_aim ? 0.24f : 0.08f);
  ModLog("test key     : %s: fight_far is %d now, frame %llu. %s", by,
         g_settings.by_aim ? 1 : 0, ControllersFrameCount(),
         g_settings.by_aim
             ? "In a fight you aim at a Creature from a distance"
             : "In a fight a press acts on a Creature at the Hand only");
}

int FightNearValue() { return g_settings.by_place ? 1 : 0; }

void FightNearChange(const char* by) {
  g_settings.by_place = !g_settings.by_place;
  ControllersGesturePulse(0.5f, g_settings.by_place ? 0.24f : 0.08f);
  ModLog("test key     : %s: fight_near is %d now, frame %llu. %s", by,
         g_settings.by_place ? 1 : 0, ControllersFrameCount(),
         g_settings.by_place
             ? "The fight mode follows your distance from the fight"
             : "The fight mode follows the distance of the game camera");
}

// The words "aimfoe" and "aimmine" of the scripted controller: a point at 60
// percent of the height of the body. Before the fight the other Creature is
// the Creature of the test.
bool FightViewTestPoint(bool foe, float out[3]) {
  void* creature = OwnCreature();
  if (foe) {
    creature = Partner();
    if (creature == nullptr && g_test.stage < 3) creature = g_test.creature;
  }
  controller_math::Capsule body;
  if (creature == nullptr || !HandDirectCreatureBody(creature, &body)) {
    return false;
  }
  for (int i = 0; i < 3; ++i) out[i] = body.base[i];
  out[1] += 0.6f * body.height;
  return true;
}

// From mod_main.cpp, after ComfortCameraInstall.
void FightViewInstall() {
  Load();
  ModLog("fight view   : fight_move=%d. %s", g_settings.move ? 1 : 0,
         g_settings.move
             ? "In a fight of Creatures the player moves the God view, and the "
               "game camera stays with the fight"
             : "A fight of Creatures holds the view at the game camera");
  Hook(kStartFight, kStartFightBytes, sizeof(kStartFightBytes),
       reinterpret_cast<void*>(&h_StartFight),
       reinterpret_cast<void**>(&o_StartFight), "CameraModeNew3::StartFight");
  ModLog("fight view   : fight_near=%d. %s", g_settings.by_place ? 1 : 0,
         g_settings.by_place
             ? "The fight mode starts and ends by the distance of the player"
             : "The fight mode starts and ends by the distance of the game "
               "camera");
  ModLog("fight view   : fight_far=%d. %s", g_settings.by_aim ? 1 : 0,
         g_settings.by_aim
             ? "In a fight the grip and the trigger act on the Creature that "
               "the hand aims at"
             : "In a fight a press acts on a Creature at the Hand only");
  Hook(kWantToQuit, kWantToQuitBytes, sizeof(kWantToQuitBytes),
       reinterpret_cast<void*>(&h_WantToQuit),
       reinterpret_cast<void**>(&o_WantToQuit),
       "CameraModeNew3::WantToQuitFight");
  Hook(kFightStep, kFightStepBytes, sizeof(kFightStepBytes),
       reinterpret_cast<void*>(&h_FightStep),
       reinterpret_cast<void**>(&o_FightStep), "the step of a fight");
  if (g_test.frame != 0) {
    ModLog("fight test   : test key fight_test=%llu: a second Creature at that "
           "frame and a fight %llu frames later (fight_test_script=%d, "
           "fight_test_kind=%d, fight_test_percent=%d, "
           "fight_test_distance=%d)", g_test.frame, kTestWait,
           g_test.script ? 1 : 0, g_test.kind, g_test.percent,
           g_test.distance);
  }
}
