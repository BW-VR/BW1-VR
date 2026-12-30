# Controller hints

This file records how the game draws its mouse and key hints, what the mod
does with them while a controller is in use, how the hint cards work, and
what is still open (pictures in the hints of the game).

While a controller owns the pointer, the hints show on cards with prompts for
the controller (section 9). The launcher row "Show 3D controller for hints"
(`hint_controller`, on by default) chooses the look. On (`hint_style=2`): a
hand with a hint shows the model of its controller, with each button of the
hint lit and a small card for each lit button (9.14). Off (`hint_style=1`,
`hint_card_pictures=0`): the cards are at the wrists, with the button words
only. The words of
the controller replace the mouse words in the game's help text (section 8).

Marks: **[V]** verified (disassembly, symbols, the game files or the SDK
headers). **[I]** inferred, not yet seen at run time. **[?]** unknown, needs a
test. **[M]** measured in a run.

All addresses are for `runblack.exe` v1.42, image base `0x00400000`.

## Summary

- One function, `CameraHelp::DrawKeyOrMouse` `0x00447EA0`, draws every hint
  that has words. It has three looks: a mouse picture with a lit button, a
  key cap with text inside, or plain text with no picture [V].
- The mouse picture is one 256 by 256 texture, `data\textures\mousehelp.raw`,
  cut into 16 cells of 64 by 64. The game builds its material once, from a
  path string that sits in writable memory [V]. The mod could point that path,
  or the cached material, at its own art without touching the game folder [I].
- The game asks the control map which input an action uses, through
  `fn_005C78F0` `0x005C78F0`. So the hint follows the player's own bindings.
  This one function is the place to say "the controller" instead of "the
  mouse" [V].
- The key cap look needs no art. Any wide string goes into the cap [V]. The
  mod converts each mouse hint to a key cap with the word of the controller
  control ("Trigger", "Grip") and hides the hints for inputs that the
  controller does not have.
- The help text says "Action Button" 129 times and "left mouse" or "right
  mouse" zero times [V]. So most words need no change. The mod changes about
  16 lines (the mouse names, the wheel, the keyboard) in memory.
- With a controller, no hint of the game draws in an eye picture. The words go
  to a hint card, a small quad layer beside the wrist of each hand. The card
  also shows prompts for what the controller can do now. A hint of the game
  that is false with the controllers does not show.
- A text of the game can wait for a click of the left button. The prompt of
  the game for that click shows on the card in each view, and the trigger is
  the click (section 10).
- A line of a prompt that teaches an action goes away after the player did
  the action 3 times, and comes back after 10 minutes of play with no use of
  it. In a lesson of the tutorial each line shows (`hint_learn`, 9.10).
- Each line of a button on a card has a small picture of the controller
  with that button lit, from the drawing of the page Controls
  (`hint_card_pictures`, 9.13).
- While a hand has a hint, the model of its controller (WebXR Input
  Profiles, MIT) shows in the hand with each button of the hint lit, and each
  lit button has its own scroll card with a line of ink to it
  (`hint_style=2`, 9.14).
- Not built: glyph pictures of the buttons in the hints of the game
  (section 5).

## 1. How the hint icons work

### 1.1 The draw function

`CameraHelp::DrawKeyOrMouse` is `__cdecl` with 11 arguments. The symbol gives
the types: `(CH_ANIMTYPE, int, int, wchar_t*, int, int, int, KEYALIGN,
LH3DColor*, LH3DColor*, int)` [V, `symbols.txt`]. The mod (`draw_hooks.cpp`)
names the first three `blink`, `button` and `row_or_label`.

| Arg | Mod name | Meaning | Evidence |
| --- | --- | --- | --- |
| 1 | `blink` | Blink style. `-1` means "draw a key cap". Otherwise it goes to `fn_00447450` as its third argument, where `1`, `2` and `3` pick a blink pattern from `GetTickCount` and any other value is steady. | `0x00448011` compares it to `-1`. `0x00447486` to `0x004474EC` is the pattern switch [V] |
| 2 | `button` | The mouse button code (section 1.2). In key cap mode it is a key code with modifier bits, or `0` to use the string in arg 3. | `0x00448019` to `0x0044807A`, and the call `fn_00447450(arg2, arg3, arg1, ...)` at `0x0044859E` [V] |
| 3 | `row_or_label` | The row of the mouse picture: `0` two buttons, `1` three buttons, `2` wheel mouse. `3` means "no picture, text only". In key cap mode it is a pointer to the key name. | `fn_00447450` exits at `cmp ebx, 3` (`0x00447455`). `0x00448122` sets the icon width to 0 when it is 3. `0x0044802A` to `0x004480EB` copies arg 3 with `wcscpy` in key mode [V] |
| 4 | text | The caption, beside the picture or cap. | `wcslen` and `GetStringWidth` at `0x004481DC` [V] |
| 5 to 7 | x, y, size | Position and size in render pixels. | [V] |
| 8 | flags | `KEYALIGN`. Bits `0x10` and `0x20` pick the alignment. `0x400` and `0x800` shift the box. `0x100` and `0x200` add extra frames. | `0x0044813F` to `0x00448187`, `0x004484C3` to `0x00448544` [V] |
| 9, 10, 11 | colors, alpha | Text color, box color, alpha. | [V] |

The hint box is built from `SetupThing::DrawBox` `0x00412980` calls with the
front end texture `0x00EDC368` (frame pieces). The mouse picture is drawn by
`fn_00447450`. The key cap is drawn by `fn_00447990`, which makes three
`DrawBox` calls (left end, middle, right end) and the text [V].

**The three looks.**

1. Mouse picture and caption: arg 1 is not `-1` and arg 3 is `0`, `1` or `2`.
2. Key cap: arg 1 is `-1`. The label is arg 3 (a string). The cap is drawn at
   `0x0044857B` [V].
3. Text only: arg 3 is `3`. This is the tooltip look.

The key cap copies the string with `wcscpy` into a stack buffer of about 118
wide characters (`0x004480EB`, buffer at `esp+0xD4` in a `0x1C0` frame)
[V for the copy, I for the size]. A label must stay short.

### 1.2 The button codes

`ControlMap::GetClickTypeForAction` `0x00471620` turns the binding of an
action into a button code [V]:

| Binding kind in the control map | Code returned | Meaning |
| --- | --- | --- |
| 1 | `0x01` | Left button [I] |
| 2 | `0x02` | Right button [I] |
| 3 | `0x04` | Middle button [I] |
| 4 | `0x10` | Wheel, one direction [I] |
| 5 | `0x08` | Wheel, the other direction [I] |
| a key | `-1` | Not a mouse binding. The key name goes to arg 3. |

The picture code, `fn_00447450` `0x00447450`, reads the code and picks a cell
of the atlas. The jump table is at `0x00447818` and the index bytes are at
`0x00447838` [V]:

| Code | Cell (frame `f`, then `f + 4 * row`) | Flip | Looks like |
| --- | --- | --- | --- |
| `0` | frame 0 | no | plain mouse |
| `1` | frame 1 | yes (`u` is mirrored, `0x00447611`) | left button lit [I, from the mirror] |
| `2` | frame 1 | no | right button lit |
| `3` | frame 2 | no | both buttons lit |
| `4` | frame 3 | no | middle button lit (three button and wheel rows) |
| `8`, `0x10` | absolute cells 15 down to 12, then 11 | no | wheel scrolling, two directions |
| `5`, `6`, `7`, `9` to `15` | as `1` | yes | not used by the control map [I] |

The blink style makes the frame flip between the lit cell and frame 0 (`edi`
is zero, `esi` becomes 0). Any other blink style keeps the lit cell.

### 1.3 The texture

`fn_00447450` builds its material on first use. It pushes the string at
`0x009CDF8C`, which is `data\textures\mousehelp.raw`, calls the loader
`fn_008379E0`, then `LH3DRender::CreateMaterial(5, ...)`. The material is
cached at `0x00C5A318` [V, `0x0044757F` to `0x004475A3`, and the string read
from the exe]. The string is in `.data`, which is writable [V, section flags
`0xC0000040`].

The files in `Data\Textures` are `mousehelp.raw` (196608 bytes) and
`mousehelpa.raw` (65536 bytes). That is 256 by 256 in BGR and a 256 by 256
alpha plane [V]. The atlas is a 4 by 4 grid:

| Row | Cells (left to right) |
| --- | --- |
| 0 | Two button mouse: plain, right lit, both lit, both lit |
| 1 | Three button mouse: plain, right lit, both lit, middle lit |
| 2 | Wheel mouse: plain, right lit, both lit, wheel lit (this is cell 11) |
| 3 | Wheel mouse with the wheel scrolling, four frames (cells 12 to 15) |

The UV code uses steps of `0.25` [V, `0x004475D0`]. So a cell is 64 by 64
pixels.

**Which mouse row the game picks.** `fn_005C4800` `0x005C4800` returns 2 when
the global `0x00E85248` is set (a wheel mouse), else 1 or 0 by a second global
(`0x00E8524C`, the button count) [V]. It runs on the player's real hardware.

### 1.4 Where the values come from

`fn_005C78F0` `0x005C78F0` is the choke point. It takes an action number and
fills three outputs [V]:

- If the action is bound to a mouse button: arg 2 is `0`, arg 3 is the button
  code, and arg 4 is the mouse row.
- If the action is bound to a key: arg 2 is `-1`, arg 3 is `0`, and arg 4 is a
  pointer to the key name (a wide string at `0x00D16110`).

Its six callers [V, `--callers`]:

| Caller | What it makes |
| --- | --- |
| `ToolTips::SubmitToolTips` `0x005C9A70` (at `0x005C9BC4`) | The tooltip beside the Hand for an action. The node goes into a list of `GKMIcon` records. |
| `GInterface::CalculateOverObject` `0x005C9FC0` (at `0x005CA07C`) | The tooltip for the object under the Hand. |
| `HelpSystem::Draw3D` `0x005C59A0` (at `0x005C5A45`) | Tooltips when the help system draws in the 3D pass. |
| unnamed, `0x005C5D63` | The same, in the help callback. |
| `fn_00457041` (at `0x004571AD`, the draw at `0x0045729D`) | A hint from that function. The purpose is not known [?]. |
| `fn_005760C0` (at `0x0057622C`, the draw at `0x005763CC`) | The icon inside a speech bubble. |

**The speech bubble tokens.** `fn_005760C0` reads two tokens in the help text:
`$m<number>` and `$g<number>`. `$m` asks `fn_005C78F0` for the action and
draws the icon with `DrawKeyOrMouse` (arg 4 is the buffer at `0x00C4CD30`).
`$g` draws a gesture glyph through `fn_005763E0` [V, the `0x24`, `0x6D` and
`0x67` compares at `0x005760C7` to `0x005761F6`].

### 1.5 Every caller that draws a hint

The direct callers of the two draw functions [V, `--callers`]:

| Function | Caller | Address | What it is |
| --- | --- | --- | --- |
| `DrawKeyOrMouse` | `fn_00448AC0` | `0x00448BD4` | One `GKMIcon` tooltip node. `fn_00447850` walks the list at `0x00C5AFE0` and calls it for each node [V]. |
| `DrawKeyOrMouse` | `fn_00457041` | `0x0045729D` | See above [?]. |
| `DrawKeyOrMouse` | `fn_005760C0` | `0x005763CC` | The bubble icon. |
| `fn_00447450` | `DrawKeyOrMouse` | `0x0044859E` | The picture inside every hint above. |
| `fn_00447450` | `fn_00447850` | `0x004478CD` | The screen edge hint: a picture with no text. Its button code, row, blink flag, position and fade are globals at `0x00C5AFBC` to `0x00C5AFDC`. Only `fn_00447850` reads them [V]. What writes them is not traced [?]. |
| `fn_00447450` | unnamed | `0x005129BB` | The controls page of the options. Each row shows the bound button picture [V by the mod's own comment in `draw_hooks.cpp`]. |

`fn_00447850` itself has these callers [V]: `HelpSystem::Draw3D`
(`0x005C5B31`), the help callback (`0x005CCE41`), `FrontEnd::JustDoABox`
(`0x005451A4`) and an unnamed one (`0x0053CDBB`).

**Producers of a `GKMIcon` node.** `fn_004489D0` adds a node and
`??_GKMIcon` `0x00448C00` removes it. The adders are `HelpSystem::Draw3D`,
`fn_005C5C5C`, `fn_005C9D00` and one unnamed caller (`0x005C5E37`) [V]. The
removers include `HelpSystem::ClearTextDisplayed`, `ResetIcons` and
`ProcessInterface` [V]. So the help system owns the hint list. A real hint
reaches the mod through `fn_00448AC0` (return `0x00448BD9`) [M], with button 1
for the land and button 2 for a pile of the store.

### 1.6 The hints that matter in play

The help text names the action, not the device. The counts below are from
`Scripts\InfoScript2.txt` (6974 `ADD_TEXT` lines) [V]:

| Marker | Lines | Use in play [I where marked] |
| --- | --- | --- |
| `$m2` | 134 | Most hints: "Click the Action Button on ...". Pick up, drop, throw, drag, cast, stroke, leash, open a door, activate a scroll. |
| `$m1` | 25 | Camera and Hand hints: "rotate by holding the sides of the screen and moving the Hand", "pitch up and down", "double-click on the land to go straight there". Which binding action 1 is stays unknown [?]. |
| `$m4` | 10 | Zoom with the wheel. |
| `$m6` to `$m10`, `$m15` | 3 to 5 each | Keyboard move, rotate, pitch and zoom keys (5 lines). |
| `$m17`, `$m20`, `$m21`, `$m24`, `$m26`, `$m27` | 1 to 4 | Single keys: the Temple key, Space bar, and others. |
| `$g1` | 2 | A gesture glyph. |

What the controller does for each action is in `controllers.md`. The prompts
of the card (9.4) say what is true now. A hint for an action that the
controller cannot do must not show. The tilt hint and the keyboard hints are
the clear cases.

## 2. Ways to swap a mouse icon for a controller icon

Four ways, from the cheapest.

**A. Change the words only.** Edit the help text at load time. This cannot
change the mouse picture, because the picture comes from the binding, not from
the text. It only helps where words name a device (section 4). The mod does
this (8.4).

**B. Convert the hint to a key cap at draw time.** In the hook of
`DrawKeyOrMouse`, when controllers are in use and the button code is one of
`1`, `2`, `3`, `4`, `8`, `0x10`, call the original with arg 1 `-1`, arg 2 `0`
and arg 3 a pointer to a mod string such as `Trigger`. The game draws its own
cap and text. No art. It covers hints that go through `DrawKeyOrMouse` [V]. It
does not cover the screen edge hint from `fn_00447850`, which has no text (it
goes through `fn_00447450` only). The mod does this (8.3).

**C. Swap the picture in the game's own atlas.** Give the game a different
`mousehelp` material. Two ways [I]:

1. Change the operand of `push 0x009CDF8C` at `0x0044757F` to a string in the
   mod, for example `bwvr\hints\touch.raw`. Change it before the first icon
   draw. The loader then reads the mod file. A second file with an `a` suffix
   holds the alpha, as `mousehelpa.raw` does (the alpha name is [I], from the
   file pair).
2. After the game builds the material, replace the pointer at `0x00C5A318`
   with a material the mod built the same way. This lets the mod switch atlas
   at any time, for example when the player picks up the other controller.

Do not overwrite `Data\Textures\mousehelp.raw`. It is the player's game
folder. The mod must leave it alone.

The game picks a cell from a button code and a row. With code `0`, `2`, `3` or
`4` and rows 0 to 2 the mod can reach cells 0 to 11 with no flip. The codes `8`
and `0x10` reach cells 11 to 15 [V]. That is 17 cells the mod can fill with any
picture. To pick a cell the mod rewrites the arguments of `fn_00447450`, or of
`DrawKeyOrMouse`, in a hook. Code `1` always mirrors cell 1, so the mod must
not send `1` to the game. It sends `0`, `2`, `3` or `4` and puts trigger art in
the chosen cell.

Cost: one fixed 64 by 64 cell. It covers everything that reaches
`fn_00447450`, including the screen edge hint and the options page [V]. It
keeps the game's blink and its box.

**D. Draw the mod's own picture.** Skip the game's icon and call
`SetupThing::DrawBox` `0x00412980` with a material the mod made [V]. Its symbol
is `DrawBox(int x0, int y0, int x1, int y1, float u0, float v0, float u1,
float v1, LH3DMaterial*, LH3DColor*, int, int, int, bool, float)`. The callers
in `fn_00447990` show a normal call: `100.0f`, `0`, `0xA000`, `0xFFFF6000`,
`0`, the color pointer, the material, four floats, four ints [V]. The last five
arguments are not decoded [?]. Advantage: any size, any aspect, any UV, a flip
for the left hand, and art that is not tied to 64 by 64 cells. It needs the
mod to place the picture by hand, next to the game's box. It needs the same
recipe as `fn_00447450` for the material: the loader `fn_008379E0` and
`CreateMaterial(5, ...)` [V for the recipe, I that the mod can call them at the
right time].

The hint card (section 9) is a fifth way: the mod draws the hint on its own
OpenXR layer and the game draws nothing. A picture of a button could go on the
card with no game call.

## 3. Controller art

The mod must not ship art it may not ship. Three levels. The page Controls
of the settings window has a drawing of each kind of controller in code
(`ui-layer.md`, 24.6). Level (b) comes from it, on the hint cards (9.13).
Level (c) is the model of each controller in the hand (9.14). No level is in
the hints that the game draws.

### (a) Flat icons per profile

A trigger shape, a grip shape, a stick, and a round button for A and B. The
mod draws them from art it owns.

- Effort: small. About 12 cells for a 64 by 64 atlas (trigger, grip, both,
  stick click, stick up, stick down, stick left, stick right, primary face
  button, secondary face button, menu, idle). Draw them once as vector art. One
  atlas covers all controllers that share a layout, and one small atlas covers
  the rest.
- Look: clear and readable at a small size. Not tied to the real controller.
- Legal: safe when the art is original. The controller shapes must be generic.
  Do not copy the logo, the ring or the exact outline of a real product. Do
  not copy icons from Meta, Valve, HTC or Microsoft brand kits. Check the
  license of any public set before use.

### (b) A small picture of the controller with the button lit

A silhouette of the controller family with the used button in a bright color.
This is the "modern VR" look at a small size.

- Effort: medium. One silhouette per family and one lit variant per control.
  Six or seven variants for four families. Draw them with a script from
  primitives (rounded rectangles and circles) so the art is code, not a scan.
- Look: good. The player sees which control to press, not only its name. Each
  cell must stay clear at 64 by 64.
- Legal: safe with own generic silhouettes. Left and right hands mirror one
  another on most controllers, so one picture serves both when the mod can flip
  the UV (needs way D, or two cells, or the card).

### (c) A 3D model of the controller in the player's hand

The real controller model, drawn at the real controller pose, with the
button lit and a label. Built with `hint_style=2` (9.14).

**The models.** The mod ships the models of the WebXR Input Profiles
(`bwvr/assets/controllers`, MIT, Copyright 2019 Amazon). The installer puts
them in `bwvr-controllers` of the game folder. The README of the folder has
the source, the version and the trademark note of the project: some models
show the trademarks of the makers, and the license gives no right to use
them. So a model shows only for the controller that it shows. The mod reads
the meshes and the nodes, and draws them in its own colors. It does not read
the textures, so no logo of a texture shows.

**What a runtime offers** [V, `third_party/OpenXR-SDK`, version 1.1.43].
`XR_MSFT_controller_model` (Windows Mixed Reality) and `XR_FB_render_model`
(Meta) give a model at run time. Virtual Desktop's 32 bit OpenXR runtime
lists neither [M]. The mod does not use them: the shipped models work with
each runtime.

**Controller families.** The mod uses the profile string from
`XrScreen::HandProfile` (`FamilyOf` in `controller_hints.cpp`, which is
`button_map::KindOfProfile`, `controllers.md`, 5.7):

| Family | Profiles | Layout |
| --- | --- | --- |
| Touch like | `oculus/touch_controller`, newer Meta touch profiles, Pico. Also the fake controller and any unknown profile. | Trigger, grip, thumbstick, two face buttons, menu (left hand) |
| Index | `valve/index_controller` | Trigger, grip, thumbstick, trackpad, A and B |
| Wand | `htc/vive_controller` | Trigger, grip, trackpad, menu. No thumbstick. |
| Mixed reality | `microsoft/motion_controller` and other Windows Mixed Reality makers | Trigger, grip, thumbstick, trackpad, menu |
| Simple | `khr/simple_controller` | Select and menu only |

## 4. Where the words matter

### 4.1 What the text says

`Scripts\InfoScript2.txt` is UTF-16, 6974 `ADD_TEXT` lines [V]. Counts by
phrase:

| Phrase | Lines | Meaning for controllers |
| --- | --- | --- |
| "Action Button" | 129 | Correct as it stands. The icon shows the trigger. |
| "click", "clicking" | 91 | Understood with a trigger. Keep. |
| "left mouse", "right mouse", "left click", "right click" | 0 | Nothing to fix. |
| "mouse wheel" or "wheel" | 8 | Say "stick". |
| "mouse" | 32 | Most are banter ("I can see your mouse from here"). Keep. |
| "keyboard", "key", "Escape", "Space Bar" | about 28 | Hide or reword (see 8.4). |

Fixed words for the options page [V]: `HELP_TEXT_ACTIONS_LEFTMOUSEBUTTON` is
"LMB", `..._RIGHTMOUSEBUTTON` is "RMB ", `..._MIDDLEMOUSEBUTTON` is "MMB",
`..._WHEEL_UP` is "Wheel Up" and `..._WHEEL_DOWN` is "Wheel Down". These are
the names of the five mouse inputs in the controls page.

### 4.2 Voice lines

Most narrator lines have a spoken voice, tied to the text by the key name
(`docs/input-devices.md`). The voice says "Action Button". If the subtitle said
"trigger", the eye and the ear would disagree. So the mod keeps every spoken
line as it is. It does not replace "Action Button". It changes the icon beside
it.

### 4.3 How the text changes without shipping Lionhead's text

The game reads the help text at load. `GSetup::LoadTextScripts` `0x00719280`
calls `LHScriptX::Load` with the path `scripts/InfoScript2.txt` and a handler
at `0x007192E0` [V]. The handler reads each `ADD_TEXT` line and calls a method
of `HelpTextDataBase` (object `0x00D17CA8`) at `0x005CCF80`, which calls
`0x005CAD00` [V]. The mod hooks `0x005CAD00` (8.4). It ships only its own
sentences and the key names (identifiers). It never ships a Lionhead sentence.
Everything happens in memory on the player's own file. Nothing is written to
disk.

## 5. Plans for pictures

The words, the cards and the model in the hand (9.14) are built. This part
is open:

1. **Flat glyph atlas.** Replace the mouse picture in every hint by a
   controller glyph, including the screen edge hint and the controls page.
   Make the atlas by script: a 256 by 256 BGR file plus a 256 by 256 alpha file
   per family (cells of 64 by 64), in the mod folder. Point the game at the file
   (section 2, way C). Rewrite the button code and row so the game reads the
   cell the mod wants, and never send code `1`. Keep the blink and the game's
   box. About 12 glyphs per family. Risks: the loader `fn_008379E0` may check
   the file size or a flag (`0x41`), and the alpha name is inferred [?] (test
   with a copy of the original atlas first). The path string has room for about
   27 characters if written in place, so use a pointer to a mod string. The game
   builds the material once, so a late switch needs the pointer swap and a safe
   release of the old material [?]. A 64 by 64 cell at the 20 percent hint size
   is about 13 pixels, which may be too small. The atlas also shows on the
   options controls page, so switch it by input state.

## 6. Risks that cut across

- **The controller mapping can change.** The label table reads the same mapping
  as `controllers.cpp`, from one place (`BuildWords`). A hint must never show a
  button that does nothing.
- **Two hands.** The pointer hand decides the profile and the labels. If the
  player switches hands, the hint follows. If the hands are different kinds
  (rare), the pointer hand wins.
- **Quest 3 profile.** The Quest 3 may report a newer Meta profile or the older
  Touch one, depending on the runtime. The mod logs the profile
  (`controllers.cpp`). Unknown profiles use the Touch like words.
- **Stereo.** A flat hint in the eye pictures needs the once per pass rule and
  a place that is right in both eyes. The hint card avoids this (9.1).
- **Live A/B.** `hint_card` and the test key of 9.5 switch the card and the
  hints in the eye pictures for a live comparison. A key that cycles pictures
  would be needed for items 1 to 3 of section 5.

## 7. Open questions

1. What action numbers `$m1` and `$m2` are, and what `fn_00457041` draws. The
   census (8.2) answers both in a play session with `help_test=1`.
2. What writes the screen edge globals at `0x00C5AFBC` to `0x00C5AFDC`. Likely
   the `CameraHelp` update code at `0x00449xxx`, which reads and writes through
   a base register [I]. The census shows the values without reading the writer.
3. Which arguments of `DrawBox` after the material are needed for an own
   picture (way D).
4. Whether the loader `fn_008379E0` accepts a file from the mod folder and how
   it names the alpha file.
5. Whether a hint can stay a 64 by 64 cell at the size the mod uses in a
   headset. Only a headset test answers this.

## 8. The words

Code: `src/mod/controller_hints.cpp` and `.h` (the words, the census, the help
text), the hook `h_DrawKeyOrMouse` in `src/mod/draw_hooks.cpp`, and
`ControllersHintState` in `src/mod/controllers.cpp`. Keys of `bwvr.ini`:

| Key | Default | Meaning |
| --- | --- | --- |
| `controller_hints` | 1 | 0 leaves the hints and the help text as the game makes them |
| `hint_profile` | empty | Test key. Forces a profile string, for example `htc/vive_controller`. Empty takes the profile the runtime reports. |
| `hint_selftest` | 0 | Test key (8.5). 2 also draws two hints at the game's Hand (`ui-layer.md`, 15.6) |
| `help_test` | 0 | Test key. Turns the game's help on in memory (`ui-layer.md`, 15.1). |
| `hint_mode` | 1 with head tracking, else 2 | What to do with the two copies the game draws of a picture hint: 0 draw both, 1 keep the copy at the Hand, 2 keep the pinned copy (`draw_hooks.cpp`) |
| `controller_swap_buttons`, `gesture_button`, `grab_world` | `controllers.md` | Change the words (the trigger and the grip swap, the gesture word, the word of the world grip) |

### 8.1 When the controller words show

Only while `ControllersOwnPointer()` is true and `controller_hints` is 1. The
state is latched once a frame, when the left eye pass starts
(`UiDepthSetEye(0)` calls `ControllerHintsPass`). So both eyes always agree.
With the mouse as the owner, with `controllers=0` or with
`controller_hints=0`, no hook changes anything.

### 8.2 The census

Three read only hooks and a table of 128 distinct calls. Each call goes in the
log once (`hints : census ...`). The counts go in the log again every 1200
frames, if they changed.

- `fn_005C78F0` (action, kind, code, row or label): the ask.
- `fn_00447450` (7 arguments, cdecl): the picture. The screen edge hint is the
  call that returns to `0x004478D2`.
- `DrawKeyOrMouse`: return address, blink, button, look (cap, text only or
  mouse picture) and the caption.

The log also has the profile of the pointing hand, the profile used, the family
and every word (`the pointing hand reports ...`). With the VR start it also
lists the OpenXR instance extensions of the runtime, and says if it has
`XR_MSFT_controller_model` or `XR_FB_render_model`.

The screen edge picture is called in every eye pass with button 0, row 0 and
blink 0 [M].

### 8.3 Key caps

`h_DrawKeyOrMouse` acts when the controller words are on, inside an eye pass,
not in a menu, not from the speech bubble, and with `hint_mode` not 0:

1. A key cap of the game (blink -1) is hidden. It names a keyboard key.
2. A hint with a mouse picture (row 0 to 2) gets a label from
   `ControllerHintLabel(button)`. If there is no label, the hint is hidden.
   Otherwise the call becomes a key cap: blink -1, button 0, row a pointer to
   the label.
3. The call then takes the tooltip path. With the hint card on (9.2), it goes
   to the card as words. With `hint_card=0` it is kept once in a pass, moved as
   a whole and drawn flat (`ui-layer.md`, section 15). The two copies of the
   game are one call after the change, so each eye draws exactly one cap.

The labels come from one function, `BuildWords`. It follows `xr_screen.cpp`
(which controls a profile has) and `controllers.cpp` (what each one does):

| Button code | Word | Hidden when |
| --- | --- | --- |
| 1, the left button | Trigger (Grip with `controller_swap_buttons`) | never. The Simple profile says "Select". |
| 2, the right button | Grip (Trigger when swapped) | Simple has no grip |
| 8 and 0x10, the wheel | Stick ("Pad click" on Wand, because its pad works only when clicked) | Simple has no stick |
| 4, the middle button | none | always, it has no controller input |
| 3 | none | always, the control map never gives it |

`BuildWords` also has the words for the prompts (`ControllerHintWord`):

| Word | Touch like | Index | Other profiles |
| --- | --- | --- | --- |
| jump | A, or X on the left hand | A | none |
| gesture (`gesture_button`) | B, or Y on the left hand | B | the stick click, or the pad click on Wand (`gesture_button=2`) |
| menu (the game menu), `button_layout=1` | Menu: the menu button of the left controller | A, on the other hand | Menu |
| menu, `button_layout=0` | Y, or B when the left hand points | B | Menu |
| world (the grip of the other hand, with `grab_world`) | Grip | Grip | Grip (not Simple) |
| ring (the control of the other hand that opens the ring menu), `button_layout=1` | Y, or B when the left hand points | B | the stick, when only the stick opens the ring |
| ring, `button_layout=0` | X, or A when the left hand points | A | the stick, when only the stick opens the ring |
| book (the spell book, `spell_book=1`), `button_layout=1` | X, or A when the left hand points | none: that button sends Esc | none |

The words follow the layout of the buttons in use (`button_layout`,
`controllers.md`, 5.1), and the map of the buttons (`button_map_hand`,
`button_map_other`, `controllers.md`, 5.7): the word of a job is the word of
the button that the map gives its slot. With the map as made, the table
above holds. The test key of the layout builds the words again, so
the next card shows the new buttons. The word of the menu button of the left
controller is on the card of the left hand: the other hand, or the pointing
hand of a left handed player (`ControllerHintMenuOnPointing`). The cards have
no line for the jobs of a stick, so the walk with the stick has no line.

The screen edge picture is hidden while the words are on, because it teaches
the mouse at the edge of the screen. The bubble icon (return address
`0x005763D1`) is not changed.

### 8.4 The word list

The hook is on `0x005CAD00`. It stores one `ADD_TEXT` line: `entry+0` and
`entry+4` are two numbers, and `entry+8` is the text copy. The key name of the
line is the third argument and the text is the fourth. For a line that the mod
words differently, the hook keeps a row (the slot and the game's own copy).
When a profile is known, it makes a second copy with the game's allocator
(`0x007DB790`). A frame latch switches the pointer at `entry+8` between the two
copies. So the game's own free stays valid, and the mouse words come back when
the mouse owns the pointer. The mod holds only its own sentences and the key
names.

- Four mouse names (`..._LEFTMOUSEBUTTON`, `..._RIGHTMOUSEBUTTON`,
  `..._WHEEL_UP`, `..._WHEEL_DOWN`) use the label table.
  `..._MIDDLEMOUSEBUTTON` stays.
- Five keyboard lines (`HELP_TEXT_HAND_DEMO_USE_KEYBOARD_01` to `_04` and
  `HELP_TEXT_TUTORIAL_LAND_108`, with `$m7` to `$m10`) and two long wheel lines
  (`HELP_TEXT_DYK_18`, `HELP_TEXT_JUST_IN_CASE_37`) get one short sentence of
  the mod, for example "Push the stick to turn and zoom."
- Any other line with the whole words "mouse wheel" or "the wheel" gets "stick"
  ("pad" on Wand) in their place. Five lines match.
- The camera lessons of the tutorial and the hints about them tell of the
  Move Button at the edge of the screen. In the God view the stick turns, and
  the head looks up and down (`god-view.md`, section 7, "The turn lesson").
  The turn lesson line (`HELP_TEXT_FINAL_BEGINNING_44`) gets "Push the stick
  left or right to turn.", and the turn hint (`HELP_TEXT_NEW_INTERFACE_03`)
  "You know, Boss, you can turn with the stick." Eight lines about looking up
  and down get a sentence about the head: the tilt lesson
  (`HELP_TEXT_FINAL_BEGINNING_50`, "Look up and down with your head."), its
  hint (`HELP_TEXT_NEW_INTERFACE_04`) and the six hints for a look at the sky
  (`HELP_TEXT_INTERFACE_LOOK_AT_SKY_01` to `_06`). The voice of the spirits
  still says the game's own words.
- The Island Keeper of the Gods' Playground names the mouse at the two steps
  that wait for a hold of the mouse. The step of the turn
  (`HELP_TEXT_TUTORIAL_LAND_30`, "Move the Hand to the left of the screen.")
  gets "Push the stick left or right to turn.", and the step of the zoom
  (`HELP_TEXT_TUTORIAL_LAND_80`, "Hold down the Action and Move Buttons on the
  mouse.") gets "Push the stick forward or back to zoom." A snap turn and a
  zoom of the stick end these steps (`script_camera_moves`, `god-view.md`,
  section 16.6).
- The Escape lines (`TUTORIAL_LAND_09`, `_10`, `_40`, `_106`,
  `CITADEL_GUIDE_13`) and "Action Button" stay. The menu button has no job
  there.
- A profile with no stick (Simple) leaves the wheel lines as they are.

The log lists each new line once. A line that the game changes later is left
alone. The mod's sentences are not longer than the originals, so they fit the
text boxes that the game sizes for the original.

### 8.5 Tests

A desktop run seldom shows a real hint. The test key `hint_selftest=1` draws
five hints of its own after the help layer, two copies of each, as the game
does: a left button, a right button, a middle button, a wheel hint and the key
cap of a keyboard key. Use the fake controller (`fake_controller=1`,
`controller_hand=1`), `hint_profile=htc/vive_controller` and
`ui_scale_pct=100`.

- With the mouse as the owner, the four mouse hints and the "Space" cap draw as
  the game draws them.
- With the controller as the owner, caps with "Trigger", "Grip" and "Pad
  click" draw once in each eye at the same place. The middle button hint and
  the "Space" cap do not draw. Each pass has three converted hints and two
  hidden ones.

To see real hints, use `help_test=1` (the profile of a test PC may have the
game's help options at 0, `ui-layer.md`, 15.1). Over the land the game shows
"Move" and a key cap "Trigger". With an object in the Hand it shows "Drop". Over
a wood pile of the store it shows "Wood Amount: 30000" and a key cap "Grip". A
bulk take shows "Amount: 57" and on, as text only. The words of the help text
(8.4) were not seen in a run, because no help text line showed.

### 8.6 What needs the headset

The switch of the help text to the words of the mouse works in the desktop
runs, at the start. The checks in a headset are in `headset-checks.md`, and
the checks that a desktop run can prove are in `roadmap.md`, R12.

## 9. The hint card

Code: `src/mod/hint_card.cpp` and `.h` (the cards), `src/mod/hint_card_math.h`
(the place, the true hints, the prompt rule, the fade), the route in
`h_DrawKeyOrMouse` of `src/mod/draw_hooks.cpp`, the quad layers in
`src/vr/xr_screen.cpp`, and `ControllersCardPose` in `src/mod/controllers.cpp`.

### 9.1 Why a card

A flat hint in the eye pictures shows two times when the two pictures do not
agree. Each rule that gave a flat hint a place had a case where they did not:

| Case | What happens |
| --- | --- |
| A hint with no disparity | The same pixel in both eyes is at infinity. The eyes look at the hand, 0.3 to 0.6 m away, so they see that hint two times. This happens when the Hand has no point in the view: in a land drag, in a Tug, with a Miracle, and with the hand out of the view. |
| A hint that changes place | Each time the state of the Hand changes, a hint at the Hand and a hint at the game's 2D place give two places. |
| A hint in the Hand | At the depth of the Hand's point, the Hand's mesh hides a part of the hint, and a different part in each eye. The game draws the Hand after the help. |
| One eye at the Hand, one eye flat | A Hand's point in the view of one eye only gives a hint at the Hand in that eye and a flat hint in the other eye. At 0.48 m that band is 138 pixels wide at each side of the view. |
| One frame late | The tooltip list draws in the walk, before the glow sets the Hand's point of that frame. So the hint moves against the Hand. |
| Less than 90 frames a second | The headset shows each game frame two times, and anything in the eye pictures that moves with the hand shows two times while the hand moves. |

No rule that puts a flat hint in two eye pictures is safe. A quad layer shows
at one place of the room to both eyes, so the hint cannot be double.

### 9.2 One card in the room

While a controller owns the pointer (`ControllerHintsActive`) and `hint_card`
is 1, no hint of the game draws in an eye picture:

1. `UiDepthSetEye(0)` latches the route for the frame (`HintCardRoute`), so
   both eye passes agree.
2. `h_DrawKeyOrMouse` gives each hint that took the tooltip path to
   `HintCardGameHint` as words: the controller word (for a hint that had a
   mouse picture) and the caption. Then it returns. The game draws nothing, and
   its callers run their fades as before.
3. After both eye passes (`UiDepthSetEye(-1)`), `HintCardEndFrame` draws the
   words of each card into a picture of 768 by 320 pixels with GDI. With
   `hint_card_style=1` the card is a parchment scroll with dark brown letters,
   and the button word is on a wax seal (9.11). With `hint_card_style=0` it is
   a dark card with white Segoe UI letters, and the button word is on a badge.
   In both looks the trigger is green and the grip is gold or amber, as the
   glow at the Hand's point. Other buttons have a red seal or a light badge.
4. `XrScreen::StageCard` gives the picture and its pose to
   `XrScreen::EndFrame`. That makes a small swapchain at the first layer of a
   card, writes the part that shows with a frame of clear texels and its mip
   levels (`ui-layer.md`, section 26), and adds one quad layer for the card
   in the LOCAL space, after the projection layer and the panels.

The runtime puts the quad again for each displayed frame from the head pose, so
a slow frame of the game does not double it when the head moves.

The card needs no interface panel, so it works with `ui_panel=0`. The hints
that are hidden stay hidden: a key cap of a keyboard key, a mouse button with
no controller input, and the screen edge picture. The icon in a speech bubble
and a hint in a menu do not change. With the mouse as the owner, with
`controller_hints=0`, with `hint_card=0`, and in the stereoscopic window (a
headset with no projection layer), the hints draw in the eye pictures. If the
runtime refuses the swapchain, the hints go back to the eye pictures too.

### 9.3 The place of the card

`CardPose` in `hint_card_math.h`, from the grip pose of the hand of the card and
the head center, both in the LOCAL space (`ControllersCardPose`). The card uses
no game transform, so it is at the real wrist at each scale of the world.

- The hand: `HandFromGrip` and `HandOutline` use the test hand of the overlay
  (`overlay_math.h`). The wrist is 9.3 cm from the grip toward the forearm. The
  outline is the corners of the palm and the five tips of the open fingers.
- The side: the card is beside the wrist as the head sees it, level with it,
  and at its distance from the head. `ext` is how far the outline goes to that
  side of the wrist in the view. The center is `ext` + 3 cm (`kGap`) + half the
  width from the wrist.
- By construction, each point of the hand is at `ext` or less, and the card
  starts at `ext` + 3 cm. So the card is not in the hand in any pose, it does
  not cover the hand in the view, and it is not on the place where the fingers
  work. The runtime draws the quad over the eye pictures, so the Hand cannot
  hide the card.
- The card starts on the outer side: right of the right wrist, and left of the
  left wrist. A hand at the right of the body that points ahead has its fingers
  toward the middle of the view. When the fingers point far to the side of the
  card (the extent on its side is 4 cm more than on the other side,
  `kSideExcess`), the card changes side, one time. It changes back only after
  the same excess the other way.
- The card is square to the line of sight to the wrist, with no roll. It goes
  with the hand one to one. It has no motion of its own: no glide and no follow
  delay. The card fades in in 0.25 s and out in 0.35 s, in place.
- The size: 4000 pixels of the picture are 1 m (40 pixels a cm), so a capital
  letter is about 8 mm high and a card with one line is 2.2 cm high. That
  letter is 0.8 degrees at 55 cm, the length of an arm. Most cards are 7 to
  14 cm wide. A wider card stops at 19 cm. `hint_card_size_pct` scales all of
  it. The scroll is opaque, and its rolls and its drop shadow add 1.1 cm to
  the width and 0.8 cm to the height. The plain card has an alpha of 0.86 and
  round corners.

A card on the forearm side of the wrist in the room (away from the fingers and
up) would be between the eyes and the hand when the fingers point along the
line of sight, which is the usual reach into the land. A card under the hand in
the view would go past the finger tips when the fingers point down, and then it
would cover the object that the Hand touches. So the card is beside the wrist.

### 9.4 The prompts

The card also shows what the controller can do now, as a button word and a
short order. The context comes from the mod's own state. `ContextNow` reads it
once a frame, and the first match counts, in this order:

| Context | Source | Prompt |
| --- | --- | --- |
| A dialog box | `ControllersMenuRay` | Trigger: "Select" |
| The spell book is open, or the game refused a miracle of the book less than 4 s ago | `SpellBookHint` (`spell_book.cpp`) | Grip: "Hold and pull out Fireball" for the miracle under the pointing hand ("Take Fireball" with `spell_book_pull_cm=0`). "Pull farther to take it" and grip: "Open to put it back" while the hand pulls a miracle out. "Fireball: No prayer power. Villagers must worship" for a miracle that the game refuses now. "Put your hand on a miracle" with no miracle under the hand. "No miracle to ask for now" and the reason for an empty book. The reason of a refusal for 4 s. In a fight of Creatures (`spell_book_fight=1`): grip: "Use Fireball" for the move under the pointing hand, "Special move: Your Creature has moves to do first" for a move that cannot go now, and "Put your hand on a move". The lines stay while the book is open, and the card of the other hand does not show then (`miracles.md`, "The spell book") |
| A room of the Temple, with the ray | `TempleCardRoom` (`temple.cpp`) | "Select" (the trigger with `temple_click=1`, else the grip), the ring word: "Rooms", the menu word: "Leave the Temple" in the hall, "Back to the hall" in other rooms |
| The teleport aim | `TeleportAiming` | A: "Release to go" |
| A miracle, or a one-off seed, in the Hand | `MiracleHint` (`miracle.cpp`) | The lines of `miracle.cpp`: what the grip does with this kind of miracle, why the game refused the last cast, and how to cancel (the gesture word and the shake) |
| The totem of the Village Centre or a miracle icon of a Worship Site | `VillageHint` (`village.cpp`) | The lines of `village.cpp`. They stay while the Hand is there. |
| The door of the Temple or a leash post, on the land | `TempleLandHint` (`temple.cpp`) | The lines of `temple.cpp` |
| The trigger is held with the arc of a Creature command | `CreatureCommandHint`, aim | Trigger: "Release to send" |
| A far target that the Hand can take | `FarGrabDrawState`, active and valid | Grip: "Pull to fetch". "Activate" for a scroll and for an object that only a script watches (`village.md`), "Hold to collect" for a bulk source, "Hold, then move up or down" for the totem of a Village Centre. For the player's own Creature: "Put the leash on", "Take the leash off" or "Take the leash back", and with `creature_hold_stay=1` a second line, Grip hold: "Make it stay". While the grip holds the Creature in a stay, the one line is Grip: "Open to let it go". With the leash on, the trigger lines of a command target are added. |
| An object under the aim that the Creature can act on, with the leash on | `CreatureCommandHint`, object | Trigger: "Send the Creature". Trigger x2: "Tie the leash", when the leash can go on it. |
| The player's own Creature under the aim, with the leash on | `CreatureCommandHint`, Creature | Trigger: "Take the leash off" |
| A leash tied to an object, with the aim on that object or on the Creature | `CreatureCommandHint`, tied | Trigger: "Take the leash back". Trigger x2 when the aim is on the object. |
| The Hand holds an object | `HandDirectGlowFacts`, holding | Grip: "Open to drop". In a forest, or with the bundle of a take from a forest: the line of `forest_take.cpp`. |
| A fight of Creatures, with an empty Hand | `SpellBookFightNow` (`spell_book.cpp`) | The gesture word "Tap for the moves" while a tap of B can open the spell book (`miracles.md`, "The book of a fight"). The attack and the block have the hints of the game |
| An object to take | hand mode 9 | Grip: "Take" |
| A pile, a field or a fish farm | hand mode `0xD` | Grip: "Hold to collect" |
| An object that the grip taps or clicks, in the same two hand modes: a bell of a quest, or a house that only a script watches (`village.md`) | `HandDirectPressKind`, a tap | Grip: "Activate" |
| The Hand touches the Creature | hand mode `0x13` | Grip: "Stroke or slap". While the mod holds the press for the open hand (`creature_stroke_open`, `creature.md`, 2.10): "Move slowly to stroke" and "Hit fast to slap", with no button. With `creature_open_slap=0`: "Move the hand to stroke", and Grip: "Close and swing to slap" |
| The land, with the leash on | hand mode 3 with the leash | Trigger: "Send the Creature", A: "Teleport" while a press of A can move the player |
| The land | hand mode 3 | On the card of the other hand: the world word "Move the land" (the grip of the other hand, in the God view and on the table), the walk word "Move" (the stick of the other hand) while a push of the stick moves the player, the ring word "Ring menu", the book word "Spells" while a press can open the spell book (`SpellBookCanOpen`), and the first time the menu word "Game menu". On the card of the pointing hand: A "Teleport" (or "Jump" with `teleport=0`) while a press of A can move the player, and the gesture word "Tap for spells" while a tap of B can open the spell book (`SpellBookTapCanOpen`, `spell_book_b=1`). In the old immersive view the trigger moves the land, so Trigger: "Move the land" shows on the card of the pointing hand. |

**The lines of the moves** (`prompt_moves`, 1). A line says what a control
does now, so the lines of the walk and of A show only while the control can
move the player:

- The walk word is the word of the stick ("Stick", or "Pad click" on a wand).
  It shows while the stick of the other hand has the job of the walk
  (`move_stick` 1 or 2, and the stick does not drive the ring), that hand is
  active, the God view owns the view, no grip holds the world, no dialog box
  is up, the camera is the player's, and the game's switch for the drag of
  the land is on (`ControllersWalkPossible`). These are the reasons for which
  `PumpWalk` refuses a push.
- The line of A shows while `TeleportPossible` is true: the last frame of
  the teleport found no reason to refuse a press (`god-view.md`, 14.1). With
  `teleport=0` it shows while the game's jump switch is on.

With `prompt_moves=0` the card has no line for the walk, and the line of A
shows in each case.

The words come from `ControllerHintWord`, the same table as the key caps
(8.3), so they follow the profile, the left hand and `controller_swap_buttons`.
A line for a button that the controller does not have is left out. Outside
the contexts of a target, a line that has the same button word as a hint of the
game on the same card is left out (the hint of the game says what the button
does now). For a target, see "One text for one action" below. The Hand's mode is latched in
the left eye pass, in the `HelpText` callback, after the world is drawn
(`HintCardLatchContext`).

A prompt must help and must not stay in the way (`PromptStep`). Each context
has a dwell, a hold time and a count (`kRules` in `hint_card.cpp`):

1. The context must hold for the dwell before the prompt shows: 0.3 s for most
   contexts, 0.5 s for a dialog or a room of the Temple, 0.6 s for an object in
   the Hand, 1.0 s for the land with the leash on, 1.5 s for the land. A hand
   that moves across objects shows nothing.
2. The prompt shows for the hold time, 4 to 6 s. Then it goes, and it stays
   away until the context ends and starts again.
3. A context shows its prompt 2 to 4 times in a session. After that the player
   knows it.
4. Outside the contexts of a target, a hint of the game for the same button on
   the same card takes the place of the prompt, and that does not count as a
   show.

With `hint_learn=1` a line also goes away when the player knows its action,
in each context and each session (9.10).

**One text for one action.** The hint of the game for the button of a target
comes some frames after the target. With `hint_words` 1, 2 or 3 (3 is the
default) the prompt of a target owns its button for as long as the target is
there: the
hint of the game for that button does not show, so the words of the card do
not change while the target and the action stay the same. The mod chooses its
own prompt because it is there in the first frame and it names the action of
the controller. The hints of the game for other buttons, and the hints with no
button (for example the name of a miracle), stay. For the contexts that are
not about a target (an object in the Hand, the empty land, a dialog box, the
teleport aim) the hint of the game still takes the place of the prompt, and it
is the only text there when it came before the dwell of the prompt ended. With
`hint_words=0` the hint of the game takes the place of the prompt in every
context.

**The take in work.** After the grip closes on an object to take, the game
puts the Hand in its pick up state (state 3), and some frames later the Hand
holds the object (9 frames in a desktop run). In state 3 the mod has no facts
of the Hand, so the context is none. The game gives its hint of the take
("Pick Up") in those frames, and for some frames more while the Hand already
holds the object (6 in a desktop run). Then it gives the hint of the object in
the Hand ("Drop").

With `hint_words` 2 or 3 the context of the take stays for those frames
(`TakeKeepStep` in `hint_card_math.h`). So the card says "Grip Take" from the
frame in which the target comes until the hint of the object in the Hand
comes. The rule:

1. It starts when the grip closes while the card has the prompt of the take,
   or less than 0.15 s after that prompt showed (`kLingerSeconds`). A grip that
   closes on nothing, or on a target with a different prompt, starts nothing.
2. It holds while the Hand is on the object, and while the Hand is empty and
   on no target. It also holds while the Hand has the object and the game
   still gives the hint that the prompt owned.
3. It ends when a different context comes, or when the grip opens. It also
   ends 1.0 s after the close (`kTakeKeepSeconds`), when the game did not take
   the object.

The hints of the game for other buttons, and the hints with no button, show
all through the take. With `hint_words=1` the hint of the game for the grip
shows from the close of the grip until the hint of the object in the Hand
comes.

**The fetch in work.** A fetch from a distance ends as a take does. The far
target goes when the game puts the object in the Hand (`far_grab.cpp`). The
Hand is then in its pick up state, and the mod draws the object on its way to
the Hand (the glide, `grab.md`). The game gives its hint of the take ("Pick
Up") in those frames. In a desktop run it gives "Pick Up" for 16 frames after
the far target went, then no hint for the grip for 3 frames, and then the hint
of the object in the Hand ("Drop").

With `hint_words=3` the context of the fetch stays for those frames
(`FetchKeepStep` in `hint_card_math.h`). So the card says "Grip Pull to fetch"
from the frame in which the far target comes until the Hand holds the object
(`hint_held_latch=1`), or until the hint of the object in the Hand comes
(`hint_held_latch=0`). The rule:

1. It starts when the far target goes while the card has the prompt "Pull to
   fetch", or less than 0.15 s after that prompt showed. The grip must be
   closed, and the object must be on its way to the Hand
   (`FarGrabGlideOrigin`: the game took the press of the fetch). A far target
   that goes for a different reason starts nothing. A far target with a
   different prompt (a scroll, a bulk source, the Creature) starts nothing.
2. It holds while the Hand is empty and on no target.
3. With `hint_held_latch=1` it ends in the frame in which the Hand holds the
   object (see "One text for one object in the Hand"). With
   `hint_held_latch=0` it also holds while the Hand has the object and the
   game still gives the hint that the prompt owned, and while the object is
   still on its way and the game gives no hint for the grip (`FetchWaits`).
   It then ends when the game gives a new hint for the grip.
4. It also ends as the take in work ends: a different context comes, the
   grip opens, or 1.0 s passed since the far target went.

With `hint_words` 2 or less the hint of the game for the grip shows from the
end of the far target until the hint of the object in the Hand comes.

**One text for one object in the Hand** (`hint_held_latch=1`). The context of
a frame comes from the facts of that frame. The game gives its hint for the
object in the Hand 0 to 6 frames after the Hand has it. Later it can give no
hint for the grip for a frame or two, for example while the aim turns, or
while its hint for the object changes from one text to another ("Combine
Scaffolds", then "Build"). So:

1. The fetch in work ends in the frame in which the Hand holds the object,
   and it does not start while the Hand holds an object. From that frame
   until the game gives a new hint for the grip (1.0 s at most), the line of
   the grip has the words of the mod for the object in the Hand
   (`HoldWords`): the words of a tree that the opening does not plant
   ("Lower to plant. Open to drop", the same words that the card gives to
   the hint of the game), the line of a take from a forest, "Open to plant"
   for a tree that the opening plants, or "Open to drop". The hint of the
   take that the prompt owned does not show then (`OwnedStale`). So the card
   says what the grip does with the object from the first frame with the
   object in the Hand. With `hint_held_latch=0` the card says "Pull to
   fetch" until the hint of the game comes, and the fetch in work can start
   again while the object is still on its way.
2. A far target that is not locked is no context while the Hand holds an
   object. The far grab is not ready then, and such a target is the state of
   the frame before.
3. A frame with no words on the pointing card, while the Hand holds the same
   object as in the last frame with words, keeps those words for 0.10 s at
   most (`kHeldGapSeconds`). A card with no words for one or two frames
   between two hints of the game for the same object is a blink.

`hint_held_latch=0` gives each frame the words of its own context.

**After the prompt went.** The card has the hint of the game for the button of
a target for some frames after the target went: 1 to 11 frames in desktop
runs, at most 0.17 s. The last 4 of those frames are the hold of the card
(`kHoldFrames`). No prompt owns the button in those frames. With
`hint_words=3` a hint of the game that a prompt owned does not show for 0.25 s
after the prompt went (`kOwnedSeconds`, `OwnedStale` in `hint_card_math.h`),
while the card has the same button and the same text with no break. So the
card keeps the words of the target for the linger time (see below) and then
shows nothing. It does not show "Pick Up" and then "Take" again. A change of
the target for one frame does not change the words.

The rule hides only the hint that the prompt owned:

1. A hint with a different text shows at once.
2. A hint that comes after a frame with no such hint shows at once.
3. A hint that the game still gives 0.25 s after the prompt went shows then:
   it is true for the place of the Hand. In a frame of the hold of the card
   the game gives the hint no more, so the hint does not show in that frame.

With `hint_words` 2 or less the hint of the game shows in the frame after the
target went, and the words of the target come back for the rest of the linger
time when the hint goes.

A hint of the game with no words (the text has no letter and no digit, for
example "," or ".") never goes to the card with `hint_words` 1, 2 or 3.

**The prompt of a target follows the target.** With `prompt_timing=1` (the
default) rules 1 to 3 do not apply to a context about a thing that the Hand or
the aim is on (`IsTargetContext`, `TargetRule`): a far target, a pile, a field
or a fish farm, an object to take, the Creature, the targets of the Creature
commands and of the leash, the aim of a command, the totem or a miracle icon,
and the door of the Temple or a leash post. Its prompt shows in the frame in
which the context begins, it stays for as long as the target is there, and it
shows each time. When the target changes, the card changes in that frame.

The contexts that are not about a target keep rules 1 to 3, so they do not stay
in the way: the empty land (with or without the leash), an object in the Hand
(its line does not depend on what is under it), a dialog box, a room of the
Temple, and the teleport aim.

A target at the edge: the words of the last target stay for 0.15 s
(`kLingerSeconds`, `LingerOpen`) after it goes, when no other words show. A
new target does not wait for this. The fade of a card that comes is 0.10 s with
`prompt_timing=1` and 0.25 s with 0. `prompt_timing=0` gives the rules 1 to 3
for all contexts, and no linger.

The facts of the frame are the Hand's facts of the same frame: the left eye
pass latches them, and `HintCardEndFrame` reads them after both passes. The
hints of the game for the same button (rule 4) come from the draw of the game
and stay for 4 frames after the last one (`kHoldFrames`).

A miracle in the Hand and the Village lines have no dwell and no limit on
shows: a player with a miracle in the Hand must always see how to cast it and
how to cancel it. With `prompts=2`, rules 2 and 3 do not apply. With
`prompts=0` the card shows only the hints of the game. The prompts do not need
the help options of the game, so a player with "No ToolTips" sees them too.

### 9.5 The keys and the test key

| Key of `bwvr.ini` | Default | Meaning |
| --- | --- | --- |
| `hint_style` | 2 | 2 the model of the controller in the hand, with a card for each lit button (9.14). 1 the card at each wrist |
| `hint_card` | 1 | 1 shows the hints on the card while a controller points. 0 draws them in the eye pictures (`ui-layer.md`, section 15). |
| `prompts` | 1 | 0 no prompts, 1 the first times, 2 always |
| `hint_card_size_pct` | 100 | The size of the card, 50 to 200 |
| `prompt_timing` | 1 | 1 the prompt of a target shows at once, stays while the target is there and shows each time. 0 the dwell, hold and count for all prompts (9.4) |
| `hint_words` | 3 | 1 the prompt of a target owns its button and a hint of the game with no words does not show. 2 is 1, and the prompt of a take also keeps the grip from the close of the grip until the Hand holds the object. 3 is 2, and the prompt of a fetch keeps the grip from the end of the far target until the Hand holds the object, and a hint of the game that a prompt owned does not show for 0.25 s after the prompt went. 0 the hint of the game takes the place of the prompt, as it comes (9.4) |
| `hint_held_latch` | 1 | 1 the card keeps one text for one object in the Hand: a fetch in work ends in the frame in which the Hand holds the object, and the card has the words of the mod for the object until the game gives its hint for it. A far target with no lock is no context while the Hand holds an object, and a frame with no words keeps the words for the same object for 0.10 s at most. 0 each frame has the words of its own context, and the fetch in work waits for the hint of the game (9.4, "One text for one object in the Hand") |
| `hint_palm_check` | 1 | 1 a grip hint of the game over the land does not show while the search at the palm is off, because a press there acts on no object. 0 it shows (9.9) |
| `text_click` | 1 | 1 shows the prompt of a text that waits for a click in each view, and makes the trigger that click. 0 gives that prompt the rule of each other hint of the left button (section 10) |
| `prompt_moves` | 1 | 1 the prompt of the land has the line of the walk with the stick while a push moves the player, and the line of A shows only while a press of A can move the player. 0 no line for the walk, and the line of A shows in each case (9.4) |
| `hints_follow_game` | 1 | 1 the ToolTips option of the game chooses the rule of `hint_learn`: All ToolTips is 0, the other options are 1 (9.10). 0 `hint_learn` chooses. Not in the launcher |
| `hint_learn` | 1 | With `hints_follow_game=0`: 1 a line of a prompt that teaches an action goes away after the player did the action 3 times, and comes back after 10 minutes of play with no use of it. Each line shows in a lesson of the tutorial. 0 each line shows always, and the mod counts nothing (9.10). Not in the launcher |
| `hint_counts_test_file` | empty | Test key. The full path of the file of the counts. Empty is `bwvr-hint-counts.ini` beside `bwvr.ini` (9.10) |
| `hint_card_style` | 1 | 1 each card is a parchment scroll with dark ink and a wax seal for each button word (9.11). 0 the plain dark card with white Segoe UI letters. The launcher row "Card look": "Scroll" is 1, "Plain" is 0. The same key sets the look of the spell book (`miracles.md`), of the ring (`controllers.md`, 10.4) and of the keyboard in the headset (`ui-layer.md`, section 21) |
| `hint_card_pictures` | from `hint_controller` | 1 each line of a button has a small picture of the controller with that button lit, before the badge or the seal (9.13). 0 the button word only. The default is 1 with `hint_controller=1` and 0 with `hint_controller=0` (9.14). Not in the launcher: a save of the launcher removes it, and a test can write it |
| `hint_card_saving` | 1 | 1 while the game saves, the card of the pointing hand says "Saving..." (9.12). 0 the cards say nothing in a save |
| `hint_card_save_test` | 0 | Test key. 1 saves each new picture of a card as `bwvr-hintcard-draw-NNN-FFFFF.bmp` over a checkerboard (NNN counts the pictures, FFFFF is the frame, 40 pictures at most) |
| `font_warm` | 1 | 1 a thread of the mod draws each letter of each font of the cards one time at the start of the game (9.11, "The first draw of a font"). 0 the first draw of each font of a card makes its letters on the frame thread |
| `panel_warm` | 1 | With `font_warm=1`: 1 the same thread then draws the page and the parts of the first picture of the panel of places and of the settings window, and a thread draws the drawing of the page Controls (9.11, "The warm of the panels"). 0 the first picture of each panel draws them on the frame thread |
| `hint_card_fonts_test_dir` | empty | Test key. The folder of the font files of the scroll. Empty is `bwvr-fonts` beside `runblack.exe`. A desktop run sets the staged folder `bwvr\out\stage\bwvr-fonts` of its worktree |

`hint_card.cpp` reads the keys itself, at the first frame. With `test_keys=1`
and `ui_panel=0`, Ctrl Shift F11 switches between the card and the hints in the
eye pictures, for a live comparison. With `test_keys=1`, Ctrl End switches
`prompt_timing` between 1 (a long pulse in the pointing controller) and 0 (a
short pulse). Ctrl Home changes `hint_words` from 3 to 2 to 1 to 0 and back.
The pointing controller gives one short pulse for each unit of the value:
three pulses for 3, two for 2 and one for 1. It gives one long pulse for 0.
Ctrl and Shift with the period key switch `prompt_moves` between 1 (a long
pulse) and 0 (a short pulse). The word `promptkey` of the scripted controller
does the same in a desktop run. `hint_learn` has no test key: the launcher
row "Hints" sets it. `hint_card_style` has no key of the keyboard. With
`debug_menu=1` the switch "Card look" (group Interface) of the debug page
changes it, and each card draws its picture again in the next frame. The
ring (`controllers.md`, 10.4) and the keyboard in the headset follow it too.
The switch "Card pictures" of the same group changes `hint_card_pictures`
in the same way.

### 9.6 The log

- `hint card : hint_card=1, ... prompts=1, ...` once, with the settings, and
  one line each for `prompt_timing`, `hint_words`, `prompt_moves` and
  `hint_card_style`.
- `card scroll : the words use Alegreya and the seals use Alegreya SC, from
  the folder bwvr-fonts. The noise tile and the fonts took 8.5 ms on the warm
  thread`: once, on the thread of the warm, or on the frame thread at the
  first picture of a scroll with `font_warm=0`. When a font file does not
  load, the line names the font in its place (Georgia, then Segoe UI) and
  the first file that did not load.
- `card scroll : font_warm=1: a thread of the mod drew each letter of 20
  fonts of the cards one time in N ms`: once, at the start of the game.
- `card scroll : a card asks for the font of the words with a capital of N
  px, and the warm did not draw it`: once for each such font. The table
  `kWarm...Caps` of `card_scroll.cpp` must then get the new size.
- `hint card : frame N, a new picture of the card of the pointing hand in
  the scroll look, 501 by 119 px, took 1.80 ms`: one line for each new
  picture (24 lines at most). The report window has a line with the count of
  the new pictures, their mean time and the longest time.
- `hint card : frame N, the card of the right hand: [Grip] Take. 6.0 by 2.2 cm,
  241 by 86 px, at x y z m, 7.4 cm to the right of the wrist in the view and
  55 cm from the head. The prompt is for an object to take`: each time the words
  or the side of a card change (160 lines at most).
- `hint card : frame N, the pointing card now says: [Grip] Take. The context of
  the Hand is an object to take since frame M, so the card is K frames and T ms
  behind it (prompt_timing=1)`: one line each time the words of the pointing
  card change (400 lines at most). K is the wait of the player.
- `hint card : frame N, the grip closed on an object to take. The prompt of the
  take keeps the grip until the Hand holds the object ...`, and `hint card :
  frame N, the prompt of the take let the grip go K frames after the close:
  the context of the Hand is now an object in the Hand` (or `the grip opened`,
  or `the time limit passed`): one line for the start and one for the end of
  each take in work, with `hint_words` 2 or 3 (60 lines at most).
- `hint card : frame N, the far target went with the grip closed, and the
  object comes to the Hand. The prompt of the fetch keeps the grip ...`, and
  `hint card : frame N, the prompt of the fetch let the grip go K frames after
  the far target went: the context of the Hand is now an object in the Hand`
  (or `the grip opened`, or `the time limit passed`): one line for the start
  and one for the end of each fetch in work, with `hint_words=3`. These lines
  count in the same 60 lines.
- `hint card : frame N, the Hand holds P, the object of the fetch, and the
  game gives no new hint for the grip yet. The prompt of the fetch goes now,
  and the card has the words of the mod for the object`, `hint card : frame
  N, the words of the mod for P end after K frames: the game gives its hint
  for the grip` (or `the Hand does not hold it now`, or `the time limit
  passed`), `hint card : frame N, the pointing card keeps "[Grip] Combine Scaffolds": the Hand holds the
  same object P, and this frame has no words for it. The context is ..., the
  prompt is ..., and the game gives K lines, J of them on the card`, and
  `hint card : frame N, the far target T is no context: the Hand holds P`:
  with `hint_held_latch=1` (60 lines at most). The report window has the
  count of each, with `hint_held_latch=N`.
- `hint card : frame N, the hint "[Grip] Pick Up" of the game did not show on
  K frames after its prompt went at frame M: the game gives it no more` (or
  `the time limit passed, so it shows now`, or `a prompt owns it again`): one
  line for each hint that a prompt owned and that did not show after the
  prompt went, with `hint_words=3` (60 lines at most).
- `hint card : the hint "[Trigger] Move" of the game does not show: the trigger
  does not move the land here. The grip of the other hand moves it`: one time
  for each of the two false hints (9.9).
- `hint card : hint_learn=1, a line that teaches an action goes away after the
  player did the action 3 times, and comes back after 600 s of play with no
  use of it. ... The counts are in <path>: 1234 s of play, take 3, collect 0,
  ...` once. With `hint_learn=0` one line says that the mod counts nothing.
- `hint card : frame N, the camera controls of the game are 0x48. A lesson of
  the tutorial runs, so each line of the cards shows, whatever its count`: at
  the first frame and at each change (9.10).
- `hint card : frame N, the player did the action "fetch": the Hand holds the
  object of the far target. It worked 3 times now, so its line goes away. It
  comes back after 600 s of play with no use of it`: one line for each use.
- `hint card : frame N, the line "[Grip] Pull to fetch" does not show: the
  player did its action "fetch" 3 times, the last 4 s of play ago`, and `...
  shows again: the player did not use its action for a long time` (or `a
  lesson of the tutorial runs`): one line when the line of an action goes, and
  one when it comes back. These lines and the two above are 200 lines at most.
- `hint card : the mod cannot write the counts of the lines to <path> (error
  N)`: once, and the mod then writes no more.
- On a capture frame: the line above, a line with the whole pose (the turn, the
  wrist, the finger tips, the grip, the head and the two extents), and two
  pictures for each card beside the eye pictures:
  `bwvr-hintcard-right-NNNNN.bmp` or `bwvr-hintcard-left-NNNNN.bmp` (with its
  alpha) and the same name with `-over` (over a checkerboard).
- Each report window: the frames with the route, the frames with each card, the
  hints of the game that went to the cards, the frames with a false hint that
  did not show, the frames with words and no tracked hand, the frames that a
  card did not show because it was on the other hand, the changes of side, and
  the prompts by context. The line of `hint_words` has the hints with no
  words, the hints that a prompt owned, the closes of the grip on a take, and
  the frames with no target in which the prompt of the take kept the grip. It
  also has the fetches in work, the frames in which the prompt of the fetch
  kept the grip, and the hints that did not show after their prompt went.
  With `hint_learn=1` a line gives the frames on which a line that the player
  knows did not show, whether a lesson runs, the play clock and the counts.
  `ui depth : N tooltip calls went to the hint card and
  did not draw in an eye picture`. `XrScreen` counts the quad layers of each
  card.

### 9.7 What is not built

- Glyph pictures of the buttons in the hints of the game (section 5). The
  badge, the seal and the picture of the button (9.13) are the mod's own
  art.

### 9.8 Tests

The math test (`hint_checks.h`, in `test/controller_math`) covers:

- The hand: the wrist, the mirror image of the left hand, the outline.
- 4000 poses of both hands, with any turn: each one has a card, no point of the
  outline is nearer than 3 cm to the card, each corner of the card is at the
  depth of the wrist, and the card is square to the line of sight with no roll.
- 3000 poses of play (the hand 25 to 60 cm ahead and 20 to 50 cm under the
  head, the fingers ahead and down, turned 40 degrees to each side, rolled 60
  degrees): the card covers no point of the hand in an eye, its center is 8 to
  16 cm from the wrist, and its front is less than 32 degrees from the head.
- The side: fingers that turn to the right change the side one time, at 38
  degrees, and back one time, more than 10 degrees later. Between the changes,
  1 degree of turn moves the card less than 4 mm. A hand that shakes 3 degrees
  never changes the side.
- A wrist straight under the head uses the last direction.
- The size, the prompt rule (dwell, hold, count, a hand that goes across
  objects, always), the rule of a target (no dwell, hold or count), the linger
  and the fade.
- The take in work and the fetch in work: each start, each end, and each case
  that starts nothing. The hint that a prompt owned: 6 frames of it do not
  show at each frame rate from 24 frames a second, and it shows after 0.25 s.
- `GameHintTrue` for each case of 9.9.
- 2000 poses of two hands: each has two cards, more than 95 percent start on
  the outer side, no card is on its own hand or on the other hand, and the two
  cards never meet. A left hand at the card of the right hand, and
  `CardsOverlap`.

The desktop runs to make: the card with the hints of the game (`help_test=1`)
and the card with the prompts only (`prompts=2`). The pictures of the cards are
sharp at 40 pixels a cm.

The lines that the player knows (9.10) have their own math test
(`learn_checks.h`) and desktop runs of their own (9.10, "Tests").

The desktop has no runtime, so no desktop run shows the quad layers of the
cards. The hand pose is from the game frame, and the runtime moves the quad
only for the head. The desktop runs have 60 to 90 frames a second. The checks
in a headset are in `headset-checks.md`, and the checks that a desktop run can
prove are in `roadmap.md`, R12.

### 9.9 Two cards and true hints

**The hints of the game, and what is true.** `GameHintTrue` in
`hint_card_math.h` is the rule. It tests the button code and the mod's own
state, never the caption, so it holds in each language of the game. The
prompt "Continue" is known by its node in the HelpSystem, not by its words
(section 10).

| Hint of the game | Mouse button | With the controllers | The card |
| --- | --- | --- | --- |
| "Move" over the land | Left, code 1 | False in the God view and on the table. The game's land drag runs, but the picture does not come from the game camera, so nothing moves (`GodDragAfter`). The grip of the other hand moves the land. False also with the leash on: the trigger commands the Creature and does not reach the game. True in the old immersive view. | Does not show where it is false. The land prompt shows "Grip Move the land" on the card of the other hand. |
| "Focus Creature" over the land with the leash on | Right, code 2 | False. It is the tooltip of the leash (`0xEA2`): a press sends the Creature to that place. `creature_command.cpp` leaves that packet out for the grip, and the trigger sends the Creature. | Does not show over the land (hand mode 3) while the leash is on. The prompt shows "Trigger Send the Creature". |
| A grip hint over the land (hand mode 3), for example "Pick Up" near a fish farm in the sea | Right, code 2 | False while the search at the palm is off (one target, `palm_search=0`). The game names an object near the land behind the palm, and a right press with an empty pick record takes it (`fn_005D39E0`). The mod gives such a press no object. An object at the Hand's point is in the record, and then the hand mode is not the land | Does not show (`hint_palm_check=1`). At a fish farm the prompt shows "Grip Hold to collect" ([grab.md](grab.md), "The fish in the sea"). `hint_palm_check=0` shows it |
| "Continue", while a text waits for a click | Left, code 1 | True in each view: the trigger is the left button, and the game takes that click at each place of the pointer (section 10) | Shows as the first line, "Trigger Continue". No prompt of the mod for the trigger takes its place. With `text_click=0` it has the rule of "Move" |
| "Pick Up", "Plant", "Catch", "Throw", "Drop", "Activate", "Reminder" | Right, code 2 | True: the grip does the work of the right button | Shows. With an object in the Hand the card says "Grip Drop", and "Grip Throw" while the game gives that word (`creature_recipe.ps1 -Kind open`, with `help_test=1`) |
| "Plant" with a tree in the Hand | Right, code 2 | The text is the same for each release, so it is not always true: a hand higher than `release_fall_cm`, a tree that leans more than 0.2 rad, no dry land, a tree on fire or a body in the way lets the tree fall | The card keeps "Plant" when the opening plants the tree. Else it says "Lower to plant. Open to drop" or a line for the other cause, for example "Object in the way. Open to drop" (`tree_plant_hint`, `tree_plant_bodies`, `grab.md`, "A tree in the Hand") |
| "Interact" on the Creature | Right, code 2 | True. The grip is the control that touches the Creature. | Shows. The prompt of the mod says "Grip Stroke or slap". |
| "Zoom Out" | The wheel, code `0x10` | True: the stick zooms | Shows |
| "Temple Health: 100%", "Amount: 128" | None | True | Shows |

**The control that touches the Creature** [V]. `controllers.cpp` sends the
trigger as the game's left button and the grip as the right button. The game's
step of the default action (`0x005D5190`) gives a left press to `0x005D1320`,
which is a jump to `fn_005D1AB0`: the land drag, with the camera and the
altitude of the land and no test of an object. It gives a right press to
`fn_005D1330`, which reads the object of the next pick record and its bit
`0x10` (`0x005D13DC`). So the grip starts the stroke and the slap, and the
trigger does not.

**One card for each controller.** A line names a control of one controller, so
it shows at the hand that holds that controller.

- The card of the hand that points: each hint of the game, and each prompt for
  the trigger, the grip, the stick and the face buttons of that hand.
- The card of the other hand: the prompts for the grip that moves the land
  (`kWordWorld`, only while `grab_world` is on), for the stick that moves the
  player (`kWordWalk`, only while that stick has the job of the walk), for
  the button of the game menu (`kWordMenu`: the menu button of the left
  controller, or Y with `button_layout=0`), and for the control of the ring
  (`kWordRing`: Y, or X with `button_layout=0`, or the stick when only the
  stick opens the ring).
  For a left handed player the menu button is on the controller of the
  pointing hand, and its prompt is on that card. The card of the other hand
  does not show while the ring is open.
- Both cards can show in one frame. Each one is a quad layer of its own with
  its own swapchain (`kCardHintPointing` and `kCardHintOther` in `xr_screen.h`),
  placed by `CardPose` at the wrist of its hand.
- A card that would hide a point of the other hand in the view does not show
  (`CardCoversAny`, with 1 cm of margin). When the two cards overlap in the view
  (`CardsOverlap`), the card of the other hand does not show.
- A hand that is not tracked has no card.

**The look.** Short lines (at most four), a badge with the button word, and one
size of letter. The fade is soft: 0.25 s in (0.10 s with `prompt_timing=1`) and 0.35 s out, in place. The
prompts of a target show at once and stay while the target is there. The other
prompts keep their rule: with `prompts=1` each one shows only the first times,
and with `prompts=2` each one shows always.

The subtitles and the help text have a card of their own, fixed in the room:
`ui-layer.md`, section 17.

### 9.10 The lines that the player knows

Code: `src/mod/hint_learn_math.h` (the count, the time to come back, the
lesson, the take and the drop), `LearnFrame` and `LearnFilter` in
`src/mod/hint_card.cpp`, and the calls of `HintCardLearnDone`.

The ToolTips option of the game (Options, Help Options) chooses the rule,
with `hints_follow_game=1` (the default): All ToolTips shows each line
always, and Intelligent ToolTips (the default of the game), Minimum ToolTips
and No ToolTips take a line away when the player knows it. The mod reads the
option once a frame (`HintCardFollowTooltips`), and a change in the options
of the game acts at once. With `hints_follow_game=0` the key `hint_learn`
chooses, as below. The launcher and the VR Settings window have no row for
it.

With `hint_learn=1` a line of a prompt that teaches an action goes away when
the player knows the action:

1. The mod counts each use of the action that worked (the table below).
2. After 3 uses the line does not show.
3. When the player does not use the action for 10 minutes of play, the line
   shows again. The next use takes it away again.
4. While a lesson of the tutorial runs, each line shows, whatever its count.
   The counts still go up.

With `hint_learn=0` ("Always") each line shows as the rules of 9.4 give it.
The mod then counts nothing and writes no file.

| Action, in the file | The lines | A use that worked | Where the mod sees it |
| --- | --- | --- | --- |
| `take` | Grip "Take" | The grip closes while the Hand is on an object to take, and the Hand holds an object less than 1 s later, with the grip still closed | `TakeStep`, from the facts of the Hand |
| `collect` | Grip "Hold to collect", at the Hand and at a distance | At the Hand: as for `take`, on a pile, a field or a fish farm. At a distance: the game takes from the bulk source | `TakeStep`, and the Take state in `far_grab.cpp` |
| `fetch` | Grip "Pull to fetch" | The Hand holds the object of the far target | `far_grab.cpp` |
| `drop` | Grip "Open to drop" | The Hand held an object (not a miracle), and then it holds nothing with the grip open | `DropStep` |
| `world` | Grip "Move the land", in the God view and on the table | From the press to the release, a grab moved the land 5 cm or more in the room, turned it 3 degrees or more, or changed its scale by 3 percent or more | `Release` in `world_grab.cpp` |
| `walk` | Stick "Move" | A walk with the stick went 10 cm or more in the room | `StopWalk` in `tabletop.cpp` |
| `teleport` | A "Teleport", A "Release to go" | The teleport moved the player | `Commit` in `teleport.cpp` |
| `ring` | "Ring menu" | The ring opened | `RadialMenuOpen` |
| `send` | Trigger "Send the Creature", Trigger "Release to send" | The game sent the Creature to an object or to a place | `creature_command.cpp` |

The other lines always show: the hints of the game (the "Help Options" of the
game control them), the lines of a miracle, of the Village and of the Temple,
the lines of the leash and of the stay, "Activate" at a scroll or at an object
that only a script watches, "Stroke or slap", "Select" in a dialog box, "Game menu" (it shows only the first time in
a session), "Jump" with `teleport=0`, the lines of a forest, and "Trigger Move
the land" in the old immersive view.

**The button stays owned.** A line that the player knows still owns its
button for a target (9.4, "One text for one action"). So the hint of the game
for that button ("Pick Up") does not take its place, and the card has no line
for the grip at that target. A card with no line does not show.

**The lesson.** `CameraHelp::EnabledFeatures` `0x009CDD6C` holds the camera
controls that a script lets the player use. A script of the tutorial sets an
interface level for each step, and level 0 (0x1BF) at its end (`god-view.md`,
"The interface levels"). The mod reads the value once a frame, and each value
other than 0x1BF is a lesson: the walk to the village (0x48), the way to the
Temple (0x18), the lessons of the turn, the tilt and the zoom (0x1A, 0x1B,
0x3F), and a scene of a quest with no camera controls (0). In the test saves
`pen` and `temple` the value is 0x1BF [M].

**The play clock** counts the seconds in which the hints go to the cards: a
controller points in the game. A long frame counts as 0.25 s. The 10 minutes
are on this clock, so a session of tomorrow does not bring back each line.

**The file** is `bwvr-hint-counts.ini` in the game folder, beside `bwvr.ini`.
It is never in the profile of the player and never in the registry:

```
[hint_counts]
play_seconds=1234
take=3,1200
fetch=5,1180
```

Each value is the count and the play clock at the last use. The mod reads the
file at the first frame. It writes the whole file again when a count changed
or the play clock is 60 s past the file, at most once in 10 s: first to
`bwvr-hint-counts.ini.new`, then in its place. To show each line again, the
player deletes the file. The uninstaller deletes it. A desktop run sets
`hint_counts_test_file` to a file in the folder of the run (`desk_test.ps1`)
and deletes that file before the run. So each run starts with no counts, and
no run writes the file of the game folder.

**The default.** "Until learned" is the default, because the line that a new
player needs most, the grip on an object, still shows long enough. It shows
at each object until the grip took 3 of them, and the walk to the village and
each camera lesson of the tutorial show each line. When the player does not
take an object for 10 minutes of play, the line comes back.

**Tests.** The math test (`learn_checks.h`): the count and the time to come
back, the rule of a line in a lesson and with `hint_learn=0`, the lessons of
each interface level, the play clock, the take (and the cases that are no
take), the drop, a start of the ring, the grab, the walk, and the values of
the file. The desktop runs:

- Six takes at the store of Land 1, in the test save `pen`:
  `hand_run.ps1 -Kind one -Set "seek_plan=hold,hold,hold,hold,hold,hold;near_test_flips=4610;hint_learn=1;hints_follow_game=0"`.
  Each seek goes to the nearest object that the Hand can hold, and the flip
  at 4610 gives `near_rule=2` before the first seek. The card has "Grip Take"
  for the first three takes, and no line for the grip at the next three. The
  hints of the game and the lines of the Village stay. With `hint_learn=0`
  the card has the line at each take.
- A file of the counts with each count at 5 (`hint_counts_test_file`). In the
  test save `pen` (0x1BF) the far target has no line "Grip Pull to fetch". In
  the walk to the village of a new game (`spawn_run.ps1 -Choice normal`, 0x48)
  "Grip Pull to fetch", "A Teleport" and the four lines of the other card
  show. That run needs a press of the trigger for each text of the story that
  waits for a click: at 47 frames a second the fourth one comes at frame 10224.
- `verify_build.ps1`: the fetch, the drop and the teleport of the run `aim2`
  count, and the file of the counts is in the folder of the run.

A far fetch of the rock at the pen does not repeat in a run: after the first
fetch the word `aimfar` finds no target inside the influence. So a run cannot
show three fetches there.

Not shown by a run: the collect, the grab of the land, the walk, the ring,
the commands of the Creature, and a line that comes back after 10 minutes of
play. The math test has the rules for them.

### 9.11 The look of the card

Code: `src/mod/card_scroll.cpp` and `.h` (the art), `RasterScroll` in
`src/mod/hint_card.cpp` (the layout). The fonts are in
`third_party/fonts`.

With `hint_card_style=1` (the default) each card is a small parchment scroll,
to match the old world look of the game. The same key and the same art give
the page of the spell book (`miracles.md`, "The spell book") and the seals
and the card of the ring (`controllers.md`, 10.4). The parts, from the back:

1. A soft drop shadow 3 px to the right and 5 px down. It comes from the
   outline of the shape with a distance test, so it needs no blur.
2. The paper: a warm color with light and dark areas and a grain of fibers,
   a torn top and bottom edge, and a burnt brown rim along the edge.
3. A rolled end at each side: a cylinder with a shade, a line where the paper
   wraps, and a hollow at each end.
4. A wax seal for each button word, with an uneven edge, a raised rim, a
   shine and its own small shadow. The trigger is green, the grip is amber,
   and other buttons are red. The word is in capitals: light letters on green
   and red, dark letters on amber.
5. The words in dark brown ink. The ink bleeds 1 px into the paper.

The grid of the plain card stays: 40 px a cm, a row of 66 px, a seal of
50 px, and a pad of 18 px. The capital letter of the words is 31 px, as the
capital letter of Segoe UI at 44 px, and that of a seal word is 23 px. The
mod measures the capital H of each font, so a font in place of Alegreya has
the same letter height. The rolls and the shadow add a margin around the
paper (`card_scroll.h`). The paper is opaque.

**The fonts.** The words use Alegreya Bold and the seals use Alegreya SC Bold,
both under the SIL Open Font License 1.1. Alegreya is a variable font: GDI
gives its Bold instance for the weight 700. The installer and `dev.ps1 install`
put the files in `bwvr-fonts` of the game folder, with `OFL.txt`. The mod
loads them with `AddFontResourceEx` and `FR_PRIVATE`, so they are for the game
process only. When a file does not load, the words use Georgia, then Segoe
UI, and the log says so. No font of the game is used.

**The grain and the cost.** The headset shows a card smaller than its picture
(about 26 pixels of the view for each cm at 55 cm), so a detail of 1 px would
shimmer. The smallest cell of the noise is 4 px. The swapchain of each card
also has mip levels and a clear edge (`ui-layer.md`, section 26), so the
thin lines of the words do not shimmer and the edge of the quad is clear. `card_scroll::Start` makes
one noise tile of 256 by 256 pixels and the tables of the burnt edge, one
time. It also bakes the paper into the tile: the color of each pixel with
its light and dark areas and its grain, and the opaque pixel 64 px or more
from each edge, where the burn of the edge is at its last step. A pixel of
paper is then one read and the burn of its edge, and a pixel deep in the
paper is one read only. A baked pixel is the same, bit for bit, as the
pixel of the full mix. A new picture makes no blur. The picture is drawn
again only when the words of the card change. The text of GDI costs most,
not the paper.

**The first draw of a font.** The first DrawTextW of a font at one size
costs 6 to 11 ms: GDI makes each letter, and the text layout of Windows,
which DrawTextW goes through, makes its own data for that font and size.
Each card draws its words with DrawTextW. Both costs are for the whole
process, for each thread and each DC. Without a warm they come on the frame
thread at the first card, the first picture of the book, the ring, the
keyboard, the panel of places and the debug window. With `font_warm=1`
(the default) `card_scroll::WarmStart` starts a thread of the mod at the
install of the hooks, with a priority below normal. The thread loads the
fonts and makes the noise tile (`card_scroll::Start`, which the frame
thread then finds done), then draws the printable ASCII, the letters of
Latin-1, the quotes, the dashes and the dots one time in each font of the
cards, with DrawTextW: the words in 16 sizes, the seals in 5 and the digits
in 1. Each size
comes from a constant of the card that uses it (the table in
`card_scroll.cpp`). A font that a card asks for and the table does not have
gets a line in the log. A draw with TextOutW is not enough: it makes the
letters, but not the data of the text layout. A test program with
`card_scroll.cpp` outside the game measured the first DrawTextW of a line of
words: 6.6 to 10.9 ms with no warm, 7.2 to 10.5 ms after a warm with
TextOutW, and 0.10 to 0.26 ms after a warm with DrawTextW. The warm takes
about 0.3 s on its thread. The warm does nothing with `hint_card_style=0`,
which uses Segoe UI.

The other parts of a first picture are the parchment itself. In the same
test a page of 1024 by 1024 px (`card_scroll::Page`) took 1.8 to 3.4 ms and
a key 0.1 ms. The panel of places draws 42 parts in its first picture, so
its keys are about 4 ms of it. Later pictures copy the parts
(`panel_kit::Tiles`).

**The warm of the panels.** With `panel_warm=1` (the default) the thread of
the warm runs jobs after the fonts (`card_scroll::WarmAdd`). The job of the
panel of places draws its page and the parts of a first picture. The job of
the window of the settings and of the debug switches draws its page, its
tabs and the rows of the first group of the settings (`ui-layer.md`, 22.4
and 23.3). So the first open of a panel copies these parts. The drawing of
the controllers of the page Controls gets a thread of its own when the
profiles of the controllers are known (`ui-layer.md`, 24.6). A panel that a job draws waits for the end of the thread
before it uses its picture (`card_scroll::WarmWait`). The thread ends long
before a player can open a panel. When a panel waits, the log says so.

**Tests.** A desktop run saves each new picture of a card with
`hint_card_save_test=1`, and loads the fonts from the staged folder of its
worktree (`package.ps1 -StageOnly`, then `hint_card_fonts_test_dir`). The
run is the six takes at the store of Land 1 (9.10), with the keys
`hint_learn=0;hints_follow_game=0;prompts=2;hint_card_save_test=1;hint_card_fonts_test_dir=<folder>`
added to `-Set`. With `hint_card_style=1` the pictures show the scroll, the
seals and the ink, and the log line `card scroll` names Alegreya and
Alegreya SC. With `hint_card_style=0` the pictures are the plain cards. In
these runs a new picture of the scroll takes 0.55 to 1.1 ms, and a plain one
0.3 to 0.9 ms. The first picture of the scroll takes about 14 ms: it makes
the noise tile and loads the fonts (about 8.5 ms), and GDI draws each letter
of the new fonts for the first time. A line that is too long for 19 cm gets
a smaller font, down to 70 percent, and then a second row of the card, in
both looks (`ui-layer.md`, "Words that fit"). A card has at most 4 rows.

The checks in a headset are in `headset-checks.md`, and the checks that a
desktop run can prove are in `roadmap.md`, R12.

### 9.12 The card of a save

The game writes a save on the game thread. `GameOSFile::SaveAllGame`
(`0x00558160`) draws the save box in one frame with no scene
(`GameSavingBox`, `0x00557FC0`), writes the files, and only then returns. The
mod sends no frame of that box: the frame comes less than 150 ms after the
last stereo frame, so it is no screen with no scene (`ui-layer.md`, 1.4). The
game gives no frame until the save is over, so no card can change in that
time. The headset shows the layers of the last frame, which the hold sends
again (`backend.md`, "The hold of the last frame").

So a hook on `SaveAllGame` makes the card before the save starts
(`HintCardSavingLayer`). The card of the pointing hand has one line,
"Saving...", at the place of the card of the last frame.
`XrScreen::HoldCard` puts it into the layers of the hold. The card shows
until the game gives a frame again, and then it fades out in 0.35 s, as each
card does. The card needs the route of the last frame: a controller points,
and the cards showed.

| Key | Default | Meaning |
| --- | --- | --- |
| `hint_card_saving` | 1 | 1 the card "Saving..." in a save. 0 the cards say nothing in a save |

The log: `hint card : frame N, the game saves: the card of the right hand
says "Saving..."` at the start, and `save card : the game saved in N ms` at
the end, with the reason when the card did not go to the hold. With
`hint_card_save_test=1` the picture of the card is in the folder of the run.

A new game of the desktop saves near frame 830, so
`creature_recipe.ps1 -Kind open -NewGame` shows the card. A desktop run has
no headset session, so it shows the picture and the log, not the hold. Only
a headset can show that the card stays in the view for the whole save, and
with `xr_hold_ms=0` there is no hold and no card.

### 9.13 The pictures of the buttons

Code: `src/mod/hint_picture_math.h` (the picture) and `PutPictures` in
`src/mod/hint_card.cpp` (the layout). The checks are in
`test/controller_math/hint_picture_checks.h`.

With `hint_card_pictures=1` (the default with `hint_controller=1`) each line of a button has a small
picture before its badge or its seal: a drawing of the controller with the
button of the line lit. The words stay. A line with no button, or with a
button that the drawing does not show, has no picture.

**Two views.** The face buttons, the stick, the pad and the menu button are
on the top of a controller. Their picture is a part of the drawing of the
page Controls (`controller_art_math.h`, `ui-layer.md`, 24.6), seen from
above. The trigger and the grip are under the controller and on its handle.
Their picture is the side of the controller (`SideOf`): the head, the
handle, the stick on the top, the trigger under the front of the head and
the grip on the handle. Each kind has its own side: the flat head of a
Touch controller, the long bar of an Index controller, and the ring and the
long handle of a wand and of a Mixed Reality controller. The select button
of a simple controller is on its top. All of it is our own art in code.

**The button of a line.** The mod finds the control from the button word
and from the controller of the card (`ControlOfWord`). The words are those
of `controller_hints.cpp`, so a change of the map of the buttons changes the
picture too. "A x2" and "Grip hold" name the same control as "A" and "Grip".
The kind of the controller comes from its interaction profile, or from the
test key `hint_profile`, as on the page Controls. The left controller is the
mirror of the right one, and the menu button of a Touch controller is only
on the left one.

**The window.** A full controller from above in the height of a row would
be too small: a face button would be about 4 px of the view at 55 cm. So
the picture of a top view is a square window of 140 units of the drawing
around the lit control, in 60 by 60 px of the card (1.5 cm). Each window of
a top view has the same scale, so a face button of a Touch controller is
about 10 px of the card and 7 px of the view. When the part of the body
that has the control fits in the window, the window holds all of it: the
whole ring of the face buttons of a Touch controller. Else the control is
in the middle of the window, and the window goes at most 16 units past the
drawing. A side view holds the whole controller, with a margin of 7 units.
The edge of the picture fades out over 5 px, with round corners, so a cut
outline does not end in a hard line.

**The look** (`LookOf`). On the scroll the outline is a dark brown ink,
darker than the words, 3.4 px wide, and the body has a pale fill, so the
shape reads on the paper. On the plain card the outline is light gray, 3 px
wide, on a slate fill. The other controls are at 85 percent on the scroll
and 75 percent on the plain card. The lit control has the color of its
badge or its seal: green for the trigger, amber or gold for the grip, red on
the scroll and white on the plain card for the other buttons. It has a soft
halo of the same color and a thin edge in ink.

**The layout.** The picture is in the middle of its row, before the badge
or the seal, with 10 px to it. While one line of a card has a picture, each
line of a button has the place of a picture, so the badges and the seals
stay in one column. A line with no button starts at the left edge. A picture makes its line 70 px wider. A line that is too
long for 19 cm gets a smaller font, and then a second row, as with no
picture.

**The cost.** The mod makes each picture one time for each look and tone
(`Bake`), and keeps 24 of them. A new picture of a card copies the pictures
of its lines. Each bake writes a line in the log, 24 at most:
`hint card : frame N, the picture of the right Touch first face button for
"A" in the scroll look, 60 by 60 px, took N ms`. The line of each new
picture of a card gives the count of its pictures of buttons.

**Tests.** A desktop run with `hint_card_save_test=1` saves each new
picture of a card (9.11). The run is the six takes at the store of Land 1
(9.10) with `hint_learn=0;hints_follow_game=0;prompts=2`, one time for each kind with
`hint_profile`, and one time with `hint_card_pictures=0`. A desktop run has
the fake controller only, which is a Touch controller, so the other kinds
come from `hint_profile`.

Only a headset can show whether a picture is clear at 55 cm, and whether
the player finds the button from it (`headset-checks.md`).

### 9.14 The controller in the hand

Code: `src/mod/hint_model.cpp` and `.h` (the load, the place, the draw),
`src/mod/hint_model_math.h` (the model of each profile, the nodes, the press,
the place of the cards), `ModelCards` in `src/mod/hint_card.cpp` (the
cards), and the cards of the buttons in `src/vr/xr_screen.h`
(`kCardHintButton0`). The checks are in
`test/controller_math/hint_model_checks.h`.

With `hint_style=2` (the default) the mod does what Half-Life: Alyx does
(`research-hla.md`, section 7), in the look of the scroll cards:

1. While a hand has a hint, the model of its controller fades in at the
   real grip pose of that hand, in 0.2 s. It fades out in 0.35 s when the
   hint ends.
2. The body of the controller is faint: a warm parchment tone at 30
   percent alpha, with a dark brown ink outline at its silhouette, so it
   reads on bright land.
3. Each button of a hint is solid and lit in a warm gold that pulses: one
   slow beat a second, from 35 percent of the light to full light and back
   (`PulseLevel`). A new set of lit buttons starts at full light. A pressed
   button moves as the model says (the press, below).
4. Each lit button has its own small scroll card beside the controller, with
   a line of ink, 2 mm across, from the button to the middle of the inner
   edge of its card. A dot of ink marks the place where the line leaves the
   box of its button.
5. The hand of the player stays, at 68 percent of its opacity
   (`HandOpacity`, `hint_hand_opacity_pct`). So the player still sees where
   the Hand touches, and the controller shows through the hand.

The logic of when a line shows does not change: the prompts (9.4), the
hints of the game (9.9) and the lines that the player knows (9.10) are the
same. Only the look and the place change.

**The model of each controller** (`ModelOfProfile`). The models are in
`bwvr-controllers` beside the mod (section 3 (c)). The interaction profile
gives the model. Virtual Desktop gives `oculus/touch_controller` for each
Quest, so the name of the headset (`XrSystemProperties`, the log line
`openxr: headset`) tells the Touch controllers apart:

| Profile | Name of the headset | Model |
| --- | --- | --- |
| `oculus/touch_controller`, and `fake` | "Quest 3", "Quest 3S", an other name | `meta-quest-touch-plus` |
| `oculus/touch_controller` | "Pro" | `meta-quest-touch-pro` |
| `oculus/touch_controller` | "Quest 2", "Quest2" | `oculus-touch-v3` |
| `oculus/touch_controller` | "Quest" (the first one), "Rift S" | `oculus-touch-v2` |
| any | "Pico" | `pico-4` |
| `valve/index_controller` | | `valve-index` |
| `htc/vive_controller` | | `htc-vive` (one file for both hands) |
| `htc/vive_cosmos_controller`, `htc/vive_focus3_controller` | | `htc-vive-cosmos`, `htc-vive-focus-3` |
| `microsoft/motion_controller` | "HP", "Reverb" | `hp-mixed-reality` |
| `microsoft/motion_controller` | an other name | no model (the first Mixed Reality controllers have a touchpad) |
| `khr/simple_controller` | | `generic-trigger` |

No profile yet, or an other profile, gives no model. Then that hand has the
card at the wrist of `hint_style=1`, with the drawn pictures of the buttons
(9.13, `hint_card_pictures=1` with `hint_controller=1`). The same is true while a model loads, and when a model does not
load. The bridge to the Steam Frame host does not send the name of the
headset, so there a Touch profile gives the Touch Plus.

**The load.** At the first frame in which the hints go to the cards, the mod
starts a thread for the model of each hand. cgltf reads the meshes, the
normals and the nodes, and no texture. A test program outside the game measured
0.4 to 2.7 ms for each file. The model in use changes when the profile or the test key
changes.

**The nodes** (`NodeBases`). Each control of the drawing of the page
Controls (`controller_art.h`) has a node of the model: `a_button` (`x_button`
on a left Touch), `b_button` (`y_button`), `xr_standard_trigger`,
`xr_standard_squeeze` (the grip), `xr_standard_thumbstick` (the stick and
its click, or `xr_standard_touchpad` on a wand), and `menu`. The node is the
base and `_pressed_value`. The meshes under that node are the lit part. The
control of a line comes from its button word (`ControlOfWord`), so a change
of the map of the buttons changes the lit button too. Two controls have no
mesh of their own: the grip of an Index (its value node has no mesh, so a
small gold diamond marks it), and the menu button of a Touch controller (no
node at all, so its line goes to the card with no button).

**The press.** A value node goes between its `_min` and `_max` nodes with
the value of the control, as the WebXR profiles say: the trigger and the
grip with their travel, a face button and the stick click with the press,
and the stick with its two axes. The touch dot of a pad does not show.

**The cards of the buttons** (`ModelCards`). The lines of a hand go to its
cards:

- One card for each lit button, with the lines of that button.
- The lit button shows which button it is. So a line has no seal when its
  button word is only the name of the button ("Grip", "A"). A word with
  " x2" or " hold" keeps its seal, so the player sees the double press or
  the hold.
- The lines with no button (a hint of the game such as "Temple Health:
  100%"), and the lines of a button with no node, are one card with no line
  of ink, with their seals. It is the top card.
- A hand has 4 cards at most. The hand that points takes its own card and
  then the cards of the buttons (`kCardHintButton0` to `+3`). The other hand
  takes its own card and the cards that are left. So both hands have 6 cards
  at most.
- The cards have the scroll look (or the plain look with
  `hint_card_style=0`), the size of the hint card (9.3), and no drawn
  pictures of the buttons.

**The place of the cards** (`Stack`). The cards of a hand are a column on the
outer side of the hand, as the head sees it: right of the right hand and
left of the left hand. The column is laid out in the view of the head (the
mean turn of the two eyes): the inner edges of the cards are on a line that
is vertical in the view, 2 cm (at the distance of the controller) past the
outline of the palm and of the box of the controller as the head sees it, so
no card is on the hand or on the controller. Each card faces the head from
its own middle, and its width is level in the view, so a head that looks
down sees no card turned. In the view the cards are 6 mm apart: the
place of each card comes from the corners of the card above it as the head
sees them, because a tilted card is taller in the view than in the plane of
the controller. The middle of the column is at the height of the middle of
the controller (within 1.2 cm), so the column stays beside the controller.
The cards with no button are at the top of the column.

The cards do not change side. A hand that holds a controller is closed, so
the tips of the open fingers are not in the outline (only the corners of the
palm), and the side of the card at the wrist (9.3) does not apply.

The order of the cards is the one with no crossing of the lines in the view.
In a frame with the same cards as the frame before, Stack tries the order of
that frame first and keeps it when its lines do not cross. Else it tries each
order (24 for 4 cards) and takes the one with the fewest
crossings, then the one with the least vertical distance from each button to
its card. A line goes from its button to the inner edge of its card, and
the column is outside the outline, so a line does not go over a card. A card
of a hand that would hide the other hand does not show. A card of the other
hand that would overlap a card of the hand that points does not show.

**The depth.** The controller, the diamond and the lines draw in the eye
pictures, after the opaque meshes of the overlay and after the mesh of the
hands, with the depth of the scene (`overlay.cpp`). So the land can hide
them. Each eye has three draws: the lit parts and the lines, then the front
faces of the body (faint, with the depth write), then the outline: the back
faces again, each corner pushed out 1.2 mm along its normal, in ink. Inside
the silhouette the front faces are nearer and hide the outline, so only a
thin edge round the body shows. The back faces of the body do not draw.

**The hand and the controller in depth** (`hint_hand_first=1`). The
controller is in the real hand, so the hand and the controller are in the
same place, and their surfaces cross each other. The hand draws first, and
then the controller:

- A faint hand (68 percent) writes no depth. So the controller tests only
  the depth of the scene, and its faint body, its outline and its lit
  buttons go over the hand. The controller shows through the hand in a
  fixed order: no part of the hand is lost, and no pixel changes between the
  hand and the land from one frame to the next.
- A solid hand writes depth: a hand in front of the page of the book
  (`card_hand_solid=1`, `ui-layer.md` 28), and a hand at 90 percent of its
  opacity or more while its controller fades in or out. It hides the part
  of the controller in it, as a real hand does, and the part out of it
  shows.

With `hint_hand_first=0` the controller draws first. The front faces of its
faint body write depth, so each part of the hand behind the body or in it
fails the depth test, and the land shows there through the faint body.
Where the surfaces of the hand and of the controller meet, the depth test
gives the hand in one frame and the land in the next.

The cards are quad layers, as each hint card is (9.2), so the Hand cannot
hide them. A real hand in the land is drawn on the land (`hand-model.md`,
"The Hand stops at the land"), and its controller goes with the drawn hand.
The line still ends at the edge of its card.

**The view for videos** (`video_view=1`) shows the cards of the buttons as it
shows each card. The controller and the lines are in the eye pictures.

**The keys.**

| Key of `bwvr.ini` | Default | Meaning |
| --- | --- | --- |
| `hint_controller` | 1 | The launcher row "Show 3D controller for hints". 1 gives `hint_style=2` and `hint_card_pictures=1`: the controller in the hand, and a hand with no model has the cards at the wrists with the pictures of the buttons. 0 gives `hint_style=1` and `hint_card_pictures=0`: the cards at the wrists with the button words only (`hint_model_math.h`, `StyleOfSwitch` and `PicturesOfSwitch`) |
| `hint_style` | from `hint_controller` | 2 the controller in the hand, with a card for each lit button. 1 the cards at the wrists (9.3). The default is 2 with `hint_controller=1` and 1 with `hint_controller=0`. Not in the launcher: a save of the launcher removes it, and a test can write it |
| `hint_hand_opacity_pct` | 68 | The opacity of the hand while its controller shows, in percent. 35 is the fainter hand |
| `hint_pulse` | 1 | 1 the lit buttons pulse, one beat a second from 35 percent of the light to full light. 0 a steady light |
| `hint_hand_first` | 1 | 1 the hand draws before its controller, so the faint body of the controller does not hide a part of the hand ("The hand and the controller in depth"). 0 the controller draws first, with the depth of its body. The switch "Hint order" of the debug page (group Hand) and the script word `orderkey` change it live |
| `view_check` | 1 | 1 the check of the view (9.15) and the scale check (9.16) run in the God view and write their log lines. 0 no check |
| `hint_body_fine` | 1 | 1 the simpler body of a heavy model has cells of 3.4 mm at most and a cell for each side of the normal, so the ink outline of a thin part (a ring, a strap) does not break. 0 the cells grow until the body has 2500 triangles, with one cell for all the normals |
| `hint_model_test` | empty | Test key. The folder of a model for both hands, for example `valve-index`, in place of the model of the profile |
| `hint_model_test_dir` | empty | Test key. The folder of the models. Empty is `bwvr-controllers` beside `runblack.exe`. `desk_test.ps1` sets `bwvr\assets\controllers` of its worktree |

With `test_keys=1`, Ctrl Shift H switches `hint_style` between 2 and 1, for a
live comparison.

**The log.**

- `hint model   : hint_controller=1, hint_style=2, ...` once, with the folder of the models,
  and `hint model   : hint_hand_opacity_pct=68, ... hint_pulse=1, ...` with
  the opacity of the hand and the light of the lit buttons, and
  `hint model   : hint_hand_first=1: the hand draws before its controller,
  ...` with the order of the two.
- `hint model   : the right hand reports the profile "oculus/touch_controller"
  and the headset "Meta Quest 3", so the model is meta-quest-touch-plus`:
  once for each hand, and again when the model changes.
- `hint model   : the model meta-quest-touch-plus of the right hand loaded in
  0.4 ms on a thread: 31 nodes, 6 meshes, 3340 vertices, 4470 triangles, a
  box of 6.8 by 6.0 by 12.3 cm. The controls with a node: first face button,
  ...`: once for each load, or the reason when the load failed.
- `hint model   : the controller meta-quest-touch-plus shows in the right
  hand, with 2 cards`: the first time for each hand.
- `hint card    : frame N, the controller of the right hand has 2 cards: Take
  (grip, 4.1 by 2.2 cm, at x y z m); [A] Teleport (first face button, ...)`:
  each time the cards of a hand change, in the 160 lines of 9.6.
- `hint model   : the controllers cost N ms a frame on the CPU over 120
  frames (the build and 2.0 eye passes a frame), N ms at most, N triangles
  a frame`:
  once, and in each report window with the frames in which each controller
  showed. The report of the hint card has the frames of the cards of the
  buttons, and the cards that did not show.

**The cost.** The load welds the vertices with the same place and normal in
a part (Touch v3: 12111 vertices in the file, 4048 after the weld; Touch v2:
10005 and 2270; Vive Cosmos: 14838 and 10001; Vive wand: 17551 and 15190),
and keeps each vertex, its normal and its corner of the outline in the grip
space. A body with more than 2500 triangles gets a simpler mesh at the load:
its vertices go into cells of a grid (2 mm, then 30 percent larger each step,
until it has 2500 triangles or less), one vertex for each cell at the mean
place and normal. With `hint_body_fine=1` the cell stops at 3.4 mm, and each
cell is also for one side of the normal (the largest axis of the normal and
its sign, `NormalSide`). Two opposite normals are never in one cell, so the
two faces of a thin part (the ring of a Touch v3 or a Cosmos, the strap of
an Index) stay apart. With one cell for both faces, or a cell larger than
the part is thick, the part becomes one sheet with a mean normal of almost
zero, and its outline breaks. The lit parts and the parts that move keep
all their detail. The body in the file and after the load:

| Model | In the file | `hint_body_fine=1` | `hint_body_fine=0` |
| --- | --- | --- | --- |
| Vive wand | 14288 | 6853 (cells of 3.4 mm) | 1930 (7.4 mm) |
| Vive Cosmos | 15740 | 6934 (3.4 mm) | 1702 (7.4 mm) |
| Index | 7213 | 4333 (3.4 mm) | 2130 (5.7 mm) |
| Touch v3 | 4341 | 3104 (3.4 mm) | 2411 (4.4 mm) |
| Touch Plus | 3163 | 2345 (2 mm) | 2221 (2 mm) |

The load line gives both counts and the cell. A frame computes again
only the vertices of the parts that a press
moves, and the color of each vertex from a table of the light. Each eye puts
each corner on the screen once, with one matrix from the grip space to the
camera, and the triangles go to compact lists, so each draw sends only the
vertices that it uses. The cost of a frame is the build and all its eye
passes, and the next build closes it. The log line gives the vertices that
the draws sent. The triangles
of a hand after the load, with `hint_body_fine=1`: Touch Plus 3652, Touch
Pro 3201, Touch v3 4594, Touch v2 3335, Index 6053, Vive wand 9909, Vive
Cosmos 9670, Vive Focus 3 3444, HP 4826, Pico 4 3835, the controller with
only a trigger 2682. The goal is under 0.3 ms a frame for two controllers and four cards.
The Vive wand and the Vive Cosmos have almost three times the triangles of
the Touch Plus, so they cost more. Desktop runs (Direct3D 9, the hints
recipe, the last window of 450 frames), `hint_body_fine` at 1 and 0: Touch
Plus 0.205 and 0.183 ms, Touch v3 0.239 and 0.206, Index 0.305 and 0.196,
Cosmos 0.414 and 0.206, Vive wand 0.587 and 0.360. The fine body loads in 7
to 14 ms on the thread.

The outline also draws short ink dashes inside the body where the surface
folds (along the handle of the Index). The full model of the file has
them too. They do not hide the shape.

**Tests.** The math test (`hint_model_checks.h`): the model of each profile
and headset name, the nodes of each control, the control of each word, the
press, the crossing of two lines, and 3000 poses of play with 1 to 4 cards:
no two lines cross in the view, no two cards of a hand overlap, no card
covers a point of the hand or of the controller, each line ends at the
inner edge of its card as it is turned, and each card is less than 1 degree
off its own line of sight. A test program outside
the game loaded each model with `hint_model.cpp`, placed four cards and drew
the controllers on the CPU: each model loads, and its lit parts are the
trigger, the grip and A. It also drew each model with `hint_body_fine` at 1
and 0 and with no simpler body: at 1 the outlines of the rings and the
strap are continuous, as with no simpler body.

The desktop runs: `hand_run.ps1 -Kind hints` holds both fake controllers
as a player holds them (the grips turned 60 degrees up), 40 cm ahead and
25 cm down, so both controllers are
in the view, with the cards of the land prompt on both hands
(`prompts=2`). A run with each model (`hint_model_test`), the cost, and
`hint_style` at 1 and 2. With Direct3D 9 they save the eye pictures, and
with Vulkan and `video_view=1` the pictures of the view for videos
(`bwvr-vk-video-N.bmp`), which have the cards over the eye picture.

**The fit in the hand.** The models and the drawn hand move together. The
model is on the controller axes of `OverlayHand` (`controller`), and the
drawn hand is on its own axes (`rotation`): the grip with the angle of the
real hand, 37.9 degrees from the frame of the model about the palm normal
(`hand_angle=1`, hand.md, "The angle of the hand"). So the real hand wins
over the fit of the drawn hand to the model. On a runtime of the table of
9.15 the controller axes are the frame of the model on the grip pose
(`grip_fit=1`). With `hand_angle=0` the hand is on the controller axes, as
the rest of this paragraph has it. The test program drew the low
poly hand of the overlay at the grip of each model, and gave the box of
each model in the grip space. The frames agree: the fingers of the hand
open along -y, the back of the right hand is at +x (the strap of the Index
goes to +8.9 cm, over the back of the hand), and the handle of each
controller goes along z through the closed fingers, under the line of the
knuckles. The trigger is about 3 cm under the origin and 2.5 cm ahead, at
the index finger. The grip button of a Touch is at x -0.6 cm, on the side
of the finger tips. The -z axis of the grip goes through the closed
fingers from the little finger to the thumb, so in a natural hold it points
up and ahead. A fake controller at a pitch of 0 has the forearm straight up,
and its controller and hand look turned on their side.

The check of the view (9.15) shows whether the mod draws the controller and
the hand at the frame that it gives them. Only a headset can show whether
the faint body and the pulse of the gold buttons read at 55 cm over the
land, and whether the cards and their lines are easy to follow
(`headset-checks.md`).

### 9.15 The place of the controller

The drawn controller, the drawn hand and the Hand of the game are on one
frame of each controller. This section gives the frame (the fit and the
trim), each step from that frame to the pixels of the eye pictures, and the
check of the whole chain.

Code: `src/mod/grip_fit_math.h` (the table and the math of the fit and the
trim), `src/mod/grip_fit.cpp` (the keys, the log and the change of the hands
of each frame), `src/mod/view_check_math.h` and `src/mod/view_check.cpp`
(the check), `XrScreen::DeclaredView` in `src/vr/xr_screen.cpp` (the views
that the projection layer declares), and `StereoDeclaredView` in
`stereo.cpp`. The checks are in `test/controller_math/grip_fit_checks.h` and
`view_check_checks.h`. The tool `tools/grip_fit.py` makes the numbers of the
table.

**The frame of the model.** The origin of a WebXR model is the grip space
of the browser of the Quest. The grip pose of Virtual Desktop, of the Oculus
runtime and of SteamVR is a different frame:

- Virtual Desktop copies the grip pose and the aim pose of the Oculus
  runtime (`controllers.md`, 8.1, the constants of
  `rebindControllerActions`).
- SteamVR gives the component `openxr_grip` of its own model of each Quest
  controller (`resources/rendermodels/oculus_quest*_controller_*`). Its aim
  pose is 60 degrees down from that grip pose and 9.96 cm from it, as in
  Virtual Desktop.
- The SteamVR model of a controller and the WebXR model of the same
  controller have the same shape. `tools/grip_fit.py` puts the SteamVR
  model in its `openxr_grip` frame and fits it on the WebXR model. The
  points of the surfaces are 1.2 to 1.8 mm apart after the fit.

| WebXR model | Turn | Origin of the model in the grip frame (x right, y up, z back) | Move of the middle |
| --- | --- | --- | --- |
| `meta-quest-touch-plus` (Quest 3, 3S) | 18.0 degrees, down about x | 0.32, -1.09, -2.62 cm | 2.7 cm |
| `meta-quest-touch-pro` | 16.1 degrees | 0.35, -0.94, -2.65 cm | 2.7 cm |
| `oculus-touch-v3` (Quest 2) | 16.5 degrees | -0.04, -1.03, -2.31 cm | 2.8 cm |
| `oculus-touch-v2` (Quest, Rift S) | 17.9 degrees | -0.02, -1.22, -2.11 cm | 2.9 cm |

The values are for the right hand. The left hand has the mirror image, as
Virtual Desktop mirrors its poses. With the WebXR model on the grip pose of
the runtime, the middle of a Touch Plus shows 2.7 cm from the real middle:
2.5 cm toward the bottom of the handle and 1.0 cm away from the trigger. With
a level aim that is 2.1 cm back toward the player and 1.6 cm down
(`grip_fit_checks.h`). The drawn hand is fitted to the models (9.14, "The
fit in the hand"), so it shows at the same wrong place.

**The fit.** With `grip_fit=1`, `GripFitFrame` changes the grip pose of each
hand of a frame to the frame of its model: the position moves by the
offset of the table in the frame of the grip, and the orientation turns by
the turn of the table. It does this for a runtime whose name starts with
`VirtualDesktopXR`, `Oculus` or `SteamVR`, and for a model of the table (the
model of `ModelOfProfile`, from the profile and the name of the headset).
Each other runtime and model keeps the grip pose of the runtime. The aim
pose does not change: it is the aim pose of the runtime, and the presets of
`controllers.md`, 8, are on it.

The change is in `ControllersFrame`, before any code reads the hands. So
the model, the hand, the cards at the wrist, the Hand of the game and its
point of the pick, the throw and the check of the view all use the grip
point of the frame of the model. The model and its cards use its axes. The
hand turns from them by the angle of the real hand (`hand_angle`, hand.md,
"The angle of the hand"). The log line of the grip to aim (`controllers.md`, 8.4) reads
the poses of the runtime. The bridge (`xr_bridge=1`) does not send the name
of the runtime, so it has no fit.

**The trim.** For a player whose controller still does not fit, the VR
Settings window (`ui-layer.md`, 24.1, the tab Hands) moves the controllers
ahead, up or out in steps of 5 mm, from -30 to 30 mm: `grip_trim_ahead_mm`,
`grip_trim_up_mm` and `grip_trim_out_mm`. The axes are the axes of the aim
pose of the runtime: ahead is where the controller points, up is to its top
face, and out is away from the other hand. The trim moves the grip pose and
the aim pose of both hands by the same move, so the drawn controller, the
hand, the Hand and the ray move together. A change acts at the next frame,
and the window writes the key into `bwvr.ini`.

**What a player can compare in the headset.** The Quest menu shows its own
controllers only while it is open, and then the game has no input focus and
the mod draws no controller. Two still checks need no menu: the tips of the
two real controllers touch, and the drawn tips must touch too. And a real
finger on the real trigger must be on the drawn trigger.

**The chain.** Each step must keep a point of the room at its place:

| Step | What the mod does | Why it keeps the place |
| --- | --- | --- |
| The head | The middle of the two eye positions of `xrLocateViews` (LOCAL), in the room of `head_pose.cpp` | The same function puts the grip in the room |
| The God view | `world = P0 + Lt * (s / 7.5) * room`, for the head (the lean of `head_camera.cpp`) and for the grip (`ControllersOverlayHands`) | One map, one gain and one basis for both |
| The turn | `R = L * H`. The engine builds a camera with no roll, and each eye pass adds the roll | `eye_camera.cpp` puts the eye offset after the roll, on the rolled right axis |
| The eyes | Each eye pass moves the camera by half the separation: the IPD of the runtime times `s` | The log gives 6.3 world units at 100 units a meter for 63.3 mm |
| One walk | The right eye is the left eye with each vertex moved by `per_rhw * rhw` | `one_walk_math.h`: exact for each depth |
| The frustum | `LH3DTech::ChangeFov` gives `1 / tan(half)` across and `aspect / tan(half)` up, with the aspect of the render (square pixels) | The layer declares the same half angle, and the vertical angle of the same aspect |
| The picture | The Vulkan target goes to the swapchain with a copy of the same size (`vkCmdCopyImage`) | No crop and no scale |
| The pose of the layer | The eye poses that the render used (the frame before), with the frustum of the render (`DeclaredView`) | The engine built its camera from those poses |
| The controller | The model of the WebXR profile at the frame of the model (the grip pose with the fit): `world = position + rotation * (x, y, -z) * units` | The origin of a WebXR model is the frame of the model |

**The check in the game.** In each eye pass of the God view,
`ViewCheckEye` puts the grip point of each hand on the screen with the
matrix of the eye pass (`OverlayEyeMatrix`, the matrix that draws the
controller and the hand). With one walk the right eye gets the move of one
walk. The same grip point, as the runtime gives it in LOCAL, goes through
the view that `DeclaredView` gives for each eye. Two numbers come out:

- the distance between the two pixels of each eye, and
- the place where the two eyes see the grip: the ray of each pixel of the
  game through its declared view, and the point where the two rays meet. Its
  error along the line from the middle of the head to the grip is the error
  of depth.

The invented head of a desktop run has no layer. Then the check takes the
views that a layer would declare: the pose of each invented eye
(`HeadPoseFakeEye`, with `fake_eye_cant_deg`) and the frustum of the render.

**The math test** runs the chain with the real `head_pose.cpp` and
`controller_math.h`, and with the steps of `head_camera.cpp`,
`eye_camera.cpp`, `LH3DTech::UpdateWorldToCamera`, `ChangeFov` and one walk
as those files do them. In 1080 cases (the scales 7.5 to 4000, three
headings, six turns of the head with roll, three leans and four hands), the
worst pixel is 0.8 pixels from its declared pixel (0.03 degrees), and the
worst error of depth is 0.3 mm. That is the float precision of the game at
the life size scale, where the world is 1500 units from its origin and a
hand is 3 units from the eye. A planted error shows with the size that the
geometry gives: a separation 6 percent too large shows the grip 2.67 cm
nearer at 47 cm, and both eyes 2.5 cm forward show it 2.1 cm nearer along
the line to the grip.

**What the check shows.** The chain of the mod has no step that moves a
still grip point. In a session with Virtual Desktop on a Quest 3 the check
gave 0.00 cm between the place where the game draws the grip point and the
place that the declared views give it, at 50 cm from the head. So the eyes
see the controller at the frame that the mod gives it. The check cannot see
an error of that frame against the real controller: the fit corrects that.

**The log.**

- `view check   : view_check=1. ...` once.
- `view check   : frame N, the right hand. The grip point is 50.5 cm from the
  middle of the head. The game draws it at pixel ... and the declared views
  put it at ... (0.02 and 0.03 pixels apart). The two eyes see it 0.01 cm
  nearer to the head, and 0.00 cm to the side. The declared eyes are 63.3 mm
  apart, the pictures are 3600 by 2880 with the tangents ...`: once, with the
  first point.
- `view check   : N points of the grip. On average the two eyes see the grip
  N cm nearer to the head ..., the worst N cm ... The worst gap of a pixel of
  the game and a pixel of the declared view is N pixels`: in each report
  window with points.

- `grip fit     : grip_fit=1. On Virtual Desktop, the Oculus runtime and
  SteamVR, the grip pose of a Meta Touch controller is the frame of its
  model: the model, the hand and the Hand of the game go on that frame. The
  trim of the player is N mm ahead, N mm up and N mm out`
  once.
- `grip fit     : the right hand, runtime "VirtualDesktopXR", model
  meta-quest-touch-plus: the frame of the model is turned 18.0 degrees from
  the grip pose of the runtime, at 0.3 -1.1 -2.6 cm in the frame of the grip
  (x right, y up, z back). The middle of the controller moves 2.7 cm, frame
  N` for each hand, and again when the runtime, the model or the switch
  changes (16 lines at most). With no fit: `... the table has no fit for
  them. The model and the hand are on the grip pose of the runtime`.
- `grip fit     : the VR Settings window: the trim is N mm ahead, N mm up
  and N mm out now ...` at each change of a trim row.
- `grip fit     : the debug page: grip_fit is N now ...` at each change of
  the switch.

**The keys.**

| Key | Default | Meaning |
| --- | --- | --- |
| `grip_fit` | 1 | 1 the grip pose is the frame of the model of the controller, for the runtimes and the models of the table. 0 the grip pose of the runtime. The switch "Controller fit" of the debug page (group Hand) changes it live |
| `grip_trim_ahead_mm` | 0 | The trim of the player, -30 to 30 mm: ahead along the aim of the controller. A row of the VR Settings window |
| `grip_trim_up_mm` | 0 | The trim up, to the top face of the controller |
| `grip_trim_out_mm` | 0 | The trim out, away from the other hand |
| `grip_fit_test` | 0 | Test key. 1 gives the hands of the scripted controller the fit of Virtual Desktop and the Touch Plus. A desktop run has no runtime, so with 0 the scripted hands have no fit |

Open: only a headset shows that the drawn controllers and hands are on the
real ones with the fit (`headset-checks.md`). The table is made from the
models of SteamVR and of the WebXR profiles, not from a measure of a real
controller in Virtual Desktop.

### 9.16 The scale that the eyes see

The walk, the grab and the zoom use the scale of the God view (units per
meter). The scale check measures the scale that the player sees from the
matrices of the eye passes and the poses of the runtime, with no number of
the God view in it, and puts the two side by side. It runs with
`view_check=1`, in the same passes as the check of 9.15.

| Measure | From | Gives |
| --- | --- | --- |
| The eyes | The camera of each eye pass, from the inverse of its matrix (`CameraPosition`), or with one walk the separation that the move of the right eye uses (`OneWalkSeparation`), over the declared eyes apart | The units per meter of the stereo picture |
| The head | A move of 5 cm or more of the declared left eye while the version of the God view stays: the move of the camera of the left eye pass, over the move. Once with the declared eye of the same frame, and once with the declared eye of the frame before | The units per meter of a move of the head |
| The drawn grip | The same for the grip point that draws the controller, over the grip of the runtime | The units per meter of a move of the hand |
| The Hand of the game | The same for the Hand's world position in the game (`0x00C5E680`), over the grip of the pointing hand | The same for the Hand that the game draws. A turn of the controller and the stop at the land change it a little |
| The walk | The camera that the game gets (`0x00EA1DB8`) in the frames of a walk, in units for each second, over the units per meter of the eyes | The speed in the room that the player sees, in all, across the land, and up and down. On a slope the follow of the land adds the move up and down, so the speed in all is more than the speed of the stick |
| The grab | The same camera in the frames of a grab of the world, over the units per meter of the eyes, beside the way of the grips | The move of the land in the room for the move of the hand |

**The frame of the head pose.** The main camera call of the game builds the
camera of a frame before `xrWaitFrame` of that frame. With
`head_pose_frame=1` (the default) that call locates the head for the display
time of its frame. With `head_pose_frame=0` it takes the pose that the frame
before located. In each case the projection layer declares the pose of the
camera, so the picture and the declared pose agree (`backend.md`, "The head
pose of the frame"). The head measure with the declared eye of the same
frame is the one for a session.

On the desktop the word `lean` of the scripted controller acts in the frame
function of the controllers, after the head of that frame. The declared view
of the invented head (`HeadPoseFakeEye`) has the lean in that frame. The
main camera call of the next frame has it with `head_pose_frame=1`, so the
picture comes 1 frame after the declared eye. With `head_pose_frame=0` the
camera has it one frame later, 2 frames after the declared eye. The first of
these frames is in the invented head only.

**The step watch.** A move of the declared left eye of 5 cm or more from one
frame to the next is a step: a lean of the invented head or a recenter. For
the frame of the step and the 5 frames after it, the watch takes how far the
camera of the left eye pass is from its place in the frame before the step.
The first frame with 90 percent of the move at the scale of the eyes is the
lag, and the move in that frame over the step is the scale of the head. A
real head in a headset does not step 5 cm in one frame, so the watch acts
only on the desktop and at a recenter. The line below has
`head_pose_frame=0`.

```
scale check  : a step of the head of 14.14 cm at frame 171. The camera of the left eye pass from its place in the frame before: 0.0000 0.0000 0.1414 0.1414 0.1414 0.1414 units in that frame and the 5 after (the full move is 0.1414 units at 1.000 units per meter of the eyes). So the camera has the full move 2 frames after the declared eye, and with the declared eye of 2 frames before the head gives 1.000 units per meter
```

The math test runs the chain at 1, 7.5 and 100 units per meter: the cameras
of the eye passes, the shift of one walk, a move of the head of 14 cm and a
move of the grip of 14 cm each give the scale within 0.2 percent, and a
render separation 6 percent too large shows as 6 percent more in the eyes.

The log has one line in each report window, and one when the scale of the
God view changes and the scale before had 30 frames or more (at most 400
lines in a game):

```
scale check  : a report window. The God view is at 1.000 units per meter. The eye cameras of the game give 1.000 units per meter (1.000 to 1.000, 450 frames), a move of the head 1.000 with the declared eye of the frame before (2 moves of 5 cm) and 0.500 with the declared eye of the same frame (2), a move of the drawn grip 1.000 (3), and a move of the Hand of the game 0.000 (0). In 119 frames of a walk the camera of the game went 2.98 units in 1.98 s: 150.0 cm of the room each second at the units per meter of the eyes, 150.0 across the land and 0.0 up and down. The scale makes the speed of the stick 1.00 times move_stick_speed_cm (move_stick_scale), and the speed across over that factor is 150.0 cm each second.
scale check  : a move of the head of 14.14 cm from frame 160 to frame 171, with the declared eye of the frame before: the camera of the left eye pass went 0.1414 units, 1.000 units per meter
```

The first line is from a desktop run with `move_stick_scale=0`. With the
speed by the scale (`god-view.md`, 5.7) the speed of the walk is the speed
of the key times the factor, for example 600 cm each second at 1 unit per
meter, and the speed across over the factor gives the key again. The line of a move comes for each of
the first 40 moves of the head in a game.

A walk at the same room speed looks slower when the land is farther below
the head: the land moves under the eyes at the speed over its distance. At
2.3 m each second the land 1 m below moves at about 130 degrees each
second, and the land 9 m below at about 15 (`god-view.md`, section 5.7, "The
land under the head").

## 10. A text that waits for a click

Code: `src/mod/text_click.cpp` and `.h` (the flag of the game, the log, the
keys), `src/mod/text_click_math.h` (the rules), `KeepTrueHints` in
`src/mod/hint_card.cpp`, and `PumpButtons` in `src/mod/controllers.cpp`.

### 10.1 What the game does

`[V]` is from the disassembly and from the compiled scripts
(`Scripts\Quests\challenge.chl`).

- **The mode of a text.** The script word `RUN_TEXT` (native 13,
  `GScript::RunText` `0x006F7D60`) takes three values: a flag, the number of
  the help text, and a mode. It gives the number and the mode to
  `fn_005C5F90` of the HelpSystem. `fn_005C6100` sets `HelpSystem + 0x57C`
  for mode 1 and `HelpSystem + 0x580` for mode 2 [V]. The scripts call
  `RUN_TEXT` 1767 times with a fixed mode: 1552 times with 0, 154 times with
  1 ("with interaction") and 61 times with 2. The 154 are in 53 scripts of 24
  script files: the guide of the Creature, the hand demos, and many
  challenges [V].
- **The wait.** While `HelpSystem + 0x57C` is set,
  `HelpSystem::IsTextRead` `0x005C64E0` gives 0. The script word `TEXT_READ`
  (native 15, `0x006F8260`) gives that value, so a script that waits until
  the text is read does not go on. The text stays on the screen [V].
- **The prompt.** `HelpSystem::Draw3D` `0x005C59A0` makes a hint while the
  flag is set: the picture of the button of action 1 (the left button), the
  caption of help text 3705 ("Continue"), and a blink. It keeps the node at
  `HelpSystem + 0x24`. `fn_004489D0` copies the caption into the node at
  `+ 0x20`, and the draw of the node (`fn_00448AC0`) gives that copy to
  `CameraHelp::DrawKeyOrMouse` [V]. On a monitor the prompt is in the lower
  right corner of the screen.
- **The click.** The step of the interface (`fn_005D1120`, at `0x005D11C0`)
  calls `HelpSystem::ProcessInterface` `0x005C69B0` with bit `0x20` of
  `GInterface + 0x39`: the left button went up. When the text came 1 s ago
  or more (`fn_005C68C0`), the function clears the flag and deletes the
  node. No time clears the flag. The other writers are the next text
  (`fn_005C6100`), `HelpSystem::ReInitialiseText` `0x005C7A80`, the load of
  a saved game (a saved game keeps the flag), and
  `HelpSystem::ClearTextDisplayed` `0x005C54E0`. That function runs through
  `HelpSystem::ClearAllText` `0x005C5550` when a task gets the dialogue
  (`HelpSystem::DialogueControlRequest` `0x005C6790`), when the dialogue
  ends, and for the script words `GAME_CLEAR_DIALOGUE` and
  `GAME_CLOSE_DIALOGUE` [V]. With the cinema bars up, the same click ends
  the text at once.
- **One dialogue.** A script says a text in a dialogue. `START_DIALOGUE`
  (native 120, `GScript::StartDialogue` `0x00710690`) gives the dialogue to
  the task when `HelpSystem + 0x45CC` is 0, and it gives 0 to each other
  task while a task has it. One case is different: a script of type 1 (a
  challenge) takes the dialogue from a script of type 2 (a help script,
  `GScript::StopHelpScripts` `0x006EC780`). A script calls
  `START_DIALOGUE` again until it gets 1. `END_DIALOGUE` (native 121) comes
  after the text is read [V].
- **A cinema.** A script that starts a cinema calls `START_CAMERA_CONTROL`
  (native 30) first, then `START_DIALOGUE`, then `START_GAME_SPEED` and
  `SET_WIDESCREEN` [V]. So while a different script has the dialogue, the
  new script has the camera, and the cinema bars are down.

A plain player moves the land with the left button, so the first move ends
the wait. A player who gives no left click has a text that stays. The
script that said it does nothing more, and each story that starts after it
stops with the camera of its script and no cinema bars. A left click then
lets all of them go on.

**The sailors of Land 1** (`TheMissionaries.txt`, the scroll with the
number 18) [V]:

- The script takes wood only as a pile: an object of type 16 with the kind 9
  that is 40 units or less from the boat. It does not take a pile while the
  Hand or the Creature holds a sailor. It looks each 3 s.
- Each 3.4 s, until the boat has its wood and one time only, the script looks
  for an object of type 13 (a tree) 40 units or less from the boat. When
  there is one, the good advisor says help text 1275, "A tree is no good.
  These people require prepared wood.", with mode 1, in a dialogue.
- The test for the wood comes after that text in the loop of the script. So
  while the text waits for a click, the boat takes no wood.
- "Can we have some more wood please?", "That's good grain. Please can we
  have more?" and "We need more meat, though." have mode 1 too.

### 10.2 What the mod does

With `text_click=1`:

- **The prompt shows in each view.** The hint is a hint of the left button,
  and the rule of 9.9 hides each other one where the trigger does not move
  the land (the God view, the table, and with the leash on).
  `TextClickIsPrompt` knows the hint by the node of `HelpSystem + 0x24`
  while the flag is set. `GameHintTrue` then gives true. The line is the
  first line of the card of the pointing hand: "Trigger Continue", with the
  caption in the language of the game.
- **No prompt of the mod takes its place.** The prompt of a target does not
  own it, and a miracle in the Hand keeps it in the place of the name of the
  miracle. A prompt of the mod for the trigger does not show beside it, also
  not a line for two presses ("Trigger x2").
- **The trigger is the click.** While the flag is set, a new press of the
  trigger is no Creature command and makes no seed active
  (`TriggerMayCommand`): it goes to the game as the left button. It starts
  with the Hand off the view too (`PressMayStart`), as a press in the cut
  scene window does. A grab of the land with the other hand still holds the
  trigger back.

The mod writes nothing in the game for this, except in the test for the
desktop runs. `TextClickFrame` reads the flag one time for a frame. With
`text_click=0` the prompt has the rule of "Move", and the trigger keeps its
other jobs.

In the cut scene window the card does not show. The prompt of the game is in
the picture there, and the trigger is a left click (`cutscene-window.md`).

**The test key**, with `test_keys=1`: Shift with Insert, and Ctrl up, switches
`text_click`. The pointing controller gives a long pulse for 1 and a short
pulse for 0.

**The test for the desktop runs.** `text_click_test=N` or `N,M` (4 frames at
most): at each frame the mod starts a wait. With `text_click_test_text=0`
it sets `HelpSystem + 0x57C`. With a text number it makes the game say that
text with mode 1, through `fn_005C5F90`, as `RUN_TEXT` does for the values
1, the number and 1. The prompt, the wait and the click are then the
game's own. The text of the test has no script, so no task has the
dialogue: a script that starts a dialogue in the wait ends the wait.

### 10.3 The log

- `text click : text_click=1. ...` once, with the rule.
- `text click : a text of the game waits for a click now (HelpSystem + 0x57C),
  frame N. The script task T has the dialogue (0 is none), and the cinema
  bars are down. text_click=1`: the start of each wait.
- `text click : the wait for a click is over after K frames, frame N. The
  controller sent P presses of the left button to the game in that time`: its
  end.
- `hint card : frame N, the game gives its prompt for a text that waits for a
  click, "[Trigger] Continue". It shows on the card of the pointing hand, also
  here, where the trigger does not move the land (text_click=1)`: one line for
  each wait (80 lines at most). With `text_click=0` the line says that the
  prompt does not show.
- Each report window with a wait: the waits that started, the frames with a
  text that waits, the frame of the start of a wait that still holds, and the
  frames on which the prompt showed and did not show.

### 10.4 Tests

The math checks (`test/controller_math/text_click_checks.h` and
`hint_checks.h`): the wait from frame to frame with its length and its
clicks, `TriggerMayCommand`, `PressMayStart`, the frames of the test key, and
`GameHintTrue` for the click prompt in each view, with the leash on and with
`text_click=0`.

The desktop run is `creature_recipe.ps1 -Kind click` in `bwvr/tools/desk`
(the God view, in the test save `temple`, or with `-NewGame` the start "Keep
your old Creature"). The leash goes on, and the test makes the game say help
text 1275 with mode 1 at the frames 960 and 1500. The advisor speaks the
line, and the text is in the picture. The frames here are the frames of the
recipe. In a run in the test save, a frame of the log is about 730 less.

| Step | `text_click=1` | `text_click=0` |
| --- | --- | --- |
| The wait starts | The card says "Trigger Continue" as its first line, with the lines of the grip under it | The card does not have the line |
| The trigger at frame 1100, with the leash on and the aim on the Creature | The press goes to the game as the left button, and the wait is over 1 frame after the button goes up. No command | The press is a Creature command (the leash comes off). No left press goes to the game, and the wait goes on |
| The trigger at frame 1300 | A Creature command: the leash comes off | The left button. The wait is over 1 frame after the button goes up |
| The trigger at frame 1700, with the hand behind the head | The press goes to the game, and the second wait is over 1 frame after the button goes up | The press is dropped, and the wait stays to the end of the run (2500 frames) |

With `text_click=0` the press at frame 1100 is a command for the object in
the aim. When that object is not the Creature, the Creature gets a job. In
one run the wait was then over 10 frames after the command, with no left
press. The text of the test has no task that has the dialogue, so a script
that starts a dialogue ends the wait [I].

Not run: the quest of the sailors itself, a miracle or a seed in the Hand in
a wait, and a wait in the Temple. A desktop run does not reach that quest.
The start "Keep your old Creature" has no scroll at the place of the boat.
The start "Skip all of the Creature tutorial" plays the first story and
goes to the Creature select, and it has no scroll there too.

### 10.5 Limits

- A script that has the camera and waits for the dialogue has no cinema
  bars. The God view stands aside for each story camera, so the player then
  sees the camera of the game with a held shot (`script_camera`,
  `backend.md`), and the cut scene window does not open. The same must
  happen for the time of a spoken line, when a quest starts while a
  different challenge script has the dialogue [I].

The checks in a headset are in `headset-checks.md`, and the checks that a
desktop run can prove are in `roadmap.md`, R12.
