---
id: "0059"
title: Two to four players on one PC
status: in-progress
state_items: S028
created: 2026-12-25
---

# 0059 — Two to four players on one PC

psxport issue 0255, this game's part.

- `Runtime::padPorts()` is 4. Player 2 sits on port 2; with a third or fourth controller all of them sit on a multitap in
  port 1, which `pads_read` takes as pads 0 to 3. The game's own SELECT NUMBER OF PLAYERS offers as many players as
  there are controllers, so a match for more starts in the game's own menus.
- A controller joins with its first press of a button: the first one with the keyboard as player 1, each further one as
  the next player.
- `Keyboard plays with` in Controls (`PSXPORT_CRASHBASH_KEYBOARD_PLAYER`): with "Nobody" the keyboard is player 1 alone and the
  controllers are players 2 to 4.
