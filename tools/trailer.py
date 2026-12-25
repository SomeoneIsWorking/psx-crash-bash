#!/usr/bin/env python3
"""Films the takes of the trailer (plan 0060) with psxport's `tools/port/film.py`.

    python3 tools/trailer.py                    every take, to scratch/film/takes/<name>.mov
    python3 tools/trailer.py four-crates ...    only these takes
    python3 tools/trailer.py --list

It needs a build in build/agent, the disc (PSXPORT_CRASHBASH_DISC), ffmpeg and a display; the workspace's `ally.py run`
gives all of them. A *moment* is a battle reached through the game's menus and saved as a state; a *take* loads its moment.
Every person's character is moved by an `Autopilot`, which looks at the arena and presses that person's controller. In a
take that is the other half of a `pair` the presses of the first are played again, so the two line up picture by picture.

The game's music and voices are off and its effects are kept (the port's own Sound rows).
"""

from __future__ import annotations

import argparse
import math
import os
import random
import subprocess
import sys
import threading
from collections.abc import Mapping
from dataclasses import dataclass, field
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "external/psxport/tools/port"))

import film as filming  # noqa: E402

SETTINGS = {"aspect": "1", "fps60": "1", "ires": "0", "PSXPORT_CRASHBASH_MUSIC": "0"}
NARROW, AS_IT_WAS, NATIVE = {"aspect": "0"}, {"fps60": "0"}, {"ires": "1"}
# The players' records and the balls' list, with what is read of them (external/crash_bash_decomp: HeroInfo, NAS, EXTengine).
HEROES, HERO_BYTES, HERO_ENGINE, HERO_STATUS = 0x8009D52C, 0x6C, 0x4, 0x32
MODE, BALLS = 0x8005A648, 0x8005AA38
OBJECT_NEXT, OBJECT_ENGINE, PLACE = 0x20, 0x54, 0x10
DEAD = 0x2000
BUTTONS = ("up", "down", "left", "right", "x", "o", "sq", "t", "r1", "r2", "l1", "l2")
CRATES, POLAR, POGO, BALLISTIC = range(4)  # the game's own order in CHOOSE LEVEL

REACH = 1000  # from the middle of an arena
UP = 1  # the way up in the picture is along the z axis

Event = tuple[int, str]


@dataclass(frozen=True)
class Moment:
    people: int
    arena: int
    level: int = 0
    play: int = 300  # pictures from GO on, played by the autopilots


@dataclass(frozen=True)
class Take:
    moment: str
    pictures: int  # of the finished take, at 60 a second
    events: tuple[Event, ...] = ()
    start: Mapping[str, str] = field(default_factory=dict)  # settings read when the game starts: a run for each set
    live: Mapping[str, str] = field(default_factory=dict)  # settings changed in the run
    pair: str = ""
    rate: int = 60  # pictures the game shows in a second of its time
    driven: int = 4  # people the autopilots drive for, of those in the battle
    alone: bool = False  # leaves a menu, a changed key or the touch buttons behind: a run of its own


def person(number: int) -> str:
    return "" if number == 0 else f" p{number + 1}"


def taps(first: int, names: str, every: int = 14) -> tuple[Event, ...]:
    """Taps of the keyboard, one after the other."""
    return tuple((first + index * every, f"key {name} tap") for index, name in enumerate(names.split()))


def menu() -> tuple[Event, ...]:
    """The port's menu: Picture, then Controls, the keyboard's player to Nobody and back, and a new key for Jump."""
    look = taps(30, "escape return", 26) + taps(150, "backspace down down return", 20)
    look += taps(260, "right", 1) + taps(330, "left", 1)
    return look + taps(380, "down " * 8, 10) + taps(476, "return", 1) + taps(520, "b", 1)


# The touch buttons in a picture of 1920x1080, by what an autopilot presses, and the stick's middle and reach.
TOUCHED = {"sq": (1500, 894), "x": (1728, 864), "o": (1743, 624)}
STICK, THROW = (306, 726), 230


MOMENTS = {
    "crates4": Moment(4, CRATES),
    "polar4": Moment(4, POLAR),
    "pogo4": Moment(4, POGO),
    "balls4": Moment(4, BALLISTIC),
    "crates2": Moment(2, CRATES, 1),
    "polar2": Moment(2, POLAR),
    "pogo2": Moment(2, POGO, 1),
    "crates1": Moment(1, CRATES),
    "polar1": Moment(1, POLAR),
    "pogo1": Moment(1, POGO),
    "balls1": Moment(1, BALLISTIC),
}
TAKES = {
    "four-crates": Take("crates4", 600),
    "four-polar": Take("polar4", 600),
    "four-pogo": Take("pogo4", 600),
    "four-balls": Take("balls4", 600),
    "two-crates": Take("crates2", 600),
    "two-polar": Take("polar2", 600),
    "two-pogo": Take("pogo2", 600),
    "wide-polar": Take("polar1", 420, pair="wide-polar"),
    "wide-polar-4x3": Take("polar1", 420, start=NARROW, pair="wide-polar"),
    "wide-crates": Take("crates1", 420, pair="wide-crates"),
    "wide-crates-4x3": Take("crates1", 420, start=NARROW, pair="wide-crates"),
    "fps-60": Take("pogo1", 420, pair="fps"),
    "fps-30": Take("pogo1", 420, start=AS_IT_WAS, pair="fps", rate=30),
    "sharp": Take("crates1", 420, pair="sharp"),
    "sharp-native": Take("crates1", 420, live=NATIVE, pair="sharp"),
    "speed-3x": Take("pogo1", 240, ((2, "key 53 down"), (236, "key 53 up")), rate=90),
    "quick": Take("polar1", 540, ((2, "key f5 tap"), (330, "key f9 tap"))),
    "menu": Take("crates1", 620, menu(), driven=0, alone=True),
    "touch": Take("crates1", 420, ((2, f"touch 0 down {STICK[0]} {STICK[1]}"),), alone=True),
    "end-balls": Take("balls1", 480),
    "end-polar": Take("polar1", 480),
}


def run_of(name: str) -> tuple[int, tuple[tuple[str, str], ...], str]:
    """What two takes must share to be filmed in one run."""
    take = TAKES[name]
    return MOMENTS[take.moment].people, tuple(take.start.items()), name if take.alone else ""


def signed(word: int) -> int:
    return word - (1 << 32) if word >> 31 else word


class Autopilot(threading.Thread):
    """Plays one person's character until told to stop; `pressed` keeps what it did, by picture."""

    def __init__(self, stage: Stage, number: int, clock, touch: bool) -> None:
        super().__init__(daemon=True)
        self.client = filming.LiveClient(stage.client.port)
        self.number, self.clock, self.dice = number, clock, random.Random(number)
        self.placed = stage.placed if touch else None
        self.stop, self.held = threading.Event(), set()
        self.pressed: list[Event] = []
        self.heading, self.until, self.again = (0.0, 0.0), 0.0, 0.0

    def touched(self, line: str) -> str:
        verb, button, *_ = line.split()
        if verb == "tap":
            return "touch 2 tap {} {} 5".format(*TOUCHED[button])
        across, down = (b in self.held for b in ("right", "down"))
        across, down = across - ("left" in self.held), down - ("up" in self.held)
        return f"touch 0 move {STICK[0] + across * THROW} {STICK[1] + down * THROW}"

    def press(self, line: str) -> None:
        if self.placed:
            line = self.placed(self.touched(line))
        self.pressed.append((self.clock(), line))
        self.client.send(line)

    def now(self) -> float:
        """The game's time in seconds, at any speed it runs."""
        return self.client.frames()["total"] / 60

    def hold(self, button: str, down: bool) -> None:
        if down != (button in self.held):
            self.held ^= {button}
            self.press(f"{'press' if down else 'release'} {button}{person(self.number)}")

    def place(self, engine: int) -> tuple[float, float]:
        words = self.client.words(engine + PLACE, 3)
        return signed(words[0]), signed(words[2])

    def others(self) -> list[tuple[float, float]]:
        found = []
        for number in range(4):
            hero = HEROES + number * HERO_BYTES
            if number != self.number and not self.client.word(hero + (HERO_STATUS & ~3)) >> 16 & DEAD:
                if engine := self.client.word(hero + HERO_ENGINE):
                    found.append(self.place(engine))
        return found

    def balls(self) -> list[tuple[float, float]]:
        found, ball = [], self.client.word(BALLS)
        while ball and len(found) < 8:
            if engine := self.client.word(ball + OBJECT_ENGINE):
                found.append(self.place(engine))
            ball = self.client.word(ball + OBJECT_NEXT)
        return found

    def goal(self, arena: int, here: tuple[float, float]) -> tuple[tuple[float, float], str]:
        """Where to go, and a button to press on the way."""
        near = lambda places: min(places, key=lambda there: math.dist(there, here), default=here)  # noqa: E731
        now = self.now()
        if arena == BALLISTIC:  # along the own goal, to meet the nearest ball
            ball = near(self.balls())
            sideways = abs(here[1]) > abs(here[0])
            return (ball[0], here[1]) if sideways else (here[0], ball[1]), "sq" if math.dist(ball, here) < 700 else ""
        if arena == POGO or (arena == CRATES and now < self.until):
            if now > self.until:
                self.heading, self.until = (self.dice.uniform(-1, 1) * REACH, self.dice.uniform(-1, 1) * REACH), now + 1.2
            return self.heading, "sq" if arena == POGO else ""
        foe = near(self.others())
        if arena == POLAR:
            # Back to the middle before the edge is near.
            return ((0, 0), "") if math.hypot(*here) > REACH else (foe, "sq")
        if math.dist(foe, here) < 500:  # a kick, then somewhere else
            self.heading, self.until = (self.dice.uniform(-1, 1) * REACH, self.dice.uniform(-1, 1) * REACH), now + 1.0
            return foe, "sq"
        return foe, self.dice.choice(("o", "x", "sq"))

    def run(self) -> None:
        engine = self.client.word(HEROES + self.number * HERO_BYTES + HERO_ENGINE)
        mode = self.client.word(MODE) & 0xFFFF
        arena = CRATES if mode < 5 else POGO if mode < 0xE else BALLISTIC if mode < 0x12 else POLAR
        while not self.stop.is_set():
            here = self.place(engine)
            there, button = self.goal(arena, here)
            right, up = there[0] - here[0], (there[1] - here[1]) * UP
            self.hold("right", right > 90)
            self.hold("left", right < -90)
            self.hold("up", up > 90)
            self.hold("down", up < -90)
            now = self.now()
            if button and now > self.again:
                self.press(f"tap {button} 5{person(self.number)}")
                self.again = now + self.dice.uniform(0.4, 0.9)


class Stage(filming.Film):
    """One run of the game, with its people at the controllers."""

    states: dict[str, Path] = {}  # by moment, shared by the runs
    scripts: dict[str, list[Event]] = {}  # by pair: what the autopilots pressed in the first take

    def __init__(self, people: int, start: Mapping[str, str], out: Path, size: tuple[int, int], port: int) -> None:
        self.takes, self.people, self.scale = out, people, size[0] / 1920
        super().__init__(ROOT / "build/agent/bin/crashbash_port", out.parent / "runs" / f"people{people}",
                         disc=os.environ["PSXPORT_CRASHBASH_DISC"], settings=SETTINGS | dict(start), size=size, port=port)
        self.wait(300)
        self.send("key p tap")
        self.wait(200)
        for number in range(1, people):  # a controller joins with its first press
            self.send(f"tap l1 6{person(number)}")
            self.wait(12)
        self.title = self.out / "title.state"
        self.send(f"state save {self.title}")

    def load(self, state: Path) -> None:
        if "loaded" not in (reply := self.send(f"state load {state}")):
            raise RuntimeError(f"{state.name}: {reply}")

    def release(self) -> None:
        for number in range(self.people):
            for button in BUTTONS:
                self.send(f"release {button}{person(number)}")

    def pilots(self, people: int, clock, touch: bool = False) -> list[Autopilot]:
        crew = [Autopilot(self, number, clock, touch) for number in range(min(people, self.people))]
        for pilot in crew:
            pilot.start()
        return crew

    def dismiss(self, crew: list[Autopilot]) -> list[Event]:
        for pilot in crew:
            pilot.stop.set()
        for pilot in crew:
            pilot.join()
        return sorted((event for pilot in crew for event in pilot.pressed), key=lambda event: event[0])

    @staticmethod
    def menus(moment: Moment) -> list[str]:
        """From the title to GO: a press and the pictures to wait after it; "all" is every person."""
        level = ["right 20"] * moment.arena + ["down 20"] * moment.level
        return ["down 20", "x 60", *["down 20"] * (moment.people - 1), "x 90", "all x 110", "x 150", *level, "x 90", "x 170", *["x 90"] * 5]

    def moment(self, name: str) -> Path:
        if name not in self.states:
            moment = MOMENTS[name]
            self.load(self.title)
            self.wait(10)
            for step in self.menus(moment):
                *who, button, pictures = step.split()
                for number in range(self.people if who else 1):
                    self.send(f"tap {button} 6{person(number)}")
                    self.wait(8)
                self.wait(int(pictures))
            crew = self.pilots(self.people, lambda: 0)
            self.wait(moment.play)
            path = self.takes.parent / "runs" / f"{name}.state"
            self.send("pause")
            print(f"[trailer] {name}: {self.send(f'state save {path}')}", flush=True)
            self.send("play")
            self.dismiss(crew)
            self.release()
            self.states[name] = path
        return self.states[name]

    def placed(self, line: str) -> str:
        """A touch given for 1920x1080, at this film's size."""
        words = line.split()
        if words[0] == "touch" and words[2] != "up":
            words[3:5] = [str(round(int(word) * self.scale)) for word in words[3:5]]
        return " ".join(words)

    def shoot(self, name: str) -> None:
        take = TAKES[name]
        state = self.moment(take.moment)
        if name == "touch":  # the first touch only brings up the buttons, and they stay
            for _ in range(2):
                self.send(self.placed("touch 3 tap 960 330 4"))
                self.wait(60)
        self.load(state)
        self.wait(4)  # the picture that stood before the load is gone
        self.send("pause")
        self.load(state)
        for key, value in take.live.items():
            self.send(f"setires {value}" if key == "ires" else f"cvar {key} {value}")
        share = take.rate / 60
        pictures = round(take.pictures * share)
        first = self.client.frames()["total"]
        told = self.scripts.get(take.pair, []) if take.pair else []
        crew = [] if told else self.pilots(take.driven, lambda: round((self.client.frames()["total"] - first) / share), name == "touch")
        filming.FPS = take.rate
        events = [(max(2, round(at * share)), self.placed(line)) for at, line in (*take.events, *told)]
        path = self.take(name, pictures, [(1, "play"), *events])
        script = self.dismiss(crew)
        if take.pair and not told:
            self.scripts[take.pair] = script
        self.release()
        for key in take.live:
            self.send(f"setires {SETTINGS['ires']}" if key == "ires" else f"cvar {key}")
        if take.rate != 60:
            even = path.with_suffix(".even.mov")
            subprocess.run(["ffmpeg", "-loglevel", "error", "-y", "-i", str(path), "-vf", "fps=60", "-c:v", "libx264", "-preset", "veryfast",
                            "-crf", "8", "-pix_fmt", "yuv444p", "-c:a", "copy", str(even)], check=True)
            even.replace(path)
        path.replace(self.takes / path.name)


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("takes", nargs="*")
    parser.add_argument("--list", action="store_true")
    parser.add_argument("--out", type=Path, default=ROOT / "scratch/film/takes")
    parser.add_argument("--size", default="1920x1080", help="a smaller one for a trial")
    parser.add_argument("--port", type=int, default=6173, help="the control port, one for each game that runs at a time")
    options = parser.parse_args()
    wanted = options.takes or list(TAKES)
    if unknown := [name for name in wanted if name not in TAKES]:
        parser.error(f"no such take: {', '.join(unknown)}")
    if options.list:
        for name in wanted:
            print(f"{name:20} {TAKES[name].pictures / 60:4.1f} s  {TAKES[name].moment}")
        return 0
    width, height = map(int, options.size.split("x"))
    out = options.out.resolve()
    out.mkdir(parents=True, exist_ok=True)
    for run in sorted({run_of(name) for name in wanted}, key=lambda run: (run[0], bool(run[1]), run)):
        with Stage(run[0], dict(run[1]), out, (width, height), options.port) as stage:
            for name in wanted:
                if run_of(name) == run:
                    stage.shoot(name)
                    print(f"[trailer] {name}: done", flush=True)
    return 0


if __name__ == "__main__":
    sys.exit(main())
