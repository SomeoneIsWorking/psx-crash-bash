# Crash Bash Revamped

Play *Crash Bash* on your PC, from your own PlayStation disc.

![Polar Push in widescreen: four racers on polar bear cubs on an ice floe under the aurora](docs/media/polar-push.jpg)

## What the port adds

- **Widescreen.** The view is wider and shows more of the level. Nothing is stretched. Scores and portraits sit at the
  edges.
- **60 fps.** The original runs at 30; the frames in between are drawn from the game's own movement.
- **Sharper picture.** 3D is drawn at up to 8 times the original resolution.
- **No waiting for the disc.** The game's own loading waits are cut short.
- **Saves without memory card questions.** The save list shows when each game was saved and opens on the newest one. The
  levels and cups your saves have unlocked are open in Battle and Tournament mode without asking.

## What you need

A disc image of the game. No game files come with the download.

| Game | Version | Disc | CRC32 |
|---|---|---|---|
| Crash Bash | USA | `SCUS_945.70` | `69A6CD83` |

Other regions and revisions are refused. The image can be a `.chd` or a `.bin`/`.cue`. The CRC32 is that of the disc's
raw data track, the `.bin` file; a `.chd` file has a different one.

## Play

1. Download the file for your system from the [latest release](https://github.com/SomeoneIsWorking/psx-crash-bash/releases/latest):

   | System | File |
   |---|---|
   | Windows 10 or 11, 64-bit | `-windows-x86_64.zip`: unpack it and open the `.exe` |
   | Linux, 64-bit, Steam Deck included | `.AppImage`: make it executable and open it |
   | macOS 13.3 or later | `-macos-arm64.zip` for Apple silicon, `-macos-x86_64.zip` for Intel: unpack it and open the app; macOS asks you to allow it the first time |

2. The first screen asks for your disc image. Choose it once; the program remembers it.

   It needs a graphics card with Vulkan support.

Play with a controller or the keyboard. Esc opens the port's own menu, with the picture settings and the options
above; F11 switches full screen.

| PlayStation button | Key |
|---|---|
| D-pad | Arrow keys or W A S D |
| Cross, Circle, Square, Triangle | K, L, J, I |
| L1, R1, L2, R2 | Q, E, 1, 3 |
| Start, Select | Enter, Right Shift or Tab |

## Screenshots

![Crashball at the original 30 fps and at 60 fps side by side](docs/media/crashball-interpolation.webp)
*Crashball at the original 30 fps and at 60 fps.*

Pictures in widescreen with the resolution raised.

![Crate Crush: a TNT crate counts down in the jungle temple](docs/media/crate-crush.jpg)
![Crashball: four bumper cars guard their goals](docs/media/crashball.jpg)
![Adventure mode: the hub with the ways to Crashball and Polar Panic](docs/media/adventure-hub.jpg)

## Known problems

In v0.3.2, the current release:

- **Not every mode has been tried.** Crate Crush, Polar Push, Pogo Pandemonium, Crashball and the start of Tournament
  mode have been played. In Adventure mode, only the hub, saving and loading have been tried. The other games have not.
- **A second controller probably does not work yet**, so expect to play against the computer only.
- In widescreen, a small dark gap can show at the left or right edge of the sea in Polar Push.
- There is no autosave yet: save in Adventure mode's hub before you quit.
- The macOS version starts on an Apple silicon Mac, but has not been played there.

Press B in the game to save a report of what went wrong, or [open an
issue](https://github.com/SomeoneIsWorking/psx-crash-bash/issues).

## For developers

The port is C++ on [psxport](https://github.com/SomeoneIsWorking/psxport). [docs/development.md](docs/development.md)
says how to build it, how it works and where everything is.

## Legal

The code's licence is in [COPYING](COPYING).

This is a fan project, not affiliated with or endorsed by the owners of the game, who hold all rights to it.

Built with AI assistance (Claude and other LLMs).
