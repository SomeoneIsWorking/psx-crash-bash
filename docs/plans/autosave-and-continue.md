---
title: autosave on hub transitions and a leading Continue
status: done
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

Built (`game/save/adventure_autosave.*`): in a warp room, when the progress differs from the newest copy, the game's save
record is kept through psxport's card autosave as host files (newest plus three; the Saves menu restores a backup). No
card slot is touched. SELECT GAME TYPE leads with a selected CONTINUE when there is a save: it loads the newer of the
newest copy and the newest card slot, and goes on in the hub through the game's own level load.

To do with the release that carries it: the README gains an Autosave line and loses "There is no autosave yet".
