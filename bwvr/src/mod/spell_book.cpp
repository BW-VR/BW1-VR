// The spell book. See spell_book.h and docs/miracles.md, "The spell book".
//
// WHY. In the plain game the player asks for a miracle at a Worship Site
// with a chain of two gestures, or with a tap on its icon. In the headset
// the gestures are hard to learn. The book shows the miracles that the
// player can ask for now over the hand that does not point, and the pointing
// hand takes one with the grip.
//
// THE GAME'S WAY. The list is the game's own. Each Worship Site of the player
// (GPlayer+0xA48, the Citadel, and its 6 sites at +0x34) has a miracle icon
// for each miracle of its towns. An item of the book is a miracle with an
// icon whose magic type is on (vtable slot 0xD4 of the icon). The game's
// test for a request (fn_0064BEC0, thiscall on the GPlayer with the
// GInterfaceStatus and the seed type) says whether the player can ask for it
// now: the Hand is free, the icon does not charge, and the site has prayer
// power. The take sends the request that the end of a chain of gestures
// sends (fn_005CFAE0): packet 0x25 with the seed type (fn_00550C20 on the
// GGame). The handler of the packet (fn_005DABA0) makes the test again and
// lets the best icon charge (fn_0064BDB0). So the game takes the prayer
// power and puts the Miracle in the Hand, as it does for the gestures.
//
// THE DEBUG SWITCH "All miracles" (debug_all_miracles=1, for tests). Each
// town of the player knows each miracle of the game (Town::AddMagicTypesHeld,
// the function of the setup of a land and of a reward), and its Worship Site
// gets the icons (WorshipSite::AddTownSpells). Each Worship Site of the
// player has no limit of prayer power: the flag of the site at +0x108, which
// WorshipSite::GetTotalChantsAvailable reads as 1,000,000 chants. A save of
// the game keeps the miracles that the towns know and the flag of the sites.
// The switch at 0 puts the flags back. The miracles stay.
//
// THE BOOK OF ALL MIRACLES (debug_all_book=1, a test). A Worship Site has at
// most 6 icons, and packet 0x25 asks only for a miracle with an icon
// (fn_005DABA0 tests GPlayer::ValidForRequestSpell, then
// GPlayer::RequestSpell charges the best icon). With the switch, the book
// shows each seed type that the game has on (GSpellSeedInfo+0x17C) and each
// of its power levels (the magic types at +0x124): 23 miracles and 11
// levels, on pages of 6 (spell_book_math::PagesOf) with the cells "Back" and
// "Next". It needs no Worship Site and no miracle that the town knows, and
// the switch changes nothing of the town. Each take calls
// OneOffSpellSeed::CreateSpellIntoHand (0x0072A730) with the seed type and
// the level, also for a miracle with an icon: the function of the script
// command that makes a one-off spell in the Hand
// (SCRIPT_OBJECT_TYPE_ONE_SHOT_SPELL_IN_HAND), and of the tap of a one-off
// seed. It needs only a free Hand, and no prayer power and no influence: it
// makes the SpellSeed with a full store of chants and puts it in the Hand.
// So a take works the same each time. A take while a miracle is in the Hand
// first takes that miracle out with the game's own drop (MiracleBookCancel),
// and the new one comes when the Hand is free. The seed takes the icon of a
// site when one fits (GPlayer::FindBestSpellIconForSpellSeed), as each
// one-off seed of the game does, so a cancel gives its chants to that site.
//
// THE PICTURE shares the quad layer of the ring (kCardRing): the book does
// not open while the ring shows, and the ring closes the book. A hand in
// front of the page shows in front of it (hand_cut.cpp, card_hand_front=1).
//
// THE POINT OF THE PICK (spell_book_point=1). The grip point of the pointing
// hand picks an item, along the normal of the page. So the page shows a
// mark at the foot of that point while the hand is near the page, and the
// glow at the Hand's point (hand_glow.cpp) does not show while the book is
// open: a grip on the page takes from the book, not from the world.
//
// THE ORBS (spell_book_orbs=1). Each cell shows the orb of the game: the
// glass ball with the miracle in it, as on the land and in the Hand. The game
// draws it in its own picture of each eye (book_bubble.cpp) at the middle of
// the bubble of the cell, on the plane of the book. The page has a hole
// there, so the orb shows through it. The orb of a miracle that the game
// refuses now is behind a veil of the page. The words of the book fit their
// boxes (text_fit.h): a smaller font, then more lines, and no ellipsis.
//
// THE PULL (spell_book_pull_cm). The grip on an item does not take the
// miracle at once. The bubble of the item comes out of the book on an
// elastic band, on a quad of its own (kCardBubble), and its cell shows an
// empty socket. Both hands buzz, more as the hand goes farther. At the pull
// length the bubble snaps into the hand and the book sends the request. A
// grip that opens before that puts the miracle back: the bubble springs back
// to its cell. So the player can let go of a wrong miracle with no cost.
//
// THE BOOK OF A FIGHT (spell_book_fight=1). In a fight of Creatures the game
// asks for no miracle of a Worship Site. It asks for the gestures of the
// moves: the special move of your Creature, and the miracles that it knows
// (fn_005CFDE0). So while the fight mode is on, the book has these moves, from
// the same list as the sheet over the palm (FightViewGestures). One press of
// the grip or of the trigger on a move sends it, with no pull: the press gives
// the game one match of the gesture of the move (GestureAirForce), and the
// game puts the move in the queue and sends its own packet. The book closes at
// the press, because the hand must aim at a Creature again. When the game does
// not take the move, the card says why. Each press on the page stays with the
// book until it opens, also between two moves, because in a fight each press
// that the game gets is an attack, a block or a walk. The book closes when a
// fight starts or ends, so its list never changes under the hand.
//
// THE KEYS of bwvr.ini:
//
//   spell_book=1             0: the first face button of the hand that does
//                            not point has no job
//   spell_book_b=1           a tap of B (the second face button of the
//                            pointing hand) opens and closes the book while
//                            no miracle is in the Hand. 0: B does not
//   spell_book_palm=0        1: the book also opens when the palm of the
//                            other hand turns up and stays up for 0.4 s, and
//                            closes when that palm turns down. 0: the palm
//                            shows the sheet of the gestures
//                            (gesture_sheet.cpp)
//   spell_book_fight=1       in a fight of Creatures the book has the moves
//                            of the fight, and one press sends a move. 0: the
//                            book has the miracles of the Worship Sites in a
//                            fight too
//   spell_book_pull_cm=20    the pull that takes a miracle out of the book,
//                            in cm of hand motion, 3 to 30. 0: the grip
//                            takes the miracle at once
//   debug_all_miracles=0     1: each Worship Site of the player has every
//                            miracle of the game, with no limit of prayer
//                            power. For tests
//   debug_all_book=0         1: the book shows each miracle and power level
//                            of the game on pages of 6, and each take puts
//                            the miracle in the Hand with the function of
//                            the script. For tests. 0: the book shows the
//                            icons of the Worship Sites
//   spell_book_test_items    a test key: for each word "book" of the
//                            scripted controller in turn, the cell that the
//                            hand steps to, for example "8 3"
//   spell_book_orbs=1       each cell shows the orb of the game. 0: a flat
//                            picture with the two gestures of the miracle
//   spell_book_point=1       the mark of the point of the pick on the page,
//                            and no glow at the Hand's point while the book
//                            is open. 0: no mark, and the glow as always
//   spell_book_test_depths   a test key: for each word "book" of the
//                            scripted controller in turn, the distance of
//                            the hand in front of the page in cm, for
//                            example "0 5 -2.5" (below 0 behind the page),
//                            16 values at most
//   spell_book_test_save=0   a test key: the mod saves the first N pictures
//                            of the book as bwvr-book-NNNNN.bmp
//   hint_card_style=1        1: the book is a page of parchment with dark
//                            ink, as the hint cards (card_scroll.h). 0: the
//                            dark panel with white letters
//   spell_book_look=1        with hint_card_style=1: the book is a scroll
//                            with sockets and the wax seals of the ring
//                            (see "the scroll" below). 0: the flat page

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>

#include "../vr/xr_screen.h"
#include "audio.h"
#include "book_bubble.h"
#include "card_scroll.h"
#include "controller_hints.h"
#include "controllers.h"
#include "cutscene_window.h"
#include "debug_menu.h"
#include "fight_math.h"
#include "fight_view.h"
#include "gesture_panel.h"
#include "gesture_panel_math.h"
#include "haptics.h"
#include "miracle_math.h"
#include "radial_menu.h"
#include "spell_book.h"
#include "spell_book_math.h"
#include "temple.h"
#include "text_fit.h"
#include "hand_cut.h"
#include "hand_cut_math.h"
#include "ring_icon_math.h"

extern void ModLog(const char* format, ...);

uint64_t ControllersFrameCount();
void ControllersGrabPulse(int hands, float amplitude, float seconds);
bool ControllersCardPose(int which, float grip_position[3],
                         float grip_orientation[4], float head[3], bool* left);
void EyeCaptureSaveUi(const char* name, uint64_t frame, int style,
                      const void* pixels, int pitch, uint32_t width,
                      uint32_t height);

// A Creature miracle: its chain starts with the inverse spiral.
bool IsCreatureType(int type);
// miracle.cpp: the game's own drop of the miracle in the Hand, before the
// next interface step, as the button B does it.
void MiracleBookCancel();
// gesture_air.cpp: one match of a gesture for the step of a fight, with no
// drawing (fight_math::Force).
bool GestureAirForce(int type, const char* why);
bool GestureAirCanForce();
const fight_math::Force& GestureAirForceNow();
// hint_card.cpp: the check of a line of a hint card (text_fit_test=1).
void HintCardCheckLine(const wchar_t* text);

namespace {

using namespace spell_book_math;

// --- the game --------------------------------------------------------------------

const uintptr_t kGame = 0x00D0195C;
// GGame::MyInterface, thiscall, no arguments: the GInterface of this player.
const uintptr_t kMyInterface = 0x00555850;
const int kGameInTemple = 0x205A28;       // 1 while the player is in the Temple
const int kGameHelp = 0x25005C;           // the HelpSystem
const int kHelpCinemaA = 0x45E8;          // both not 0 while a cut scene plays
const int kHelpCinemaB = 0x45EC;
const int kGameGestureList = 0x250064;    // GestureSystemDataList*
// GInterface.
const int kFaceGetPlayer = 0x1C;          // a vtable slot, thiscall
const int kFaceStatus = 0x39C;            // the local GInterfaceStatus
const int kFaceHand = 0x3A0;              // the CHand
// GInterfaceStatus: the seed type of the last miracle (fn_005DCA40), the one
// that the gesture "again" asks for.
const int kStatusLast = 0x34;
// CHand.
const int kHandState = 0x4878;
const int32_t kStateGrain = 8;            // a miracle is in the Hand
// GPlayer.
const int kPlayerCitadel = 0xA48;
const int kCitadelSites = 0x34;           // 6 WorshipSite*
const int kSites = 6;
const int kPlayerTowns = 0xA50;
const int kTownNext = 0x75C;
const int kTownSite = 0x98C;
const int kTownMagic = 0xDFC;             // 1 for each magic type it knows
                                          // (Town::IsMagicTypeHeld)
const int kMaxTowns = 8;
// WorshipSite.
const int kSiteIcons = 0xE0;              // the first WorshipSpellIcon
const int kSiteTurn = 0xF8;               // the chants of this game turn
const int kSiteUsed = 0xFC;               // the chants that this turn used
const int kSiteNoLimit = 0x108;           // not 0: 1,000,000 chants
// WorshipSpellIcon.
const uintptr_t kIconTable = 0x0099D878;
const int kIconOn = 0xD4;                 // a vtable slot: 1 when its magic
                                          // type is on for the player
const int kIconInfo = 0x80;               // GSpellSeedInfo*
const int kIconNext = 0x110;
const int kIconCharging = 0x120;          // a byte
const int kIconStore = 0x134;             // the chants in the icon
const int kMaxIcons = 32;
// GSpellSeedInfo: 30 of 0x190 bytes.
const uintptr_t kSeedInfoTable = 0x00D9D678;
const int kSeedInfoSize = 0x190;
const int kSeedTypes = 30;
const int kInfoGestures = 0x100;          // 3 gesture types of the chain
const int kInfoMagic = 0x124;             // the magic type of the miracle, and
                                          // of its 2 power levels after it
const int kInfoOn = 0x17C;                // not 0: the game has the seed on
const int kMagicTypes = 0x2A;
// The gesture templates: the list at +0x08, the count at +0x0C. A template
// is 0x65C bytes: from +0x08 up to 80 corners of 5 floats (x, a pad, y, the
// turn, the direction), on a square of side 1 with y down. The count of the
// corners is the byte at +0x648, and the gesture type the byte at +0x649.
const int kListTemplates = 0x08;
const int kListCount = 0x0C;
const int kTemplateSize = 0x65C;
const int kTemplateCorners = 0x648;
const int kTemplateType = 0x649;
const int kMaxCorners = 80;
const int kGestureTypes = 24;

// fn_0064BEC0, thiscall on the GPlayer (GInterfaceStatus*, seed type), ret 8:
// 1 when a Worship Site of the player has an icon of that seed that
// ValidForRequestSpell lets the player ask for now.
const uintptr_t kCanRequest = 0x0064BEC0;
const uint8_t kCanRequestBytes[8] = {0x83, 0x7C, 0x24, 0x08,
                                     0xFF, 0x53, 0x55, 0x56};
// fn_00550C20, thiscall on the GGame (packet, a, b), ret 0xC: a packet of
// the interface. Packet 0x25 with the seed type is the request of a miracle.
const uintptr_t kSendPacket = 0x00550C20;
const uint8_t kSendPacketBytes[8] = {0x8B, 0x54, 0x24, 0x08,
                                     0x8B, 0x44, 0x24, 0x04};
const int kPacketRequest = 0x25;
// GInterfaceStatus::IsHandReadyForObject, thiscall, no arguments.
const uintptr_t kHandReady = 0x005DC890;
const uint8_t kHandReadyBytes[4] = {0x56, 0x8B, 0xF1, 0xE8};
// Town::AddMagicTypesHeld, thiscall (MAGIC_TYPE), ret 4.
const uintptr_t kTownAddMagic = 0x0073D380;
const uint8_t kTownAddMagicBytes[9] = {0x55, 0x57, 0x8B, 0x7C, 0x24,
                                       0x0C, 0x83, 0xFF, 0x2A};
// WorshipSite::AddTownSpells, thiscall (Town*), ret 4: an icon for each
// miracle of the town that the site does not have yet.
const uintptr_t kSiteAddTownSpells = 0x0077C910;
const uint8_t kSiteAddTownSpellsBytes[9] = {0x53, 0x8B, 0x5C, 0x24, 0x08,
                                            0x56, 0x57, 0x8B, 0xF9};
// OneOffSpellSeed::CreateSpellIntoHand, cdecl (GInterfaceStatus*, seed type,
// POWER_UP_TYPE, float), the caller cleans 0x10 bytes (0x0072A663): the
// SpellSeed in the Hand, or 0 when the Hand is not free.
const uintptr_t kIntoHand = 0x0072A730;
// GMagicInfo::Infos: a GMagicInfo* for each magic type. Its cast rule
// (CAST_RULE_TYPE) is at +0x34.
const uintptr_t kMagicInfos = 0x00D37D10;
const int kMagicCastRule = 0x34;
const uint8_t kIntoHandBytes[10] = {0x83, 0xEC, 0x0C, 0x56, 0x8B,
                                    0x74, 0x24, 0x14, 0x8B, 0xCE};

typedef void*(__fastcall* MyInterfaceFn)(void* game, void* unused);
typedef void*(__fastcall* VirtualPtrFn)(void* self, void* unused);
typedef int(__fastcall* VirtualIntFn)(void* self, void* unused);
typedef int(__fastcall* CanRequestFn)(void* player, void* unused, void* status,
                                      int type);
typedef void(__fastcall* SendPacketFn)(void* game, void* unused, int packet,
                                       int a, int b);
typedef int(__fastcall* IntArgFn)(void* self, void* unused, int value);
typedef void(__fastcall* PtrArgFn)(void* self, void* unused, void* value);
typedef void*(__cdecl* IntoHandFn)(void* status, int32_t type, int32_t level,
                                   float size);

// The names of the seed types (miracle.cpp).
const wchar_t* const kSeedName[kSeedTypes] = {
    L"Storm",              L"Forest",             L"Fireball",
    L"Food",               L"Spiritual Shield",   L"Physical Shield",
    L"Lightning",          L"Heal",               L"Wood",
    L"Water",              L"Flock of birds",     L"Flock of animals",
    L"Creature Freeze",    L"Creature Small",     L"Creature Big",
    L"Creature Weak",      L"Creature Strong",    L"Creature Fat",
    L"Creature Thin",      L"Creature Invisible", L"Creature Compassion",
    L"Creature Angry",     L"Creature Hungry",    L"Creature Frightened",
    L"Creature Tired",     L"Creature Ill",       L"Creature Thirsty",
    L"Creature Itchy",     L"Teleport",           L"Explosion"};

// AN ITEM of the book is a key (spell_book_math::KeyOf): the seed type, and
// the power level for the book of all miracles. The names of the levels are
// the words of the game's tooltips ("Fireball Miracle Increase", "Poisoned
// Food Miracle").
const int kLevels = kKeyLevels;
static_assert(kKeyTypes == kSeedTypes, "a key holds each seed type");

bool KeyOk(int key) {
  return key >= 0 && key < kSeedTypes * kLevels;
}

// The name of an item: the miracle, and the word of its level.
const wchar_t* ItemName(int key) {
  static wchar_t buffer[48];
  if (key == kKeyBack) return L"Back";
  if (key == kKeyNext) return L"Next";
  if (key == kKeySpecial) return L"Special move";
  if (!KeyOk(key)) return L"a miracle";
  const int type = TypeOfKey(key), level = LevelOfKey(key);
  if (level == 0) return kSeedName[type];
  if (type == 3 && level == 1) return L"Poisoned Food";
  swprintf_s(buffer, L"%s %s", kSeedName[type],
             level == 1 ? L"Increase" : L"Extreme");
  return buffer;
}

const char* NarrowName(int key) {
  static char buffer[48];
  if (!KeyOk(key) && !IsNavKey(key) && key != kKeySpecial) return "a miracle";
  size_t n = 0;
  for (const wchar_t* w = ItemName(key); *w != 0 && n + 1 < sizeof(buffer);
       ++w) {
    buffer[n++] = static_cast<char>(*w);
  }
  buffer[n] = 0;
  return buffer;
}

// The word on the badge: a Creature miracle without the word "Creature", and
// a power level as a plus for each level ("Fireball++").
const wchar_t* BadgeName(int key) {
  static wchar_t buffer[48];
  if (key == kKeyBack) return L"Back";
  if (key == kKeyNext) return L"Next";
  if (key == kKeySpecial) return L"Special move";
  if (!KeyOk(key)) return L"";
  const int type = TypeOfKey(key), level = LevelOfKey(key);
  const wchar_t* name = kSeedName[type];
  if (wcsncmp(name, L"Creature ", 9) == 0) return name + 9;
  if (level == 0) return name;
  if (type == 3 && level == 1) return L"Poisoned Food";
  swprintf_s(buffer, L"%s%s", name, level == 1 ? L"+" : L"++");
  return buffer;
}

void** VTable(void* object) { return *static_cast<void***>(object); }

uintptr_t TableOf(const void* object) {
  return reinterpret_cast<uintptr_t>(*static_cast<void* const*>(object));
}

bool SameBytes(uintptr_t address, const uint8_t* bytes, size_t count) {
  const void* at = reinterpret_cast<const void*>(address);
  return !IsBadReadPtr(at, count) && memcmp(at, bytes, count) == 0;
}

uint8_t* Game() {
  void* const* slot = reinterpret_cast<void* const*>(kGame);
  if (IsBadReadPtr(slot, sizeof(void*))) return nullptr;
  return static_cast<uint8_t*>(*slot);
}

uint8_t* Face() {
  uint8_t* game = Game();
  if (game == nullptr) return nullptr;
  return static_cast<uint8_t*>(
      reinterpret_cast<MyInterfaceFn>(kMyInterface)(game, nullptr));
}

uint8_t* PlayerOf(uint8_t* face) {
  return static_cast<uint8_t*>(reinterpret_cast<VirtualPtrFn>(
      VTable(face)[kFaceGetPlayer / 4])(face, nullptr));
}

template <typename T>
T* At(const uint8_t* base, int offset) {
  return *reinterpret_cast<T* const*>(base + offset);
}

int SeedTypeOf(const uint8_t* icon) {
  const uintptr_t info = reinterpret_cast<uintptr_t>(At<void>(icon, kIconInfo));
  if (info < kSeedInfoTable ||
      info >= kSeedInfoTable + kSeedInfoSize * kSeedTypes ||
      (info - kSeedInfoTable) % kSeedInfoSize != 0) {
    return -1;
  }
  return static_cast<int>((info - kSeedInfoTable) / kSeedInfoSize);
}

const uint8_t* SeedInfo(int type) {
  return reinterpret_cast<const uint8_t*>(kSeedInfoTable +
                                          type * kSeedInfoSize);
}

// The Worship Sites of the player, as fn_0064BEC0 walks them.
int Sites(uint8_t* player, uint8_t* out[kSites]) {
  int count = 0;
  if (player == nullptr || IsBadReadPtr(player + kPlayerCitadel, 4)) return 0;
  uint8_t* citadel = At<uint8_t>(player, kPlayerCitadel);
  if (citadel == nullptr ||
      IsBadReadPtr(citadel + kCitadelSites, 4 * kSites)) {
    return 0;
  }
  for (int i = 0; i < kSites; ++i) {
    uint8_t* site = At<uint8_t>(citadel, kCitadelSites + 4 * i);
    if (site != nullptr && !IsBadReadPtr(site, kSiteNoLimit + 4)) {
      out[count++] = site;
    }
  }
  return count;
}

int Icons(const uint8_t* site, uint8_t* out[kMaxIcons]) {
  int count = 0;
  uint8_t* icon = At<uint8_t>(site, kSiteIcons);
  while (icon != nullptr && count < kMaxIcons &&
         !IsBadReadPtr(icon, kIconStore + 4)) {
    if (TableOf(icon) == kIconTable) out[count++] = icon;
    icon = At<uint8_t>(icon, kIconNext);
  }
  return count;
}

int Towns(uint8_t* player, uint8_t* out[kMaxTowns]) {
  int count = 0;
  if (player == nullptr || IsBadReadPtr(player + kPlayerTowns, 4)) return 0;
  uint8_t* town = At<uint8_t>(player, kPlayerTowns);
  while (town != nullptr && count < kMaxTowns &&
         !IsBadReadPtr(town, kTownNext + 4)) {
    out[count++] = town;
    town = At<uint8_t>(town, kTownNext);
  }
  return count;
}

float SiteChants(const uint8_t* site) {
  if (*reinterpret_cast<const int32_t*>(site + kSiteNoLimit) != 0) {
    return 1000000.0f;
  }
  return *reinterpret_cast<const float*>(site + kSiteTurn) -
         *reinterpret_cast<const float*>(site + kSiteUsed);
}

// --- the settings ----------------------------------------------------------------

bool g_read = false;
bool g_on = true;
bool g_all = false;
bool g_all_book = false;  // debug_all_book: the book of all miracles
int g_all_page = 0;       // the page of the book of all miracles
bool g_into_ok = false;   // CreateSpellIntoHand has its bytes
int g_save = 0;
int g_saved = 0;
bool g_test_keys = false;
int g_pull_cm = 20;       // 0: the grip takes the miracle at once
int g_pull_ini = 20;      // the value of bwvr.ini, for the debug page
bool g_style = true;      // hint_card_style: the book is a page of parchment
bool g_game_bubble = true;  // the game draws the bubble that the hand pulls out
bool g_palm = false;      // spell_book_palm: the palm that turns up opens it
bool g_tap_b = true;      // spell_book_b: a tap of B opens and closes it
int g_tap_limit_ms = 400; // miracle_cancel_ms: the longest press of a tap
bool g_tap_asked = false; // controllers.cpp saw a tap of B in this frame
float g_tap_ms = 0.0f, g_tap_cm = 0.0f;  // that tap, for the log
uint64_t g_taps = 0;      // the taps of B that opened or closed the book
bool g_orbs = true;       // spell_book_orbs: the cells show the orbs of the game
bool g_point = true;      // spell_book_point: the mark of the point of the pick
bool g_ring = true;       // spell_book_ring: the items on a ring
bool g_ring_order = true; // spell_book_ring_order: the reading order
// spell_book_look: the book is a scroll with a socket for each miracle
bool g_look = true;
bool g_fight_on = true;   // spell_book_fight: the book of a fight
bool g_game_ok = false;   // the functions of the game have their bytes

bool IniPath(char path[MAX_PATH]) {
  const DWORD length = GetModuleFileNameA(nullptr, path, MAX_PATH);
  if (length == 0 || length >= MAX_PATH) return false;
  char* slash = strrchr(path, '\\');
  if (slash == nullptr) return false;
  slash[1] = 0;
  if (strlen(path) + 9 >= MAX_PATH) return false;
  strcat_s(path, MAX_PATH, "bwvr.ini");
  return true;
}

int IniKey(const char* key, int fallback) {
  char path[MAX_PATH];
  if (!IniPath(path)) return fallback;
  return static_cast<int>(GetPrivateProfileIntA("bwvr", key, fallback, path));
}

void ReadSettings() {
  if (g_read) return;
  g_read = true;
  g_on = IniKey("spell_book", 1) != 0;
  g_all = IniKey("debug_all_miracles", 0) != 0;
  g_all_book = IniKey("debug_all_book", 0) != 0;
  g_into_ok = SameBytes(kIntoHand, kIntoHandBytes, sizeof(kIntoHandBytes));
  g_save = IniKey("spell_book_test_save", 0);
  g_test_keys = IniKey("test_keys", 0) != 0;
  g_pull_cm = IniKey("spell_book_pull_cm", 20);
  if (g_pull_cm < 0) g_pull_cm = 0;
  if (g_pull_cm > 0 && g_pull_cm < 3) g_pull_cm = 3;
  if (g_pull_cm > 30) g_pull_cm = 30;
  g_pull_ini = g_pull_cm > 0 ? g_pull_cm : 20;
  g_game_bubble = IniKey("spell_book_bubble", 1) != 0;
  g_style = IniKey("hint_card_style", 1) != 0;
  g_palm = IniKey("spell_book_palm", 0) != 0;
  g_tap_b = IniKey("spell_book_b", 1) != 0;
  g_tap_limit_ms = IniKey("miracle_cancel_ms", 400);
  if (g_tap_limit_ms < 50) g_tap_limit_ms = 50;
  if (g_tap_limit_ms > 2000) g_tap_limit_ms = 2000;
  g_orbs = IniKey("spell_book_orbs", 1) != 0;
  g_point = IniKey("spell_book_point", 1) != 0;
  g_ring = IniKey("spell_book_ring", 1) != 0;
  g_ring_order = IniKey("spell_book_ring_order", 1) != 0;
  g_look = IniKey("spell_book_look", 1) != 0;
  g_fight_on = IniKey("spell_book_fight", 1) != 0;
  g_game_ok =
      SameBytes(kCanRequest, kCanRequestBytes, sizeof(kCanRequestBytes)) &&
      SameBytes(kSendPacket, kSendPacketBytes, sizeof(kSendPacketBytes)) &&
      SameBytes(kHandReady, kHandReadyBytes, sizeof(kHandReadyBytes));
  ModLog("spell book   : spell_book=%d: %s. debug_all_miracles=%d%s",
         g_on ? 1 : 0,
         g_on ? "the first face button of the hand that does not point opens "
                "the book (button_layout=1)"
              : "the first face button of the hand that does not point has "
                "no job",
         g_all ? 1 : 0,
         g_all ? ": each Worship Site of the player gets every miracle of the "
                 "game and no limit of prayer power (a test)"
               : "");
  ModLog("spell book   : debug_all_book=%d: %s%s", g_all_book ? 1 : 0,
         g_all_book ? "the book shows each miracle and power level of the "
                      "game on pages of 6, and each take puts the miracle in "
                      "the Hand with OneOffSpellSeed::CreateSpellIntoHand (a "
                      "test). The town learns nothing"
                    : "the book shows the icons of the Worship Sites",
         g_all_book && !g_into_ok
             ? ". CreateSpellIntoHand does not have the bytes of v1.42, so "
               "the book shows the icons only"
             : "");
  if (g_pull_cm > 0) {
    ModLog("spell book   : spell_book_pull_cm=%d: the hand pulls a miracle %d "
           "cm out of the book, and then it snaps into the hand", g_pull_cm,
           g_pull_cm);
  } else {
    ModLog("spell book   : spell_book_pull_cm=0: the grip takes a miracle from "
           "the book at once");
  }
  ModLog("spell book   : hint_card_style=%d: %s", g_style ? 1 : 0,
         g_style ? "the book is a page of parchment with dark ink"
                 : "the book is a dark panel with white letters");
  ModLog("spell book   : spell_book_bubble=%d: %s", g_game_bubble ? 1 : 0,
         g_game_bubble ? "the game draws the bubble that the hand pulls out: "
                         "its glass ball with the miracle in it"
                       : "the bubble that the hand pulls out is a flat "
                         "picture");
  ModLog("spell book   : spell_book_palm=%d: %s", g_palm ? 1 : 0,
         g_palm ? "the book also opens when the palm of the hand that does "
                  "not point turns up and stays up for 0.4 s, and it closes "
                  "when that palm turns down"
                : "the palm does not open the book. With gesture_sheet=1 it "
                  "shows the sheet of the gestures");
  ModLog("spell book   : spell_book_ring=%d: %s", g_ring ? 1 : 0,
         g_ring ? "a book of 1 to 6 miracles has them on a ring, the first at "
                  "the upper left, and a page of the book of all miracles is a ring "
                  "of 6 with the seals Back and Next in its middle"
                : "the miracles are in rows and columns, and the seals in a "
                  "third row");
  ModLog("spell book   : spell_book_ring_order=%d: %s", g_ring_order ? 1 : 0,
         g_ring_order
             ? "the miracles of a ring are in the reading order, left to "
               "right and from the top. A page with two families of three "
               "has the first family down the left side and the second down "
               "the right side"
             : "the miracles of a ring go clockwise from the upper left");
  ModLog("spell book   : spell_book_look=%d: %s", g_look ? 1 : 0,
         g_look ? "the book is a scroll with a roll at the top and the "
                  "bottom, each miracle is in a socket, an empty place shows "
                  "an empty socket, and Back and Next are the wax seals of the "
                  "ring"
                : "the book is a flat page with a ring round each miracle");
  ModLog("spell book   : spell_book_b=%d: %s", g_tap_b ? 1 : 0,
         g_tap_b ? "a tap of B (the second face button of the pointing hand, "
                   "at most miracle_cancel_ms and 5 cm) opens and closes the "
                   "book, while no miracle is in the Hand"
                 : "a tap of B does not open the book");
  ModLog("spell book   : spell_book_fight=%d: %s%s", g_fight_on ? 1 : 0,
         g_fight_on ? "in a fight of Creatures the book has the special move "
                      "and the miracles that your Creature knows, and one "
                      "press of the grip or of the trigger sends a move"
                    : "in a fight of Creatures the book has the miracles of "
                      "the Worship Sites",
         g_fight_on && !GestureAirCanForce()
             ? ". The hook of the gesture match is not there, so the book has "
               "the miracles of the Worship Sites in a fight too"
             : "");
  ModLog("spell book   : spell_book_orbs=%d: %s", g_orbs ? 1 : 0,
         g_orbs ? "each cell shows the orb of the game, the glass ball with "
                  "the miracle in it"
                : "each cell shows a flat picture with the two gestures of "
                  "the miracle");
  ModLog("spell book   : spell_book_point=%d: %s", g_point ? 1 : 0,
         g_point ? "the page shows the point of the pick, and the glow at the "
                   "Hand's point does not show while the book is open"
                 : "no mark of the point of the pick, and the glow at the "
                   "Hand's point as always");
  if (!g_game_ok) {
    ModLog("spell book   : the functions of the game do not have the bytes "
           "of v1.42, so the book does not open");
  }
}

// --- the frame state -------------------------------------------------------------

// THE FIGHT of this frame: the fight mode is on, your Creature fights, and a
// press can give the game a move (spell_book_fight=1). The book that is open
// keeps the kind of its opening.
bool g_fight_now = false;
bool g_fight_full = false;    // the queue of moves of your Creature is full
bool g_fight_book = false;    // the open book is the book of a fight

// The book of all miracles is on: the key debug_all_book, and the function
// of the game with its bytes. It does not need the switch "Unlock all". A
// fight has its own book.
bool AllBook() { return g_all_book && g_into_ok && !g_fight_book; }

// The shape of the book (spell_book_math, THE SHAPES): with spell_book_ring=1
// a book of 1 to 6 items is a ring, and a page of the book of all miracles a
// ring of 6 with the seals in its middle.
int BookShape() {
  if (!g_ring) return kShapeGrid;
  return AllBook() ? kShapeRingPage : kShapeRing;
}

// The shape of the book (spell_book_math, THE SHAPES): with spell_book_ring=1
// a book of 1 to 6 items is a ring, and a page of the book of all miracles a
// ring of 6 with the seals in its middle.
int g_pages = 0;              // the count of its pages
int g_all_count = 0;          // the count of its items, 34 in v1.42
bool g_now_ready = true;      // the Hand was free at the last list
// After a take while a miracle is in the Hand, the take waits for the
// game's drop of that miracle for at most this many frames.
const uint64_t kSwapFrames = 180;

struct Item {
  int type;          // the key: the seed type and the power level
  bool can;          // the game lets the player ask for it now
  const wchar_t* why;  // why not, for a dim item
  bool last;         // the last miracle, which the gesture "again" asks for
  bool creature;     // its chain starts with the inverse spiral
  int gesture;       // the gesture of a move of a fight, else 0
};

Item g_items[kMaxItems];
int g_count = 0;

// The order of the items on a ring (spell_book_math, THE ORDER): with
// spell_book_ring_order=1 the reading order, and down the two sides for a
// page of the book of all miracles with two families of three.
int BookOrder() {
  if (!g_ring_order) return kOrderClock;
  if (BookShape() != kShapeRingPage) return kOrderRows;
  int cells[kPageCells];
  for (int c = 0; c < kPageCells; ++c) {
    cells[c] = c < g_count ? g_items[c].type : kKeyEmpty;
  }
  return PageOrder(cells, g_count);
}
const wchar_t* g_empty_why = L"";
bool g_open = false;
int g_hover = -1;             // the item under the pointing hand, this frame
int g_hover_type = -1;
Plane g_plane;
bool g_have_plane = false;
Layout g_layout = LayoutFor(0);
bool g_left = true;           // the book is at the left hand
bool g_button_seen_up = false;
bool g_button_before = false;
// The book on the palm (spell_book_palm=1).
gesture_panel_math::PalmBook g_palm_book = {false, false, 0.0};
bool g_open_by_palm = false;      // the palm opened the book that is open
uint64_t g_palm_opens = 0, g_palm_closes = 0;
GripClaim g_grip = {};
volatile LONG g_grip_claimed = 0;  // the book holds the grip now
GripClaim g_trigger = {};          // the trigger, in a fight only
bool g_pluck_trigger = false;      // that pluck was a press of the trigger
// The other button of a hand that closes comes a moment after the first one,
// and the first one closes the book. So the press of a move keeps both
// buttons from the game for this long.
const double kBothSeconds = 0.3;
double g_fight_hold_until = 0.0;
// The move that the game did not take yet, or -1.
int g_move_type = -1;
uint64_t g_move_frame = 0;
double g_move_at = 0.0;
uint64_t g_moves_taken = 0;
volatile LONG g_pluck_asked = 0;  // the pump saw a pluck
int g_pluck_type = -1;            // the type of that pluck
int g_request_type = -1;          // the request for the interface step
uint64_t g_request_frame = 0;
int g_watch_type = -1;            // a request that went out: watch the Hand
uint64_t g_watch_frame = 0;
// After a refusal the card says why for a while.
const double kNoticeSeconds = 4.0;
double g_notice_until = 0.0;
wchar_t g_notice[64] = L"";
int g_test_item = 0;              // the next item of the word "book"

// The pull of a bubble out of the book.
enum PullState { kPullNone, kPullOut, kPullBack };
struct PullNow {
  int state;
  int type;          // the seed type of the item
  float start_gap;   // the gap from the cell to the hand at the grip
  float share;       // how much of the pull is done, 0 to 1
  float most;        // the most share of this pull
  float offset[3];   // at the release: the bubble from its cell, in the axes
                     // of the book (right, up, toward the head)
  double back_at;    // the time of the release
  bool landed;       // the bubble came back to its cell one time
};
PullNow g_pull = {kPullNone, -1, 0.0f, 0.0f, 0.0f, {0.0f, 0.0f, 0.0f}, 0.0,
                  false};
// After the snap the bubble stays at the hand until the Miracle is in the
// Hand, for at most kSnapFrames.
const uint64_t kSnapFrames = 20;
int g_snap_type = -1;
uint64_t g_snap_frame = 0;
// The counts of a report window.
uint64_t g_pulls = 0, g_snaps = 0, g_backs = 0;
uint64_t g_opens = 0, g_closes = 0, g_plucks = 0, g_refusals = 0;
uint64_t g_requests = 0, g_arrived = 0, g_rasters = 0;
double g_raster_ms = 0.0;
// The parts of the first draws of the book. A size of a font costs most at
// its first use, when GDI makes its letters.
int g_draw_logs = 0;
const int kMaxDrawLogs = 12;
int g_logs = 0;
const int kMaxLogs = 400;

bool LogRoom() {
  if (g_logs >= kMaxLogs) return false;
  ++g_logs;
  return true;
}

// The book of all miracles has a log of its own, so a long test session
// has the line of each take and each cast.
int g_all_logs = 0;
const int kMaxAllLogs = 4000;

bool AllLog() {
  if (g_all_logs >= kMaxAllLogs) return false;
  ++g_all_logs;
  return true;
}

// THE TALLY of the book of all miracles: for each key, the takes, the
// takes that the game refused, the casts and the casts that the game
// refused, with the last reason. The report of each window has the list.
struct Tally {
  int takes;
  int take_refused;
  int casts;
  int cast_refused;
  const char* why;
};
Tally g_tally[kSeedTypes * kKeyLevels] = {};
bool g_tally_new = false;
int g_book_key = -1;  // the key of the last take of the book of all miracles

double NowSeconds() {
  static LARGE_INTEGER frequency = {};
  if (frequency.QuadPart == 0) QueryPerformanceFrequency(&frequency);
  LARGE_INTEGER count;
  QueryPerformanceCounter(&count);
  return static_cast<double>(count.QuadPart) /
         static_cast<double>(frequency.QuadPart);
}

// --- the list of the game --------------------------------------------------------

struct GameNow {
  uint8_t* game;
  uint8_t* face;
  uint8_t* player;
  uint8_t* status;
  bool temple;
  bool cutscene;
  bool hand_ready;
  bool grain;
};

bool ReadGame(GameNow* g) {
  memset(g, 0, sizeof(*g));
  g->game = Game();
  if (g->game == nullptr || !g_game_ok) return false;
  g->face = Face();
  if (g->face == nullptr || IsBadReadPtr(g->face, kFaceHand + 4)) return false;
  g->player = PlayerOf(g->face);
  g->status = At<uint8_t>(g->face, kFaceStatus);
  if (g->player == nullptr || g->status == nullptr) return false;
  g->temple = *reinterpret_cast<const int32_t*>(g->game + kGameInTemple) == 1;
  const uint8_t* help = At<uint8_t>(g->game, kGameHelp);
  g->cutscene =
      help != nullptr && !IsBadReadPtr(help + kHelpCinemaA, 8) &&
      *reinterpret_cast<const int32_t*>(help + kHelpCinemaA) != 0 &&
      *reinterpret_cast<const int32_t*>(help + kHelpCinemaB) != 0;
  g->hand_ready = reinterpret_cast<VirtualIntFn>(kHandReady)(g->status,
                                                             nullptr) != 0;
  const uint8_t* hand = At<uint8_t>(g->face, kFaceHand);
  g->grain = hand != nullptr && !IsBadReadPtr(hand + kHandState, 4) &&
             *reinterpret_cast<const int32_t*>(hand + kHandState) ==
                 kStateGrain;
  return true;
}

bool CanRequest(const GameNow& g, int type) {
  return reinterpret_cast<CanRequestFn>(kCanRequest)(g.player, nullptr,
                                                     g.status, type) == 1;
}

// The keys of the book of all miracles: each seed type that the game has on,
// with its power levels, in a fixed order, so an item keeps its cell.
int AllBookKeys(int keys[kMaxItems]) {
  bool on[kSeedTypes], creature[kSeedTypes];
  int levels[kSeedTypes];
  for (int t = 0; t < kSeedTypes; ++t) {
    const uint8_t* info = SeedInfo(t);
    on[t] = *reinterpret_cast<const int32_t*>(info + kInfoOn) != 0;
    creature[t] = IsCreatureType(t);
    levels[t] = 0;
    for (int k = 0; k < kLevels; ++k) {
      const int32_t magic =
          *reinterpret_cast<const int32_t*>(info + kInfoMagic + 4 * k);
      if (magic <= 0 || magic >= kMagicTypes) break;
      levels[t] = k + 1;
    }
    if (levels[t] == 0) on[t] = false;
  }
  return AllKeys(on, levels, creature, keys, kMaxItems);
}

// A miracle of the book of all miracles can be taken now: the Hand is free,
// or a miracle is in it, which the take drops first.
bool TakeReady(const GameNow& g) {
  return g.hand_ready || (AllBook() && g.grain);
}

// The list of the book of all miracles: the 9 cells of the page that is open
// (spell_book_math::PageCells). A miracle needs only a free Hand, or a
// miracle in the Hand.
void BuildAllList(const GameNow& g) {
  int keys[kMaxItems];
  g_all_count = AllBookKeys(keys);
  int starts[kMostPages + 1];
  g_pages = PagesOf(keys, g_all_count, starts, kMostPages);
  if (g_all_page >= g_pages) g_all_page = g_pages > 0 ? g_pages - 1 : 0;
  if (g_pages == 0) {
    g_empty_why = L"The game has no miracle on";
    return;
  }
  int cells[kPageCells];
  PageCells(keys, starts, g_pages, g_all_page, cells);
  // With spell_book_look=1 a book of one page has no seal to turn it.
  if (g_look && g_pages <= 1) {
    cells[kCellBack] = kKeyEmpty;
    cells[kCellNext] = kKeyEmpty;
  }
  const int last = *reinterpret_cast<const int32_t*>(g.status + kStatusLast);
  const bool ready = TakeReady(g);
  g_now_ready = g.hand_ready;
  for (int c = 0; c < kPageCells; ++c) {
    Item& item = g_items[g_count++];
    item.type = cells[c];
    item.last = cells[c] >= 0 && !IsNavKey(cells[c]) && cells[c] == last;
    item.creature = cells[c] >= 0 && !IsNavKey(cells[c]) &&
                    IsCreatureType(TypeOfKey(cells[c]));
    item.can = IsNavKey(cells[c]) || (cells[c] >= 0 && ready);
    item.why = item.can || cells[c] < 0 ? L"" : L"The Hand must be empty";
    item.gesture = 0;
  }
}

// For the log of the book of all miracles: what the towns of the player know
// and the icons of their Worship Sites, so a log shows that the book changes
// nothing of them.
void TownWords(const GameNow& g, char* out, size_t size) {
  out[0] = 0;
  uint8_t* towns[kMaxTowns];
  const int count = Towns(g.player, towns);
  for (int t = 0; t < count; ++t) {
    if (IsBadReadPtr(towns[t] + kTownMagic, 4 * kMagicTypes)) continue;
    int known = 0;
    for (int m = 0; m < kMagicTypes; ++m) {
      if (*reinterpret_cast<const int32_t*>(towns[t] + kTownMagic + 4 * m) ==
          1) {
        ++known;
      }
    }
    uint8_t* site = At<uint8_t>(towns[t], kTownSite);
    int icons = 0;
    if (site != nullptr && !IsBadReadPtr(site, kSiteNoLimit + 4)) {
      uint8_t* list[kMaxIcons];
      icons = Icons(site, list);
    }
    char one[96];
    sprintf_s(one, "%sthe town %p knows %d magic types, and its Worship Site "
                   "%p has %d icons", t > 0 ? ", " : "", towns[t], known,
              site, icons);
    strncat_s(out, size, one, _TRUNCATE);
  }
  if (count == 0) strncat_s(out, size, "the player has no town", _TRUNCATE);
}

// Why the book of a fight has a dim move, or why the game took no move.
const wchar_t kWhyFull[] = L"Your Creature has moves to do first";
const wchar_t kWhyLine[] = L"It cannot hit the other Creature now";
const wchar_t kWhyLate[] = L"The game did not take it. Try again";
const wchar_t kNoMove[] = L"Your Creature knows no move";

// The list of the book of a fight: the moves that the game asks a gesture for
// (FightViewGestures, as the sheet over the palm).
void BuildFightList() {
  int special = 0;
  int seeds[kSeedTypes], gestures[kSeedTypes];
  const int count = FightViewGestures(&special, seeds, gestures, kSeedTypes);
  Move moves[kMaxItems];
  const int found =
      count < 0 ? 0
                : MovesOfFight(special, seeds, gestures, count, moves,
                               kMaxItems);
  if (found == 0) g_empty_why = kNoMove;
  for (int i = 0; i < found; ++i) {
    Item& item = g_items[g_count++];
    item.type = moves[i].key;
    item.can = !g_fight_full;
    item.why = item.can ? L"" : kWhyFull;
    item.last = false;
    item.creature = false;
    item.gesture = moves[i].gesture;
  }
}

// The list of this frame: each miracle of an icon of a Worship Site of the
// player whose magic type is on, one item for each seed type. The last
// miracle comes first.
void BuildList(const GameNow& g) {
  g_count = 0;
  g_empty_why = L"";
  if (g_fight_book) {
    BuildFightList();
    return;
  }
  if (AllBook()) {
    BuildAllList(g);
    return;
  }
  uint8_t* sites[kSites];
  const int site_count = Sites(g.player, sites);
  if (site_count == 0) {
    g_empty_why = L"You have no Worship Site";
    return;
  }
  bool seen[kSeedTypes] = {};
  // For each type: an icon that charges, and an icon with chants.
  bool charging[kSeedTypes] = {};
  bool power[kSeedTypes] = {};
  int order[kSeedTypes];
  int found = 0;
  for (int s = 0; s < site_count; ++s) {
    uint8_t* icons[kMaxIcons];
    const int count = Icons(sites[s], icons);
    const float chants = SiteChants(sites[s]);
    for (int i = 0; i < count; ++i) {
      const int type = SeedTypeOf(icons[i]);
      if (type < 0) continue;
      if (reinterpret_cast<VirtualIntFn>(VTable(icons[i])[kIconOn / 4])(
              icons[i], nullptr) != 1) {
        continue;
      }
      if (icons[i][kIconCharging] != 0) charging[type] = true;
      if (chants > 0.0f ||
          *reinterpret_cast<const float*>(icons[i] + kIconStore) > 0.0f) {
        power[type] = true;
      }
      if (!seen[type]) {
        seen[type] = true;
        order[found++] = type;
      }
    }
  }
  if (found == 0) {
    g_empty_why = L"Your Worship Site has no miracle";
    return;
  }
  const int last = *reinterpret_cast<const int32_t*>(g.status + kStatusLast);
  // The last miracle first, then the order of the icons.
  for (int pass = 0; pass < 2; ++pass) {
    for (int k = 0; k < found && g_count < kMaxItems; ++k) {
      const int type = order[k];
      if ((pass == 0) != (type == last)) continue;
      Item& item = g_items[g_count++];
      item.type = type;
      item.last = type == last;
      item.gesture = 0;
      item.creature =
          *reinterpret_cast<const int32_t*>(SeedInfo(type) + kInfoGestures) ==
          2;
      item.can = g.hand_ready && CanRequest(g, type);
      item.why = item.can          ? L""
                 : !g.hand_ready   ? L"The Hand must be empty"
                 : charging[type]  ? L"The miracle charges now"
                 : !power[type]    ? L"No prayer power. Villagers must worship"
                                   : L"The game refuses it now";
    }
  }
}

// --- the gestures ----------------------------------------------------------------

// The corners of the first template of each gesture type, on a square of
// side 1 with y down. Read once, when the list of the game is there.
struct Shape {
  int count;
  float x[kMaxCorners];
  float y[kMaxCorners];
};
Shape g_shapes[kGestureTypes];
bool g_shapes_read = false;

void ReadShapes() {
  if (g_shapes_read) return;
  uint8_t* game = Game();
  if (game == nullptr) return;
  const uint8_t* list = At<uint8_t>(game, kGameGestureList);
  if (list == nullptr || IsBadReadPtr(list, kListCount + 4)) return;
  const int count = *reinterpret_cast<const int32_t*>(list + kListCount);
  const uint8_t* templates = At<uint8_t>(list, kListTemplates);
  if (templates == nullptr || count <= 0 || count > 1000 ||
      IsBadReadPtr(templates, count * kTemplateSize)) {
    return;
  }
  g_shapes_read = true;
  memset(g_shapes, 0, sizeof(g_shapes));
  int read = 0;
  for (int i = 0; i < count; ++i) {
    const uint8_t* t = templates + i * kTemplateSize;
    const int type = t[kTemplateType];
    int corners = t[kTemplateCorners];
    if (type <= 0 || type >= kGestureTypes || g_shapes[type].count > 0) {
      continue;
    }
    if (corners > kMaxCorners) corners = kMaxCorners;
    Shape& s = g_shapes[type];
    for (int c = 0; c < corners; ++c) {
      const float* f = reinterpret_cast<const float*>(t + 8 + c * 20);
      if (!(f[0] >= -0.5f && f[0] <= 1.5f && f[2] >= -0.5f && f[2] <= 1.5f)) {
        s.count = 0;
        break;
      }
      s.x[s.count] = f[0];
      s.y[s.count] = f[2];
      ++s.count;
    }
    if (s.count >= 2) ++read;
    else s.count = 0;
  }
  ModLog("spell book   : the pictures of %d gesture types come from the %d "
         "templates of Data\\Gestures.jty in the game", read, count);
}

// --- the picture -----------------------------------------------------------------

struct Rgb {
  float r, g, b;
};
const Rgb kPanel = {22.0f, 26.0f, 34.0f};
const Rgb kCellLit = {70.0f, 64.0f, 40.0f};
const Rgb kGod = {54.0f, 104.0f, 196.0f};       // a miracle of the god
const Rgb kCreatureFill = {196.0f, 120.0f, 40.0f};
const Rgb kDimFill = {90.0f, 92.0f, 98.0f};
const Rgb kHalo = {255.0f, 206.0f, 84.0f};      // the gold of a target
const Rgb kWhite = {255.0f, 255.0f, 255.0f};
const Rgb kDimInk = {160.0f, 164.0f, 172.0f};
const Rgb kNoteInk = {255.0f, 196.0f, 60.0f};
// The page of parchment (hint_card_style=1): dark brown ink, a red brown
// note, a tan cell under the hand, deep gold for its halo, and brown rings.
const Rgb kPageInk = {52.0f, 30.0f, 14.0f};
const Rgb kPageDimInk = {140.0f, 112.0f, 84.0f};
const Rgb kPageNoteInk = {150.0f, 40.0f, 20.0f};
const Rgb kPageCellLit = {196.0f, 160.0f, 96.0f};
const Rgb kPageHalo = {176.0f, 110.0f, 20.0f};
const Rgb kPageRing = {90.0f, 55.0f, 25.0f};

// What the picture shows. It is drawn again only when this changes.
struct Look {
  int count;
  int type[kMaxItems];
  bool can[kMaxItems];
  bool last[kMaxItems];
  int hover;
  int pulled;        // the item whose bubble is out of the book, or -1
  bool all;
  bool orbs;         // the cells have holes for the orbs of the game
  int shape;         // spell_book_math::kShapeGrid, kShapeRing or kShapeRingPage
  int order;         // spell_book_math::kOrderClock, kOrderRows or kOrderSides
  bool scroll;       // spell_book_look=1: the scroll with sockets
  bool fight;        // the book of a fight
  int gesture[kMaxItems];  // the gesture of each move of a fight
  wchar_t title[48];
  wchar_t note[64];
};

HDC g_dc = nullptr;
HBITMAP g_dib = nullptr;
uint32_t* g_bits = nullptr;
HFONT g_title_font = nullptr;
HFONT g_note_font = nullptr;
HFONT g_name_font[3] = {nullptr, nullptr, nullptr};
HPEN g_pen[3] = {nullptr, nullptr, nullptr};
bool g_raster_failed = false;
bool g_page = false;  // the book is a page of parchment (hint_card_style=1)
uint8_t g_base[kTexture * kTexture * 4];
uint8_t g_staged[kTexture * kTexture * 4];
// The staged picture for the right eye while a hand is in front of the page
// (hand_cut.cpp).
uint8_t g_staged_right[kTexture * kTexture * 4];
// The foot of the grip point of the pointing hand on the page this frame:
// meters to the right and up, and its distance in front of the page.
bool g_point_valid = false;
float g_point_at[3] = {0.0f, 0.0f, 0.0f};
bool g_staged_marked = false;
// The mark in the staged picture: its middle in pixels and its strength.
int g_mark_drawn[3] = {0, 0, 0};
int g_width_px = 0, g_height_px = 0;
Look g_drawn;
bool g_have_drawn = false;
bool g_staged_new = false;
// The number of the staged picture (bwvr::CardLayer::serial).
uint32_t g_staged_serial = 0;
// The box of the mark in the staged picture. When only the mark moved, the
// staged picture differs from the picture of g_staged_changed_from only in
// g_staged_changed (g_staged_part).
int g_mark_box[4] = {0, 0, 0, 0};
bool g_staged_part = false;
int g_staged_changed[4] = {0, 0, 0, 0};
uint32_t g_staged_changed_from = 0;
// The hole of the game's bubble in the page in this frame, and whether the
// staged picture has a hole now.
spell_book_math::Hole g_hole = {};
uint64_t g_hole_frame = 0;
bool g_staged_holed = false;

int CellSize(const Layout& l) {
  return static_cast<int>(l.cell_m * kPixelsPerMeter + 0.5f);
}

// The three sizes of a cell (6.5, 5 and 4 cm) have their own font and pen.
int SizeIndex(const Layout& l) {
  return l.cell_m > 0.06f ? 0 : (l.cell_m > 0.045f ? 1 : 2);
}

bool RasterStart() {
  if (g_dc != nullptr) return true;
  if (g_raster_failed) return false;
  g_dc = CreateCompatibleDC(nullptr);
  BITMAPINFO info;
  memset(&info, 0, sizeof(info));
  info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
  info.bmiHeader.biWidth = kTexture;
  info.bmiHeader.biHeight = -kTexture;  // top first
  info.bmiHeader.biPlanes = 1;
  info.bmiHeader.biBitCount = 32;
  info.bmiHeader.biCompression = BI_RGB;
  void* bits = nullptr;
  if (g_dc != nullptr) {
    g_dib = CreateDIBSection(g_dc, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
  }
  // The page uses the font of the hint cards, with the capital letter of
  // Segoe UI at the same size (0.7 of the em).
  g_page = g_style && g_dc != nullptr && card_scroll::Start(g_dc);
  const auto font = [](int em, int weight) {
    if (g_page) return card_scroll::WordsFont(g_dc, em * 7 / 10);
    return CreateFontW(-em, 0, 0, 0, weight, FALSE, FALSE, FALSE,
                       DEFAULT_CHARSET, OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS,
                       ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS,
                       L"Segoe UI");
  };
  g_title_font = font(54, FW_SEMIBOLD);
  g_note_font = font(36, FW_SEMIBOLD);
  const int name_em[3] = {30, 25, 21};
  const int pen_px[3] = {5, 4, 3};
  bool fonts = g_title_font != nullptr && g_note_font != nullptr;
  for (int i = 0; i < 3; ++i) {
    g_name_font[i] = font(name_em[i], FW_BOLD);
    g_pen[i] = CreatePen(PS_SOLID, pen_px[i], RGB(255, 255, 255));
    if (g_name_font[i] == nullptr || g_pen[i] == nullptr) fonts = false;
  }
  if (g_dc == nullptr || g_dib == nullptr || bits == nullptr || !fonts) {
    g_raster_failed = true;
    ModLog("spell book   : GDI gave no picture for the book, so the book does "
           "not show. The card names the miracles");
    return false;
  }
  g_bits = static_cast<uint32_t*>(bits);
  SelectObject(g_dc, g_dib);
  SetBkMode(g_dc, TRANSPARENT);
  SetTextColor(g_dc, RGB(255, 255, 255));
  return true;
}

float Clamp01(float v) { return v < 0.0f ? 0.0f : (v > 1.0f ? 1.0f : v); }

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
  return Clamp01(0.5f - d);
}

// One layer over a pixel of the base: color at alpha, with the color
// multiplied by the alpha in the base.
void Over(uint8_t* out, const Rgb& color, float a) {
  if (a <= 0.0f) return;
  const float keep = 1.0f - a;
  out[0] = static_cast<uint8_t>(color.b * a + out[0] * keep + 0.5f);
  out[1] = static_cast<uint8_t>(color.g * a + out[1] * keep + 0.5f);
  out[2] = static_cast<uint8_t>(color.r * a + out[2] * keep + 0.5f);
  out[3] = static_cast<uint8_t>(255.0f * a + out[3] * keep + 0.5f);
}

// The middle of a cell in pixels of the picture, y down.
void CellPixel(const Layout& l, int i, float* x, float* y) {
  float mx = 0.0f, my = 0.0f;
  ItemCenter(l, i, &mx, &my);
  *x = 0.5f * g_width_px + mx * kPixelsPerMeter;
  *y = 0.5f * g_height_px - my * kPixelsPerMeter;
}

// The bubble of a cell: its middle and its radius in pixels.
void Bubble(const Layout& l, int i, float* x, float* y, float* r) {
  CellPixel(l, i, x, y);
  const float cell = static_cast<float>(CellSize(l));
  *y -= kBubbleRise * cell;
  // A seal in the middle of a ring page is smaller than an orb.
  *r = (SealCell(l, i) ? kSealShare : kBubbleShare) * cell;
}

// The half width of the part of the picture that belongs to item i: half a
// cell, and less for a seal in the middle of a ring page.
float HalfCell(const Layout& l, int i) {
  const float cell = static_cast<float>(CellSize(l));
  return SealCell(l, i) ? kSealOut * cell : 0.5f * cell;
}

// The orb of a dim item has this share of the page cleared over it.
const float kOrbVeilClear = 0.55f;

// The boxes of the words, in pixels of a picture w by h: the band at the
// top (or the upper half of a book with no item), the note of a book with no
// item, and the name under the bubble of item i. With the scroll
// (spell_book_look=1) the name of a miracle starts under the rim of its
// socket.
void TitleBox(int count, int w, int h, RECT* out) {
  const int title_px = static_cast<int>(kTitleM * kPixelsPerMeter);
  *out = {16, 2, w - 16, count == 0 ? h / 2 + 4 : title_px};
}

void EmptyNoteBox(int w, int h, RECT* out) { *out = {16, h / 2, w - 16, h - 6}; }

void NameBox(const Layout& l, int i, RECT* out, bool scroll = false) {
  float bx = 0.0f, by = 0.0f, br = 0.0f;
  Bubble(l, i, &bx, &by, &br);
  float cx = 0.0f, cy = 0.0f;
  CellPixel(l, i, &cx, &cy);
  const float cell = static_cast<float>(CellSize(l));
  const float half = HalfCell(l, i);
  *out = {static_cast<LONG>(cx - half + 4),
          static_cast<LONG>(by + br +
                            (scroll && !SealCell(l, i) ? kSocketOutPx : 2)),
          static_cast<LONG>(cx + half - 4),
          static_cast<LONG>(cy + 0.5f * cell - 2)};
  // On the scroll the word of a seal is just under the seal, as on the ring.
  if (scroll && SealCell(l, i)) out->bottom = out->top + static_cast<LONG>(0.2f * cell);
}

// The picture of one gesture type in a box of side `side` at x, y (its
// middle), with the pen of the size.
void DrawShape(int type, float x, float y, float side) {
  if (type <= 0 || type >= kGestureTypes || g_shapes[type].count < 2) return;
  const Shape& s = g_shapes[type];
  float x0 = 1e9f, y0 = 1e9f, x1 = -1e9f, y1 = -1e9f;
  for (int i = 0; i < s.count; ++i) {
    if (s.x[i] < x0) x0 = s.x[i];
    if (s.x[i] > x1) x1 = s.x[i];
    if (s.y[i] < y0) y0 = s.y[i];
    if (s.y[i] > y1) y1 = s.y[i];
  }
  const float span = (x1 - x0) > (y1 - y0) ? (x1 - x0) : (y1 - y0);
  if (!(span > 1e-4f)) return;
  const float scale = side / span;
  POINT points[kMaxCorners];
  for (int i = 0; i < s.count; ++i) {
    points[i].x = static_cast<LONG>(x + (s.x[i] - 0.5f * (x0 + x1)) * scale);
    points[i].y = static_cast<LONG>(y + (s.y[i] - 0.5f * (y0 + y1)) * scale);
  }
  Polyline(g_dc, points, s.count);
  // A dot marks the start of the gesture.
  Ellipse(g_dc, points[0].x - 5, points[0].y - 5, points[0].x + 5,
          points[0].y + 5);
}

// The two gestures of the chain of a miracle in its bubble at x, y with the
// radius r, in pixels.
void DrawBubbleShapes(int type, float x, float y, float r) {
  const uint8_t* info = SeedInfo(type);
  const int first = *reinterpret_cast<const int32_t*>(info + kInfoGestures);
  const int second = *reinterpret_cast<const int32_t*>(info + kInfoGestures + 4);
  DrawShape(first, x - 0.42f * r, y, 0.55f * r);
  DrawShape(second, x + 0.30f * r, y, 0.95f * r);
}

// Item i has the orb of the game. The special move of a fight has none.
bool HasOrb(const Look& look, int i) {
  return look.orbs && IsOrbKey(look.type[i]);
}

// The fill of a bubble with no orb: amber for a move or a miracle of the
// Creature, and blue for the others.
const Rgb& FillOf(const Look& look, int i) {
  if (!look.can[i]) return kDimFill;
  if (look.type[i] == kKeySpecial) return kCreatureFill;
  return !IsNavKey(look.type[i]) && IsCreatureType(TypeOfKey(look.type[i]))
             ? kCreatureFill
             : kGod;
}

bool SameLook(const Look& a, const Look& b) {
  return memcmp(&a, &b, sizeof(Look)) == 0;
}

// --- the scroll (spell_book_look=1) ----------------------------------------------
//
// The page is a scroll of the paper of the hint cards (card_scroll::Scroll):
// a roll at the top and at the bottom, each on a rod with a knob at each end.
// Each place of a miracle is a socket in the paper (card_scroll::Socket): a
// rim of brass round the hole of the orb and a ring of ink with six dots. A
// ring always shows its 6 sockets, and a socket with no miracle is an empty
// dip in the paper. A thin ring of ink and gold goes through the sockets, as
// the ring menu has it through its seals. The socket under the hand has a gold
// rim and a glow. Back and Next are the round wax seals of the ring menu
// (radial_menu.cpp): red wax, the ring of the stamp and an arrow, and under
// the hand the gold wax with the gold rim and glow.
static_assert(kSocketOutPx == card_scroll::kSocketOut,
              "the name under a socket starts under its rim");

// The scroll with no item on it, for the size of the picture now. Scroll
// takes some ms, so the book keeps it and copies it for each new picture.
uint8_t g_frame[kTexture * kTexture * 4];
int g_frame_w = 0, g_frame_h = 0;

void ScrollFrame(int w, int h) {
  // The thread of the warm draws the scroll of a ring (SpellBookWarm).
  card_scroll::WarmWait();
  if (g_frame_w != w || g_frame_h != h) {
    const card_scroll::Picture frame = {g_frame, kTexture, w, h};
    card_scroll::Scroll(frame, kScrollPadX + kScrollPaperIn, kScrollRollTop,
                        w - kScrollPadX - kScrollPaperIn,
                        h - kScrollRollBottom, 5);
    g_frame_w = w;
    g_frame_h = h;
  }
  for (int y = 0; y < h; ++y) {
    memcpy(g_base + static_cast<size_t>(y) * kTexture * 4,
           g_frame + static_cast<size_t>(y) * kTexture * 4,
           static_cast<size_t>(w) * 4);
  }
}

// A picture over the book, with its color times its alpha.
void PutOver(const uint8_t* in, int pitch, int x0, int y0, int w, int h) {
  for (int row = 0; row < h; ++row) {
    const int y = y0 + row;
    if (y < 0 || y >= g_height_px) continue;
    const uint8_t* src = in + static_cast<size_t>(row) * pitch * 4;
    uint8_t* out = g_base + static_cast<size_t>(y) * kTexture * 4;
    for (int col = 0; col < w; ++col, src += 4) {
      const int x = x0 + col;
      const int a = src[3];
      if (a == 0 || x < 0 || x >= g_width_px) continue;
      uint8_t* o = out + x * 4;
      const int k = 255 - a;
      for (int c = 0; c < 4; ++c) {
        o[c] = static_cast<uint8_t>(src[c] + (o[c] * k + 127) / 255);
      }
    }
  }
}

// THE SEAL of Back or Next: the round seal of the ring menu with its middle
// at cx, cy. It is drawn in a picture of its own, so the gold wax of the seal
// under the hand changes only the wax.
const int kSealWork = 160;
uint8_t g_seal_px[kSealWork * kSealWork * 4];
uint32_t g_seal_letters[kSealWork * kSealWork];

void ScrollSeal(float cx, float cy, bool next, bool lit) {
  memset(g_seal_px, 0, sizeof(g_seal_px));
  memset(g_seal_letters, 0, sizeof(g_seal_letters));
  const int d = lit ? card_scroll::kMedalChosen : card_scroll::kMedal;
  const card_scroll::Picture p = {g_seal_px, kSealWork, kSealWork, kSealWork};
  const int x0 = (kSealWork - d) / 2, y0 = (kSealWork - d) / 2;
  card_scroll::Seal(p, x0, y0, x0 + d, y0 + d, 0, next ? 23 : 17);
  if (lit) {
    card_scroll::Rewax(p, card_scroll::kWaxGold);
    card_scroll::Rim(p, x0, y0, x0 + d, y0 + d, 1.0f);
  }
  const float m = 0.5f * (2 * x0 + d);
  card_scroll::StampLetters(g_seal_letters, kSealWork, kSealWork, m, m,
                            0.5f * d - card_scroll::kStampInset);
  const float is =
      static_cast<float>(card_scroll::kMedalIcon) * d / card_scroll::kMedal;
  card_scroll::IconLetters(
      g_seal_letters, kSealWork, kSealWork,
      next ? ring_icon_math::kIconPageNext : ring_icon_math::kIconPageBack,
      m - 0.5f * is, m - 0.5f * is, is);
  // The gold wax has dark letters, as on the ring.
  card_scroll::SealInk(p, g_seal_letters, x0, y0, x0 + d, y0 + d, lit ? 2 : 0);
  PutOver(g_seal_px, kSealWork, static_cast<int>(cx - m + 0.5f),
          static_cast<int>(cy - m + 0.5f), kSealWork, kSealWork);
}

// The thin ring of ink and gold through the middles of the sockets of a
// ring. It goes under the sockets, and it fades out in kLineFade px before
// the name of a miracle.
const float kLineFade = 14.0f;

void ScrollRingLine(const Layout& l, const Look& look, float hole) {
  const float cell = static_cast<float>(CellSize(l));
  float mx = 0.0f, my = 0.0f;
  RingSlotCenter(l, -1, &mx, &my);
  const float cx = 0.5f * g_width_px + mx * kPixelsPerMeter;
  const float cy = 0.5f * g_height_px - my * kPixelsPerMeter -
                   kBubbleRise * cell;
  const float r = l.ring_m * kPixelsPerMeter;
  float socket[kRingMost][2];
  for (int s = 0; s < kRingMost; ++s) {
    float sx = 0.0f, sy = 0.0f;
    RingSlotCenter(l, s, &sx, &sy);
    socket[s][0] = 0.5f * g_width_px + sx * kPixelsPerMeter;
    socket[s][1] = 0.5f * g_height_px - sy * kPixelsPerMeter -
                   kBubbleRise * cell;
  }
  RECT names[kMaxItems];
  int name_count = 0;
  for (int i = 0; i < look.count; ++i) {
    if (look.type[i] == kKeyEmpty || IsNavKey(look.type[i])) continue;
    NameBox(l, i, &names[name_count++], true);
  }
  const Rgb kLineInk = {70.0f, 40.0f, 18.0f};
  const Rgb kLineGold = {214.0f, 170.0f, 78.0f};
  const float inside = hole + 8.0f;
  const float outer = r + 6.0f, hollow = r - 6.0f;
  const int y0 = static_cast<int>(cy - outer), y1 = static_cast<int>(cy + outer);
  for (int y = y0 < 0 ? 0 : y0; y <= y1 && y < g_height_px; ++y) {
    const float py = y + 0.5f;
    const float dy = py - cy;
    if (dy * dy >= outer * outer) continue;
    // The left span and the right span of the row, not the inside.
    const float reach = sqrtf(outer * outer - dy * dy) + 1.0f;
    const float in = hollow * hollow > dy * dy
                         ? sqrtf(hollow * hollow - dy * dy) - 1.0f
                         : 0.0f;
    // A row with no inside is one span.
    const int left_end =
        in > 0.0f ? static_cast<int>(cx - in) + 1 : static_cast<int>(cx + reach) + 1;
    const int spans[2][2] = {
        {static_cast<int>(cx - reach), left_end},
        {in > 0.0f ? static_cast<int>(cx + in) : 0,
         in > 0.0f ? static_cast<int>(cx + reach) + 1 : -1}};
    uint8_t* row = g_base + static_cast<size_t>(y) * kTexture * 4;
    const auto pixel = [&](int x) {
      const float px = x + 0.5f;
      const float d = fabsf(sqrtf((px - cx) * (px - cx) + dy * dy) - r);
      if (d >= 5.5f) return;
      for (int s = 0; s < kRingMost; ++s) {
        const float ex = px - socket[s][0], ey = py - socket[s][1];
        if (ex * ex + ey * ey < inside * inside) return;
      }
      float keep = 1.0f;
      for (int n = 0; n < name_count; ++n) {
        const RECT& b = names[n];
        const float ox =
            px < b.left ? b.left - px : (px > b.right ? px - b.right : 0.0f);
        const float oy =
            py < b.top ? b.top - py : (py > b.bottom ? py - b.bottom : 0.0f);
        const float k = Clamp01(sqrtf(ox * ox + oy * oy) / kLineFade);
        if (k < keep) keep = k;
      }
      if (keep <= 0.0f) return;
      Over(row + x * 4, kLineInk, 0.5f * keep * Clamp01(5.5f - d));
      Over(row + x * 4, kLineGold, 0.9f * keep * Clamp01(2.5f - d));
    };
    for (const auto& span : spans) {
      for (int x = span[0] < 0 ? 0 : span[0]; x <= span[1] && x < g_width_px;
           ++x) {
        pixel(x);
      }
    }
  }
}

// The cells of the scroll: the ring line, the sockets, the seals and the
// holes of the orbs.
void ScrollCells(const Look& look, const Layout& l) {
  const float cell = static_cast<float>(CellSize(l));
  const float hole = kBubbleShare * cell;
  const bool ring = l.shape != kShapeGrid;
  if (ring) ScrollRingLine(l, look, hole);
  const card_scroll::Picture page = {g_base, kTexture, g_width_px, g_height_px};
  // The empty sockets of a ring.
  if (ring) {
    int item[kRingMost];
    SlotItems(l, look.type, item);
    for (int s = 0; s < kRingMost; ++s) {
      if (item[s] >= 0) continue;
      float sx = 0.0f, sy = 0.0f;
      RingSlotCenter(l, s, &sx, &sy);
      card_scroll::Socket(page, 0.5f * g_width_px + sx * kPixelsPerMeter,
                          0.5f * g_height_px - sy * kPixelsPerMeter -
                              kBubbleRise * cell,
                          hole, card_scroll::kSocketEmpty, s);
    }
  }
  for (int i = 0; i < look.count; ++i) {
    if (look.type[i] == kKeyEmpty) continue;
    float bx = 0.0f, by = 0.0f, br = 0.0f;
    Bubble(l, i, &bx, &by, &br);
    if (IsNavKey(look.type[i])) {
      ScrollSeal(bx, by, look.type[i] == kKeyNext, i == look.hover);
      continue;
    }
    const bool pulled = i == look.pulled;
    int socket = pulled ? card_scroll::kSocketEmpty : card_scroll::kSocketFull;
    if (i == look.hover) socket |= card_scroll::kSocketLit;
    if (!look.can[i]) socket |= card_scroll::kSocketDim;
    card_scroll::Socket(page, bx, by, hole, socket, i);
    if (pulled) continue;
    const int x0 = static_cast<int>(bx - hole) - 1;
    const int x1 = static_cast<int>(bx + hole) + 2;
    const int y0 = static_cast<int>(by - hole) - 1;
    const int y1 = static_cast<int>(by + hole) + 2;
    // With no orb of the game (spell_book_orbs=0, or a check of the code of
    // the bubble failed), the socket holds the flat picture of the flat page:
    // the blue or amber fill, and the white gestures of the ink pass.
    // The special move of a fight always has it.
    const Rgb& fill = FillOf(look, i);
    const bool orb = HasOrb(look, i);
    for (int y = y0 < 0 ? 0 : y0; y < y1 && y < g_height_px; ++y) {
      const float py = y + 0.5f;
      uint8_t* row = g_base + static_cast<size_t>(y) * kTexture * 4;
      for (int x = x0 < 0 ? 0 : x0; x < x1 && x < g_width_px; ++x) {
        const float px = x + 0.5f;
        const float d = sqrtf((px - bx) * (px - bx) + (py - by) * (py - by));
        const float in = Clamp01(hole + 0.5f - d);
        if (in <= 0.0f) continue;
        uint8_t* out = row + x * 4;
        if (!orb) {
          Over(out, fill, (look.can[i] ? 0.95f : 0.6f) * in);
          continue;
        }
        // The hole of the orb. The game draws the orb in the eye picture
        // under the page. A miracle that the game refuses now keeps a veil of
        // the page over its orb.
        const float clear = in * (look.can[i] ? 1.0f : kOrbVeilClear);
        const float keep = 1.0f - clear;
        for (int k = 0; k < 4; ++k) {
          out[k] = static_cast<uint8_t>(out[k] * keep + 0.5f);
        }
      }
    }
  }
}

void Raster(const Look& look) {
  if (!RasterStart()) return;
  const double start = NowSeconds();
  const Layout l = LayoutFor(look.count, look.shape, look.order);
  // The scroll (spell_book_look=1) has room round the layout for its rolls
  // and knobs, and the layout keeps its middle.
  const bool scroll = look.scroll && g_page;
  const int pad_x = scroll ? kScrollPadX : 0;
  const int pad_y = scroll ? kScrollPadY : 0;
  g_width_px = PictureWidth(l, scroll);
  g_height_px = PictureHeight(l, scroll);
  const int w = g_width_px, h = g_height_px;
  // The ink first, white on black: the green of a pixel is its cover.
  for (int y = 0; y < h; ++y) {
    memset(g_bits + static_cast<size_t>(y) * kTexture, 0,
           static_cast<size_t>(w) * 4);
  }
  // The band at the top: the title, or the note in its place. A book with
  // no item has the title in its upper half and the note in its lower half.
  // Each text fits its box (text_fit.h).
  const int title_px = static_cast<int>(kTitleM * kPixelsPerMeter);
  const bool note_in_band = look.count > 0 && look.note[0] != 0;
  {
    RECT band;
    TitleBox(look.count, w - 2 * pad_x, h - 2 * pad_y, &band);
    OffsetRect(&band, pad_x, pad_y);
    SelectObject(g_dc, note_in_band ? g_note_font : g_title_font);
    text_fit::Draw(g_dc, note_in_band ? look.note : look.title, band,
                   DT_CENTER | DT_VCENTER, look.count == 0 ? 2 : 1,
                   note_in_band ? "spell book note" : "spell book title");
  }
  if (look.count == 0 && look.note[0] != 0) {
    RECT note;
    EmptyNoteBox(w - 2 * pad_x, h - 2 * pad_y, &note);
    OffsetRect(&note, pad_x, pad_y);
    SelectObject(g_dc, g_note_font);
    text_fit::Draw(g_dc, look.note, note, DT_CENTER | DT_VCENTER, 2,
                   "spell book note");
  }
  const int size = SizeIndex(l);
  const float cell = static_cast<float>(CellSize(l));
  SelectObject(g_dc, g_pen[size]);
  SelectObject(g_dc, GetStockObject(WHITE_BRUSH));
  for (int i = 0; i < look.count; ++i) {
    if (look.type[i] == kKeyEmpty) continue;
    float bx = 0.0f, by = 0.0f, br = 0.0f;
    Bubble(l, i, &bx, &by, &br);
    if (IsNavKey(look.type[i]) && scroll) {
      // The round seal of the scroll has its arrow (ScrollSeal).
    } else if (IsNavKey(look.type[i])) {
      // The seal of a turn of the page: an arrow in its bubble.
      RECT seal = {static_cast<LONG>(bx - br), static_cast<LONG>(by - br),
                   static_cast<LONG>(bx + br), static_cast<LONG>(by + br)};
      SelectObject(g_dc, g_title_font);
      DrawTextW(g_dc, look.type[i] == kKeyBack ? L"<" : L">", -1, &seal,
                DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    } else if (look.fight && !HasOrb(look, i)) {
      // A move of a fight has one gesture.
      DrawShape(look.gesture[i], bx, by, 1.15f * br);
    } else if (i != look.pulled && !look.orbs) {
      // The two gestures of the chain in the bubble: the start (the spiral
      // or the inverse spiral) small at the left, and the gesture of the
      // miracle larger at the right. A bubble that the hand pulls out has no
      // gestures in the book: they go with the bubble. With the orbs, the
      // cell has the orb of the game in place of the gestures.
      DrawBubbleShapes(TypeOfKey(look.type[i]), bx, by, br);
    }
    RECT name;
    NameBox(l, i, &name, scroll);
    SelectObject(g_dc, g_name_font[size]);
    text_fit::Draw(g_dc, BadgeName(look.type[i]), name, DT_CENTER | DT_VCENTER,
                   1, "spell book name");
  }
  GdiFlush();
  const double t_text = NowSeconds();

  // The shapes, then the ink over them.
  if (scroll) {
    ScrollFrame(w, h);
  } else if (g_page) {
    // The page fills the picture, with its torn edge 4 px inside, so the
    // cells keep their place.
    const card_scroll::Picture page = {g_base, kTexture, w, h};
    card_scroll::Page(page, 4, 4, w - 4, h - 4, 5);
  } else {
    for (int y = 0; y < h; ++y) {
      memset(g_base + static_cast<size_t>(y) * kTexture * 4, 0,
             static_cast<size_t>(w) * 4);
    }
    for (int y = 0; y < h; ++y) {
      const float py = static_cast<float>(y) + 0.5f;
      uint8_t* row = g_base + static_cast<size_t>(y) * kTexture * 4;
      for (int x = 0; x < w; ++x) {
        const float px = static_cast<float>(x) + 0.5f;
        Over(row + x * 4, kPanel,
             0.86f * RoundCover(px, py, 0.0f, 0.0f, static_cast<float>(w),
                                static_cast<float>(h), 28.0f));
      }
    }
  }
  const double t_page = NowSeconds();
  if (scroll) ScrollCells(look, l);
  const Rgb& cell_lit = g_page ? kPageCellLit : kCellLit;
  const float cell_lit_alpha = g_page ? 0.55f : 0.9f;
  const Rgb& halo_color = g_page ? kPageHalo : kHalo;
  const Rgb& ring_color = g_page ? kPageRing : kWhite;
  const float ring_alpha = g_page ? 0.4f : 0.25f;
  const float socket_alpha = g_page ? 0.45f : 0.30f;
  for (int i = 0; !scroll && i < look.count; ++i) {
    if (look.type[i] == kKeyEmpty) continue;
    float bx = 0.0f, by = 0.0f, br = 0.0f;
    Bubble(l, i, &bx, &by, &br);
    float cx = 0.0f, cy = 0.0f;
    CellPixel(l, i, &cx, &cy);
    const bool lit = i == look.hover;
    const Rgb& fill = FillOf(look, i);
    const float half = HalfCell(l, i);
    const int x0 = static_cast<int>(cx - half);
    const int y0 = static_cast<int>(cy - 0.5f * cell);
    // The ring stays inside its cell (spell_book_math::BubbleRing).
    const Ring halo = BubbleRing(by, br, static_cast<float>(y0), cell, lit);
    const int x1 = static_cast<int>(cx + half);
    const int y1 = static_cast<int>(cy + 0.5f * cell);
    // On a ring the light under the hand is a disc, as on the ring menu, so
    // it stays clear of the items next to it.
    const float lit_r = half - 3.0f;
    for (int y = y0 < 0 ? 0 : y0; y < y1 && y < h; ++y) {
      const float py = static_cast<float>(y) + 0.5f;
      uint8_t* row = g_base + static_cast<size_t>(y) * kTexture * 4;
      for (int x = x0 < 0 ? 0 : x0; x < x1 && x < w; ++x) {
        const float px = static_cast<float>(x) + 0.5f;
        uint8_t* out = row + x * 4;
        if (lit) {
          const float cover =
              l.shape != kShapeGrid
                  ? Clamp01(lit_r + 0.5f -
                            sqrtf((px - cx) * (px - cx) + (py - cy) * (py - cy)))
                  : RoundCover(px, py, x0 + 3.0f, y0 + 3.0f, x1 - 3.0f,
                               y1 - 3.0f, 0.12f * cell);
          Over(out, cell_lit, cell_lit_alpha * cover);
        }
        const float d = sqrtf((px - bx) * (px - bx) + (py - by) * (py - by));
        // The halo: a ring of gold round the bubble of the item under the
        // hand, and a thin ring of light round each other bubble.
        const float ring = Clamp01(halo.outer + 0.5f - d) *
                           Clamp01(d - halo.fill + 0.5f);
        if (i == look.pulled) {
          // The empty socket of a bubble that the hand pulls out.
          const float edge = Clamp01(br + 0.5f - d) * Clamp01(d - br + 3.5f);
          Over(out, ring_color, socket_alpha * edge);
          continue;
        }
        if (lit) {
          Over(out, halo_color, ring);
        } else {
          Over(out, ring_color, ring_alpha * ring);
        }
        if (HasOrb(look, i)) {
          // The hole of the orb. The game draws the orb in the eye picture
          // under the page. A miracle that the game refuses now keeps a veil
          // of the page over its orb.
          const float clear = Clamp01(halo.fill + 0.5f - d) *
                              (look.can[i] ? 1.0f : kOrbVeilClear);
          if (clear > 0.0f) {
            const float keep = 1.0f - clear;
            for (int k = 0; k < 4; ++k) {
              out[k] = static_cast<uint8_t>(out[k] * keep + 0.5f);
            }
          }
          continue;
        }
        Over(out, fill,
             (look.can[i] ? 0.95f : 0.6f) * Clamp01(halo.fill + 0.5f - d));
      }
    }
  }
  const double t_cells = NowSeconds();
  for (int y = 0; y < h; ++y) {
    uint8_t* row = g_base + static_cast<size_t>(y) * kTexture * 4;
    const uint32_t* letters = g_bits + static_cast<size_t>(y) * kTexture;
    for (int x = 0; x < w; ++x) {
      const float cover =
          static_cast<float>((letters[x] >> 8) & 0xFF) * (1.0f / 255.0f);
      if (cover <= 0.0f) continue;
      const Rgb* ink = g_page ? &kPageInk : &kWhite;
      const Rgb* note_ink = g_page ? &kPageNoteInk : &kNoteInk;
      if (look.count == 0) {
        if (y >= h / 2) ink = note_ink;
      } else if (y < pad_y + title_px) {
        if (note_in_band) ink = note_ink;
      } else {
        // The letters of a cell: dim for an item that the game refuses now.
        const float mx = (x - 0.5f * w) / kPixelsPerMeter;
        const float my = (0.5f * h - y) / kPixelsPerMeter;
        float best = 1e9f;
        int cell_of = -1;
        for (int i = 0; i < look.count; ++i) {
          float ix = 0.0f, iy = 0.0f;
          ItemCenter(l, i, &ix, &iy);
          const float dd = (mx - ix) * (mx - ix) + (my - iy) * (my - iy);
          if (dd < best) {
            best = dd;
            cell_of = i;
          }
        }
        if (cell_of >= 0 && !look.can[cell_of]) {
          ink = g_page ? &kPageDimInk : &kDimInk;
        }
        // The gestures in a bubble stay white on its fill.
        if (g_page && cell_of >= 0) {
          float bx = 0.0f, by = 0.0f, br = 0.0f;
          Bubble(l, cell_of, &bx, &by, &br);
          const float dx = x + 0.5f - bx, dy = y + 0.5f - by;
          if (dx * dx + dy * dy < br * br) ink = &kWhite;
        }
      }
      Over(row + x * 4, *ink, cover);
    }
  }
  g_drawn = look;
  g_have_drawn = true;
  g_staged_new = true;
  ++g_rasters;
  const double ms = (NowSeconds() - start) * 1000.0;
  if (ms > g_raster_ms) g_raster_ms = ms;
  if (g_draw_logs < kMaxDrawLogs) {
    ++g_draw_logs;
    ModLog("spell book   : a new picture of the book, %d by %d px, took %.2f "
           "ms: the text of GDI %.2f, the %s %.2f, the cells %.2f and the ink "
           "%.2f ms", w, h, ms, (t_text - start) * 1000.0,
           g_page ? "page" : "panel", (t_page - t_text) * 1000.0,
           (t_cells - t_page) * 1000.0, ms - (t_cells - start) * 1000.0);
  }
  if (g_saved < g_save) {
    ++g_saved;
    EyeCaptureSaveUi("book", ControllersFrameCount(), 1, g_base, kTexture * 4,
                     static_cast<uint32_t>(w), static_cast<uint32_t>(h));
  }
}

// THE BUBBLE that the hand pulls out of the book: its own small picture, with
// the gold halo, the fill of its kind and its two gestures, on a clear
// background. It is drawn one time at the start of each pull.
const int kBubbleTexture = 256;
uint8_t g_bubble[kBubbleTexture * kBubbleTexture * 4];
int g_bubble_px = 0;
// The number of the picture of the bubble (CardLayer::serial), new at each
// draw, so the view for videos copies the bubble card only after a change.
uint32_t g_bubble_serial = 0;

bool RasterBubble(int key, const Layout& l) {
  const int type = TypeOfKey(key);
  if (!RasterStart() || type < 0 || type >= kSeedTypes || l.count <= 0) {
    return false;
  }
  const int size = SizeIndex(l);
  const float cell = static_cast<float>(CellSize(l));
  const float br = kBubbleShare * cell;
  const float halo = br + 0.16f * cell;
  int side = static_cast<int>(2.0f * halo + 6.0f);
  side += side & 1;
  if (side > kBubbleTexture) side = kBubbleTexture;
  const float c = 0.5f * static_cast<float>(side);
  for (int y = 0; y < side; ++y) {
    memset(g_bits + static_cast<size_t>(y) * kTexture, 0,
           static_cast<size_t>(side) * 4);
  }
  SelectObject(g_dc, g_pen[size]);
  SelectObject(g_dc, GetStockObject(WHITE_BRUSH));
  DrawBubbleShapes(type, c, c, br);
  GdiFlush();
  const Rgb& fill = IsCreatureType(type) ? kCreatureFill : kGod;
  memset(g_bubble, 0, sizeof(g_bubble));
  for (int y = 0; y < side; ++y) {
    const float py = static_cast<float>(y) + 0.5f;
    uint8_t* row = g_bubble + static_cast<size_t>(y) * kBubbleTexture * 4;
    const uint32_t* letters = g_bits + static_cast<size_t>(y) * kTexture;
    for (int x = 0; x < side; ++x) {
      const float px = static_cast<float>(x) + 0.5f;
      uint8_t* out = row + x * 4;
      const float d = sqrtf((px - c) * (px - c) + (py - c) * (py - c));
      Over(out, kHalo, Clamp01(halo + 0.5f - d) * Clamp01(d - br + 0.5f));
      Over(out, fill, 0.95f * Clamp01(br + 0.5f - d));
      const float cover =
          static_cast<float>((letters[x] >> 8) & 0xFF) * (1.0f / 255.0f);
      Over(out, kWhite, cover);
    }
  }
  g_bubble_px = side;
  g_bubble_serial = bwvr::XrScreen::NewCardSerial();
  // The GDI ink of the book is gone, so the next picture of the book draws
  // all of it again.
  g_have_drawn = false;
  if (g_saved < g_save) {
    ++g_saved;
    EyeCaptureSaveUi("bubble", ControllersFrameCount(), 1, g_bubble,
                     kBubbleTexture * 4, static_cast<uint32_t>(side),
                     static_cast<uint32_t>(side));
  }
  return true;
}

// The bubble card of this frame at the point `at`, facing the head.
void StageBubble(const float at[3], const float head[3]) {
  if (g_bubble_px <= 0 || bwvr::XrScreen::CardFailed(bwvr::kCardBubble)) {
    return;
  }
  bwvr::CardLayer layer = {};
  layer.visible = true;
  layer.pixels = g_bubble;
  layer.texture_width = kBubbleTexture;
  layer.texture_height = kBubbleTexture;
  layer.rect[0] = 0;
  layer.rect[1] = 0;
  layer.rect[2] = g_bubble_px;
  layer.rect[3] = g_bubble_px;
  for (int i = 0; i < 3; ++i) layer.position[i] = at[i];
  controller_math::FacePose(at, head, layer.orientation);
  layer.width = g_bubble_px / kPixelsPerMeter;
  layer.height = layer.width;
  layer.serial = g_bubble_serial;
  bwvr::XrScreen::StageCard(bwvr::kCardBubble, layer);
}

void BuildLook(Look* look) {
  memset(look, 0, sizeof(*look));
  look->count = g_count;
  look->hover = g_hover;
  look->pulled = -1;
  if (g_pull.state != kPullNone) {
    for (int i = 0; i < g_count; ++i) {
      if (g_items[i].type == g_pull.type) look->pulled = i;
    }
  }
  look->all = g_all;
  look->orbs = g_orbs && !BookBubbleFailed();
  look->shape = BookShape();
  look->order = BookOrder();
  look->scroll = g_look;
  look->fight = g_fight_book;
  for (int i = 0; i < g_count; ++i) {
    look->type[i] = g_items[i].type;
    look->can[i] = g_items[i].can;
    look->last[i] = g_items[i].last;
    look->gesture[i] = g_items[i].gesture;
  }
  if (g_count == 0) {
    wcscpy_s(look->title,
             g_fight_book ? L"No move now" : L"No miracle to ask for now");
    wcsncpy_s(look->note, g_empty_why, _TRUNCATE);
    return;
  }
  if (g_hover >= 0 && g_hover < g_count && IsNavKey(g_items[g_hover].type)) {
    const bool next = g_items[g_hover].type == kKeyNext;
    swprintf_s(look->title, L"%s: page %d of %d", next ? L"Next" : L"Back",
               TurnPage(g_all_page, g_pages, next) + 1, g_pages);
  } else if (g_hover >= 0 && g_hover < g_count) {
    const Item& item = g_items[g_hover];
    swprintf_s(look->title, L"%s%s", ItemName(item.type),
               item.last ? L" (again)" : L"");
    if (!item.can) wcsncpy_s(look->note, item.why, _TRUNCATE);
  } else if (g_fight_book) {
    wcscpy_s(look->title, L"Moves of the fight");
  } else if (AllBook()) {
    swprintf_s(look->title, L"Miracles %d of %d", g_all_page + 1, g_pages);
  } else {
    wcscpy_s(look->title, g_all ? L"Miracles: all (test)" : L"Miracles");
  }
  if (g_notice_until > NowSeconds() && look->note[0] == 0) {
    wcsncpy_s(look->note, g_notice, _TRUNCATE);
  }
}

// --- the debug switch ------------------------------------------------------------

// The flag of no limit that each site had before the switch set it.
struct SiteFlag {
  uint8_t* site;
  int32_t before;
};
SiteFlag g_flags[kSites * 2];
int g_flag_count = 0;
uint64_t g_all_next = 0;
bool g_all_said_no_site = false;

// The magic types of the 30 miracles of the game.
int MiracleMagicTypes(int out[kSeedTypes]) {
  int count = 0;
  for (int type = 0; type < kSeedTypes; ++type) {
    const int magic =
        *reinterpret_cast<const int32_t*>(SeedInfo(type) + kInfoMagic);
    if (magic < 0 || magic >= kMagicTypes) continue;
    bool seen = false;
    for (int k = 0; k < count; ++k) seen = seen || out[k] == magic;
    if (!seen) out[count++] = magic;
  }
  return count;
}

// Once a second while the switch is on: each town knows each miracle, its
// Worship Site has the icons, and each Worship Site of the player has no
// limit of prayer power. Each call of the game does nothing a second time.
void ApplyAll(const GameNow& g, uint64_t frame) {
  if (frame < g_all_next) return;
  g_all_next = frame + 60;
  if (!SameBytes(kTownAddMagic, kTownAddMagicBytes,
                 sizeof(kTownAddMagicBytes)) ||
      !SameBytes(kSiteAddTownSpells, kSiteAddTownSpellsBytes,
                 sizeof(kSiteAddTownSpellsBytes))) {
    return;
  }
  int magic[kSeedTypes];
  const int magic_count = MiracleMagicTypes(magic);
  uint8_t* towns[kMaxTowns];
  const int town_count = Towns(g.player, towns);
  for (int t = 0; t < town_count; ++t) {
    int added = 0;
    for (int k = 0; k < magic_count; ++k) {
      if (reinterpret_cast<IntArgFn>(kTownAddMagic)(towns[t], nullptr,
                                                    magic[k]) != 0) {
        ++added;
      }
    }
    uint8_t* site = At<uint8_t>(towns[t], kTownSite);
    int icons_before = 0, icons_after = 0;
    if (site != nullptr && !IsBadReadPtr(site, kSiteNoLimit + 4)) {
      uint8_t* icons[kMaxIcons];
      icons_before = Icons(site, icons);
      reinterpret_cast<PtrArgFn>(kSiteAddTownSpells)(site, nullptr, towns[t]);
      icons_after = Icons(site, icons);
    }
    if ((added > 0 || icons_after != icons_before) && LogRoom()) {
      ModLog("spell book   : debug_all_miracles=1: the town %p now knows %d "
             "more of the %d magic types of the miracles "
             "(Town::AddMagicTypesHeld), and its Worship Site %p has %d "
             "miracle icons (it had %d), frame %llu", towns[t], added,
             magic_count, site, icons_after, icons_before, frame);
    }
  }
  uint8_t* sites[kSites];
  const int site_count = Sites(g.player, sites);
  if (site_count == 0 && !g_all_said_no_site) {
    g_all_said_no_site = true;
    ModLog("spell book   : debug_all_miracles=1: the player has no Worship "
           "Site, so no miracle can come from the book, frame %llu", frame);
  }
  for (int s = 0; s < site_count; ++s) {
    int32_t* flag = reinterpret_cast<int32_t*>(sites[s] + kSiteNoLimit);
    if (*flag != 0) continue;
    bool known = false;
    for (int k = 0; k < g_flag_count; ++k) known = known || g_flags[k].site == sites[s];
    if (!known && g_flag_count < kSites * 2) {
      g_flags[g_flag_count].site = sites[s];
      g_flags[g_flag_count].before = *flag;
      ++g_flag_count;
    }
    *flag = 1;
    ModLog("spell book   : debug_all_miracles=1: the Worship Site %p has no "
           "limit of prayer power now (+0x108), frame %llu", sites[s], frame);
  }
}

// The switch goes to 0: each site gets its flag back.
void UndoAll(uint64_t frame) {
  GameNow g;
  if (!ReadGame(&g)) {
    g_flag_count = 0;
    return;
  }
  uint8_t* sites[kSites];
  const int site_count = Sites(g.player, sites);
  for (int k = 0; k < g_flag_count; ++k) {
    for (int s = 0; s < site_count; ++s) {
      if (sites[s] != g_flags[k].site) continue;
      *reinterpret_cast<int32_t*>(sites[s] + kSiteNoLimit) = g_flags[k].before;
      ModLog("spell book   : debug_all_miracles=0: the Worship Site %p has its "
             "limit of prayer power again. The miracles that the towns know "
             "stay, frame %llu", sites[s], frame);
    }
  }
  g_flag_count = 0;
}

// THE SAVE. A save writes the flag of no limit of each Worship Site. So
// before each save the sites get the flags that they had before the switch,
// and after the save the switch sets them again. The miracles that the towns
// know stay in the save (see docs/miracles.md, "What a save keeps").
int g_flags_for_save = 0;

void FlagsForSave(bool before_save) {
  GameNow g;
  if (g_flag_count == 0 || !ReadGame(&g)) {
    g_flags_for_save = 0;
    return;
  }
  uint8_t* sites[kSites];
  const int site_count = Sites(g.player, sites);
  int changed = 0;
  for (int k = 0; k < g_flag_count; ++k) {
    for (int s = 0; s < site_count; ++s) {
      if (sites[s] != g_flags[k].site) continue;
      int32_t* flag = reinterpret_cast<int32_t*>(sites[s] + kSiteNoLimit);
      const int32_t want = before_save ? g_flags[k].before : 1;
      if (*flag != want) {
        *flag = want;
        ++changed;
      }
    }
  }
  if (before_save) g_flags_for_save = changed;
  if (changed > 0 && LogRoom()) {
    ModLog("spell book   : debug_all_miracles=1: %s, %d Worship Sites %s the "
           "flag of no limit of prayer power that they had before the "
           "switch, frame %llu",
           before_save ? "before the save" : "after the save", changed,
           before_save ? "get back" : "lose again", ControllersFrameCount());
  }
}

// --- the frame -------------------------------------------------------------------

const char* const kCloseWords[] = {
    "", "", "", "the button", "the ring opened", "a dialog box or the game "
    "menu is up", "the pointing hand took a miracle", "the book cannot stay "
    "now", "a fight started or ended"};
const char kClosePalmWords[] = "the palm turned down";
const char kCloseMoveWords[] = "a press sent a move of the fight";

void SetNotice(const wchar_t* text) {
  wcsncpy_s(g_notice, text, _TRUNCATE);
  g_notice_until = NowSeconds() + kNoticeSeconds;
}

void Pluck(const GameNow& g, uint64_t frame, bool* plucked) {
  const int type = g_pluck_type;
  int index = -1;
  for (int i = 0; i < g_count; ++i) {
    if (g_items[i].type == type) index = i;
  }
  if (index < 0) return;
  const Item& item = g_items[index];
  if (AllBook() && item.can && TakeReady(g)) {
    // THE BOOK OF ALL MIRACLES: a miracle in the Hand goes out first, with
    // the game's own drop. The take then waits for the free Hand.
    const bool swap = !g.hand_ready;
    if (swap) MiracleBookCancel();
    g_request_type = type;
    g_request_frame = frame;
    ++g_plucks;
    *plucked = true;
    HapticsPulseHands(2, haptics_math::kActivate);
    AudioCue(kAudioCueRingChoose, g_left ? 0.4f : -0.4f);
    if (AllLog()) {
      ModLog("spell book   : all miracles: the pointing hand takes %s (seed "
             "type %d, power level %d, page %d of %d) from the book%s, frame "
             "%llu", NarrowName(type), TypeOfKey(type), LevelOfKey(type),
             g_all_page + 1, g_pages,
             swap ? ". A miracle is in the Hand, so the game's own drop takes "
                    "it out first"
                  : "",
             frame);
    }
    return;
  }
  if (item.can && g.hand_ready && CanRequest(g, type)) {
    g_request_type = type;
    g_request_frame = frame;
    ++g_plucks;
    *plucked = true;
    HapticsPulseHands(2, haptics_math::kActivate);
    AudioCue(kAudioCueRingChoose, g_left ? 0.4f : -0.4f);
    if (LogRoom()) {
      ModLog("spell book   : the pointing hand takes %s%s from the book, "
             "frame %llu", NarrowName(type), item.last ? " (the last miracle)"
                                                       : "", frame);
    }
    return;
  }
  ++g_refusals;
  HapticsPulseHands(2, haptics_math::kRefused);
  SetNotice(item.why[0] != 0 ? item.why : L"The game refuses it now");
  if (LogRoom()) {
    char why[64];
    size_t n = 0;
    for (const wchar_t* w = g_notice; *w != 0 && n + 1 < sizeof(why); ++w) {
      why[n++] = static_cast<char>(*w);
    }
    why[n] = 0;
    ModLog("spell book   : the pointing hand takes %s from the book, and the "
           "game refuses it: %s, frame %llu", NarrowName(type), why, frame);
  }
}

// The words of a wide text for the log.
void Narrow(const wchar_t* text, char* out, size_t size) {
  size_t n = 0;
  for (; *text != 0 && n + 1 < size; ++text) {
    out[n++] = static_cast<char>(*text);
  }
  out[n] = 0;
}

// A press on a move of the book of a fight.
void PluckMove(uint64_t frame, bool* plucked) {
  int index = -1;
  for (int i = 0; i < g_count; ++i) {
    if (g_items[i].type == g_pluck_type) index = i;
  }
  if (index < 0) return;
  const Item& item = g_items[index];
  const char* button =
      g_pluck_trigger ? "left button (the trigger)" : "right button (the grip)";
  if (item.can && GestureAirForce(item.gesture, "a press on the book")) {
    *plucked = true;
    g_move_type = item.type;
    g_move_frame = frame;
    g_move_at = NowSeconds();
    g_fight_hold_until = g_move_at + kBothSeconds;
    ++g_plucks;
    HapticsPulseHands(2, haptics_math::kActivate);
    AudioCue(kAudioCueRingChoose, g_left ? 0.4f : -0.4f);
    if (LogRoom()) {
      ModLog("spell book   : fight: a press of the %s on %s (gesture type %d). "
             "The book asks the game for the move, frame %llu", button,
             NarrowName(item.type), item.gesture, frame);
    }
    return;
  }
  ++g_refusals;
  HapticsPulseHands(2, haptics_math::kRefused);
  const wchar_t* words = item.can ? kWhyLate : item.why;
  SetNotice(words);
  if (LogRoom()) {
    char why[64];
    Narrow(words, why, sizeof(why));
    ModLog("spell book   : fight: a press of the %s on %s, and the move cannot "
           "go now: %s, frame %llu", button, NarrowName(item.type), why, frame);
  }
}

// After that press: the game takes the move in one of its next steps, or it
// does not take it in fight_math::kForceSeconds. A game that is paused makes
// no step, so the book has a limit of its own.
void WatchMove(uint64_t frame) {
  if (g_move_type < 0) return;
  const fight_math::Force force = GestureAirForceNow();
  const int type = g_move_type;
  if (force.state == fight_math::kForceTaken) {
    g_move_type = -1;
    ++g_moves_taken;
    if (LogRoom()) {
      ModLog("spell book   : fight: the game took %s, %llu frames after the "
             "press, frame %llu", NarrowName(type), frame - g_move_frame,
             frame);
    }
    return;
  }
  const bool late = force.state == fight_math::kForceLate ||
                    NowSeconds() - g_move_at > fight_math::kForceSeconds + 0.2;
  if (g_fight_now && !late) return;
  GestureAirForce(0, "");
  g_move_type = -1;
  char why[64] = "the fight ended";
  if (g_fight_now) {
    const wchar_t* words = g_fight_full    ? kWhyFull
                           : force.blocked ? kWhyLine
                                           : kWhyLate;
    ++g_refusals;
    HapticsPulseHands(2, haptics_math::kRefused);
    SetNotice(words);
    Narrow(words, why, sizeof(why));
  }
  if (LogRoom()) {
    ModLog("spell book   : fight: the game did not take %s: %s. The game %s, "
           "%llu frames after the press, frame %llu", NarrowName(type), why,
           force.asked ? "asked for its gesture" : "did not ask for its gesture",
           frame - g_move_frame, frame);
  }
}

// After a request: the Miracle comes into the Hand (the Grain state), or the
// icon charges first. One line when it comes, or when it did not come in 10 s.
void Watch(const GameNow& g, uint64_t frame) {
  if (g_watch_type < 0) return;
  if (g.grain) {
    ++g_arrived;
    if (LogRoom()) {
      ModLog("spell book   : the Miracle %s is in the Hand, %llu frames after "
             "the request, frame %llu", NarrowName(g_watch_type),
             frame - g_watch_frame, frame);
    }
    g_watch_type = -1;
    return;
  }
  if (frame - g_watch_frame > 600) {
    if (LogRoom()) {
      ModLog("spell book   : the Miracle %s did not come into the Hand in 600 "
             "frames after the request, frame %llu", NarrowName(g_watch_type),
             frame);
    }
    g_watch_type = -1;
  }
}

// --- the pull --------------------------------------------------------------------

float Dot3(const float a[3], const float b[3]) {
  return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

int ItemOfType(int type) {
  for (int i = 0; i < g_count; ++i) {
    if (g_items[i].type == type) return i;
  }
  return -1;
}

// The middle of the bubble of item i in its cell, in the room.
void CellPoint(int i, float out[3]) {
  float x = 0.0f, y = 0.0f;
  ItemCenter(g_layout, i, &x, &y);
  PointOn(g_plane, x, y, out);
}

// The buzz of the pull on both hands: the pointing hand at the strength, and
// the hand of the book at half of it. Each frame of the pull sends one, so
// the buzz does not stop while the hand pulls.
void PullBuzzNow(float share) {
  const float strength = PullBuzz(share);
  const float pct = static_cast<float>(HapticsPct()) * 0.01f;
  float amplitude = (0.03f + 0.42f * strength) * pct;
  if (amplitude > haptics_math::kMostAmplitude) {
    amplitude = haptics_math::kMostAmplitude;
  }
  if (!(amplitude > 0.0f)) return;
  ControllersGrabPulse(2, amplitude, 0.020f);
  ControllersGrabPulse(1, 0.5f * amplitude, 0.020f);
}

void StopPull() {
  g_pull.state = kPullNone;
  g_pull.type = -1;
}

// The grip closes on an item with the pull on. The miracle stays in the book
// until the hand pulls it out. A dim item is refused at once, as without the
// pull. False when the pull cannot start: then the grip takes at once.
bool StartPull(const GameNow& g, uint64_t frame) {
  const int index = ItemOfType(g_pluck_type);
  if (index < 0 || !g_have_plane || !g_items[index].can || !TakeReady(g) ||
      IsNavKey(g_items[index].type)) {
    return false;
  }
  float hand[3], turn[4], head[3];
  bool left = false;
  if (!ControllersCardPose(0, hand, turn, head, &left)) return false;
  if (!RasterBubble(g_items[index].type, g_layout)) return false;
  float cell[3];
  CellPoint(index, cell);
  g_pull.state = kPullOut;
  g_pull.type = g_items[index].type;
  g_pull.start_gap = controller_math::Distance(cell, hand);
  g_pull.share = 0.0f;
  g_pull.most = 0.0f;
  g_pull.landed = false;
  ++g_pulls;
  HapticsPulseHands(2, haptics_math::kTake);
  if (LogRoom()) {
    ModLog("spell book   : the pointing hand grips %s and pulls it out of the "
           "book: the hand is %.1f cm from its cell, and %d cm more takes it, "
           "frame %llu", NarrowName(g_pull.type), g_pull.start_gap * 100.0f,
           g_pull_cm, frame);
  }
  return true;
}

// One frame of a pull that runs: the snap, the release, or more buzz.
void PullStep(const GameNow& g, uint64_t frame, bool* plucked) {
  const int index = ItemOfType(g_pull.type);
  float hand[3], turn[4], head[3];
  bool left = false;
  if (index < 0 || !ControllersCardPose(0, hand, turn, head, &left)) {
    if (LogRoom()) {
      ModLog("spell book   : the pull of %s stops: %s, frame %llu",
             NarrowName(g_pull.type),
             index < 0 ? "the miracle left the book" : "the hand has no pose",
             frame);
    }
    StopPull();
    return;
  }
  float cell[3];
  CellPoint(index, cell);
  const float gap = controller_math::Distance(cell, hand);
  g_pull.share = PullShare(gap, g_pull.start_gap, g_pull_cm * 0.01f);
  if (g_pull.share > g_pull.most) g_pull.most = g_pull.share;
  if (InterlockedCompareExchange(&g_grip_claimed, 0, 0) == 0) {
    // The grip opened before the snap: the bubble springs back.
    float bubble[3];
    PullBubble(cell, hand, bubble);
    float d[3];
    for (int k = 0; k < 3; ++k) d[k] = bubble[k] - cell[k];
    g_pull.offset[0] = Dot3(d, g_plane.right);
    g_pull.offset[1] = Dot3(d, g_plane.up);
    g_pull.offset[2] = Dot3(d, g_plane.normal);
    g_pull.state = kPullBack;
    g_pull.back_at = NowSeconds();
    ++g_backs;
    HapticsPulseHands(2, haptics_math::kLetGo);
    if (LogRoom()) {
      ModLog("spell book   : the grip opens at %.0f percent of the pull (the "
             "most was %.0f percent), so %s springs back into the book, frame "
             "%llu", g_pull.share * 100.0f, g_pull.most * 100.0f,
             NarrowName(g_pull.type), frame);
    }
    return;
  }
  if (g_pull.share >= 1.0f) {
    const int type = g_pull.type;
    g_pluck_type = type;
    Pluck(g, frame, plucked);
    if (*plucked) {
      ++g_snaps;
      const float pct = static_cast<float>(HapticsPct()) * 0.01f;
      float amplitude = 0.65f * pct;
      if (amplitude > haptics_math::kMostAmplitude) {
        amplitude = haptics_math::kMostAmplitude;
      }
      if (amplitude > 0.0f) {
        ControllersGrabPulse(2, amplitude, 0.035f);
        ControllersGrabPulse(1, 0.4f * amplitude, 0.025f);
      }
      g_snap_type = type;
      g_snap_frame = frame;
      StopPull();
      if (LogRoom()) {
        ModLog("spell book   : %s snaps into the hand: the hand is %.1f cm "
               "from its cell, frame %llu", NarrowName(type), gap * 100.0f,
               frame);
      }
      return;
    }
    // The game refuses it now: the bubble goes back to the book.
    float d[3];
    for (int k = 0; k < 3; ++k) d[k] = (hand[k] - cell[k]) * kPullFollow;
    g_pull.offset[0] = Dot3(d, g_plane.right);
    g_pull.offset[1] = Dot3(d, g_plane.up);
    g_pull.offset[2] = Dot3(d, g_plane.normal);
    g_pull.state = kPullBack;
    g_pull.back_at = NowSeconds();
    ++g_backs;
    return;
  }
  PullBuzzNow(g_pull.share);
}

// The bubble of this frame at the point `at` of the room: the game's bubble
// in the world and its hole in the page, or the flat picture.
void PlaceBubble(int type, const float at[3], const float head[3],
                 uint64_t frame) {
  float world[3], units = 0.0f;
  if (g_game_bubble && !BookBubbleFailed() &&
      ControllersLocalToWorld(at, world, &units)) {
    BookBubbleShow(TypeOfKey(type), world, units, frame,
                   PowerUpOfLevel(LevelOfKey(type)));
    // card_ball_cut=1: the cut of hand_cut.cpp makes the hole for each eye,
    // the size of the bubble as that eye sees it. Else the book makes one
    // round hole for both eyes.
    if (HandCutBallOn()) {
      HandCutBall(at, kBubbleRadiusM);
    } else if (g_have_plane && BubbleHole(g_plane, head, at, kBubbleRadiusM,
                                          &g_hole)) {
      g_hole_frame = frame;
    }
    return;
  }
  StageBubble(at, head);
}

// THE MARK of the point of the pick (spell_book_point=1): while the grip
// point of the pointing hand is near the page, a small ring with a dot
// shows at its foot on the page. It fades with the distance from the page,
// and it is gone past the distance that keeps a pick (kKeepDepthM).
const float kMarkRadiusM = 0.004f;
const float kMarkDotM = 0.0015f;
const float kMarkMargin = 0.02f;

bool MarkShows() {
  if (!g_point || !g_point_valid || !g_have_plane) return false;
  const Layout l = LayoutFor(g_drawn.count, g_drawn.shape, g_drawn.order);
  return fabsf(g_point_at[2]) <= kKeepDepthM &&
         fabsf(g_point_at[0]) <= 0.5f * l.width_m + kMarkMargin &&
         fabsf(g_point_at[1]) <= 0.5f * l.height_m + kMarkMargin;
}

// The box of the pixels of the mark at the point of this frame: x0, y0, x1,
// y1, inside the picture.
void MarkBox(int box[4]) {
  const float cx = 0.5f * g_width_px + g_point_at[0] * kPixelsPerMeter;
  const float cy = 0.5f * g_height_px - g_point_at[1] * kPixelsPerMeter;
  const float outer = kMarkRadiusM * kPixelsPerMeter;
  box[0] = static_cast<int>(floorf(cx - outer - 1.0f));
  box[1] = static_cast<int>(floorf(cy - outer - 1.0f));
  box[2] = static_cast<int>(ceilf(cx + outer + 1.0f));
  box[3] = static_cast<int>(ceilf(cy + outer + 1.0f));
  if (box[0] < 0) box[0] = 0;
  if (box[1] < 0) box[1] = 0;
  if (box[2] > g_width_px) box[2] = g_width_px;
  if (box[3] > g_height_px) box[3] = g_height_px;
}

void DrawMark() {
  const float cx = 0.5f * g_width_px + g_point_at[0] * kPixelsPerMeter;
  const float cy = 0.5f * g_height_px - g_point_at[1] * kPixelsPerMeter;
  const float outer = kMarkRadiusM * kPixelsPerMeter;
  const float inner = outer - 3.0f;
  const float dot = kMarkDotM * kPixelsPerMeter;
  float a = 1.0f - fabsf(g_point_at[2]) / kKeepDepthM;
  if (a < 0.35f) a = 0.35f;
  const Rgb& ring = g_page ? kPageInk : kWhite;
  const Rgb& middle = g_page ? kPageHalo : kHalo;
  int box[4];
  MarkBox(box);
  for (int y = box[1]; y < box[3]; ++y) {
    uint8_t* row = g_staged + static_cast<size_t>(y) * kTexture * 4;
    for (int x = box[0]; x < box[2]; ++x) {
      const float dx = x + 0.5f - cx, dy = y + 0.5f - cy;
      const float r = sqrtf(dx * dx + dy * dy);
      const float band = hand_cut_math::MarkCover(r, outer) *
                         (1.0f - hand_cut_math::MarkCover(r, inner));
      Over(row + x * 4, ring, 0.85f * a * band);
      Over(row + x * 4, middle, a * hand_cut_math::MarkCover(r, dot));
    }
  }
}

// The book picture of this frame, with the hole of the game's bubble when it
// is in front of the page. The hole is clear in its middle and soft at its
// edge.
void StagePicture(uint64_t frame) {
  const bool holed = g_hole_frame == frame && g_hole_frame != 0;
  const bool marked = MarkShows();
  // A new place or strength of the mark, in whole pixels and steps of 1/16.
  int mark[3] = {0, 0, 0};
  if (marked) {
    mark[0] = static_cast<int>(floorf(g_point_at[0] * kPixelsPerMeter + 0.5f));
    mark[1] = static_cast<int>(floorf(g_point_at[1] * kPixelsPerMeter + 0.5f));
    mark[2] = static_cast<int>(fabsf(g_point_at[2]) / kKeepDepthM * 16.0f);
  }
  const bool mark_moved = marked != g_staged_marked ||
                          (marked && (mark[0] != g_mark_drawn[0] ||
                                      mark[1] != g_mark_drawn[1] ||
                                      mark[2] != g_mark_drawn[2]));
  const bool recopy = g_staged_new || holed || g_staged_holed || mark_moved;
  if (recopy) {
    // Only the mark moved: the clean page goes back only in the box of the
    // old mark, of the new mark and of the holes of the hand cut, and the
    // cut gets that box (HandCutOffer). Else the whole page.
    const bool part = !g_staged_new && !holed && !g_staged_holed;
    int box[4] = {0, 0, g_width_px, g_height_px};
    if (part) {
      box[0] = g_width_px;
      box[1] = g_height_px;
      box[2] = 0;
      box[3] = 0;
      int add[3][4];
      int n = 0;
      if (g_staged_marked) {
        for (int k = 0; k < 4; ++k) add[n][k] = g_mark_box[k];
        ++n;
      }
      if (marked) MarkBox(add[n++]);
      if (HandCutHoles(g_staged, add[n])) ++n;
      for (int i = 0; i < n; ++i) {
        if (add[i][0] >= add[i][2] || add[i][1] >= add[i][3]) continue;
        if (add[i][0] < box[0]) box[0] = add[i][0];
        if (add[i][1] < box[1]) box[1] = add[i][1];
        if (add[i][2] > box[2]) box[2] = add[i][2];
        if (add[i][3] > box[3]) box[3] = add[i][3];
      }
      if (box[0] < 0) box[0] = 0;
      if (box[1] < 0) box[1] = 0;
      if (box[2] > g_width_px) box[2] = g_width_px;
      if (box[3] > g_height_px) box[3] = g_height_px;
      if (box[0] >= box[2] || box[1] >= box[3]) {
        box[0] = box[1] = box[2] = box[3] = 0;
      }
    }
    g_staged_changed_from = g_staged_serial;
    g_staged_part = part;
    for (int k = 0; k < 4; ++k) g_staged_changed[k] = box[k];
    g_staged_new = false;
    g_staged_serial = bwvr::XrScreen::NewCardSerial();
    for (int y = box[1]; y < box[3]; ++y) {
      memcpy(g_staged + (static_cast<size_t>(y) * kTexture + box[0]) * 4,
             g_base + (static_cast<size_t>(y) * kTexture + box[0]) * 4,
             static_cast<size_t>(box[2] - box[0]) * 4);
    }
  }
  g_staged_holed = holed;
  g_staged_marked = marked;
  for (int k = 0; k < 3; ++k) g_mark_drawn[k] = mark[k];
  if (recopy && marked) {
    DrawMark();
    MarkBox(g_mark_box);
  }
  if (!holed) return;
  const float cx = 0.5f * g_width_px + g_hole.x * kPixelsPerMeter;
  const float cy = 0.5f * g_height_px - g_hole.y * kPixelsPerMeter;
  const float r = g_hole.r * kPixelsPerMeter;
  const float edge = 3.0f;
  const int x0 = static_cast<int>(floorf(cx - r - edge));
  const int x1 = static_cast<int>(ceilf(cx + r + edge));
  const int y0 = static_cast<int>(floorf(cy - r - edge));
  const int y1 = static_cast<int>(ceilf(cy + r + edge));
  for (int y = y0 < 0 ? 0 : y0; y < y1 && y < g_height_px; ++y) {
    const float py = static_cast<float>(y) + 0.5f;
    uint8_t* row = g_staged + static_cast<size_t>(y) * kTexture * 4;
    for (int x = x0 < 0 ? 0 : x0; x < x1 && x < g_width_px; ++x) {
      const float px = static_cast<float>(x) + 0.5f;
      const float d = sqrtf((px - cx) * (px - cx) + (py - cy) * (py - cy));
      const float keep = Clamp01((d - r) / edge + 0.5f);
      if (keep >= 1.0f) continue;
      uint8_t* out = row + x * 4;
      for (int k = 0; k < 4; ++k) {
        out[k] = static_cast<uint8_t>(out[k] * keep + 0.5f);
      }
    }
  }
}

// The bubble of this frame: out with the hand, on its way back, or in the
// hand after the snap.
void ShowBubble(const GameNow* g, uint64_t frame) {
  float hand[3], turn[4], head[3];
  bool left = false;
  if (!ControllersCardPose(0, hand, turn, head, &left)) return;
  if (g_snap_type >= 0) {
    if ((g != nullptr && g->grain) || frame - g_snap_frame > kSnapFrames) {
      g_snap_type = -1;
      return;
    }
    PlaceBubble(g_snap_type, hand, head, frame);
    return;
  }
  if (g_pull.state == kPullNone || !g_have_plane) return;
  const int index = ItemOfType(g_pull.type);
  if (index < 0) {
    StopPull();
    return;
  }
  float cell[3];
  CellPoint(index, cell);
  float at[3];
  if (g_pull.state == kPullOut) {
    PullBubble(cell, hand, at);
  } else {
    const float t = static_cast<float>(NowSeconds() - g_pull.back_at);
    if (t >= kBackSeconds) {
      StopPull();
      return;
    }
    if (!g_pull.landed && t >= BackLandSeconds()) {
      // The bubble is back in its cell: a light tick on the hand of the
      // book.
      g_pull.landed = true;
      HapticsPulseHands(1, haptics_math::kTick);
    }
    const float scale = BackScale(t);
    for (int k = 0; k < 3; ++k) {
      at[k] = cell[k] + (g_plane.right[k] * g_pull.offset[0] +
                         g_plane.up[k] * g_pull.offset[1] +
                         g_plane.normal[k] * g_pull.offset[2]) *
                            scale;
    }
  }
  PlaceBubble(g_pull.type, at, head, frame);
}

// THE ORBS of this frame: the game draws the orb of each item at the middle
// of its bubble on the plane of the book, with the radius of the bubble. The
// item whose bubble is out of the book has no orb in its cell.
uint64_t g_orb_frames = 0;
bool g_said_orbs = false;

void ShowOrbs(const Look& look, uint64_t frame) {
  if (!look.orbs || !g_have_plane) return;
  const Layout l = LayoutFor(look.count, look.shape, look.order);
  int shown = 0;
  for (int i = 0; i < look.count; ++i) {
    if (i == look.pulled || !IsOrbKey(look.type[i])) continue;
    float x = 0.0f, y = 0.0f;
    OrbCenter(l, i, &x, &y);
    float at[3], world[3], units = 0.0f;
    PointOn(g_plane, x, y, at);
    if (!ControllersLocalToWorld(at, world, &units)) return;
    BookBubbleShowOrb(TypeOfKey(look.type[i]), world,
                      kBubbleShare * l.cell_m * units, frame,
                      PowerUpOfLevel(LevelOfKey(look.type[i])));
    ++shown;
  }
  if (shown > 0) ++g_orb_frames;
  if (shown > 0 && !g_said_orbs) {
    g_said_orbs = true;
    ModLog("spell book   : the game draws %d orbs in the cells of the book, "
           "each %.1f cm across, frame %llu", shown,
           2.0f * kBubbleShare * l.cell_m * 100.0f, frame);
  }
}

}  // namespace

bool IsCreatureType(int type) {
  if (type < 0 || type >= kSeedTypes) return false;
  return *reinterpret_cast<const int32_t*>(SeedInfo(type) + kInfoGestures) ==
         2;
}

bool SpellBookButtonOn() {
  ReadSettings();
  return g_on && g_game_ok && ControllersButtonLayout() != 0;
}

bool SpellBookOpen() { return g_open; }

bool SpellBookPalmOn() {
  ReadSettings();
  return g_on && g_game_ok && g_palm;
}

bool SpellBookCanOpen() {
  ReadSettings();
  if (!g_on || g_open || RadialMenuShows()) return false;
  RingHand hand;
  return ControllersRingHand(&hand) && hand.active && hand.usable &&
         hand.book_face && !hand.dialog;
}

bool SpellBookTapOn() {
  ReadSettings();
  return g_on && g_game_ok && g_tap_b;
}

bool SpellBookTapCanOpen() {
  ReadSettings();
  if (!SpellBookTapOn() || g_open || RadialMenuShows()) return false;
  RingHand hand;
  return ControllersRingHand(&hand) && hand.active && hand.usable &&
         !hand.dialog;
}

bool SpellBookFightNow() { return g_fight_now; }

// The hand is on the page of the book of a fight, or a press there sent a
// move a moment ago.
bool SpellBookOnFightPage() {
  if (NowSeconds() < g_fight_hold_until) return true;
  return g_open && g_fight_book && g_have_plane && g_point_valid &&
         OnPage(g_layout, g_point_at);
}

int SpellBookFightValue() {
  ReadSettings();
  return g_game_ok && GestureAirCanForce() ? (g_fight_on ? 1 : 0)
                                           : kDebugCannot;
}

void SpellBookFightChange(const char* by) {
  ReadSettings();
  g_fight_on = !g_fight_on;
  ControllersGrabPulse(1, 0.5f, g_fight_on ? 0.40f : 0.08f);
  ModLog("spell book   : %s: spell_book_fight=%d. %s, frame %llu", by,
         g_fight_on ? 1 : 0,
         g_fight_on ? "In a fight the book has the moves of the fight"
                    : "In a fight the book has the miracles of the Worship "
                      "Sites",
         ControllersFrameCount());
}

void SpellBookTapB(float seconds, float moved_m) {
  ReadSettings();
  if (!g_on || !g_tap_b) return;
  g_tap_ms = seconds * 1000.0f;
  g_tap_cm = moved_m * 100.0f;
  if (!miracle_math::CancelTap(seconds, moved_m, g_tap_limit_ms * 0.001f,
                               0.05f)) {
    return;
  }
  g_tap_asked = true;
}

int SpellBookTapValue() {
  ReadSettings();
  return g_tap_b ? 1 : 0;
}

void SpellBookTapChange(const char* by) {
  ReadSettings();
  g_tap_b = !g_tap_b;
  g_tap_asked = false;
  ModLog("spell book   : %s: spell_book_b=%d. %s", by, g_tap_b ? 1 : 0,
         g_tap_b ? "A tap of B opens and closes the book"
                 : "A tap of B does not open the book");
}

int SpellBookRingValue() {
  ReadSettings();
  return g_ring ? 1 : 0;
}

void SpellBookRingChange(const char* by) {
  ReadSettings();
  g_ring = !g_ring;
  g_have_drawn = false;
  g_hover = -1;
  g_hover_type = -1;
  ModLog("spell book   : %s: spell_book_ring=%d", by, g_ring ? 1 : 0);
}

int SpellBookRingOrderValue() {
  ReadSettings();
  return g_ring_order ? 1 : 0;
}

void SpellBookRingOrderChange(const char* by) {
  ReadSettings();
  g_ring_order = !g_ring_order;
  g_have_drawn = false;
  g_hover = -1;
  g_hover_type = -1;
  ModLog("spell book   : %s: spell_book_ring_order=%d. %s", by,
         g_ring_order ? 1 : 0,
         g_ring_order ? "The miracles of a ring are in the reading order"
                      : "The miracles of a ring go clockwise");
}

void SpellBookWarm() {
  // The keys only: the settings of the book belong to the frame thread.
  if (IniKey("spell_book_look", 1) == 0 || IniKey("hint_card_style", 1) == 0) {
    return;
  }
  // A ring of 1 to 6 items and a page of the book of all miracles have the
  // same size.
  const Layout l = LayoutFor(kPageCells, kShapeRingPage);
  const int w = PictureWidth(l, true), h = PictureHeight(l, true);
  const card_scroll::Picture frame = {g_frame, kTexture, w, h};
  card_scroll::Scroll(frame, kScrollPadX + kScrollPaperIn, kScrollRollTop,
                      w - kScrollPadX - kScrollPaperIn, h - kScrollRollBottom,
                      5);
  g_frame_w = w;
  g_frame_h = h;
}

int SpellBookLookValue() {
  ReadSettings();
  return g_look ? 1 : 0;
}

void SpellBookLookChange(const char* by) {
  ReadSettings();
  g_look = !g_look;
  g_have_drawn = false;
  ModLog("spell book   : %s: spell_book_look=%d. %s", by, g_look ? 1 : 0,
         g_look ? "The book is a scroll with sockets"
                : "The book is a flat page");
}

int SpellBookPalmValue() {
  ReadSettings();
  return g_palm ? 1 : 0;
}

void SpellBookPalmChange(const char* by) {
  ReadSettings();
  g_palm = !g_palm;
  ModLog("spell book   : %s: spell_book_palm=%d. %s", by, g_palm ? 1 : 0,
         g_palm ? "The palm that turns up opens the book"
                : "The palm does not open the book");
}

int SpellBookSiteMiracles(int out[], int most) {
  ReadSettings();
  GameNow g;
  if (!ReadGame(&g)) return 0;
  uint8_t* sites[kSites];
  const int site_count = Sites(g.player, sites);
  bool seen[kSeedTypes] = {};
  int found = 0;
  for (int s = 0; s < site_count; ++s) {
    uint8_t* icons[kMaxIcons];
    const int count = Icons(sites[s], icons);
    for (int i = 0; i < count && found < most; ++i) {
      const int type = SeedTypeOf(icons[i]);
      if (type < 0 || seen[type]) continue;
      if (reinterpret_cast<VirtualIntFn>(VTable(icons[i])[kIconOn / 4])(
              icons[i], nullptr) != 1) {
        continue;
      }
      seen[type] = true;
      out[found++] = type;
    }
  }
  return site_count > 0 ? found : -1;
}

int SpellBookChain(int seed, int out[3]) {
  if (seed < 0 || seed >= kSeedTypes) return 0;
  int n = 0;
  for (int k = 0; k < 3; ++k) {
    const int gesture = *reinterpret_cast<const int32_t*>(
        SeedInfo(seed) + kInfoGestures + 4 * k);
    if (gesture > 0 && gesture < kGestureTypes) out[n++] = gesture;
  }
  return n;
}

const wchar_t* SpellBookSeedName(int seed) {
  if (seed < 0 || seed >= kSeedTypes) return L"";
  return kSeedName[seed];
}

void SpellBookFrame() {
  ReadSettings();
  const uint64_t frame = ControllersFrameCount();
  GameNow g;
  const bool have_game = ReadGame(&g);
  if (have_game && g_all) ApplyAll(g, frame);
  if (have_game) Watch(g, frame);
  g_fight_now = g_on && g_fight_on && have_game && GestureAirCanForce() &&
                FightViewOwnFight(&g_fight_full);
  if (!g_fight_now) g_fight_full = false;
  WatchMove(frame);
  if (!g_on || !g_game_ok) {
    g_open = false;
    g_fight_book = false;
    return;
  }
  RingHand hand;
  const bool have_hand = ControllersRingHand(&hand);
  // The first face button of the hand that does not point. A button that is
  // down when the hand wakes is not a press.
  bool press = false;
  if (have_hand && hand.active && hand.book_face) {
    const bool raw = hand.book_button;
    if (!raw) g_button_seen_up = true;
    const bool down = raw && g_button_seen_up;
    press = down && !g_button_before;
    g_button_before = down;
  } else {
    g_button_seen_up = false;
    g_button_before = false;
  }
  // The book can be open: the hand and the game let the player ask for a
  // miracle. The first face button opens it only on a controller where that
  // button has the job of the book, and the tap of B on each controller.
  const bool can_stay = have_hand && hand.active && hand.usable &&
                        have_game && !g.temple && !g.cutscene &&
                        !CutsceneWindowFlat();
  // THE TAP OF B (spell_book_b=1). A tap with a miracle in the Hand takes
  // the miracle out (miracle.cpp), so it does not open the book. A tap where
  // the book cannot open does nothing, with no pulse: B has other jobs there.
  if (g_tap_asked) {
    g_tap_asked = false;
    const char* skip = nullptr;
    if (have_game && g.grain) {
      skip = "a miracle is in the Hand, so the tap takes it out";
    } else if (!g_open && (!can_stay || RadialMenuShows() ||
                           (have_hand && hand.dialog))) {
      skip = "the book cannot open now";
    }
    if (skip == nullptr) {
      press = true;
      ++g_taps;
    }
    if (LogRoom()) {
      ModLog("spell book   : a tap of B (%.0f ms, the hand moved %.1f cm) %s, "
             "frame %llu", g_tap_ms, g_tap_cm,
             skip != nullptr ? skip
             : g_open        ? "closes the book"
                             : "opens the book",
             frame);
    }
  }
  OpenInput in = {};
  in.press = press;
  in.can_open = can_stay && (hand.book_face || g_tap_b);
  in.ring = RadialMenuShows();
  in.menu = have_hand && hand.dialog;
  in.changed = g_open && g_fight_now != g_fight_book;
  // The palm that turns up (spell_book_palm=1). It opens the book only when
  // a press could open it, when the hand holds nothing (no grip on the land,
  // no grip, no ring), and when the row of the gestures does not want the
  // palm (GesturePanelWantsPalm). It closes only a book that it opened.
  bool palm_open = false, palm_close = false;
  if (g_palm) {
    float palm_grip[3], palm_turn[4], palm_head[3];
    bool palm_left = true;
    const bool palm_pose =
        have_hand && hand.active &&
        ControllersCardPose(1, palm_grip, palm_turn, palm_head, &palm_left);
    const float cos_up =
        palm_pose ? gesture_panel_math::PalmUp(palm_turn, palm_left) : -1.0f;
    const bool free = in.can_open && !in.ring && !in.menu &&
                      !hand.grab_held && !hand.button &&
                      hand.squeeze < 0.5f && hand.trigger < 0.5f &&
                      !GesturePanelWantsPalm();
    const int step = gesture_panel_math::PalmBookStep(
        &g_palm_book, cos_up, free, g_open, g_open_by_palm,
        g_pull.state == kPullOut, NowSeconds());
    palm_open = step == gesture_panel_math::kPalmOpen && !press;
    palm_close = step == gesture_panel_math::kPalmClose && !press;
  }
  if (palm_open) in.press = true;
  bool plucked = false;
  if (InterlockedExchange(&g_pluck_asked, 0) != 0 && g_open && have_game &&
      g_pull.state == kPullNone && !in.changed) {
    if (g_fight_book) {
      PluckMove(frame, &plucked);
    } else if (IsNavKey(g_pluck_type)) {
      // THE TURN OF THE PAGE: the grip on the cell "Back" or "Next". The
      // book stays open, and the hand stays on the cell.
      const bool next = g_pluck_type == kKeyNext;
      g_all_page = TurnPage(g_all_page, g_pages, next);
      HapticsPulseHands(2, haptics_math::kTick);
      AudioCue(kAudioCueRingMove, g_left ? 0.4f : -0.4f);
      if (AllLog()) {
        ModLog("spell book   : all miracles: the grip on \"%s\" turns the book "
               "to page %d of %d, frame %llu", next ? "Next" : "Back",
               g_all_page + 1, g_pages, frame);
      }
    } else if (g_pull_cm <= 0 || !StartPull(g, frame)) {
      Pluck(g, frame, &plucked);
    }
  }
  if (g_pull.state == kPullOut && g_open && have_game && !in.changed) {
    PullStep(g, frame, &plucked);
  }
  in.plucked = plucked;
  const bool was_open = g_open;
  int event = OpenStep(&g_open, in);
  bool closed_by_palm = false;
  if (event == kNothing && palm_close && g_open) {
    g_open = false;
    closed_by_palm = true;
    event = kClosedButton;
  }
  if (event == kOpened) {
    g_open_by_palm = palm_open;
    g_fight_book = g_fight_now;
    g_point_valid = false;
    if (palm_open) ++g_palm_opens;
    ++g_opens;
    g_left = hand.left;
    g_hover = -1;
    g_hover_type = -1;
    g_notice_until = 0.0;
    g_test_item = 0;
    HapticsPulseHands(1, haptics_math::kTick);
  } else if (event == kRefused) {
    ++g_refusals;
    HapticsPulseHands(1, haptics_math::kRefused);
    if (LogRoom()) {
      ModLog("spell book   : the book does not open: %s, frame %llu",
             !have_hand || !hand.active ? "the hand has no pose"
             : !hand.usable             ? "the controllers cannot act now"
             : in.menu                  ? "a dialog box or the game menu is up"
             : in.ring                  ? "the ring shows"
             : !have_game               ? "no game runs"
             : g.temple                 ? "the player is in the Temple"
                                        : "a cut scene plays",
             frame);
    }
  } else if (event != kNothing) {
    ++g_closes;
    // The words of the book go with the book. Only a take keeps its notice:
    // the refusal of the game comes after the book closed.
    if (event != kClosedPluck) g_notice_until = 0.0;
    if (closed_by_palm) ++g_palm_closes;
    g_open_by_palm = false;
    if (event == kClosedButton) HapticsPulseHands(1, haptics_math::kTick);
    if (LogRoom()) {
      ModLog("spell book   : the book closes: %s, frame %llu",
             closed_by_palm                          ? kClosePalmWords
             : g_fight_book && event == kClosedPluck ? kCloseMoveWords
                                                     : kCloseWords[event],
             frame);
    }
  }
  if (!g_open) {
    g_hover = -1;
    g_hover_type = -1;
    g_fight_book = false;
    if (g_pull.state != kPullNone) {
      if (LogRoom()) {
        ModLog("spell book   : the book closes while the hand pulls %s, so "
               "the miracle stays in the book, frame %llu",
               NarrowName(g_pull.type), frame);
      }
      StopPull();
    }
    if (was_open) g_have_plane = false;
    ShowBubble(have_game ? &g : nullptr, frame);
    return;
  }

  // The list of the game, the place of the book, and the pick.
  ReadShapes();
  BuildList(g);
  g_layout = LayoutFor(g_count, BookShape(), BookOrder());
  float grip[3], orientation[4], head[3];
  bool left = true;
  if (!ControllersCardPose(1, grip, orientation, head, &left)) return;
  float center[3];
  BookCenter(grip, orientation, left, center);
  PlaneAt(center, head, &g_plane);
  g_have_plane = true;
  if (event == kOpened && LogRoom()) {
    char words[1024] = "";
    for (int i = 0; i < g_count; ++i) {
      char one[64];
      sprintf_s(one, "%s%s%s", i > 0 ? ", " : "", NarrowName(g_items[i].type),
                g_items[i].can ? "" : " (dim)");
      strncat_s(words, one, _TRUNCATE);
    }
    char empty[64] = "";
    if (g_count == 0) {
      size_t n = 0;
      for (const wchar_t* w = g_empty_why; *w != 0 && n + 1 < sizeof(empty);
           ++w) {
        empty[n++] = static_cast<char>(*w);
      }
      empty[n] = 0;
    }
    ModLog("spell book   : the book opens over the %s hand%s, at %.3f %.3f "
           "%.3f m, %.0f cm from the head, %.0f by %.0f cm. %d %s: "
           "%s%s, frame %llu", left ? "left" : "right",
           g_open_by_palm ? ", because its palm turned up" : "", center[0],
           center[1],
           center[2], controller_math::Distance(center, head) * 100.0f,
           g_layout.width_m * 100.0f, g_layout.height_m * 100.0f, g_count,
           g_fight_book ? "moves of the fight" : "miracles",
           g_count > 0 ? words : "none. ", empty, frame);
  }
  // THE BOOK OF ALL MIRACLES: the page and what the towns know, at each open
  // and at each turn of the page.
  {
    static int said_page = -1;
    if (!AllBook()) said_page = -1;
    if (AllBook() && (event == kOpened || said_page != g_all_page) &&
        AllLog()) {
      said_page = g_all_page;
      char words[400] = "";
      for (int i = 0; i < g_count; ++i) {
        if (g_items[i].type < 0 || IsNavKey(g_items[i].type)) continue;
        char one[64];
        sprintf_s(one, "%s%s", words[0] != 0 ? ", " : "",
                  NarrowName(g_items[i].type));
        strncat_s(words, one, _TRUNCATE);
      }
      char town[600];
      TownWords(g, town, sizeof(town));
      ModLog("spell book   : all miracles (debug_all_book=1): the book has %d "
             "miracles and power levels on %d pages. Page %d: %s. The town "
             "is as before: %s, frame %llu", g_all_count, g_pages,
             g_all_page + 1, words, town, frame);
    }
  }
  // The item under the pointing hand: the item of the last frame keeps its
  // place by its type, so a change of the list does not move the pick.
  int current = -1;
  for (int i = 0; i < g_count; ++i) {
    if (g_items[i].type == g_hover_type) current = i;
  }
  float point[3], point_turn[4], unused_head[3];
  bool unused_left = false;
  int hover = -1;
  g_point_valid = false;
  if (g_pull.state != kPullNone) {
    // While the bubble is out of the book, or on its way back, the pick
    // stays on its item.
    hover = ItemOfType(g_pull.type);
  } else if (ControllersCardPose(0, point, point_turn, unused_head,
                                 &unused_left)) {
    float in_plane[3];
    InPlane(g_plane, point, in_plane);
    hover = Pick(g_layout, in_plane, current);
    // A cell of the book of all miracles with nothing in it picks nothing.
    if (hover >= 0 && hover < g_count && g_items[hover].type == kKeyEmpty) {
      hover = -1;
    }
    g_point_valid = true;
    for (int i = 0; i < 3; ++i) g_point_at[i] = in_plane[i];
  }
  const int hover_type = hover >= 0 ? g_items[hover].type : -1;
  if (hover_type != g_hover_type) {
    if (hover >= 0) {
      // A light pulse on the pointing hand and a soft sound when the
      // highlight goes to a new item.
      HapticsPulseHands(2, haptics_math::kTick);
      AudioCue(kAudioCueRingMove, g_left ? 0.4f : -0.4f);
    }
    if (LogRoom()) {
      if (hover >= 0) {
        ModLog("spell book   : the pointing hand is at %s%s, frame %llu",
               NarrowName(hover_type),
               g_items[hover].can ? ""
               : g_fight_book     ? ", which cannot go now"
                                  : ", which the game refuses now",
               frame);
      } else {
        ModLog("spell book   : the pointing hand is at no miracle of the "
               "book, frame %llu", frame);
      }
    }
  }
  g_hover = hover;
  g_hover_type = hover_type;

  // The picture of this frame.
  Look look;
  BuildLook(&look);
  if (!g_have_drawn || !SameLook(look, g_drawn)) Raster(look);
  ShowBubble(have_game ? &g : nullptr, frame);
  if (!g_have_drawn || g_raster_failed ||
      bwvr::XrScreen::CardFailed(bwvr::kCardRing) || RadialMenuShows()) {
    return;
  }
  ShowOrbs(g_drawn, frame);
  StagePicture(frame);
  bwvr::CardLayer layer = {};
  layer.visible = true;
  layer.pixels = g_staged;
  layer.texture_width = kTexture;
  layer.texture_height = kTexture;
  layer.rect[0] = 0;
  layer.rect[1] = 0;
  layer.rect[2] = g_width_px;
  layer.rect[3] = g_height_px;
  for (int i = 0; i < 3; ++i) layer.position[i] = g_plane.center[i];
  for (int i = 0; i < 4; ++i) layer.orientation[i] = g_plane.orientation[i];
  layer.width = g_width_px / kPixelsPerMeter;
  layer.height = g_height_px / kPixelsPerMeter;
  layer.serial = g_staged_serial;
  bwvr::XrScreen::StageCard(bwvr::kCardRing, layer);
  HandCutOffer(layer, g_staged_right, "spell book",
               g_staged_part ? g_staged_changed : nullptr,
               g_staged_changed_from);
}

bool SpellBookHidesGlow() { return g_open && g_point; }

bool SpellBookPumpGrip(bool grip_down) {
  if (!g_on) return false;
  bool pluck = false;
  const bool page = SpellBookOnFightPage();
  const bool claim =
      GripStep(&g_grip, grip_down, g_open || page, g_hover, &pluck, page);
  InterlockedExchange(&g_grip_claimed, claim ? 1 : 0);
  if (pluck) {
    g_pluck_type = g_hover_type;
    g_pluck_trigger = false;
    InterlockedExchange(&g_pluck_asked, 1);
  }
  return claim;
}

bool SpellBookPumpTrigger(bool trigger_down) {
  // Outside a fight the trigger is the game's. Each pump has its step, so a
  // trigger that is down when the book opens is no press.
  bool pluck = false;
  const bool page = g_on && SpellBookOnFightPage();
  const bool claim =
      GripStep(&g_trigger, trigger_down, page, g_hover, &pluck, page);
  if (pluck) {
    g_pluck_type = g_hover_type;
    g_pluck_trigger = true;
    InterlockedExchange(&g_pluck_asked, 1);
  }
  return claim;
}

void SpellBookInterfaceStep(void* face_in) {
  if (g_request_type < 0) return;
  const int type = g_request_type;
  g_request_type = -1;
  GameNow g;
  if (!ReadGame(&g) || g.face != face_in) return;
  const uint64_t frame = ControllersFrameCount();
  // THE BOOK OF ALL MIRACLES: each take comes into the Hand with the
  // function of the script, also a miracle with an icon, so the take does
  // not depend on the town, the icons, the prayer power or the influence.
  // After a take while a miracle was in the Hand, the take waits for the
  // game's drop of that miracle.
  const int type_of = TypeOfKey(type), level = LevelOfKey(type);
  if (AllBook()) {
    if (!g.hand_ready && g.grain && frame - g_request_frame < kSwapFrames) {
      g_request_type = type;
      return;
    }
    // The game takes the power up: -1 for the plain miracle, 0 for its
    // "Increase" and 1 for its "Extreme" (spell_book_math::PowerUpOfLevel).
    const int power_up = PowerUpOfLevel(level);
    void* seed = nullptr;
    if (g.hand_ready && KeyOk(type)) {
      seed = reinterpret_cast<IntoHandFn>(kIntoHand)(g.status, type_of,
                                                     power_up, 1.0f);
    }
    Tally& tally = g_tally[type];
    if (seed == nullptr) {
      ++g_refusals;
      ++tally.take_refused;
      tally.why = !g.hand_ready ? "the Hand was not free"
                                : "CreateSpellIntoHand gave no seed";
      HapticsPulseHands(2, haptics_math::kRefused);
      SetNotice(!g.hand_ready ? L"The Hand must be empty"
                              : L"The game refuses it now");
    } else {
      ++g_requests;
      ++tally.takes;
      g_book_key = type;
      g_watch_type = type;
      g_watch_frame = frame;
    }
    g_tally_new = true;
    // The cast rule of the magic info (GMagicInfo+0x34, fn_005FB5D0): where
    // the game lets the miracle act. A cast at the land also needs the land
    // point inside the influence of the player (FUN_005D1560).
    int rule = -1, magic = 0;
    if (KeyOk(type)) {
      magic = *reinterpret_cast<const int32_t*>(SeedInfo(type_of) +
                                                kInfoMagic + 4 * level);
      void* const* infos = reinterpret_cast<void* const*>(kMagicInfos);
      if (magic > 0 && magic < kMagicTypes &&
          !IsBadReadPtr(infos + magic, 4) && infos[magic] != nullptr &&
          !IsBadReadPtr(static_cast<const uint8_t*>(infos[magic]) +
                            kMagicCastRule, 4)) {
        rule = *reinterpret_cast<const int32_t*>(
            static_cast<const uint8_t*>(infos[magic]) + kMagicCastRule);
      }
    }
    if (AllLog()) {
      ModLog("spell book   : all miracles: %s (seed type %d, power level %d, "
             "power up %d, magic type %d, cast rule %d: %s) %s with "
             "OneOffSpellSeed::CreateSpellIntoHand: the seed %p, %llu frames "
             "after the take, frame %llu", NarrowName(type), type_of, level,
             power_up, magic, rule,
             rule == 0   ? "anywhere"
             : rule == 1 ? "on land"
             : rule == 2 ? "inside the influence"
             : rule == 3 ? "on land inside the influence"
                         : "not known",
             seed != nullptr ? "goes into the Hand" : "does not go into the Hand",
             seed, frame - g_request_frame, frame);
    }
    return;
  }
  // The same tests as the end of a chain of gestures: the Hand is free, and
  // a Worship Site has an icon of the miracle that the player can ask for.
  if (!g.hand_ready || !CanRequest(g, type)) {
    ++g_refusals;
    HapticsPulseHands(2, haptics_math::kRefused);
    SetNotice(!g.hand_ready ? L"The Hand must be empty"
                            : L"The game refuses it now");
    if (LogRoom()) {
      ModLog("spell book   : the request of %s does not go to the game: %s, "
             "frame %llu", NarrowName(type),
             !g.hand_ready ? "the Hand is not free" : "the game test says no",
             frame);
    }
    return;
  }
  reinterpret_cast<SendPacketFn>(kSendPacket)(g.game, nullptr, kPacketRequest,
                                              type, 0);
  ++g_requests;
  g_watch_type = type;
  g_watch_frame = frame;
  if (LogRoom()) {
    ModLog("spell book   : the request of %s goes to the game: packet 0x25 "
           "with the seed type %d, as at the end of a chain of gestures, "
           "%llu frames after the take, frame %llu", NarrowName(type), type,
           frame - g_request_frame, frame);
  }
}

int SpellBookHint(MiracleLine lines[kMiracleLines]) {
  const bool notice = g_notice_until > NowSeconds();
  if (!g_open && !notice) return 0;
  static wchar_t take[64];
  static wchar_t dim[96];
  int count = 0;
  if (g_open && g_count == 0) {
    lines[count++] = {-1, g_fight_book ? L"No move now"
                                       : L"No miracle to ask for now"};
    if (g_empty_why[0] != 0) lines[count++] = {-1, g_empty_why};
    return count;
  }
  if (g_open && g_pull.state == kPullOut) {
    lines[count++] = {-1, L"Pull farther to take it"};
    lines[count++] = {kWordGrab, L"Open to put it back"};
    return count;
  }
  if (g_open && g_hover >= 0 && g_hover < g_count &&
      IsNavKey(g_items[g_hover].type)) {
    const bool next = g_items[g_hover].type == kKeyNext;
    swprintf_s(take, L"%s: page %d of %d", next ? L"Next" : L"Back",
               TurnPage(g_all_page, g_pages, next) + 1, g_pages);
    lines[count++] = {kWordGrab, take};
  } else if (g_open && g_hover >= 0 && g_hover < g_count) {
    const Item& item = g_items[g_hover];
    if (item.can && g_fight_book) {
      swprintf_s(take, L"Use %s", ItemName(item.type));
      lines[count++] = {kWordGrab, take};
    } else if (item.can && AllBook() && !g_now_ready) {
      // A miracle is in the Hand: the take puts it out first.
      swprintf_s(take, L"Change to %s", ItemName(item.type));
      lines[count++] = {kWordGrab, take};
    } else if (item.can) {
      swprintf_s(take, g_pull_cm > 0 ? L"Hold and pull out %s" : L"Take %s",
                 ItemName(item.type));
      lines[count++] = {kWordGrab, take};
    } else {
      swprintf_s(dim, L"%s: %s", ItemName(item.type), item.why);
      lines[count++] = {-1, dim};
    }
  } else if (g_open) {
    lines[count++] = {-1, g_fight_book ? L"Put your hand on a move"
                                       : L"Put your hand on a miracle"};
  }
  // The line of a dim item already gives the reason of a refusal of that
  // item, so the card does not show the same reason two times.
  const bool said = count > 0 && wcsstr(lines[count - 1].text, g_notice) != nullptr;
  if (notice && !said && count < kMiracleLines) lines[count++] = {-1, g_notice};
  return count;
}

bool SpellBookTestItem(float out[3]) {
  if (!g_open || !g_have_plane || g_count == 0) return false;
  // spell_book_test_depths: for each word "book" in turn, the distance of
  // the hand in front of the page in cm (below 0 behind it), a test key.
  static float depths[16] = {0.0f};
  static int depth_count = -1;
  static int depth_next = 0;
  if (depth_count < 0) {
    depth_count = 0;
    char path[MAX_PATH], text[128] = "";
    if (IniPath(path)) {
      GetPrivateProfileStringA("bwvr", "spell_book_test_depths", "", text,
                               sizeof(text), path);
    }
    char* context = nullptr;
    for (char* word = strtok_s(text, " ,", &context);
         word != nullptr && depth_count < 16;
         word = strtok_s(nullptr, " ,", &context)) {
      depths[depth_count++] = static_cast<float>(atof(word));
    }
  }
  const float depth_cm =
      depth_count > 0 ? depths[depth_next++ % depth_count] : 0.0f;
  // spell_book_test_items: for each word "book" in turn, the item, a test
  // key. With no key the word steps to the next item.
  static int items[16] = {0};
  static int item_count = -1;
  static int item_next = 0;
  if (item_count < 0) {
    item_count = 0;
    char path[MAX_PATH], text[200] = "";
    if (IniPath(path)) {
      GetPrivateProfileStringA("bwvr", "spell_book_test_items", "", text,
                               sizeof(text), path);
    }
    char* context = nullptr;
    for (char* word = strtok_s(text, " ,", &context);
         word != nullptr && item_count < 16;
         word = strtok_s(nullptr, " ,", &context)) {
      const int value = atoi(word);
      items[item_count++] = value > 0 ? value : 0;
    }
  }
  const int i = item_count > 0 ? items[item_next++ % item_count] % g_count
                               : g_test_item % g_count;
  ++g_test_item;
  float x = 0.0f, y = 0.0f;
  ItemCenter(g_layout, i, &x, &y);
  PointOn(g_plane, x, y, out);
  for (int k = 0; k < 3; ++k) out[k] += g_plane.normal[k] * depth_cm * 0.01f;
  ModLog("spell book   : test: the word \"book\" steps the pointing hand to "
         "item %d (%s) of the book, %.1f cm in front of the page, frame %llu",
         i, NarrowName(g_items[i].type), depth_cm, ControllersFrameCount());
  return true;
}

int SpellBookValue() {
  ReadSettings();
  return g_game_ok ? (g_on ? 1 : 0) : kDebugCannot;
}

void SpellBookChange(const char* by) {
  ReadSettings();
  g_on = !g_on;
  if (!g_on && g_open) {
    g_open = false;
    ++g_closes;
  }
  ControllersGrabPulse(1, 0.5f, g_on ? 0.40f : 0.08f);
  ModLog("spell book   : %s: spell_book=%d. %s, frame %llu", by, g_on ? 1 : 0,
         g_on ? "The first face button of the hand that does not point opens "
                "the book"
              : "The first face button of the hand that does not point has "
                "no job",
         ControllersFrameCount());
}

int SpellBookPullValue() {
  ReadSettings();
  return g_game_ok ? (g_pull_cm > 0 ? 1 : 0) : kDebugCannot;
}

void SpellBookPullChange(const char* by) {
  ReadSettings();
  g_pull_cm = g_pull_cm > 0 ? 0 : g_pull_ini;
  if (g_pull.state != kPullNone) StopPull();
  ControllersGrabPulse(1, 0.5f, g_pull_cm > 0 ? 0.40f : 0.08f);
  ModLog("spell book   : %s: spell_book_pull_cm=%d. %s, frame %llu", by,
         g_pull_cm,
         g_pull_cm > 0 ? "The hand pulls a miracle out of the book"
                       : "The grip takes a miracle from the book at once",
         ControllersFrameCount());
}

int SpellBookBubbleValue() {
  ReadSettings();
  return g_game_ok && !BookBubbleFailed() ? (g_game_bubble ? 1 : 0)
                                          : kDebugCannot;
}

void SpellBookBubbleChange(const char* by) {
  ReadSettings();
  g_game_bubble = !g_game_bubble;
  ControllersGrabPulse(1, 0.5f, g_game_bubble ? 0.40f : 0.08f);
  ModLog("spell book   : %s: spell_book_bubble=%d. %s, frame %llu", by,
         g_game_bubble ? 1 : 0,
         g_game_bubble ? "The game draws the bubble that the hand pulls out"
                       : "The bubble that the hand pulls out is a flat picture",
         ControllersFrameCount());
}

int SpellBookPointValue() {
  ReadSettings();
  return g_game_ok ? (g_point ? 1 : 0) : kDebugCannot;
}

void SpellBookPointChange(const char* by) {
  ReadSettings();
  g_point = !g_point;
  ControllersGrabPulse(1, 0.5f, g_point ? 0.40f : 0.08f);
  ModLog("spell book   : %s: spell_book_point=%d. %s, frame %llu", by,
         g_point ? 1 : 0,
         g_point ? "The page shows the point of the pick"
                 : "No mark of the point of the pick",
         ControllersFrameCount());
}

int SpellBookOrbsValue() {
  ReadSettings();
  return g_game_ok && !BookBubbleFailed() ? (g_orbs ? 1 : 0) : kDebugCannot;
}

void SpellBookOrbsChange(const char* by) {
  ReadSettings();
  g_orbs = !g_orbs;
  g_have_drawn = false;
  ControllersGrabPulse(1, 0.5f, g_orbs ? 0.40f : 0.08f);
  ModLog("spell book   : %s: spell_book_orbs=%d. %s, frame %llu", by,
         g_orbs ? 1 : 0,
         g_orbs ? "Each cell shows the orb of the game"
                : "Each cell shows a flat picture with the gestures",
         ControllersFrameCount());
}

int SpellBookAllValue() {
  ReadSettings();
  return g_game_ok ? (g_all ? 1 : 0) : kDebugCannot;
}

void SpellBookAllChange(const char* by) {
  ReadSettings();
  g_all = !g_all;
  g_all_next = 0;
  ControllersGrabPulse(1, 0.5f, g_all ? 0.40f : 0.08f);
  ModLog("spell book   : %s: debug_all_miracles=%d%s, frame %llu", by,
         g_all ? 1 : 0,
         g_all ? ": each Worship Site of the player gets every miracle of the "
                 "game and no limit of prayer power (a test)"
               : "", ControllersFrameCount());
  if (!g_all) UndoAll(ControllersFrameCount());
}

void SpellBookBeforeSave() {
  ReadSettings();
  FlagsForSave(true);
}

void SpellBookAfterSave() {
  if (!g_all || g_flags_for_save == 0) return;
  FlagsForSave(false);
  g_flags_for_save = 0;
}

int SpellBookAllBookValue() {
  ReadSettings();
  return g_game_ok && g_into_ok ? (g_all_book ? 1 : 0) : kDebugCannot;
}

void SpellBookAllBookChange(const char* by) {
  ReadSettings();
  g_all_book = !g_all_book;
  if (g_pull.state != kPullNone) StopPull();
  ControllersGrabPulse(1, 0.5f, g_all_book ? 0.40f : 0.08f);
  ModLog("spell book   : %s: debug_all_book=%d. %s, frame %llu", by,
         g_all_book ? 1 : 0,
         g_all_book ? "The book shows each miracle and power level of the "
                      "game on pages of 6"
                    : "The book shows the icons of the Worship Sites",
         ControllersFrameCount());
}

// miracle.cpp: the game cast the miracle in the Hand, or refused the cast.
// A miracle of the last take of the book of all miracles goes in the tally.
// power_up is the game's power up of the seed (SpellSeed+0x6C), -1 for the
// plain miracle.
void SpellBookNoteCast(int type, int power_up, bool refused, const char* why) {
  if (g_book_key < 0 || KeyOf(type, LevelOfPowerUp(power_up)) != g_book_key) {
    return;
  }
  Tally& tally = g_tally[g_book_key];
  if (refused) {
    ++tally.cast_refused;
    tally.why = why;
  } else {
    ++tally.casts;
  }
  g_tally_new = true;
  if (AllLog()) {
    ModLog("spell book   : all miracles: %s from the book %s%s%s. It was cast "
           "%d times and refused %d times this session, frame %llu",
           NarrowName(g_book_key),
           refused ? "was refused by the game" : "was cast by the game",
           refused ? ": " : "", refused ? why : "", tally.casts,
           tally.cast_refused, ControllersFrameCount());
  }
}

void SpellBookReport() {
  // THE TALLY of the book of all miracles, when it changed: the miracles
  // that were cast, that the game refused, that came into the Hand and were
  // not cast yet, and the count that was never taken.
  if (g_tally_new && AllLog()) {
    g_tally_new = false;
    int keys[kMaxItems];
    const int count = AllBookKeys(keys);
    char cast[900] = "", refused[900] = "", held[600] = "";
    int cast_n = 0, refused_n = 0, held_n = 0, never = 0;
    for (int i = 0; i < count; ++i) {
      const Tally& t = g_tally[keys[i]];
      char one[96];
      if (t.casts > 0) {
        sprintf_s(one, "%s%s", cast_n++ > 0 ? ", " : "", NarrowName(keys[i]));
        strncat_s(cast, one, _TRUNCATE);
      }
      if (t.cast_refused > 0 || t.take_refused > 0) {
        sprintf_s(one, "%s%s (%s)", refused_n++ > 0 ? ", " : "",
                  NarrowName(keys[i]), t.why != nullptr ? t.why : "refused");
        strncat_s(refused, one, _TRUNCATE);
      }
      if (t.takes > 0 && t.casts == 0) {
        sprintf_s(one, "%s%s", held_n++ > 0 ? ", " : "", NarrowName(keys[i]));
        strncat_s(held, one, _TRUNCATE);
      }
      if (t.takes == 0 && t.take_refused == 0) ++never;
    }
    ModLog("spell book   : all miracles this session: cast %d of %d: %s. "
           "Refused %d: %s. Taken and not cast %d: %s. Never taken: %d",
           cast_n, count, cast_n > 0 ? cast : "none", refused_n,
           refused_n > 0 ? refused : "none", held_n,
           held_n > 0 ? held : "none", never);
  }
  if (g_opens + g_closes + g_refusals + g_requests + g_pulls + g_orb_frames ==
      0) {
    return;
  }
  if (g_moves_taken > 0) {
    ModLog("spell book   : fight: the game took %llu moves from the book this "
           "window (spell_book_fight=1)", g_moves_taken);
    g_moves_taken = 0;
  }
  ModLog("spell book   : the book opened %llu times and closed %llu times "
         "this window: %llu pulls (%llu snaps, %llu back into the book), "
         "%llu miracles taken, %llu requests to the game, %llu "
         "Miracles in the Hand, %llu refusals. A tap of B opened or closed "
         "it %llu times. The palm opened it %llu times and closed it %llu "
         "times. The picture was drawn %llu times, the longest draw took "
         "%.2f ms",
         g_opens, g_closes, g_pulls, g_snaps, g_backs, g_plucks, g_requests,
         g_arrived, g_refusals, g_taps, g_palm_opens, g_palm_closes,
         g_rasters, g_raster_ms);
  int shown = 0, draws = 0, made = 0;
  int orb_draws = 0;
  BookBubbleCounts(&shown, &draws, &made, &orb_draws);
  if (shown + draws + made > 0) {
    ModLog("spell book   : the game's bubble showed in %d frames this window, "
           "with %d draws (one for each eye pass). The game made %d parts of "
           "it (the glass ball and the graphic of a miracle)", shown, draws,
           made);
  }
  if (g_orb_frames > 0 || orb_draws > 0) {
    ModLog("spell book   : the orbs of the game showed in the cells of the book "
           "in %llu frames this window, with %d draws of an orb",
           g_orb_frames, orb_draws);
    g_orb_frames = 0;
  }
  g_pulls = g_snaps = g_backs = 0;
  g_opens = g_closes = g_plucks = g_requests = g_arrived = g_refusals = 0;
  g_palm_opens = g_palm_closes = 0;
  g_taps = 0;
  g_rasters = 0;
  g_raster_ms = 0.0;
}

// THE CHECK of the words (text_fit_test=1): each text that the book can
// show, in its box, with its font. See text_fit.h.
void SpellBookTextFitTest() {
  ReadSettings();
  if (!RasterStart()) return;
  const wchar_t* const kEmptyWhys[] = {L"You have no Worship Site",
                                       L"Your Worship Site has no miracle",
                                       kNoMove};
  const wchar_t* const kWhys[] = {
      L"The Hand must be empty", L"The miracle charges now",
      L"No prayer power. Villagers must worship", L"The game refuses it now"};
  const wchar_t* const kMoveWhys[] = {kWhyFull, kWhyLine, kWhyLate};
  const auto check = [](HFONT font, const wchar_t* text, const RECT& box,
                        int lines, const char* where) {
    text_fit::Check(g_dc, font, text, box.right - box.left,
                    box.bottom - box.top, lines, where);
  };
  {
    const Layout l = LayoutFor(0);
    const int w = PixelsOf(l.width_m), h = PixelsOf(l.height_m);
    RECT box;
    TitleBox(0, w, h, &box);
    check(g_title_font, L"No miracle to ask for now", box, 2,
          "spell book title");
    EmptyNoteBox(w, h, &box);
    for (const wchar_t* why : kEmptyWhys) {
      check(g_note_font, why, box, 2, "spell book note");
    }
  }
  // The keys of the book: each seed type, and the power levels of the book
  // of all miracles.
  int keys[kSeedTypes + kMaxItems];
  int key_count = 0;
  for (int type = 0; type < kSeedTypes; ++type) keys[key_count++] = type;
  {
    int all[kMaxItems];
    const int n = AllBookKeys(all);
    for (int i = 0; i < n; ++i) {
      if (LevelOfKey(all[i]) > 0) keys[key_count++] = all[i];
    }
  }
  // The counts where the cell gets smaller.
  const int counts[] = {1, kPageCells, 16, kSeedTypes};
  for (int count : counts) {
    const Layout l = LayoutFor(count);
    const int w = PixelsOf(l.width_m), h = PixelsOf(l.height_m);
    const int saved_w = g_width_px, saved_h = g_height_px;
    g_width_px = w;
    g_height_px = h;
    RECT band;
    TitleBox(count, w, h, &band);
    check(g_title_font, L"Miracles", band, 1, "spell book title");
    check(g_title_font, L"Miracles: all (test)", band, 1, "spell book title");
    check(g_title_font, L"Miracles 6 of 6", band, 1, "spell book title");
    check(g_title_font, L"Moves of the fight", band, 1, "spell book title");
    check(g_title_font, ItemName(kKeySpecial), band, 1, "spell book title");
    for (const wchar_t* why : kMoveWhys) {
      check(g_note_font, why, band, 1, "spell book note");
    }
    check(g_title_font, L"Next: page 6 of 6", band, 1, "spell book title");
    check(g_title_font, L"Back: page 6 of 6", band, 1, "spell book title");
    for (int k = 0; k < key_count; ++k) {
      wchar_t title[64];
      swprintf_s(title, L"%s (again)", ItemName(keys[k]));
      check(g_title_font, title, band, 1, "spell book title");
    }
    for (const wchar_t* why : kWhys) {
      check(g_note_font, why, band, 1, "spell book note");
    }
    RECT name;
    NameBox(l, 0, &name, g_look && g_page);
    check(g_name_font[SizeIndex(l)], BadgeName(kKeySpecial), name, 1,
          "spell book name");
    for (int k = 0; k < key_count; ++k) {
      check(g_name_font[SizeIndex(l)], BadgeName(keys[k]), name, 1,
            "spell book name");
    }
    g_width_px = saved_w;
    g_height_px = saved_h;
  }
  // The lines of the pointing card while the book is open (SpellBookHint).
  HintCardCheckLine(L"Pull farther to take it");
  HintCardCheckLine(L"Open to put it back");
  HintCardCheckLine(L"Put your hand on a miracle");
  HintCardCheckLine(L"Put your hand on a move");
  HintCardCheckLine(L"Use Special move");
  for (const wchar_t* why : kMoveWhys) {
    HintCardCheckLine(why);
    wchar_t line[96];
    swprintf_s(line, L"Special move: %s", why);
    HintCardCheckLine(line);
  }
  HintCardCheckLine(L"Next: page 6 of 6");
  HintCardCheckLine(L"Back: page 6 of 6");
  HintCardCheckLine(L"No miracle to ask for now");
  for (const wchar_t* why : kEmptyWhys) HintCardCheckLine(why);
  for (int k = 0; k < key_count; ++k) {
    wchar_t line[96];
    swprintf_s(line, L"Hold and pull out %s", ItemName(keys[k]));
    HintCardCheckLine(line);
    swprintf_s(line, L"Take %s", ItemName(keys[k]));
    HintCardCheckLine(line);
    swprintf_s(line, L"Use %s", ItemName(keys[k]));
    HintCardCheckLine(line);
    swprintf_s(line, L"Change to %s", ItemName(keys[k]));
    HintCardCheckLine(line);
    for (const wchar_t* why : kWhys) {
      swprintf_s(line, L"%s: %s", ItemName(keys[k]), why);
      HintCardCheckLine(line);
    }
  }
}
