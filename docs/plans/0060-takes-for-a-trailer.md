---
id: "0060"
title: Takes for a trailer
status: done
created: 2026-12-25
---

# 0060 — Takes for a trailer

The Crash Bash part of psxport plan 0294: the takes only. Music, cut, captions, end card and upload are psxport's.

`tools/trailer.py` films every take again with one command (its docstring has the use), through psxport's `tools/port/film.py`:

    python3 coord/ally.py run psx-crash-bash --minutes 60 -- python3 tools/trailer.py

- **A moment** is a battle started from the game's own menus (the warp of issue 0044 came later), saved as a state. A take loads
  its moment.
- **The characters are played** through each person's own controller: an autopilot goes for the nearest rival, the ball or a part of the floor,
  as the arena asks, and attacks on the way. The second take of a pair gets the first one's presses again.
- 4:3 and 60 fps off are read when a game starts, so they get a run of their own over the states the plain run saved. The 30 fps take is
  filmed at 30 and the three times faster one at 90, then put at 60.
- People playing together is the main take: four in Crate Crush, Polar Push, Pogo Pandemonium and Crashball, two among the computer's players.

## What was filmed (2026-12-25)

Twenty-one takes at 1920x1080 in `scratch/film/takes/`, all looked at as contact sheets. The game is interpolated. The camera
nearly stands still, so the motion was measured on moving characters, with the shift of `film_motion.py`: in `fps-60`, `two-polar` and
`four-crates` they move in equal pairs of steps (8.0 8.0 7.6 7.5 6.9 6.4 pixels), in `fps-30` by nothing and a full step in turn. No take
steps back; a picture repeats only in the first 20 or so and at the load in `quick`.

| take | useful pictures | |
|---|---|---|
| `four-crates` | 25-600 | the main take: four people in Crate Crush |
| `four-pogo`, `four-balls` | 0-600 | Pogo Pandemonium, Crashball |
| `four-polar` | 180-420 | issue 0054 at the left edge before and after |
| `two-crates`, `two-pogo` | 10-600; 0-600 | two people among the computer's players |
| `two-polar` | 60-420 | issue 0054 before and after |
| `wide-crates`, `wide-crates-4x3` | 8-170 | in step to a game frame |
| `wide-polar`, `wide-polar-4x3` | 90-150 | the two drift apart after that |
| `fps-60`, `fps-30` | all | the same play |
| `sharp`, `sharp-native` | 8-170 | |
| `speed-3x`, `quick`, `menu`, `touch` | all; 100-540; all; 10-420 | the load in `quick` is at 330 |
| `end-balls`, `end-polar` | all; 100-400 | |

`tools/trailer.py` steered the player by scripted button presses and was removed on 2026-12-30: nothing simulates a press (psxport issue
0326). The next takes come from the title's own demos and from commands. What follows is how the first ones were made.
