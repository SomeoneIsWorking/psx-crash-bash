# Crash Bash's controls

What the player does, and why each action sits where it does on keyboard, controller and touch screen. The keys are
`game/input/controls.cpp`; every one can be changed in the port's menu (Options, Controls). Source: the decomp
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
| Jump, Force Field | Space, Z | the thumb |
| Pick Up, Throw, Drop Mine | L, C | next to the other two |
| Go Faster, Turn Right | Left Shift, E | the little finger can hold it through a race |
| Turn Left | Q | opposite E |
| Taunt | T | its own letter, out of the way |
| Confirm | Enter | menus wait for Cross, not Start, so Enter is not Pause |
| Back | Backspace | |
| Pause | Esc, P | Esc also closes the pause menu, and goes back one page in it and in the rules |
| Skip the logos | Esc, Enter, Space | A, B or Start on a controller too; the corner names Enter while one begins |
| Speed Up | Tab, the key left of 1 | held, or on and off if the options say so |
| Quick Save, Quick Load | F5, F9 | apart from the game's own saves; also on the menu's Saves page |

Each side's two shoulder buttons are one action, because every game that reads them reads either. J, K, L and I are where versions before had
them; X, Z and C are for a hand on the arrows.

## Controller

The face buttons are the original's: X attacks, A jumps, B picks up and throws, Y taunts and goes back. Either right shoulder, **the trigger
included**, goes faster and turns right, either left one turns left. Menu pauses.

## Touch screen

A stick stands where the left thumb lands. Around the right thumb: Jump and the attack, side by side, and a third button above Jump only in the
games that have one:

- Pick Up in Crate Crush, Polar Push, Tank Wars and against the bosses;
- the accelerator in Crash Dash, which **stays on after a tap**, as the thumb that would hold it jumps and boosts.

Go Faster comes up above the attack in Crashball, and with Turn Left above it in Tank Wars and Medieval Mayhem, where they turn. Pause and Back
are small, in the top right corner. Taunt has no button of its own: it is Back, which is the same button in the game.

The controls stand in the margins beside the 4:3 picture of a wide phone, and the game's gauges stay at their 4:3 place while the controls show, so neither covers the other.

## Two players and more

Up to four people play, each with a controller. The first controller plays as player 1 together with the keyboard; every further one joins as the
next player with its first press of a button. The game's own SELECT NUMBER OF PLAYERS offers as many as there are controllers, and the computer
plays the rest.

With "Keyboard plays with: Nobody" on the Controls page, the keyboard (and the touch buttons) is player 1 alone and the controllers are
players 2 to 4, so two people need one controller. Two people on one keyboard are not offered.

## The game's prompts

The pictures of buttons in the menus and on the how-to-play pages show the key or button that is set, for the device used last. Cross is
both Jump and Confirm, and a picture shows one key: it is Jump's, Space, because the how-to-play pages must be right and the menus answer
to it too. Triangle shows Back's, and L1 and R1 the action of their side. A PlayStation controller keeps the original pictures. On a touch screen the keyboard's keys show until
psxport has pictures of the touch buttons.
