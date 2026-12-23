---
id: 52
title: Guest addresses from the decomp's symbol map
status: planned
created: 2026-12-23
---

# 0052 — Guest addresses from the decomp's symbol map

The decomp is `external/crash_bash_decomp`, our fork (MIT) of the matching decomp of this exact build. Its symbol files name all but
eight of the addresses the port writes by hand; those eight are in `configs/USA/port.txt`. `docs/our-names.md` there lists each
port constant beside the decomp's name.

## Generator

The shared `SomeoneIsWorking/symbol-constants`, pinned by this repository. One namespace per image: `main`
(`sym.main.txt` with `port.txt`), `engine`, and each slot overlay used (`titles`, `polar`), which share `0x800B32B4`.

## Order

1. Pin the generator and build the headers under `build/`.
2. `game/title/guest.h`: each address becomes a use of the generated name, under the decomp's name. Sizes, offsets and counts stay until
   the structures are generated too.
3. The constants in `game/boot`, `game/disc`, `game/frame`, `game/gameplay` and `game/render`, one directory at a time.
4. Fields of a named structure (`Loader`, `RenderState`, `DrawBuffers`, `HeroHooks`, `BattleArenas`) become the structure plus its field.
   Return addresses inside a function become the function plus an offset.
5. Build, then play a Crashball and a Polar Push match to show nothing moved.
