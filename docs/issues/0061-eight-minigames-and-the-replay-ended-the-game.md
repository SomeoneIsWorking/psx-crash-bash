---
id: "0061"
title: Most bosses and three minigames ended the game as they started, and tank levels crashed at 60 fps
status: resolved
symptom: the game closes when a boss fight, Tank Wars, Crash Dash or Medieval Mayhem starts; or in the middle of a Tank Wars match
state_items: S003, S006, S013
created: 2026-12-25
updated: 2026-12-25
---
# 0061: levels that ended the game

Found on 2026-12-25 by loading every level of the game's table in one run.

1. **Fifteen levels aborted as they started** (rc 134, "guest address claimed by none"): Papu Pummel, Tank Wars, Big Bad Fox, Crash Dash,
   Medieval Mayhem and Oxide Ride. The code of their eight overlays was never listed, and code in an image that is not listed is refused.
   Fixed: `titles/crashbash/dat28019` to `dat28359_module.json` list them, checked against the decomp's SHA-1.
2. **Tank levels crashed in the middle of a match at 60 fps** (a call to `0xDDDDDDD1` or `0xC000E71F` while an in-between was drawn). A shell or
   a mine is freed between two ticks and its memory becomes another object's; the in-between still wrote the old object's blended place there,
   over the new object's draw function. Fixed: `FreeExtension` `0x80023404` ends the life of every component in the freed block
   (`ComponentIncarnations::end`), so nothing pairs with it.
