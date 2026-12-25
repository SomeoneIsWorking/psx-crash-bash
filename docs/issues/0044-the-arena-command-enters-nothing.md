---
id: 0044
title: the `arena` command enters nothing
status: resolved
state_items: S016
created: 2026-10-16
updated: 2026-12-25
---
# 0044 — the `arena` command enters nothing

**Fixed 2026-12-25.** The menu route is gone. `warp <level>/<one player|computer>` (`game/debug/dev_warp.*`) sets the game's own next
level and exit flags, as leaving a level does, and reaches all 45 levels of its table: matches, bosses, warp rooms and menus.

**State:** S016

Still open at HEAD (2026-12-05): `game/debug/dev_arena.cpp` `Stage::AwaitArenaScreen` still commits on `guest::kArenaSelection == arena` without requiring `atArenaScreen`.

## Observed
Real-window play check (2026-10-16): `arena 0` armed at boot logs `committed at f6` and `entered at f7` with menu
screen `0x00000000` and guest arena selection `0x00000000`; the run stays in the attract demo (Pogo Painter,
`DEMO`). Armed once `arena list` answers (f33), the same. `arena 2` walks menu screens `0x800B8E28`, `0x800B8E50`,
`0x800B8E3C`, `0x800B9DF4`, `0x800B8E64`, `0x800BCC04`, never matches SELECT BATTLE TYPE and is abandoned at
f2433. The play check used `replays/flow/polar-push-control.pad` instead.

## Traced
`game/debug/dev_arena.cpp:DevArena::applyArmed` runs the mode step while no menu screen is current (screen 0) and
then, in `Stage::AwaitArenaScreen`, commits as soon as `guest::kArenaSelection` equals the request without having
seen SELECT BATTLE TYPE; the selection word is 0 before any menu runs, so arena 0 is "entered" at once. Why the
flow for arena 2 never shows a screen with SELECT BATTLE TYPE's enter/update pair is not traced.

## Gap
Rebuild the request in the Tomba! 2 `warp` pattern: arm, wait for the menu to own a screen, apply through the
guest's own transition owner, and require the arena screen before a commit; with a unit test through
`DevArena::applyArmed`.

Transcripts (checked 2026-12-05): on 2026-11-03 the `arena` verb was replaced by the warp catalogue's `arena`/`mode` levels
(25a501e), which still run `DevArena` and its unchanged commit check; no run of the warp entering an arena is recorded.
