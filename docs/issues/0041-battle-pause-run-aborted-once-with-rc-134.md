---
id: 0041
title: a Battle Crate Crush pause run aborted once (rc 134) and left no log
status: resolved
state_items: S006
created: 2026-10-09
updated: 2026-12-25
---
# 0041 — a Battle Crate Crush pause run aborted once (rc 134) and left no log

**Closed 2026-12-25, not proven.** The lost log leaves no cause. Every level of the game now loads and plays by itself without an
abort, all four Crate Crush arenas among them; the scan found and fixed two causes of the same rc 134 (issue 0061). Neither can be tied
to this run, whose replay code has been replaced since.

**State:** S006

Observed once during the issue 0039 runs: Battle Crate Crush, fps60 on, 4:3, `run 9100`, `pause open` and the page walk, the
process ended with rc 134 (SIGABRT) at about f7644 (before the pause was armed). A rerun of the same command did not abort.

Evidence retained: none. `scratch/boot-menu/battle_on/run.log` and `stdout.log` are the rerun (a clean run-end ledger, 0
fallback blocks, no `error` or abort line, producer census 14,457,937 primitives keyed 14,455,657, 2,279 unkeyed
attributed, 1 span-miss); the aborting run's log was overwritten by it.

Next: rerun the battle replay with a fresh `PSXPORT_LOG_FILE` per run and keep the rc, so an abort leaves its last log lines
(the product's refusal route logs the reason before it aborts; a run with no such line is a host fault).

Transcripts (checked 2026-12-05): no later Crash Bash abort and no rerun with a kept log are recorded after the 2026-10-09 pass; the user has not reported one.
