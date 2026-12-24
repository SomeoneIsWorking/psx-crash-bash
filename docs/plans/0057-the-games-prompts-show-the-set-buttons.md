---
id: "0057"
title: The game's prompts show the set buttons
status: done
state_items: S025
created: 2026-12-24
---

# 0057 — The game's prompts show the set buttons

psxport plan 0282, step 7: every button the game draws or names is the one that is set.

- `ui::PromptIcons` finds the button pictures of the system font (`sysfont_dbase` 0x8005B63C, textures 0x62 Circle, 0x64 Square, 0x65
  Triangle, 0x66 Cross, 0x67 L1, 0x68 R1) and names them to psxport's prompt drawing, which shows the key or the button of the pad in use.
- The hub's five texts that write "X BUTTON" get the button's picture in its place when their module is read.
- Jump stands before Confirm in the key list, because a prompt shows the first action of its button: Cross reads Space.


A PlayStation pad keeps the game's pictures. A touch screen shows the keyboard's keys until psxport has pictures of the touch buttons.

## Seen, 2026-12-24

Hidden runs on the Ally: the pause menu and the how-to-play pages of Crate Crush and Crashball show the set keys, and an Xbox controller's
buttons once one is used. Crashball's page shows Q and Shift for L1 and R1.

The cross-shaped picture of the directions stays the game's. Not seen: the hub's five texts, the pages of the arenas the battle menu keeps locked,
and a PlayStation pad.
