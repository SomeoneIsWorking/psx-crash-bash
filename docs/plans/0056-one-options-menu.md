---
id: "0056"
title: One options menu in the game's own look
status: done
state_items: S026
created: 2026-12-24
---

# 0056 — One options menu in the game's own look

The user, 2026-12-24: the plain grey psxport menu does not ship; each game gets one of its own (psxport
`docs/plans/0281-the-games-options-hold-the-pc-options.md`).

- The port's menu takes the look of the game's own menus (`assets/menu`): dark violet glass in a thick pale yellow frame, orange
  capitals with a black outline (Irish Grover, Apache 2.0), the chosen row pale yellow.
- Options opens it from the title's menu and from the pause menu (`game/ui/options_menu.*`); Esc opens it anywhere. The game's own options
  screen is no longer shown.
- The game's own options are its Sound page, kept in the settings file and given to the game whatever a save holds
  (`game/ui/game_options.*`): music, effects, speakers. The credits set their own volume, so they are left alone.
- Left out: VIBRATION, because the port drives no motor yet.
- No Gameplay page: the game has no such setting.

## Seen, 2026-12-24

Hidden runs on the Ally at 1920x1080: every page but Debug; opened and closed from the title, from the pause menu in the adventure hub and in a battle,
and by Esc in play, each time back on the same row. Music at 60% and Mono reached the game's own values.

Not heard: the volumes themselves. Not tried: a save with other volumes, a real controller.
