---
id: "0065"
title: "The hub's ring draws over the character"
status: resolved
symptom: "in Adventure's hub the back half of the machine's ring covers Crash's neck, though it stands behind him"
state_items: []
tags: [rendering, depth, user-report]
created: 2026-12-29
updated: 2026-12-29
---

Report `20261229-125743` (build 01b8e99 on psxport cf0018df, 16:9): PRESS BUTTON TO START in the hub.

Cause: the ring and its platform are one model at its own scale, sorted in an ordering table of its own that the frame
table takes whole, in a slot behind Crash. The port gave the model world depth measured in that other scale, so parts of
it tested nearer than Crash. Fix (`game/render/world_depth.cpp`): a model has world depth only when it links into one of
the two frame tables; one sorted elsewhere keeps the game's order.
