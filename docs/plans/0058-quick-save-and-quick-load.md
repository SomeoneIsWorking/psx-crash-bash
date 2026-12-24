---
id: "0058"
title: Quick save and quick load
status: done
state_items: S027
created: 2026-12-24
---

# 0058 — Quick save and quick load

psxport `docs/plans/0288-speed-up-and-save-states.md`, this game's part.

- `Runtime::quickSaves()` turns it on: F5 and F9, and a Saves page in the port's menu that also holds the older quick save, the undo and the
  three autosave backups. `Runtime::quickSaveReady` answers with `FrameDriver::atRest`: past the boot,
  with no load or disc read waiting.
- `FrameDriver::resumeProcessState`: a loaded state whose loading process already runs is not entered again.
- Esc in play now stops the game behind the menu (psxport `MenuPause`).

## Seen, 2026-12-24

Hidden runs on the Ally:

- saved in a Crate Crush battle, walked on, loaded: the same clock and places, and the battle goes on; the same from the Saves page and from
  the adventure menu;
- saved and loaded on the title, and on a rules page from a fresh start of the program while the first logo showed;
- Esc in play and over the pause menu: the battle's clock stands still behind the menu, and closing it returns to where it was.
