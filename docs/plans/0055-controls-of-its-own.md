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

## Update, 2026-12-24: fewer touch buttons

- A touch screen has the stick, Jump and Attack. Grab, Faster, Turn Left and Accelerate show only in the arenas that read them, by the arena's
  type (`touchButtonsShown`), and Accelerate stays on once pressed, a second tap letting go.
- Every gauge stays at its 4:3 place while touch shows, so no control covers one.

Seen at 2400x1080, hidden, on the Ally: Crate Crush with its Grab button, Crashball, a pogo arena, Polar Panic's rules page and the title; the
four portraits and the clock are clear of the controls. Not seen: the buttons of the arenas the battle menu keeps locked (tanks, the race, Medieval
Mayhem), whose types are read from the game's table.
