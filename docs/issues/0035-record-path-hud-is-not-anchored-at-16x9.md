---
id: 0035
title: the record path's HUD is not anchored at 16 -9
status: open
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
