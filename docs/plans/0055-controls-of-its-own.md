---
id: "0055"
title: Controls of its own for keyboard, controller and touch
status: done
state_items: S025
created: 2026-12-24
---

# 0055 — Controls of its own for keyboard, controller and touch

Crash Bash's part of psxport `docs/plans/0282-keyboard-and-mouse-play.md`, where the user's decisions are. The page with the reasons:
`docs/controls.md`.

- `game/input/controls.*`: the actions, their keys and buttons, and the touch layout. The unused layout in `touch_controls.*` is gone.

## Seen, 2026-12-24

Hidden runs on the Ally: the title, the adventure hub and a Crate Crush battle. By key: menus, moving, the jump, pause and its menu. By
touch: the layout and the Jump and Kick buttons pressed in the battle. The Controls page lists every action.

Not seen: a kick meeting a crate, the other arenas' uses of the buttons (they are read from the game's code), a phone, a real controller,
a second player.
