---
title: autosave on hub transitions and a leading Continue
status: planned
state_items: S023
created: 2026-12-05
---
# Autosave and Continue

Workspace title scope (2026-12-05): a title that saves only by hand autosaves on its screen and area transitions to
an autosave slot of its own, so a manual save is never overwritten, and its title menu leads with a selected
"Continue" that loads the newest save. Every autosave keeps the newest plus three backups, rotated as host files by
one psxport owner; the menu can restore a backup.

Crash Bash saves only by hand: Adventure's hub offers the save page (hub `HubSaveMenuInit` `0x800BB038`,
`HubSaveMenuUpdate` `0x800BB38C`) over BOOT's card menu (`InitSaveMenu` `0x80091F54`, `UpdateSaveMenu`
`0x80090E20`, `UpdateSaveScreen` `0x800923FC`). SELECT GAME TYPE → ADVENTURE MODE offers NEW GAME / LOAD GAME.

To build:

1. psxport: the autosave owner (newest plus three rotated host files, restore) — none exists yet.
2. Crash Bash: on each return to the hub (and each hub area change), write the save record through the game's own
   save routine to the autosave owner, with an autosave icon.
3. Crash Bash: SELECT GAME TYPE leads with a selected CONTINUE that loads the newest save through the game's own
   load route.
