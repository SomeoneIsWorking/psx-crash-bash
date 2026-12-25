---
id: 0043
title: front-end load holds show the older buffer every other present
status: resolved
state_items: S006
created: 2026-10-16
updated: 2026-12-25
---
# 0043 — front-end load holds show the older buffer every other present

**Closed 2026-12-25.** The load half was the defect and is fixed. The logo hold is the game's own: `UpdateIntro` holds 20 frames while
`RenderIntro` draws nothing and the display flips between the last two pictures, which differ by a few twinkling stars. It stays as it is.

**State:** S006

The load half is fixed (3ca9d08, `game/disc/loading_card_skip.cpp` keeps the loading viewport's clear); the logo-hold half below is still open.

## Observed
Real-window play check (2026-10-16, `replays/flow/polar-push-control.pad` then 75 s of the live Polar Push match,
fps60 on, 16:9): `records: presents=3646 in_betweens=3362 without_in_between=284 repeats=0 backwards=31`. All 31
steps back and all 284 presents without an in-between are before the replay completes (fence <= 1024); the live
match adds none. The steps back come in three runs of about ten: fences 344-362 and 442-460 (the EUROCOM logo hold,
replay phase `0xb9524000000`) and 1003-1023 (the load into the match, phase `0xa00dc000000`). In each run the
shown record alternates between the last two drawing records (341, 342, 341, ...), every pass's record drawing
nothing. The two pictures differ (`PSXPORT_FPS60_DUMP_FROM=336`: the real presents alternate between two hashes).
Of the 284 presents without an in-between, 232 are passes that drew nothing with no drawing record for the
displayed buffer (the device picture), 29+2 are the steps back, 21 are the first drawing records after them.

## Traced
`game/frame/display_frame.cpp:displayFrameOwned`, the native `DisplayFrame`, flips the display origin and the
ordering table on every call, as the guest function does. During these holds it is called each pass with an empty
ordering table, so the displayed buffer alternates between the two buffers last drawn, and
`FramePresenter::shownRecord` (psxport) returns the record that drew whichever one is displayed: the presenter
shows what the device displays.

## Gap
Not established whether the retail loop calls `DisplayFrame` once per pass with nothing drawn during these holds
(then the flicker between the two buffers is the console's and the §6 "never backwards" bar fails on faithful
output, as in Tomba! 2 issue 0038) or whether the port's frame driver runs passes the retail game does not.
Compare the pass sequence at the EUROCOM logo hold against an oracle run.

## Still reproduces (2026-10-21)
Spyro 1 judder pass 3 ran every title 40 s from boot at real speed (hidden window, no `PSXPORT_NOPACE`) on live
psxport, three times during the pass and once after its review fixes: each Crash Bash run shows records backwards
20 and 272 presents without an in-between, at load 13.3, 19.3, 15.1 and 5.8. The psxport changes of that pass
(sub-pixel places, composer storage) did not move it. The gap above stands.

## The loads (fixed 2026-11-17)
`game/disc/loading_card_skip.cpp` retired `gfx_set_viewport` in `RenderLoadingScreen`, which also dropped the
viewport's black clear and its draw offset: the card model kept drawing into one stale buffer and the display
flipped between it and the previous screen (boot into the titles: alternating presents differed by a mean of 56
of 255). The override now keeps the viewport and drops only the card model (S020). Same run after the fix:
`backwards=21`, none in either load except fence 998, one of the two stage 0/1 frames retail also draws nothing on.

## The logo holds (open)
Fences 344-362 and 442-460 are `UpdateIntro`'s 20-frame step delay after each logo script: `RenderIntro` draws
nothing and the display flips between the script's last two frames, which differ only by star twinkle (117 and 21
pixels of 164,160 at 684x240). This is the guest's own flip; the presenter still counts each as a step back.

## Transcripts (checked 2026-12-05)
The user reported on 2026-11-17: some Crash Bash transition and loading screens flickered.
The load half landed that day as 3ca9d08 (on `main`); the agent left the logo holds as the guest's own flip and the load between
rounds unchecked. The user has not said whether the flicker is gone, so the issue stays open on the logo holds.
