# A desktop run that reaches the Creature of the player. See
# bwvr/docs/creature.md, "A Creature in a desktop run".
#
#   creature_recipe.ps1 -Name x1 -Dll <dll>
#   creature_recipe.ps1 -Name x2 -Dll <dll> -Set "creature_stroke_hand=3"
#   creature_recipe.ps1 -Name x3 -Dll <dll> -Kind leash
#   creature_recipe.ps1 -Name x4 -Dll <dll> -Kind stay
#   creature_recipe.ps1 -Name x5 -Dll <dll> -Kind stay -Set "creature_hold_stay=0"
#   creature_recipe.ps1 -Name x6 -Dll <dll> -Kind tie
#   creature_recipe.ps1 -Name x7 -Dll <dll> -Kind click
#   creature_recipe.ps1 -Name x8 -Dll <dll> -Kind click -Set "text_click=0"
#   creature_recipe.ps1 -Name x10 -Dll <dll> -Kind walk
#   creature_recipe.ps1 -Name x11 -Dll <dll> -Kind walk -Set "creature_command_rule=3"
#   creature_recipe.ps1 -Name x12 -Dll <dll> -Kind gift
#   creature_recipe.ps1 -Name x13 -Dll <dll> -Kind gift -Set "creature_gift=0"
#   creature_recipe.ps1 -Name x14 -Dll <dll> -Kind giftfree
#   creature_recipe.ps1 -Name x15 -Dll <dll> -Kind look
#   creature_recipe.ps1 -Name x16 -Dll <dll> -Kind look -Set "creature_look_head=0"
#   creature_recipe.ps1 -Name x17 -Dll <dll> -Kind wide
#   creature_recipe.ps1 -Name x18 -Dll <dll> -Kind wide -Set "hand_wide_creature=0"
#   creature_recipe.ps1 -Name x19 -Dll <dll> -Kind walkstay
#   creature_recipe.ps1 -Name x20 -Dll <dll> -Kind shake
#   creature_recipe.ps1 -Name x21 -Dll <dll> -Kind shake -Set "leash_shake_mps=0.9"
#   creature_recipe.ps1 -Name x22 -Dll <dll> -Kind ring
#   creature_recipe.ps1 -Name x23 -Dll <dll> -Kind ring -Set "far_grab_max_m=1"
#   creature_recipe.ps1 -Name x24 -Dll <dll> -Kind ring -Set "command_look=0"
#   creature_recipe.ps1 -Name x25 -Dll <dll> -Kind touch -Set "subtitle_card_test=1"
#   creature_recipe.ps1 -Name x26 -Dll <dll> -Kind near
#   creature_recipe.ps1 -Name x27 -Dll <dll> -Kind near -Set "creature_command_near_cm=-1"
#   creature_recipe.ps1 -Name x28 -Dll <dll> -Kind fightstart
#   creature_recipe.ps1 -Name x29 -Dll <dll> -Kind fightstart -Set "fight_test_script=1"
#   creature_recipe.ps1 -Name x30 -Dll <dll> -Kind fight
#   creature_recipe.ps1 -Name x31 -Dll <dll> -Kind fight -Set "fight_move=0;fight_near=0;fight_far=0;gesture_sheet_fight=0"
#   creature_recipe.ps1 -Name x32 -Dll <dll> -Kind fight -Set "fight_test_script=1"
#   creature_recipe.ps1 -Name x33 -Dll <dll> -Kind fight -Set "fight_test_script=1;fight_move=0;fight_near=0;fight_far=0;gesture_sheet_fight=0"
#   creature_recipe.ps1 -Name x41 -Dll <dll> -Kind fightbook
#   creature_recipe.ps1 -Name x42 -Dll <dll> -Kind fightbook -Set "spell_book_fight=0"
#   creature_recipe.ps1 -Name x43 -Dll <dll> -Kind fight -Set "fake_controller_gestures=19 68;fake_controller_gesture_start=0 45"
#   creature_recipe.ps1 -Name x44 -Dll <dll> -Kind fight -Set "fake_controller_gestures=19 68;fake_controller_gesture_start=0 45;gesture_assist=0"
#   creature_recipe.ps1 -Name x45 -Dll <dll> -Kind fight -Set "fake_controller_gestures=19 68;fake_controller_gesture_start=0 45;fake_controller_gesture_back=0 1"
#
#   creature_recipe.ps1 -Name x9 -Dll <dll> -Kind leash -NewGame
#
# THE START. The run starts in the test save "temple" (README.md, "A fast
# start"): a game with no story, in which the Creature of the profile stands
# at the door of the Temple and the game camera is at rest there. When the
# save is not there, one run makes it. The steps count from frame 800 as the
# frame at which the controller first places the Hand in the loaded game
# (fake_controller_play_frame=800), so each frame in the log is about 730
# less than the frame of the step. -Save gives a different test save with
# that state.
#
# -NewGame gives a new game with the choice "Keep your old Creature" of the
# start dialog (through spawn_run.ps1 and desk_run.ps1): the state above. The
# God view goes to the door of the Temple when the dialog closes (frame 571)
# and the game camera has come to rest (near frame 675). The steps start at
# frame 800. A zoom step before the rest keeps the view at the shore: "the
# player moved the view, so the move of the game camera is dropped".
#
# -Kind state (the default):
#   Two zoom steps in (44 units a meter), so the Creature is in the view of
#   the desktop window. The head looks down. The Hand's point goes to the
#   body of the Creature, and the grip closes 6 frames later and stays closed
#   for 800 frames: the Creature state. Four strokes (steps of 2 cm), a turn
#   of the wrist out and back (the backhand: the grip is still, the Hand's
#   point moves) and a swing of the arm (a step of 12 cm out and back). Then
#   the hand aims at the Creature from a distance and holds the grip for 300
#   frames: the Creature stays, and no Creature state starts.
# -Kind leash:
#   At 100 units a meter: the grip from a distance (the leash goes on), a
#   short press of the trigger with the aim on the Creature (the leash comes
#   off), the grip again (on), and a grip of 300 frames (the Creature stays,
#   the leash does not change, and no state starts).
# -Kind tie:
#   At 100 units a meter: the grip from a distance (the leash goes on), the
#   aim on an object that a command can act on (the word "aimcmd"), and two
#   short presses of the trigger: the Creature goes to the object, and the
#   leash is tied to it. The aim goes on the object that holds the leash
#   again (the word "aimcmd" takes only that object while the leash is
#   tied), and a picture shows its ring. Then six times the word "seek", 300
#   frames apart: each one gives a log line with the place of the Creature,
#   so the log shows its walk to the object.
# -Kind ring:
#   The look of a target of a command (command_look, bwvr/docs/creature.md,
#   "The look of a target"). The leash counts as on from frame 820
#   (creature_command_test: no packet goes out), so the grab from a distance
#   can take each object (no far_test_creature) to far_grab_max_m=2. The aim
#   goes on an object that a command can act on (the word "aimcmd"),
#   pictures at 930 and 1030, and a tap of the trigger at 1100. With the
#   tree of the door of the Temple about 1.4 m from the head, the tree is a
#   target of both: a gold glow, the green ring, and the card has a line for
#   each button. With -Set "far_grab_max_m=1" the tree is past the range of
#   the grip: the ring only, and the card says "Grip Too far to take".
# -Kind near:
#   An object beside the Hand while the aim is on a different object
#   (creature_command_near_cm and creature_command_line, bwvr/docs/creature.md,
#   section 4.3). The leash counts as on, as for -Kind ring. At 100 units a
#   meter: the Hand's point goes on a pig (the place "hold"), the aim goes on
#   the nearest tree (the word "aimcmd", command_test_class=Tree), and the
#   point goes 10 cm over the pig (the place "up", seek_step_cm=10). A turn
#   of the aim moves the point, so the seek and the aim come again. A picture
#   at 1070 with the line, and a tap at 1100. Then the word "point"
#   puts the aim on bare land, a picture at 1230 shows the line along the
#   arc, and a tap comes at 1260. The line "the aim line ended at" must
#   say 0.0 cm from the land point of the press.
#   The line "hand pick: the target is" gives the gap of the pig: it must be
#   5 to 15 cm. With the default the first tap must give "packet 0x5D with
#   the Tree", and with -Set "creature_command_near_cm=-1" it must name the
#   Pig. With -Set "creature_command_line=0" the pictures have no line.
# -Kind walk:
#   The walk mode of a command (creature_command_rule, bwvr/docs/creature.md,
#   section 4.1). At 100 units a meter: the grip from a distance puts the
#   leash on. The aim goes on an object (the word "aimcmd") and the trigger
#   closes for 220 frames. 40 frames later the aim turns 25 degrees to the
#   left, to the land (the word "aimturn"), and 80 frames after that it comes
#   back to the object. Then a tap on the object, and a press of 60 frames
#   with the aim on the object. With rule 4 the first press becomes a walk
#   when the aim leaves the object, the object does not come back, and the
#   release sends the Creature to the land. With -Set "creature_command_rule=3"
#   the object shows again 100 ms after the aim is on it, and the release
#   sends the Creature to the object. The tap and the last press send the
#   Creature to the object with each rule.
# -Kind stay:
#   At 100 units a meter: the hand aims at the Creature from a distance and
#   holds the grip for 300 frames (the Creature stays at the door). A second
#   grip of 200 frames is a second stay. Then two short grips of 6 frames
#   (the leash goes on and comes off), and a grip of 40 frames (a stay that
#   ends soon after its start). The Creature of the profile stands at the
#   door between the grips, so the run does not show a stay that stops a
#   walk. With creature_hold_stay=0 each close of the grip is a leash click,
#   and no grip makes the Creature stay.
# -Kind gift:
#   The gift of an object to the Creature, with the leash on
#   (bwvr/docs/creature.md, section 2.9). After two zoom steps in: the grip
#   from a distance puts the leash on. The Hand's point goes to the nearest pig
#   (the place "hold" of seek_plan), and the grip
#   closes for 200 frames. The hand goes back to its point and then to the
#   body bone of the Creature (the place "creature"), and the grip opens
#   there: the first gift. Then the same with a second object, and the Hand's
#   point goes 9 cm of the room down from the body bone before the grip
#   opens (the place "down", seek_step_cm=9): the second gift, with the Hand
#   past the reach of the test of the game. The recipe has
#   seek_class=Pig,Pig, so each object is a pig. -Set "seek_class=..." gives
#   other classes. With -Set "creature_gift=0" the test of the game decides.
# -Kind giftfree:
#   The same with no leash.
# -Kind look:
#   The Creature looks at the player (bwvr/docs/creature.md, section 5.4).
#   A look comes from a plan of the Creature. The steps of -Kind state come
#   first: the strokes, the slaps and a stay of 300 frames. After the
#   slaps the Creature shows the player how it feels (a plan that looks at
#   the player), and the stay ends at frame 2150. Then the Creature starts
#   its plan again, so its look at the player starts at about frame 2180.
#   A picture at 2200 with the head at its place, a lean of 60 cm to the
#   left (fake_head_right_cm=-60) from 2240 to 2440, and a picture at 2275
#   in the lean. Then a second stay from 2520 to 2820 with the lean on from
#   2480 to 2900: a picture at 2860 in the lean and one at 2960 with the
#   head at its place. The lines "creature look" of the log give the target
#   of each look of the Creature at the player and the angle between its
#   eyes and the head. With -Set "creature_look_head=0" the Creature looks
#   at the game camera.
# -Kind click:
#   A text that waits for a click (bwvr/docs/controller-hints.md, section
#   10). At 100 units a meter: the grip from a distance puts the leash on.
#   At frame 960 the test key text_click_test makes the game say a text with
#   interaction (text_click_test_text, 1275 by default here). A press of the
#   trigger comes at frame 1100, with the leash on and the aim on the
#   Creature, and a second press at frame 1300. At frame 1500 the game says
#   the text again, the hand goes behind the head (off the view), and the
#   trigger is pressed at frame 1700.
#   With text_click=1 the card says "[Trigger] Continue", the first press
#   ends the first wait and is no command, the second press takes the leash
#   off, and the third press ends the second wait. With text_click=0 the
#   card does not have that line, the first press takes the leash off, the
#   second press ends the first wait, the third press is dropped, and the
#   second wait stays to the end of the run.
# -Kind open:
#   The Creature with no press (bwvr/docs/creature.md, "The stroke with the
#   open hand"). After two zoom steps in, the Hand's point goes to the body
#   of the Creature with the grip open. The Creature panel shows, and after
#   0.1 s the mod holds the Action button of the game: the Creature state.
#   Four strokes and a swing of the arm with the open hand (a slap, and with
#   -Set "creature_open_slap=0" no slap). The
#   hand goes back to its point at frame 1800, and the panel stays for 3 s:
#   a picture at frame 1840 has it, and a picture at frame 2060 does not.
#   Then the hand takes the nearest object that it can hold, for the hints of
#   the game for an object in the Hand (help_test=1). With -NewGame the game
#   also saves near frame 830: the card of a save. With
#   -Set "creature_stroke_open=0;creature_panel_linger=0;hint_card_saving=0"
#   the same steps give no press, no panel and no card of a save.
# -Kind touch:
#   The stroke and the slap with the open hand (bwvr/docs/creature.md, "The
#   stroke with the open hand"). After two zoom steps in, the Hand's point
#   goes to the body of the Creature with the grip open, and the mod holds the
#   Action button of the game. Then 17 steps of 2 cm (the word "nudge"), 15
#   frames apart: strokes, the first one with the first step in the Creature
#   state. Then four steps to 12 cm on the other side (the word "slap"), 40
#   frames apart. The first one goes from the body out to 12 cm (the wind
#   up, no slap), and the next three go through the body (three slaps).
#   Between them the hand waits about 9 cm out of the body, and the press
#   stays. Then the Hand's point goes onto the body (a slap from 12 cm out),
#   12 cm up, and 12 cm down in one frame: a slap from over the head. The
#   hand goes away at frame 1650, and the Creature panel over the Creature
#   stays for 3 s: a picture
#   at frame 1700 has it, with the picture of the Creature card when the
#   subtitle card runs (subtitle_card_test=1), and a picture at frame 1950
#   does not. With -Set "creature_stroke_wait=1" the first stroke comes 2 s
#   or more after the start of the state. With -Set "creature_open_slap=0;
#   creature_touch_easy=0;creature_stroke_wait=1;creature_slap_height=0;
#   creature_panel_over=0;creature_swing=0" the same steps give the old way:
#   a press that ends at the wind up, no slap with the open hand, and the
#   panel on the subtitle card. With the old timers the fake hand gives no
#   stroke of the game in this recipe (creature.md, section 8).
# -Kind wide:
#   The grip on the Creature in the wide reach (hand_wide_creature,
#   bwvr/docs/grab.md, "The Creature has the wide reach too"). After two zoom
#   steps in, the Hand's point goes to the body bone of the Creature, and 4
#   frames later 12 cm to the side (the word "slap"). The grip closes for 6
#   frames there: the leash click puts the leash on. Then the point goes to
#   the body bone again and 15 cm toward the head (the word "pull"), and
#   the grip closes for 6 frames. A third time at 15 cm toward the head, the
#   grip stays closed for 800 frames: the Creature state. A fourth time 12
#   cm to the side, the grip stays closed for 600 frames: the Creature state.
#   Then a grip of 6 frames with the Hand's point on the body bone, and a
#   grip of 30 frames 15 cm toward the head: the leash click takes the leash
#   off. The gap from the body is about 10 cm to the side and 11 cm toward
#   the head: the lines "hand pick" and "hand press" give it. While the
#   leash is on, the game starts its press on the Creature 17 to 22 frames
#   after the grip closes (the line "a press on the Creature"), so a grip of
#   6 frames gives no press and no leash click at each gap. With
#   -Set "hand_wide_creature=0" no grip at a gap past 4 cm has the Creature
#   as its target. A grip can then tap a scroll near the door.
# -Kind walkstay:
#   A stay that stops a walk (bwvr/docs/creature.md, section 5.3). At 100
#   units a meter: the grip from a distance puts the leash on. The aim goes
#   on an object (the word "aimcmd"), and a tap of the trigger sends the
#   Creature to it. 180 frames later the hand aims at the Creature and holds
#   the grip for 300 frames: the Creature stays. The lines "creature stay"
#   give the place of the Creature at the start, how far it moved while the
#   grip was closed, its place when it stands still, and 10 s after the stay
#   if it goes on with its walk.
# -Kind shake:
#   A shake of the hand takes the leash off (bwvr/docs/creature.md, section
#   4.4). At 100 units a meter: the grip from a distance puts the leash on.
#   Then six steps of the word "pull", each one 15 cm in 11 frames with 1
#   frame between them: strokes of 15 cm at about 0.8 m/s, 4 strokes in
#   about 0.8 s. The leash comes off. Then the grip from a distance puts the
#   leash on again, and six pulls of 15 cm in 23 frames each (about 0.4 m/s):
#   no shake, and the leash stays on. With -Set "leash_shake_mps=0.9" the
#   first shake is too slow too. The leash stays on, and the second grip
#   from a distance takes it off.
#
# -Kind fightstart:
#   A fight of Creatures (bwvr/docs/creature.md, section 6.6). After two zoom
#   steps in, the test key fight_test makes a second Creature near your
#   Creature at frame 900, and the game gives your Creature the order to fight
#   it 60 frames later. No button is pressed. Pictures at 960, 1300, 1700,
#   2100 and 2500. The lines "fight test" of the log give the start of the
#   fight, and "fight view" the fight mode of the game. With
#   -Set "fight_test_script=1" the second Creature has the script flag, as the
#   ogre of Land 4 has.
#
# -Kind fight:
#   The start of the kind "fightstart", and then the player acts in the fight.
#   The frames of these steps count from -FightAt (1800). When the log says
#   that the fight starts later, give a larger -FightAt.
#     20    the aim on the other Creature, and the grip (an attack)
#     80    the same with the trigger
#     140   the aim on your Creature, and the grip (a block)
#     200   the sheet of the gestures for 300 frames, saved as a picture
#     220   the walk stick for 60 frames
#     310   one turn to the left, and at 340 one turn back
#     380   one zoom step in, and at 420 one step out
#     460   the left grip for 60 frames, and the left hand moves 10 cm
#     550   the aim 40 degrees to the side of your Creature, and A (teleport)
#     640   the special move, drawn with B down
#     870   the first miracle that the Creature knows, drawn with B down
#     1100  the aim on the other Creature, and the grip, after the draws
#     1190  the same with the trigger. The place is then past 4.5 radii of the
#           arena, where the game ends a fight at a press of the left button
#   The mod takes the templates of the two draws from the fight
#   (fake_controller_gestures=fight). No picture comes in a press or a draw,
#   because its frame can take 250 ms and the controller then lets go of its
#   buttons. The two Creatures have the same strength, so the fight can end
#   before the last steps: read the line "your Creature is in no fight now".
#   What each line proves is in bwvr/docs/creature.md, section 6.6.
#   With -Set "fake_controller_gestures=19 68;fake_controller_gesture_start=0 45"
#   the second draw is a closed heart that starts at the dip at its top, which
#   the game does not match. fake_controller_gesture_back=0 1 draws it in the
#   other direction. The lines "the shape of the draw" and "the game took the
#   heart" prove gesture_assist=1 (section 6.10).
#
# -Kind fightbook:
#   The start of the kind "fightstart", and then the spell book in the fight
#   (bwvr/docs/miracles.md, "The book of a fight"). The frames count from
#   -FightAt, as for the kind "fight".
#     20    a tap of B opens the book
#     70    the hand on the special move, and the grip
#     220   a tap of B, the hand on the first miracle, and the trigger
#     400   a tap of B. The hand leaves the page and aims at the other
#           Creature, and the trigger is an attack with the book open
#     500   a tap of B closes the book
#     560   a tap of B, the hand on the first miracle, and the grip and the
#           trigger 2 frames apart: one move, and no attack
#   The mod saves the first pictures of the book in the folder of the log
#   (spell_book_test_save). With -Set "spell_book_fight=0" the book has the
#   miracles of the Worship Sites, and no press on it makes a move from the
#   book.
#
# What to read in bwvr.log of the run (the folder desk-<Name>):
#   hand creature: the body of the Creature ...     the body bone before a press
#   hand pick    : the target is ... (Creature)     the choice at the capsule
#   hand press   : the grip pressed on the target   the press
#   hand creature: the Creature state starts        the state
#   hand creature: a stroke / a slap / a hard slap  what reached the game
#   far grab    : the grip closed on your Creature the grip from a distance
#   far grab    : the grip opened after ...         a short grip: the leash click
#   creature stay: ...                              the stay, from start to end
#   creature look: ...                              a look of the Creature at the player
#   creature cmd : the leash is on / off
#   village      : ...                              the target of the object in the Hand, and a gift from start to end
#   text click   : ...                              a wait for a click, from start to end
#   hint card    : ... the game gives its prompt    the prompt of that wait on the card
#   haptics      : ...                              the pulses
#
# The frames of the test key text_click_test (-Kind click) count from frame
# 800 as the steps do, so they are the same in a test save and in a new game.
#
# -Seconds: the length of the run. With no -Seconds, a new game runs 65 s (75
# s for -Kind tie, 80 s for -Kind click). A run in a test save ends 4 s after
# its last step, or 14 s after it for a kind that ends with a stay (state,
# leash, stay): the log says 10 s after a stay if the Creature left its place.
#
# spawn_run.ps1 waits for an idle PC (10 minutes, no game) and gives up after
# -Minutes. The last line of the output is RUN DONE (exit code 0) or GAVE UP
# (exit code 2). The lines of the log come only after a run.
param(
    [Parameter(Mandatory = $true)][string]$Name,
    [Parameter(Mandatory = $true)][string]$Dll,
    [string]$Kind = 'state',
    [string]$Set = '',
    [int]$Seconds = 0,
    [int]$Minutes = 115,
    [string]$Save = 'temple',
    [int]$FightAt = 1800,
    [switch]$NewGame
)
$sp = Split-Path -Parent $MyInvocation.MyCommand.Path
. (Join-Path $sp 'game.ps1')
$start = ''
if (-not $NewGame) { $start = Confirm-BwvrTestSave $Save $Dll $Minutes }
# The zoom steps of this recipe keep the land under the head in its place
# (god_zoom_about=0), so the Creature stays in front of the head.
$keys = 'god_zoom_about=0;seek_plan=creature;far_test_creature=1;far_test_influence=1;grab_hand=1;' +
        'far_grab_max_m=0;fake_controller_rots=-112,1,0 8,1,0'
# In a test save the steps count from the frame at which the controller first
# places the Hand, as frame 800.
if ($start) { $keys = "fake_controller_play_frame=800;$keys" }
if ($Set -ne '') { $keys = "$keys;$Set" }
# The length of a run in a new game.
$new = 65
# After a stay the mod watches the Creature for 10 s, and then the log says
# if the Creature left its place. A kind that ends with a stay runs these
# seconds after its last step.
$watch = 10
# The points of the word "point", after the two points of the start dialog.
$points = '0,-30,60'
if ($Kind -eq 'stay') {
    # No picture in the hold: the frame of a picture can take 250 ms, and the
    # controller then lets go of its buttons.
    # The second grip closes 135 frames after the first grip opens.
    $steps = 'look@800+1700 point@860+1 aimfar@890+1 grip@910+300 ' +
             'aimfar@1335+1 grip@1345+200 ' +
             'aimfar@1700+1 grip@1720+6 aimfar@1820+1 grip@1840+6 ' +
             'aimfar@1950+1 grip@1970+40 shot@2200+1'
} elseif ($Kind -eq 'leash') {
    $steps = 'look@800+1200 point@860+1 aimfar@890+1 shot@900+1 grip@910+6 shot@950+1 ' +
             'trigger@980+6 aimfar@1060+1 grip@1080+6 aimfar@1160+1 grip@1180+300'
} elseif ($Kind -eq 'look') {
    $new = 80
    # The keys of -Set come after these in the list, so -Set can give a
    # different lean.
    $keys = "fake_head_right_cm=-60;$keys"
    $steps = 'stick_up@800+10 stick_up@830+10 look@860+2200 point@900+1 seek@930+1 grip@936+800 ' +
             'nudge@1260+1 nudge@1310+1 nudge@1360+1 nudge@1410+1 ' +
             'rot@1460+1 rot@1530+1 slap@1580+1 slap@1660+1 ' +
             'point@1800+1 aimfar@1830+1 grip@1850+300 ' +
             'shot@2200+1 lean@2240+200 shot@2275+1 ' +
             'lean@2480+420 aimfar@2500+1 grip@2520+300 shot@2860+1 shot@2960+1'
} elseif ($Kind -eq 'click') {
    $new = 80
    $watch = 0
    # The keys of -Set come after these in the list, so -Set can give a
    # different text or different frames.
    $keys = "text_click_test=960,1500;text_click_test_text=1275;$keys"
    $points = '0,-30,60 0,-40,-40'
    $steps = 'look@800+1300 point@860+1 aimfar@890+1 grip@910+6 shot@1040+1 trigger@1100+6 ' +
             'aimfar@1250+1 trigger@1300+6 point@1560+1 shot@1600+1 trigger@1700+6 shot@1800+1'
} elseif ($Kind -eq 'walk') {
    # The aim turns 25 degrees to the left at the word "aimturn".
    $watch = 0
    $keys = "$keys;fake_controller_turns=25,0,0"
    $steps = 'look@800+1600 point@860+1 aimfar@890+1 grip@910+6 ' +
             'aimcmd@1000+1 shot@1010+1 trigger@1020+220 aimturn@1060+1 shot@1100+1 ' +
             'aimcmd@1140+1 shot@1200+1 ' +
             'aimcmd@1300+1 trigger@1320+6 aimcmd@1400+1 trigger@1420+60 shot@1500+1'
} elseif ($Kind -eq 'gift' -or $Kind -eq 'giftfree') {
    # The place "hold" takes an object of the class of seek_class: a pig for
    # each gift. With no class it takes the nearest object that the Hand can
    # hold, and at the door of the Temple that can be a fish farm below the
    # view, so the press is dropped. The grip opens 80 frames after the last
    # step of the hand, so the opening is no throw. Each gift has 300 frames
    # before the hand moves again.
    $new = 80
    $watch = 0
    $keys = 'seek_step_cm=9;seek_class=Pig,Pig;' + $keys.Replace('seek_plan=creature', 'seek_plan=hold,creature,hold,creature,down')
    $leash = ''
    if ($Kind -eq 'gift') { $leash = 'aimfar@930+1 grip@950+6 ' }
    $steps = 'stick_up@800+10 stick_up@830+10 look@860+2700 point@900+1 ' + $leash +
             'seek@1020+1 grip@1030+200 point@1120+1 seek@1150+1 shot@1540+1 ' +
             'point@1560+1 seek@1600+1 grip@1610+200 point@1700+1 seek@1720+1 seek@1730+1 ' +
             'shot@2150+1'
} elseif ($Kind -eq 'open') {
    # The Creature with no press. The seek comes four times, 15 frames apart,
    # because the Creature walks until the press stops it. The strokes and
    # the swing of the arm come with the grip open. Then the hand goes back
    # to its point, and the panel stays for 3 s. Then the hand takes the
    # nearest object that it can hold (the place "hold"), so the card has the
    # hints of the game for an object in the Hand (help_test=1). A new game
    # also saves near frame 830, so -NewGame shows the card of a save.
    $new = 80
    $watch = 0
    # The head looks 25 degrees down, so the Creature at the door is in the
    # view also at a render of 3600 by 2880: the draw offers only an object
    # that the render shows.
    $keys = 'help_test=1;hint_card_save_test=1;fake_head_pitch=-25;' +
            $keys.Replace('seek_plan=creature', 'seek_plan=creature,creature,creature,creature,hold')
    $steps = 'stick_up@800+10 stick_up@830+10 look@860+2600 point@900+1 ' +
             'seek@930+1 seek@945+1 seek@960+1 seek@975+1 ' +
             'nudge@1260+1 nudge@1310+1 nudge@1360+1 nudge@1410+1 ' +
             'slap@1580+1 slap@1660+1 point@1800+1 shot@1840+1 shot@2060+1 ' +
             'seek@2150+1 grip@2160+300 point@2300+1'
} elseif ($Kind -eq 'touch') {
    # The seek comes four times, 15 frames apart, because the Creature walks
    # until the press stops it. Each "nudge" steps 2 cm to the other side:
    # about 0.2 m/s over the 100 ms of the speed, a stroke. Each "slap" steps
    # to 12 cm on the other side of the middle. The 17 nudges leave the hand
    # 2 cm to one side, in the body, so the first "slap" goes out of the body
    # (the wind up), and the next three go through it. The fifth seek puts
    # the point on the body again (from 12 cm out: a slap too),
    # the sixth 12 cm up and the seventh 12 cm down (seek_step_cm=12). No
    # picture comes in the press: the frame of a picture can take 250 ms, and
    # the controller then lets go of its buttons.
    $new = 80
    $watch = 0
    $keys = 'fake_head_pitch=-25;seek_step_cm=12;' +
            $keys.Replace('seek_plan=creature', 'seek_plan=creature,creature,creature,creature,creature,up,down')
    $nudges = (0..16 | ForEach-Object { "nudge@$(1000 + 15 * $_)+1" }) -join ' '
    $steps = 'stick_up@800+10 stick_up@830+10 look@860+1200 point@900+1 ' +
             "seek@930+1 seek@945+1 seek@960+1 seek@975+1 $nudges " +
             'slap@1330+1 slap@1370+1 slap@1450+1 slap@1490+1 ' +
             'seek@1530+1 seek@1545+1 seek@1560+1 ' +
             'point@1650+1 shot@1700+1 shot@1950+1'
} elseif ($Kind -eq 'tie') {
    # The second press of the trigger comes 17 frames after the first one: a
    # double press. The walk takes about 1500 frames, so a new game runs
    # 75 s or more.
    $new = 75
    $watch = 0
    $steps = 'look@800+2600 point@860+1 aimfar@890+1 grip@910+6 aimcmd@1000+1 shot@1010+1 ' +
             'trigger@1020+6 trigger@1037+6 aimcmd@1070+1 shot@1090+1 ' +
             'seek@1100+1 seek@1400+1 seek@1700+1 seek@2000+1 ' +
             'seek@2300+1 seek@2600+1 shot@2610+1'
} elseif ($Kind -eq 'ring') {
    # The leash counts as on, with no packet, so the grip at the Creature
    # does not need far_test_creature. The steps need no grip. The key
    # creature_command_test counts the frames of the log, which start about
    # 730 frames after the frames of the steps, so 90 is before aimcmd@900.
    $watch = 0
    $keys = $keys.Replace('far_test_creature=1;', '').Replace('far_grab_max_m=0;', 'far_grab_max_m=2;') +
            ';creature_command_test=90'
    $steps = 'look@800+600 point@860+1 aimcmd@900+1 shot@930+1 aimcmd@1000+1 shot@1030+1 ' +
             'trigger@1100+6 shot@1200+1'
} elseif ($Kind -eq 'near') {
    # The leash counts as on, as for the kind "ring". The keys of -Set come
    # after these in the list. The word "aimcmd" turns the hand, and the point
    # is the index tip, so each turn moves the point. After the second turn
    # the last two seeks move the grip by a few cm only, and the aim stays in
    # the cone of the tree.
    $watch = 0
    $keys = 'creature_command_test=90;command_test_class=Tree;seek_class=Pig,Pig,Pig;seek_step_cm=10;' +
            $keys.Replace('far_test_creature=1;', '').Replace('far_grab_max_m=0;', 'far_grab_max_m=2;').Replace(
                'seek_plan=creature', 'seek_plan=hold,hold,up,hold,up')
    $steps = 'look@800+700 point@860+1 seek@890+1 aimcmd@920+1 seek@950+1 seek@960+1 ' +
             'aimcmd@990+1 seek@1020+1 seek@1030+1 shot@1070+1 trigger@1100+6 ' +
             'point@1180+1 shot@1230+1 trigger@1260+6 shot@1290+1'
} elseif ($Kind -eq 'wide') {
    # The seek can step the hand 2 frames after the word, and it clears the
    # step to the side, so the word "slap" or "pull" comes 4 frames after it.
    # A pull stays until the next pull steps the hand back, so the hand goes
    # to its point first: an open hand in the body of the Creature presses
    # on it after 0.2 s (creature_stroke_open). The grip closes 12 frames
    # after the step, when the pick has the new gap. No picture comes in a
    # grip.
    $watch = 0
    $steps = 'stick_up@800+10 stick_up@830+10 look@860+2800 point@900+1 ' +
             'seek@930+1 slap@934+1 grip@946+6 shot@970+1 point@1000+1 ' +
             'seek@1050+1 pull@1054+1 grip@1066+6 shot@1090+1 point@1120+1 pull@1130+1 ' +
             'seek@1200+1 pull@1204+1 grip@1216+800 shot@2040+1 point@2050+1 pull@2060+1 ' +
             'seek@2100+1 slap@2104+1 grip@2116+600 shot@2740+1 point@2750+1 ' +
             'seek@2800+1 grip@2806+6 point@2816+1 ' +
             'seek@2900+1 pull@2904+1 grip@2916+30 point@2960+1 pull@2970+1 shot@2990+1'
} elseif ($Kind -eq 'walkstay') {
    # The tap is 6 frames, under creature_command_hold_ms. No picture in the
    # hold.
    $steps = 'look@800+1000 point@860+1 aimfar@890+1 grip@910+6 ' +
             'aimcmd@1000+1 shot@1010+1 trigger@1020+6 shot@1150+1 ' +
             'aimfar@1190+1 grip@1200+300 shot@1560+1 shot@1700+1'
} elseif ($Kind -eq 'fightstart') {
    $watch = 0
    $keys = "fight_test=900;$keys"
    $steps = 'stick_up@800+10 stick_up@830+10 look@860+1800 point@870+1 ' +
             'shot@960+1 shot@1300+1 shot@1700+1 shot@2100+1 shot@2500+1'
} elseif ($Kind -eq 'fight') {
    $new = 120
    $watch = 0
    $f = $FightAt
    $keys = "fight_test=900;fake_controller_gestures=fight;fake_controller_turns=40,0,0;" +
            "fake_controller_left_points=-16,-30,50 -16,-30,40;" +
            "gesture_sheet_test_frame=$($f + 200);gesture_sheet_test_save=2;$keys"
    # The head looks at the fight for the presses. It looks straight ahead for
    # the draws, because the plane of a draw faces the head.
    $steps = "stick_up@800+10 stick_up@830+10 look@860+$($f - 240) point@870+1 shot@960+1 shot@$($f)+1 " +
             "aimfoe@$($f + 20)+1 grip@$($f + 32)+12 " +
             "aimfoe@$($f + 80)+1 trigger@$($f + 92)+12 " +
             "aimmine@$($f + 140)+1 grip@$($f + 152)+12 shot@$($f + 190)+1 " +
             "lstick_up@$($f + 220)+60 shot@$($f + 295)+1 " +
             "stick_left@$($f + 310)+10 stick_right@$($f + 340)+10 " +
             "stick_up@$($f + 380)+10 stick_down@$($f + 420)+10 " +
             "lpoint@$($f + 450)+1 lgrip@$($f + 460)+60 lpoint@$($f + 490)+1 " +
             "aimmine@$($f + 540)+1 aimturn@$($f + 550)+1 a@$($f + 560)+30 shot@$($f + 610)+1 " +
             "trace@$($f + 640)+200 b@$($f + 646)+170 " +
             "trace@$($f + 870)+200 b@$($f + 876)+170 " +
             "point@$($f + 1080)+1 look@$($f + 1082)+180 " +
             "aimfoe@$($f + 1100)+1 grip@$($f + 1112)+12 shot@$($f + 1160)+1 " +
             "aimfoe@$($f + 1190)+1 trigger@$($f + 1202)+12 shot@$($f + 1240)+1"
} elseif ($Kind -eq 'fightbook') {
    $new = 120
    $watch = 0
    $f = $FightAt
    $keys = "fight_test=900;spell_book_test_items=0 1 1;spell_book_test_save=4;$keys"
    # No picture comes in a press, as for the kind "fight".
    $steps = "stick_up@800+10 stick_up@830+10 look@860+$($f) point@870+1 shot@960+1 " +
             "b@$($f + 20)+6 shot@$($f + 50)+1 book@$($f + 70)+1 grip@$($f + 85)+12 shot@$($f + 140)+1 " +
             "b@$($f + 220)+6 book@$($f + 250)+1 trigger@$($f + 265)+12 shot@$($f + 330)+1 " +
             "b@$($f + 400)+6 point@$($f + 430)+1 aimfoe@$($f + 440)+1 trigger@$($f + 452)+12 b@$($f + 500)+6 " +
             "b@$($f + 560)+6 book@$($f + 590)+1 grip@$($f + 604)+12 trigger@$($f + 606)+12 shot@$($f + 700)+1"
} elseif ($Kind -eq 'shake') {
    # Each pull starts 1 frame after the one before it ends. A picture can
    # take 250 ms, and a gap of 0.1 s in the samples ends the row of strokes,
    # so no picture comes in a shake.
    $watch = 0
    $fast = (0..5 | ForEach-Object { "pull@$(1000 + 12 * $_)+11" }) -join ' '
    $slow = (0..5 | ForEach-Object { "pull@$(1300 + 24 * $_)+23" }) -join ' '
    $steps = "look@800+800 point@860+1 aimfar@890+1 grip@910+6 shot@960+1 $fast shot@1100+1 " +
             "aimfar@1180+1 grip@1200+6 $slow shot@1480+1"
} else {
    # The Creature state starts 30 to 230 frames after the press, when the
    # Creature has ended its body action. So the strokes start at 1260.
    $steps = 'stick_up@800+10 stick_up@830+10 look@860+2000 point@900+1 seek@930+1 grip@936+800 ' +
             'shot@1220+1 nudge@1260+1 nudge@1310+1 nudge@1360+1 nudge@1410+1 ' +
             'rot@1460+1 rot@1530+1 slap@1580+1 slap@1660+1 ' +
             'point@1800+1 aimfar@1830+1 shot@1840+1 grip@1850+300'
}
if ($start) {
    # The start in a test save is 10 s shorter than the start of a new game,
    # so the run is never longer than the run in a new game less 10 s.
    if ($Seconds -le 0) { $Seconds = [Math]::Min((Get-BwvrSaveSeconds $steps 800) + $watch, $new - 10) }
} elseif ($Seconds -lt $new) {
    $Seconds = $new
}
$o = & (Join-Path $sp 'spawn_run.ps1') -Name $Name -Dll $Dll -Choice keep -Steps $steps `
    -Points $points -Set $keys -Seconds $Seconds -Minutes $Minutes -Save $start
# The RUN DONE of spawn_run.ps1 is not shown: this script gives it as its
# last line, after the lines of the log.
$o | Where-Object { "$_" -cnotmatch '^RUN DONE' }
if (-not (Test-BwvrVerdict $o 'RUN DONE')) { exit 2 }
$log = Join-Path $sp "desk-$Name\bwvr.log"
if (-not (Test-Path $log)) { "no log at $log"; exit 1 }
# The most lines of the log in the output.
$most = 80
$pattern = '^hand creature: (the body of|a press|the Creature state|the hand of|a stroke|a slap|a hard slap|the press ends)|' +
           '^hand pick    : the target is|^hand press   : the grip pressed on|' +
           '^far grab    : (the grip closed|the grip opened|the hand cannot)|^creature stay: |' +
           '^creature cmd : (the leash|a short press|a double press|the trigger opens|test: aimcmd|a shake)|' +
           '^hand pick    : the \w+ [0-9A-F]+ is [\d.]+ cm of the room from the Hand|' +
           '^creature look: |^text click   : |^hint card    : (frame \d+, the game gives its prompt|the prompt of a text)|' +
           '^controllers  : the left button press started off view|' +
           '^hand pick    : seek plan: the Creature|' +
           '^haptics      : (\d+ pulses|leash|slap|touch|activate)'
if ($Kind -eq 'gift' -or $Kind -eq 'giftfree') {
    $pattern = '^village      : (?!census)|^creature cmd : the leash|^far grab    : (the grip closed|the grip opened)|' +
               '^hand pick    : (seek|test key seek_plan)|^hand press   : the grip pressed|' +
               '^grip         : the (pick up is over|grip opens|click to let go|object left)|' +
               '^hand creature: the body of|^hooks        : the (packet with|hand-over)'
}
if ($Kind -eq 'touch') {
    $pattern = '^hand creature: (a press|the Creature state|a stroke|a slap|a hard slap|the press ends|the hand went into|' +
               'creature_stroke_wait|creature_swing|creature_slap_height|\d+ presses with no camera)|' +
               '^controllers  : (creature_stroke_open|creature_open_slap|creature_touch_easy|the open hand|the press of the open hand)|' +
               '^ui panel     : (creature_panel_over|the Hand is at|the Hand left|the Creature panel (goes|drew|was over))|' +
               '^ui panel     : frame \d+, the Creature card|^subtitles    : frame \d+, the subtitle card:|' +
               '^hint card    : frame \d+, the pointing card now says|^hand pick    : seek plan'
}
if ($Kind -eq 'open') {
    $pattern = '^hand creature: (a press|the Creature state|a stroke|a slap|a hard slap|the press ends|the hand went into)|' +
               '^controllers  : (creature_stroke_open|creature_open_slap|creature_touch_easy|the open hand|the press of the open hand)|' +
               '^ui panel     : (creature_panel_linger|creature_panel_over|the Hand is at|the Hand left|the Creature panel (goes|drew|was over))|' +
               '^save card    : |^hooks        : GameOSFile|^hint card    : (hint_card_saving|frame \d+, the game saves|frame \d+, the pointing card now says)|' +
               '^hand pick    : seek plan'
}
if ($Kind -like 'fight*') {
    $pattern = '^fight (test|view)   : |^fight aim    : |^hand fight   : |^far grab    : a fight|' +
               '^comfort      : (the game moved its own camera|the fight is over|the snap turn is refused|turned )|' +
               '^god view     : (the view goes|turned |zoomed |the walk with the stick (starts|stopped))|' +
               '^grab         : (an anchor|released)|^teleport     : A is |' +
               '^controllers  : (the fake hand (aims|has no|traces|will trace)|test keys: this trace|the \w+ button |the stick of the other hand)|' +
               '^gesture sheet: the gestures|^gesture      : (the draw (starts|ends)|the game |the path|the shape of|its path|gesture_assist|\d+ shapes)|' +
               '^spell book   : (spell_book_fight|a tap of B|the book (opens|closes|does not)|the pointing hand|fight: |test: )|' +
               '^creature cmd : the trigger'
    $most = 250
}
if ($Kind -eq 'ring' -or $Kind -eq 'tie') {
    $pattern = '^creature cmd : (command_look|the aim is on|the Hand is on|the target \w+ has the ring|the trigger|' +
               'a double press|the leash|test: aimcmd)|' +
               '^far grab    : (the \w+ \w+ in the cone holds|the grip closed|the grip opened|target [0-9A-F]+ )|' +
               '^hand pick    : grip_skips_tied|^hand glow    : a halo|' +
               '^hint card    : frame \d+, the pointing card now says'
}
if ($Kind -eq 'near') {
    $pattern = '^creature cmd : (creature_command_(near_cm|line)|the aim is on|the aim line|the Hand is on|the grip acts on|' +
               'the target \w+ has the ring|the trigger|test: )|' +
               '^hand pick    : (the target is|no target|seek plan|the \w+ [0-9A-F]+ is [\d.]+ cm)|' +
               '^controllers  : the fake hand has nothing'
}
if ($Kind -eq 'walk') {
    $pattern ='^creature cmd : (creature_command_rule|the leash|the aim is on|the trigger|a double press|test: aimcmd)|' +
               '^far grab    : (the grip closed|the grip opened)|' +
               '^hint card    : frame \d+, the pointing card now says'
}
Get-Content $log | Where-Object { $_ -match $pattern } | ForEach-Object {
    $_.Substring(0, [Math]::Min(300, $_.Length))
} | Select-Object -First $most
"RUN DONE"
exit 0
