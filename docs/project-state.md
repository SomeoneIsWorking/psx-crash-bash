# Project state

## Comparison baseline

The unmodified USA PlayStation release of *Crash Bash* on original hardware or a PS1 emulator: retail
game modes, a 4:3 camera, 30 Hz presentation, console CPU execution. The intended product
authenticates the user's game image, executes selected behavior in native title owners, dynamically
translates all remaining MIPS through psxport's pinned Lightrec revision, widens the camera, and adds
60 Hz interpolated presentation without accelerating simulation.

RE knowledge lives in the decomp, `external/crash_bash_decomp` (github.com/SomeoneIsWorking/crash_bash_decomp, our fork of
jake-r-r-w/crash_bash_decomp, MIT): its symbol files, `docs/re-frontier.md` and the port's names in `docs/our-names.md`.

User-visible deltas from that baseline, as the product stands:

- **Picture**: the guest's own GP0 output, rasterized from psxport's frame record at the internal
  resolution; at 1x 4:3 it equals the GPU device's picture.
- **60 fps**: one replayed in-between per logic frame (`fps60`); the 30 Hz picture with it off.
- **Widescreen**: the record canvas widens the display (512 → 684 at 16:9) and the guest's own
  geometry fills the margins; the match HUD's edge elements move to the widened edges.
- **Loading**: load waits and the LOADING card removed (S020).

## Current focus

**S016 through S003, then S013.** Crash Bash runs in parallel with the active Spyro 1 title on the
native/dynarec product; nothing it lands may regress Spyro 1's gates. Finish list, in order:

1. **S016 remainder**: audio/timing coverage from the headless WAV sink, and per-frame frame-time
   evidence on the other released host architectures.
2. **S003 ledger**: complete image publication for every resident and nested module on one
   representative run. The Crashball leg publishes BOOT, MENU, DAT28136 and DAT28241 in one run;
   DAT28272, DAT28382 and DAT22510 have not been seen alongside them.
3. **Issue 0030's remaining half**: the framework-side negative case for a resume whose image
   generation has been retired.
4. **S015**: every override by image identity and the original calls under the differential. The
   live-match leg is already a concrete instance: `0x800B4694` is DAT28136's registered callback in
   one image generation and DAT28241's code in the next, at the same address.
5. **S016 / S009-S012**: requalify Battle Mode Crate Crush, Tournament Crate Crush, Polar Push and
   Pogo Painter on the dynarec product. `0x4000` is the menu confirm button, and the arena the loader
   reads is chosen on SELECT BATTLE TYPE (`0x800BA72C`), not on the arena screen.
6. **S013**: the remaining modes. **S014**: audio requalification.

## Capability inventory

| ID | Capability / observable outcome | State | Dependencies | Goals |
| --- | --- | --- | --- | --- |
| S001 | The selected USA disc, executable, and measured `CRASHBSH.DAT` modules are reproducibly authenticated and provisioned | verified | — | G001 |
| S002 | The retail boot and loaded-image sequence have a recorded first-frame and menu frontier to re-establish through the dynarec | partial | S001, S003 | G001 |
| S003 | The gameplay product executes every non-native guest path through psxport's pinned Lightrec dynarec with bounded, reason-accounted fallback | partial | S001, shared psxport executor | G001 |
| S004 | Crash Bash graphics are the guest's own GP0 output on the record path and look correct across representative content | partial — `RenderPath::Record` is the only picture path; `recordcheck` mismatched=0 on 1,395/1,395 Polar Push and 3,741/3,741 Crashball presents at 4:3 with fps60 off; looked at in every match, boss, warp room and menu level (2026-12-25), 16:9, 60 fps | S002, S015 | G001, G002, G003 |
| S005 | Wider aspect ratios widen horizontal view without changing vertical framing | partial — `GuestWidescreenProjection` declares the aspect and the record canvas adds 86 columns per side at 16:9 (512 → 684), filled by the guest's own geometry in menus and Polar Push; 4:3 stays the device picture. The mesh cull `bbox_visible` is widened by the margins (`render/mesh_cull.*`, issue 0054); looked at in every level (2026-12-25). Scenery ends inside the picture in a few corners (Polar Panic, Bearminator, El Pogo Loco) | S004 | G002 |
| S019 | Widescreen anchors the UI: edge HUD elements sit at the widened edges or safe area, centred elements stay centred, nothing stretches | partial — `render/hud_anchor.*` anchors BOOT `DrawLevelHud`'s elements (portraits, power bars, score digits) to the drawn edges, the clock and centred panels stay; looked at in Polar Push and Crashball, real and in-between presents, and in the Polar Push match-end message (slot 5 panels). Menus, the hub and pause pages are not surveyed | S005 | G002 |
| S006 | Camera and world motion render between simulation ticks | partial — each in-between is the root scene present replayed in psxport's sandbox with the draw contexts, render components and scene fade blended (`docs/presentation.md`, In-betweens); Polar Push and Crashball move halfway per present; fps60 on and off reach identical guest RAM; the aurora scroll, the hub portal and UI panels and text are replayed (issues 0047-0049); a level begun again is a cut (issue 0050); a freed object is not blended (issue 0061) | S004 | G003 |
| S007 | Deterministic diagnostics compare reached hybrid-product boundaries with independent retail behavior and prove both answers | partial | S001, S003 | G001, G002, G003 |
| S008 | The retail game modes are reachable and playable end to end on the hybrid product | partial | S002, S003, S004, S015 | G001 |
| S009 | The Crashball gameplay scenario reaches a live match and accepts player control | verified | `replays/flow/crashball-control.pad` drives a live match, guest movement words are proven against an idle control leg, 0 fallback | G001 |
| S010 | Battle Mode Crate Crush reaches a live match and accepts player control | verified | `replays/flow/battle-crate-crush-control.pad`, phase-keyed v1, 9,239 of 9,239 frames delivered | G001 |
| S011 | Tournament Mode reaches its first live Crate Crush match and accepts player control | verified | `replays/flow/tournament-crate-crush-control.pad`, phase-keyed v1, 12 segments, 9,240 of 9,240 frames delivered | G001 |
| S012 | Polar Push reaches a visually correct, controllable live match | verified | `replays/flow/polar-push-control.pad` reaches the live DAT22510 match with P1 answering a held direction | G001 |
| S013 | The remaining retail modes are reachable and playable | partial — every level of the game's table loads and plays itself for half a minute (2026-12-25, issue 0061); no match was played to its end by hand. On a fresh card Battle offers Crate Crush, Polar Push, Pogo Pandemonium and Ballistix; Tank Wars, Crash Dash and Medieval Mayhem are locked until a save holds their Adventure trophies (they open from the save by themselves, S024), which is the next route | S008 | G001 |
| S014 | Retail music and sound effects play at the correct rate without premature truncation | partial | S003 | G001 |
| S015 | Every native override registration installs by runtime image identity and every original-body call executes through the dynarec | partial | S003 | G001 |
| S016 | Representative interactive gameplay passes on the native/dynarec product | partial | S003, S004, S005, S006, S007, S008, S014, S015 | G001, G002, G003 |
| S017 | Every static product path is deleted before dynarec implementation and mechanically excluded | partial — deleted; nothing excludes their return since `tools/source_policy.py` was retired | — | G001 |
| S018 | Hosted CI truthfully covers applicable Linux, Windows, macOS, and Android product boundaries | partial | S003 | G001 |
| S020 | Crash Bash: load operations complete without loading-only waits or presentation; logos cancel through the recovered route | verified | S003 | G004 |
| S021 | A whole-machine save state restores into any session (other minigame, menu, same match) with image identity, generations and native keys matching the restored RAM | verified | S003, S015 | G001 |
| S022 | Start skips every screen the player does not control | partial — from boot Start (or Cross) at the first logo goes straight to SELECT GAME TYPE through `boot/boot_logo_skip.*` (looked at 2026-12-05); match countdowns are gameplay; Adventure intros and trophy scenes not surveyed | S003 | G004 |
| S023 | Autosave on hub transitions and a leading Continue | verified — `docs/plans/autosave-and-continue.md` | S015 | G001 |
| S024 | No screen talks about a memory card: saves are listed with their dates, and what they unlock opens without asking | verified — plan 0053 (2026-12-23) | S015 | G001 |
| S025 | The game has its own controls for keyboard, controller and touch, each changeable | partial — plans 0055 and 0057, `docs/controls.md`; the button pictures show the set keys; not tried on a phone, whole matches not played | S003 | G001 |
| S026 | One options menu in the game's own look, opened by Options on the title and in the pause menu, and by Esc | verified — plan 0056 (2026-12-24) | S003, S025 | G001 |
| S027 | The player can save and load at any moment (F5, F9, the Saves page) | verified — plan 0058 (2026-12-24) | S003, S026 | G001 |
| S028 | Two to four people play on one PC, each with a controller, or one on the keyboard | partial — plan 0059, psxport issue 0255. SEEN 2026-12-25 with injected controllers, from the title: battles for two (Crate Crush) and four (Crate Crush, Polar Push, Pogo Pandemonium, Crashball), where each press moves its own person's character and nobody else's; one person is offered one player only and plays as before; "Keyboard plays with" in Controls. Gaps: real controllers, three players in a battle, Tournament and Adventure with two | S003, S025 | G001 |
| S029 | One way into the menus: Esc pauses, closes the pause menu and goes back a page, in the rules too; the boot logos are skipped with Esc, Enter or Space; the port's menu opens from OPTIONS, with Game speed under Gameplay | verified: seen in Crate Crush, its rules and pause menu (psxport plan 0310, 2026-12-26) | — | G001 |

## Capability details

### S001 — Authenticated retail inputs

The USA disc resolves through `SYSTEM.CNF` to the exact `SCUS_945.70` identity, and tracked manifests
identify the resident executable plus all measured `CRASHBSH.DAT` images without tracking copyrighted
bytes.

### S002 — Boot and loaded-image frontier

Recorded runs reach the first presented frame, MENU `0x800B5244`, and the Cross-selected DAT28136
registration/update boundary. The direct native/dynarec player authenticates the resident executable
and the completed 189-sector BOOT and 16-sector MENU reads, preserves untouched BOOT code when MENU
overwrites only part of it, and crosses the former MENU identity fault at `0x800B5244`.

Gap: re-establish the complete reached sequence through pinned Lightrec with nonzero dynamic
execution, image-correct invalidation, bounded exits, and reason-accounted fallback.

### S003 — Pinned-Lightrec gameplay executor

The direct player links pinned Lightrec as its first guest executor, and the asset-free product-link
and selector checks exclude an interpreter-only default. Whole-run translated/fallback accounting
belongs to psxport (`execution_ledger.h`); this title adds only its guest-call turn cap
(`reportGuestCallTurnCap`) and one authenticated-image line per publication, and never re-derives a
framework counter.

The numbered facts that matter:

- `Core::writeGuestMemory` issues one `notifyExecutableWrite` per mapped guest store, so a
  request-count total reads orders of magnitude too large. Quote the revoked-block count, or psxport's
  `invalidation_work` and `invalidations_by_source` lines, never the request count.
- Quote the frame driver's own `dwelling in state 0x… for N frame(s)` line for this title. Counting
  fields without counting distinct states reports the attract cycle as a large advance.
- A refused guest call is the product's one refusal route: the reason is logged and the process
  aborts. `std::abort()` runs no destructor, so the framework's own shutdown telemetry is absent on
  that path (issue 0033); quote a refused run from the error line, not from a run-end report.
- Two execution facts stay unexposed to a port and are named as exact framework changes
  (issue 0033): an admitted interpreter fallback leaves no port-visible site, and "overrides hit" has
  no framework counter at all.

A keyed 4,000-frame run with a real per-frame pad replay leaves the attract cycle, publishes DAT28136,
and presents 99%+ non-black frames at Crashball character select with zero fallback. A 3,740-frame
live-match leg publishes MENU, DAT28136, then DAT28241 at the shared `0x800B32B4` slot, where the same
address `0x800B4694` holds DAT28136's callback in one generation and DAT28241's code in the next.

Gap: representative gameplay, complete image publication, and the two framework counters above.

### S004 — Record-path graphics

The guest draws every frame through its own ordering table; psxport's `GpuDevice` executes it and the
record rasterizer replays the frame record (`RenderPath::Record`, the only path `Runtime`
declares). Evidence (2026-10-07, `PSXPORT_DEBUG=recordcheck`, 4:3, fps60 off): Polar Push replay
1,395/1,395 presents mismatched=0, Crashball replay 3,741/3,741. Producers do not change the picture:
the f1370 Polar Push shot is byte-identical with and without them. The record path also draws what
the deleted native renderer missed (Polar Push's power bars under the portraits).

World models are depth-tested per pixel (`render/world_depth.*`): each triangle by its view depth, within the 8 view units one
slot of the game's sort spans.

### S005 — Widescreen

`Runtime::guestWidescreenProjection` declares the player's aspect (`aspect` in the settings file:
0 = 4:3, 1 = 16:9); the record canvas keeps the guest's 512-wide draw and adds the margins, and every
primitive whose draw area spans the display draws into them. Nothing in guest RAM is changed and 4:3
presents the device picture. The game's own test of a mesh's box against the 4:3 picture is widened by the margins
(`render/mesh_cull.*`). In the SELECT NUMBER OF PLAYERS menu and Polar Push the margins are
continuous world geometry.

The arena the loader reads is `DAT_8009E5DC` (`0x8009E5DC`), written by the scene dispatcher
`FUN_8007F314` from `FUN_800793E8`'s index into the six-byte arena table at `0x8004DDD0` and filled in
`MENU.BIN` by `FUN_800B7EF4` from the SELECT BATTLE TYPE cursor pair. One Left on that screen is Crate
Crush; Tournament is the same mode screen with one more Down and its own flow table
`PTR_PTR_800B8ED4`.

### S006 — Interpolated presentation

`DrawReplay` replays the root scene's present (the draw section of the process present `0x80010278`)
once per in-between inside psxport's `GuestRedraw` sandbox, with every draw context `FUN_80018B08`
selected, every render component `0x80019A60`/`FUN_8001ACC0` drew and the scene clock written t of the
way between the two logic ticks (`docs/presentation.md`, `docs/plans/replay-interpolation.md`). Components
pair by address, incarnation (`registerComponentIncarnationOwners`) and model. `FrameCut` declares a cut
when the process state, scene (`0x8009F658`) or menu screen (`0x8009F8A4`) changed, or when the level is begun again.

Evidence (2026-11-11, hidden, ires 0, fps60 1, sink 3840x2160, unpaced): at t = 1 the replay's chain equals
the real chain captured before DrawOTag in 1,633 of 1,633 frames (boot, menus, Polar Push). Polar Push replay:
1,630 intervals replayed, 0 refused; components 524 of 83,655 draws unpaired, contexts 6 of 2,483. Polar Push
crops: Coco's head and the other players lie halfway between the real presents. Crashball live match, 12
presents: the two balls step 18-28 px and 59-71 px per present, evenly, the in-betweens halfway. Leak proof:
`fielddigest` over the Polar Push replay, fps60 1 against 0, the same `ram=` hash at all 1,633 shared guest
fields. Crashball replay: 781 intervals refused, all on the hub portal screen (issue 0048).

**The retail cadence is 2 FIELDS PER GAME FRAME = 30 fields/s** (issue 0031). Four of five writers
store the literal 2 into the rate global `0x8004E0E0` (`guest::kDisplayFieldsPerFrame`); the fifth
(BOOT `0x80094694`) stores 3 and is not established as per-frame, which is why the denominator is five
writers. `0x800320EC` proves the VSync argument is a field count — `a0 <= 1` takes the no-wait branch
and only `a0 >= 2` waits — so **60 fps is structurally unpaceable on the guest path** and the in-between
presentation is the only route to it. The title is therefore in lerp scope.

2026-11-11 follow-up: the aurora scroll (issue 0047), the hub portal (issue 0048) and the UI text, panels and
quads (issue 0049) are replayed. Crashball replay: 2096 intervals replayed, 0 refused. Leak proof: Polar Push
equal at all 1700 shared fields; Crashball at 2061 of 2062 (issue 0051).

Gap: a paced real-time run on a quiet host is still to be made.

### S007 — Independent diagnostics

The comparison tooling that fed the deleted oracle comparators is gone; the remaining deterministic
judges cover interrupt ordering, module loads, input delivery, menu transition, native ownership, and
graphics attribution with controlled opposite answers.

Gap: migrate every still-useful judge to the shipping native/dynarec boundary and add product-link,
selector, translated-block, override/original-call, invalidation, and representative-gameplay coverage.

### S008 — End-to-end retail mode coverage

Durable bounded scenarios cover live, controllable Crashball, Battle Crate Crush, Tournament Crate
Crush, and Polar Push behavior.

Gap: re-run that frontier through pinned Lightrec and cover every remaining retail mode family.

### S013 — Remaining modes

The debug menu's `warp <level>/<one player|computer>` (`game/debug/dev_warp.cpp`) loads any of the 45 levels of the
game's table, by the exit flags the game itself leaves a level with (issue 0044).

### S014 — Audio playback

The measured host sink sustained 44,097 samples/s against the 44,100 Hz target with zero dropped
fields, while the bounded pre/post WAV remained byte-identical.

Gap: requalify hardware listening, longer gameplay, and every title audio path through
pinned-Lightrec gameplay.

### S015 — Runtime overrides and original calls

`Runtime::registerOverrides` binds psxport's stock libcd and VSync and installs the title overrides
through the single image-qualified `runtime::registerNativeOverride` boundary (`crashbash_runtime_test`
checks named ones by image); calls to the original go through the single scoped `runtime::callOriginal` boundary.

`game/execution/guest_execution.{h,cpp}` supplies the per-Core adapter. Native owners can register
before their module is resident. The authenticated loader supplies the logical image, shared catalog
identity/generation, and complete physical range; registration publication and original calls reject a
mismatched residency. Original calls use shared scoped suppression, and replacement or unbind removes
the old generation's native keys. The context owns no independent guest image catalog.

`game/entry/catalog.cpp` is a one-title catalog for psxport's `ProductHost`, which boots it
through `TitleSession`. The host authenticates the executable against the catalog identity (built from
`titles/crashbash/executable.json`) before `Runtime::admitExecutable` maps it. A refused
admission preserves guest state; successful replacement retires the prior resident generation.

Gap: qualify every installation and the original calls on real loaded-image and gameplay routes. The
shared memory-card path also needs OS user-data configuration; its scratch fallback is not a
releasable save location.

### S016 — Representative gameplay

Partial capability: an **interactive live Crashball match** on the dynarec-first product, and Pogo
Painter live in DAT28272.

How the match is reached, from the guest's own code and nothing else: Cross taps every 32 frames
through frame 1192 leave the attract cycle and reach the menu, but **Cross alone then cycles the
roster instead of confirming**; the route needs the 800-frame Circle hold at frames 1200-1999, then
Cross at 2000 publishes DAT28241 and starts the match, then Cross at 2560 leaves the briefing.

Player movement is proven against a control leg, not asserted: two runs of the same replay differing
only in 180 frames of direction input, with whole-RAM dumps at eight frames. The parsed and active-high
pad words move under Left and Right and stay at rest in the control; 159 of 524,288 scanned words move
monotonically with a sign flip on the commanded axis; the shared start frame differs in 0 words.

Citation status, stated precisely: `0x8005133C` is fully attributable; `0x80063A92` and the movement
words are reached through a base register no `lui` materialises, so **the individual store instruction
is not yet attributed and is not claimed**. The one materialised base in that band is `0x80056998` at
BOOT `0x800825B4` / `0x80082624`.

Frame time over the match leg is ~10-11 ms per frame unpaced; the worst outlier is a one-off module
instantiation. These are unpaced host CPU costs, not a gameplay rate claim: the title still runs two
display fields per game frame. The `audio` phase slot reads 0.00 **by construction** — the per-field
SPU advance is inside the game-logic span because `GpuPerf`'s phases are a partition, and a nested
bracket would double-charge the same wall time.

The per-frame profiler channel is **`PSXPORT_DEBUG`**, not `LUCENT_DEBUG`, and the title brackets
`Game::perf.frameBegin()/frameEnd()` in the frame driver; without both brackets the healthy framework
profiler emits no line at all, which reads exactly like a clean measurement of absence.

Still missing for `verified`: audio/timing coverage from the headless WAV sink, per-frame frame-time
evidence on each other released host architecture, and requalification of Battle, Tournament and
Polar Push on the dynarec product.

### S017 — Break-first static-path removal

The tracked offline emitter integration, seed file, generated registry installer, and static-only
verifiers are deleted. The ignored generated corpus, prior static build tree, and retained static
product binaries are absent.

Gap: nothing mechanical excludes their return since `tools/source_policy.py` was retired.

### S018 — Platform CI coverage

`.github/workflows/ci.yml` configures a Linux x86-64 native adapter job with full history, read-only
permissions, pinned actions, and an explicit timeout. It resolves the framework with
psxport's `tools/psxport_fetch.py` run from psxport `main` (a clone in CI, which has no sibling checkout), uses that
checkout's shared Linux setup action, and builds `crashbash_port` through psxport's
`tools/port/consumer_build.py`.

| Platform | Applicability | Current CI evidence and exact gap |
| --- | --- | --- |
| Linux x86-64 | applicable desktop target | The native `crashbash_port` build is configured through the shared consumer build. The AppImage packages `crashbash_port` alone, whose first run is psxport's `FirstRunSetup`: a zero-argument packaged run refused with no disc (hidden) and booted from a saved disc choice; no AppImage was built in that pass, and the windowed screen has not been driven by a player. Hosted result and packaged gameplay remain unverified. |
| Windows x86-64 | applicable portable-PC target | Missing: no supported Windows native build, runtime test, first-run setup, or package boundary exists. |
| macOS arm64 | applicable portable-PC target | Missing: no Apple-Silicon native build, runtime test, first-run setup, or application package exists. |
| Android arm64 | applicable mobile target | Android metadata and setup sources exist, but the Lightrec native runtime, shared `android-port` build path, Gradle/NDK APK build, and install/runtime test are missing. |

Gap: the former green Android metadata/selftest job was removed because it did not build or install an
APK. Add Android and desktop jobs only when they drive the actual redistributable platform boundary
without game assets.

### S020 — Crash Bash loading removal

Verified. The loading-only wait is gone, and the guest's own LOADING card no longer reaches the
display. The transition clock the handoff runs on is authored and is kept.

**Where the wait was.** Retail's load pump `FUN_8001231C` advances the queue one step per call and
returns 0. Seven of its eight callers are load-completion loops that spend no frames; `0x8001039C`,
the main per-frame call, is the entire wait — three cooldown frames per queued read on top of a disc
read that completes synchronously here. The `kLoadPump` override therefore runs retail's pump to
quiescence at that one site and gives every other caller exactly retail's single step.

**The two helpers stay with the loop callers.** `0x80010AE8(&DAT_8004E0F0)` drains frame-heap work a
read completion enqueues and `0x8002BAE8` publishes the pending-completion record; retail calls both
only inside the seven loops. Calling them from the per-frame site is not a shortcut — a drain that also
emptied the queue from the loop callers left the Polar Push briefing refusing Cross with no read ever
requested.

**The LOADING card.** `0x800A00DC` is the decomp's `LevelLoadProcess`; its `LoadingProcess` render
`RenderLoadingScreen` (BOOT `0x8009421C`) sets `LoadingViewport` through `gfx_set_viewport` (`0x80018B08`), whose
draw environment clears the back buffer to black, then draws the card model with `eng_render`.
`game/disc/loading_card_skip.{h,cpp}` replaces that render with the viewport alone, so every load frame from stage 2
is black. Retiring the viewport instead left the card drawing into one stale buffer while the display flipped, the
load flicker of issue 0043. `UpdateLevelLoad` stage 1 fades in for the card (`set_fade(&ScreenFade, -0x300)`, call
returning to `0x80093DFC`) and stage 7's `GotoProcess(&RetryProcess, 0x300)` fades back out; with no card both
show only black, so the fade-in is not requested and stage 7 waits only for the fade already at black. The
first-boot `LoadingProcess2` (the Crash Bash logo scene, `RenderLoadingScene`) is authored presentation and runs
as retail.

Measured from boot through `replays/flow/polar-push-control.pad` (hidden, ires 0, fps60 1, sink 3840x2160,
unpaced): the load into the titles takes 10 frames in `LevelLoadProcess` (was 15), the load into the Polar Push
match 16 (was 21); the presents across both are logo or menu, steady black, then the next screen fading in.

**Phase-keyed replays.** `replays/flow/polar-push-control.pad` is phase-keyed v1 (1,394 frames, 13
segments, keyed through `crashbash::RecordingPhase`), so it
survives the collapse of the handoff the way an absolute recording does not. `crashball-control.pad` is
still absolute from boot and is checked against S020 rather than assumed.

## Dynamic migration acceptance

The first Crash Bash dynamic milestone must prove all of the following together:

- the exact authenticated resident and loaded images execute through the pinned psxport/Lightrec
  integration with nonzero translated-block execution;
- product link and configuration inspection excludes an interpreter-only default, with every fallback
  reached only after an explicit JIT rejection and bounded by reason-accounted counters;
- all 35 native override registrations are keyed by
  complete runtime image identity and address;
- all 11 original-body calls use a scoped original call that suppresses only the current
  override, enters the original guest body through Lightrec, and returns with correct guest state;
- loaded-image replacement at the shared `0x800B32B4` slot invalidates affected translated blocks and
  cannot reuse an override or block under the wrong image identity;
- bounded executor exits preserve VSync/frame, interrupt, exception, host-work, and thread-exit
  ownership without unwinding through translated host frames;
- the existing independently controlled boot, Cross-menu, Crashball, Battle Crate Crush, Tournament
  Crate Crush, and Polar Push scenarios reach their recorded boundaries without a guest-VSync
  violation, wrong-image dispatch, or missing native owner.

Boot, logos, menus, and a first frame are checkpoints only. S016 requires representative interactive
gameplay with observable movement, correct rendering, audio/timing coverage, and declared frame-time
evidence on each released host architecture. The static execution path is already absent and cannot be
used to obtain new evidence; comparison comes from the independent emulator, binary analysis, or a
separately built test target.

## Retained verified title facts

These facts survive the execution-engine migration because they describe the retail binary, user-visible
behavior, or native subsystem contracts rather than the retired translation method.

### Authenticated images and overlay identity

- USA `SYSTEM.CNF` boots `SCUS_945.70`. The PS-X EXE has SHA-256
  `fd5727a18feb2a2d5a6359a55966f0266284d1e50f64ee9b8a127a97091bd516`, entry `0x8002E7B0`, load
  address `0x80010000`, text size `0x69000`.
- BOOT is at LBA 35799. MENU, DAT28272, DAT28241, DAT28136, DAT28382, and DAT22510 are authenticated
  alternatives in the reused nested load region beginning at `0x800B32B4`; their tracked manifests
  remain the identity authority.
- Polar Push DAT22510 is `CRASHBSH.DAT + 0x02B81000`, 71 sectors, size `0x23800`, SHA-256
  `7477dd74ccd80f8f1b8ce63265f8acf130e36a97f1e9182767383556e8ffc7e1`, loaded at `0x800B32B4`.
- DAT28382 installs initializer `0x800BB370`. DAT22510 uses callback `0x800CBA64`. The measured Cross
  path registers DAT28136 at `0x800B4E1C`, replaces application callback `0x80093038` with
  `0x800B4694`, and then executes that update.
- DAT28136 is the 42-sector image at `CRASHBSH.DAT + 0x0367E000`. DAT28241 is the 31-sector image
  from LBA 28241. DAT28272 is the 38-sector image from LBA 28272; its code registers a behavior
  vtable at `0x8005AA70`, while its name table identifies animation states rather than a second menu
  phase.

### Boot, device, and frame ownership

- ResetCallback `0x80031A80` calls setjmp `0x8003ACEC` and resumes at `0x80031AE8`; the independent
  oracle observes `0x80031AE8` (`v0=1`, `sp=0x80068B14`) to `0x80031B58` with the same stack and
  `ra=0x80031AF8`.
- The finite native boot owner begins from the measured one-shot `0x8002718C` / `0x80010158` prefix;
  repeating process work remains owned by the frame driver.
- The IRQ2 callback is `0x8003F5F0`, draining through `0x8003E14C`. The VBlank/SIO chain registers
  class 2 element `0x8006D984`; verifier `0x8003B1BC` tests I_STAT bit 0 and handler `0x8003B224`
  drives SIO0, per-byte I_STAT bit 7, and timer 2.
- Native ownership boundaries include memory-card startup `0x800486DC`, libcd command/sync
  `0x8003EBF8 -> 0x8003E6B0`, TOC readiness `0x800349AC -> 0x8003584C`, file-read start
  `0x80027790 -> 0x8003470C`, controller handshake `0x80034B8C`, and disc/license state machine
  `0x8002D4F4`. BOOT object callbacks `0x8008ADA4` and `0x8008BB48` are native frame owners.
- The card-event callback is `0x8004718C`; retail code constructs its address at `0x80047280` rather
  than storing a discoverable pointer. The libmcrd device-table walk at `0x8004799C` returns zero for
  both "no such device" and "request started", so publishing the `bu` device and its completion event
  are independently required.
- The disc owner performs real CHD reads and may complete them synchronously, but it must not fake
  completion, manufacture a guest VSync clock, or weaken frame/watchdog ownership.

### Input and representative flow scenarios

- The pad chain changes packet `0x80077FBC` from `41 5A FF FF` to `41 5A F7 FF`, parsed P1 `0x80063A92`
  from `FFFF` to `FFF7`, and active-high P1 `0x8005133C` from 0 to 8; P2 `0x80051394` remains 0.
  Direct-buffer injection is not an accepted path.
- The active MENU table `0x800B8E28` updates through `0x800B3CA8`. Rising-edge input `0x80051380`
  accepts Cross `0x4000` at `0x800B3D88-0x800B3D8C` and schedules table `0x800B8E50` through
  `0x8009F8A8`. START is not a substitute for this transition. `kAppModeVtable` (`0x8004E0DC`) is NOT
  the mode selector — the scene record at `0x8009F658` is.
- Portal-selection byte `0x8005A677` changes from `0xFF` to `0x00` before the DAT28241 load. Guest
  state `0x8004E0B8` and application mode `0x80078C90` remain the measured transition witnesses.
- The menu pad bits are the game's own active-high PSX set: Up `0x0010`, Right `0x0020`, Down
  `0x0040`, Left `0x0080`, back `0x1000`, confirm `0x4000`.
- The retained scenarios are the minimum set for dynarec requalification, not a claim that every
  retail mode is covered: `replays/flow/crashball-control.pad` (3,740 frames, Left held 3560-3619 and
  Right 3620-3739 in a live DAT28241 match), `battle-crate-crush-control.pad`,
  `tournament-crate-crush-control.pad`, and `polar-push-control.pad`.

### Guest graphics contracts

- Model draws converge on `0x80019A60(frame code, model data, flags, object)` from the standard
  (`0x80019F1C`) and alternate (`0x8001DD50`) object draw callbacks; it draws a 0x3000 code as a flat
  sprite through `0x80029D28` and a mesh through `0x800193A8`.
- `0x80019094` pops a 10-word-per-face packet buffer from a free list per (model frame, display parity);
  `0x800193A8` writes face i at `buffer + i * 40` from `{flags, count}` strip pairs ended by count
  0xFF, culled or not. Objects drawing one model frame take buffers in call order, so the component, not
  the buffer, is the identity.
- `0x800274FC` and `0x800276C4` are the two heap-pool allocators; their live base/end ranges are the
  packet-pool windows.
- `0x80018B08` is viewport/camera/render-list setup and the LOADING card draw.