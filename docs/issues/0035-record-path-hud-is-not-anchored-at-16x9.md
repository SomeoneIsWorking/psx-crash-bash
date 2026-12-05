---
id: 0035
title: the record path's HUD is not anchored at 16 -9
status: fixed
state_items: S019
created: 2026-10-08
updated: 2026-12-05
---
# 0035 — the record path's HUD is not anchored at 16:9

**State:** S019

At 16:9 the record path presents the guest's HUD where the guest draws it, centred on the 4:3
buffer, with the world filling the margins (Polar Push f1370, record path against the previous native
product at the same frame). The native path anchored the
portraits, lives digits and power bars to the widened edges; that layout code was deleted with the
native renderer.

Proper fix: a title producer that anchors each edge element by its guest owner and a host-only
offset of its own packets. The owners are known: portraits `0x80019EE8` (`jal 0x80029D28`), lives
digits `0x8007A010`/`0x80079F9C`, the string walk `0x80024688`/`0x80024640`, and Polar Push's power
bars, which are 0x3000-code objects drawn through `0x80019A60`. psxport `presentation.md` allows a HUD
element to move only when a title producer anchors it; the record path has no such producer yet.

Transcripts (checked 2026-12-05): the PSX session lists it as open on 2026-10-07 and in the 2026-11-13 title table ("partial, HUD at 4:3"); no producer was built and the user has not reported on it.

## Fixed 2026-12-05

`game/render/hud_anchor.cpp` owns `DrawLevelHud` `0x800798A4` and splits its draws into elements at each
`eng_render`/`eng_render_subs` call; each element's packets move to the drawn edge on its side of the centre column
through psxport's `anchorHudElement`. Shown hidden at ires 0, fps60 1, sink 3840x2160: Polar Push f1370 at 16:9
moves the left portraits and power bars 160 columns (of 1280) left and the right ones 160 right of their 4:3 places,
the clock stays centred; twelve consecutive presents (real and in-between) hold the same places. Crashball f3600:
portraits and score digits at the edges together.
