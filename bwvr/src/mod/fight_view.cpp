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

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <math.h>
#include <stdint.h>
#include <string.h>

#include "../common/bw_addresses.h"
#include "MinHook.h"
#include "controller_math.h"
#include "fight_math.h"

extern void ModLog(const char* format, ...);
// hand_direct.cpp: the capsule of a Creature.
bool HandDirectCreatureBody(void* creature, controller_math::Capsule* body);
uint64_t ControllersFrameCount();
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

bool g_was_fight = false;
uint64_t g_fight_frame = 0;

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
    uint16_t* flags = reinterpret_cast<uint16_t*>(
        static_cast<uint8_t*>(g_test.creature) + kThingFlags);
    if (g_test.script) *flags |= kThingFlagScript;
    ModLog("fight test   : the game made a second Creature %p of the kind %d "
           "at %.1f %.1f, %d units from your Creature %p at %.1f %.1f. The "
           "sizes are %.3f and %.3f, and the script flag of the second "
           "Creature is %s (fight_test_script=%d), frame %llu",
           g_test.creature, g_test.kind, place.x / kMapUnits,
           place.z / kMapUnits, g_test.distance, own, from[0] / kMapUnits,
           from[1] / kMapUnits, ModelSize(second), ModelSize(model),
           (*flags & kThingFlagScript) != 0 ? "on" : "off",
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
  (void)mode;
  TestStep(ControllersFrameCount());
}

void FightViewAfterUpdate(uint8_t* mode) {
  const bool fight = Read<int32_t>(mode, kModeFight) != 0;
  if (fight == g_was_fight) return;
  g_was_fight = fight;
  const uint64_t frame = ControllersFrameCount();
  if (fight) {
    g_fight_frame = frame;
    ModLog("fight view   : the fight mode is on, the arena is %p, frame %llu",
           Read<void*>(mode, kModeArena), frame);
  } else {
    ModLog("fight view   : the fight mode is off after %llu frames, frame "
           "%llu", frame - g_fight_frame, frame);
  }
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
  if (g_test.frame != 0) {
    ModLog("fight test   : test key fight_test=%llu: a second Creature at that "
           "frame and a fight %llu frames later (fight_test_script=%d, "
           "fight_test_kind=%d, fight_test_percent=%d, "
           "fight_test_distance=%d)", g_test.frame, kTestWait,
           g_test.script ? 1 : 0, g_test.kind, g_test.percent,
           g_test.distance);
  }
}
