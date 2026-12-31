# Crash Bash Revamped

Play *Crash Bash* on your PC, from your own PlayStation disc.

![Polar Push in widescreen: four racers on polar bear cubs on an ice floe under the aurora](docs/media/polar-push.jpg)

## What the port adds

- **Widescreen.** The view is wider and shows more of the level. Nothing is stretched. Scores and portraits sit at the
  edges.
- **60 fps.** The original runs at 30; the frames in between are drawn from the game's own movement.
- **Sharper picture.** 3D is drawn at up to 8 times the original resolution.
- **Autosave and Continue.** Adventure mode saves by itself in the warp rooms, and the title menu starts with Continue.
- **Quick save and quick load** in play, with F5 and F9.
- **Two to four players.** Each has their own controller, and one can take the keyboard.
- **Your own buttons on screen.** The game's button pictures show the key or controller button you have set.
- **No waiting for the disc.** The game's own loading waits are cut short.
- **Saves without memory card questions.** The save list shows when each game was saved and opens on the newest one. The
  levels and cups your saves have unlocked are open in Battle and Tournament mode without asking.
- **Straight textures.** Floors and walls do not bend or swim as they do on the PlayStation.
- **Speed up.** The game runs two, three or four times as fast while a key is held.
- **Touch controls** with buttons made for the game, shown at the first touch.
- **Steady 3D.** Textures stay straight and edges still; one switch in the menu brings the console's look back.
- **Updates itself.** The menu says when a newer version is out, and installs it when you ask. On Windows and Linux.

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

Play with a controller, the keyboard or a touch screen. Options, on the title and in the pause menu, opens the port's
own menu. Esc pauses; F11 switches full screen. Every key and button can be changed in that menu,
under Controls.

| Action | Keyboard | Controller |
|---|---|---|
| Move | W A S D or arrow keys | Left stick or d-pad |
| Kick, Shoot, Charge | J or X | X |
| Jump, Force Field | Space or Z | A |
| Pick Up, Throw, Drop Mine | L or C | B |
| Go Faster, Turn Right | Left Shift or E | Right trigger or bumper |
| Turn Left | Q | Left trigger or bumper |
| Taunt | T | Y |
| Pause | Esc, P | Menu |
| Speed the game up | Tab, or the key left of 1, held | None until you set one |
| Quick save, quick load | F5, F9 | None until you set one |
| Confirm, Back | Enter, Backspace | A, Y |

On a touch screen: a stick on the left; Jump and Attack on the right. The other buttons show only in the arenas that
use them. The buttons come at the first touch, stand clear of the gauges on a wide phone, and can be moved and resized
in the menu.

[docs/controls.md](docs/controls.md) says why they are where they are.

## Screenshots

![Crashball at the original 30 fps and at 60 fps side by side](docs/media/crashball-interpolation.webp)
*Crashball at the original 30 fps and at 60 fps.*

Pictures in widescreen with the resolution raised.

![Crate Crush: a TNT crate counts down in the jungle temple](docs/media/crate-crush.jpg)
![Crashball: four bumper cars guard their goals](docs/media/crashball.jpg)
![Adventure mode: the hub with the ways to Crashball and Polar Panic](docs/media/adventure-hub.jpg)

## Known problems

In v0.6.1, the current release:

- **Not every mode has been tried.** Crate Crush, Polar Push, Pogo Pandemonium, Crashball and the start of Tournament
  mode have been played. In Adventure mode, only the hub, saving and loading have been tried. The other games have not.
- **Playing with several controllers has been tried only with simulated ones**, not with real ones.
- In widescreen, small black corners can show in the Bearminator and El Pogo Loco arenas, and a thin one at the horizon of Polar Push.
- The keys and touch buttons of the tank, race and Medieval Mayhem arenas have not been tried in play.
- The touch controls have been tried only on a PC, not on a real touch screen.
- The macOS version starts on an Apple silicon Mac, but has not been played there.

Something wrong? Press B in the game, or choose Report a problem in the menu. Write what is wrong and press Save. Then open the folder it
shows and attach `bug-report.zip` to a [new issue](https://github.com/SomeoneIsWorking/psx-crash-bash/issues/new). After a crash, the port
packs such a report by itself at the next start, in the same `bug-reports` folder. Nothing is sent on its own. The zip holds
pictures of the game, the buttons pressed since the start and the memory card, and no copy of the game.

## For developers

The port is C++ on [psxport](https://github.com/SomeoneIsWorking/psxport). [docs/development.md](docs/development.md)
says how to build it, how it works and where everything is.

## Credits

Button pictures by Kenney (www.kenney.nl). Button Icons and Controls by Zacksly (CC BY 3.0, https://zacksly.itch.io), made into a font.

## Legal

The code's licence is in [COPYING](COPYING).

This is a fan project, not affiliated with or endorsed by the owners of the game, who hold all rights to it.

Built with AI assistance (Claude and other LLMs).
