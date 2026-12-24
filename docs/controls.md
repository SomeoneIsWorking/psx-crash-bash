# Crash Bash's controls

What the player does, and why each action sits where it does on keyboard, controller and touch screen. The keys are
`game/input/controls.cpp`; every one can be changed in the port's menu (Esc, Controls). Source: the decomp
(`external/crash_bash_decomp`), whose arena code reads the buttons.

## From moment to moment

A party game: short rounds for four in small arenas seen from above. Every kind of game uses the stick and at most three buttons, but not the same ones
for the same thing.

| kind of game | Square | Cross | Circle | the shoulders |
|---|---|---|---|---|
| Crashball | kick | - | - | any: go faster |
| Crate Crush | kick | jump | pick up, throw | - |
| Polar Push | charge | - | special | - |
| Pogo Pandemonium | missile | - | - | - |
| Crash Dash | boost | jump | - | R1, held: accelerate |
| Tank Wars | fire | force field | drop a mine | turn the turret |
| Medieval Mayhem | kick | - | - | L2, R2: turn on the spot |

- **All the time:** move.
- **Many times a round:** Square, the attack in every game, tapped; sometimes held.
- **Often, where there is one:** jump, pick up and throw, with the stick held.
- **Held for a long time:** the accelerator in Crash Dash.
- **For fun:** Triangle taunts.

The camera stands still or follows by itself. Menus use the directions, Cross to choose, Triangle to go back and Square to change an entry; Start only
pauses.

## Keyboard

| action | keys | why there |
|---|---|---|
| Move | W A S D, arrows | |
| Kick, Shoot, Charge | J, X | the attack of every game under the forefinger |
| Jump, Force Field | Space, K, Z | the thumb |
| Pick Up, Throw, Drop Mine | L, C | next to the other two |
| Go Faster, Turn Right | Left Shift, E | the little finger can hold it through a race |
| Turn Left | Q | opposite E |
| Taunt | I | out of the way |
| Confirm | Enter | menus wait for Cross, not Start, so Enter is not Pause |
| Back | Backspace | |
| Pause | P | |

Each side's two shoulder buttons are one action, because every game that reads them reads either. J, K, L and I are where versions before had
them; X, Z and C are for a hand on the arrows.

## Controller

The face buttons are the original's: X attacks, A jumps, B picks up and throws, Y taunts and goes back. Either right shoulder, **the trigger
included**, goes faster and turns right, either left one turns left. Menu pauses.

## Touch screen

A stick stands where the left thumb lands. Around the right thumb: Jump and the attack, large; Pick Up above Jump; Go Faster above the attack, where the
right forefinger can hold it while the thumb attacks and jumps; Turn Left further in. Pause and Back are small, in the top right corner. Taunt has no button of its own:
it is Back, which is the same button in the game.

## Two players and more

The port answers for one controller port: a second controller adds to the first player, and a second keyboard player gets nothing. The other
three are played by the computer.

## The game's prompts

The pictures of buttons in the menus and the how-to-play screens are the game's own and do not follow the device.
