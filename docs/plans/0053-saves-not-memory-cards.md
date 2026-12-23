---
id: "0053"
title: Saves instead of memory card screens
status: done
created: 2026-12-23
updated: 2026-12-23
---

# 0053 — Saves instead of memory card screens

psxport plan 0245 for Crash Bash: no screen talks about a memory card. The autosave and Continue are the plan
`autosave-and-continue.md`; this one is every card screen the game can show, read from BOOT's and MENU's text and
`external/crash_bash_decomp/src/overlays/engine/gameflow.c`.

| screen | how the player reaches it | what it is now |
|---|---|---|
| CHECKING MEMORY CARD IN MEMORY CARD SLOT 1, PLEASE WAIT | every save and load | no words; the answer is there at once |
| SELECT A GAME SAVE, four slots | the hub's save page | the slots with the date and time of each save; opens on the first empty slot, else the newest save. The line itself is gone, its height goes to the dates |
| SELECT GAME TO LOAD, four slots | LOAD GAME | the same list, opened on the newest save |
| CONFIRM OVERWRITE | saving on a used slot | unchanged |
| SAVING, PLEASE DO NOT REMOVE THE MEMORY CARD | saving | SAVING |
| SAVE COMPLETED, PRESS BUTTON TO CONTINUE | after saving | GAME SAVED, and back to the hub without a press |
| SAVE FAILED, PRESS TRIANGLE | a write that failed | COULD NOT SAVE, PRESS CROSS TO GO BACK: the game only ever answered to Cross here |
| no card, unformatted card, insufficient space | a real card's states | words about the saved games; psxport's card file is always there and formatted, so only a fault shows them |
| THERE IS NO CRASH BASH DATA ON THIS MEMORY CARD | LOAD GAME with no save | NO SAVED GAMES |
| THE MEMORY CARD IS CORRUPT | a save whose sum is wrong | THE SAVED GAMES ARE DAMAGED; the save page offers to replace them (Square), and the file stays until the player saves |
| INSERT A MEMORY CARD WITH CRASH BASH DATA TO CHECK FOR UNLOCKED LEVELS, and its answers | a locked level in Battle, a locked cup in Tournament | what the saves unlock is open without asking; what is still locked says which trophy opens it |

Owners: `game/save/` (`save_words`, `guest_text`, `save_times`, `save_screens`), called after BOOT and MENU are read
(`game/disc/cd_file_read.cpp`).

The dates live in the save file's own block, at +0x860, which the game saves and loads but never uses: a mark, then for
each slot the time and the sum of the slot it belongs to. A save made elsewhere has no date and loads as before.

## Shown (2026-12-23, hidden runs at 16:9, 1920x1080 sink)

- Save in the hub, quit, start again: LOAD GAME opens on that save and brings its four trophies back.
- Two saves: the newer one is selected; overwriting asks, Triangle leaves the file as it was, Square writes it.
- The same file with the dates cleared, as earlier versions wrote it, lists and loads.
- A file with a wrong sum: the damaged screens in LOAD GAME and on the save page, replaced and saved over.
- A save with 28 trophies: the levels and cups of Tank Wars and Crash Dash open by themselves; the ones it lacks stay locked.
- Every screen above seen in pictures. COULD NOT SAVE, no room and GAME SAVED were held by setting their state, and the
  trophies were written into memory.

Not shown: the walk to the hub's save spot (the page was opened by its own process call), the "cannot be read" words.

Left to `autosave-and-continue.md`: the autosave and Continue.
