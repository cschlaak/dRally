# dRally

A port of Death Rally (1996) that runs natively on Linux, BSD and Windows. The
original DOS game was decompiled and rewritten in portable C on SDL3 -- no
emulator. You need the game files from your own copy of Death Rally (see
"Installation").

<img src="docs/screenshot.png" width="800" alt="A race in dRally at 1600x1200">

<sub>Death Rally &copy; 1996 Remedy Entertainment / Apogee Software. Screenshot for
illustration only, not covered by this project's MIT licence.</sub>

#### Requirements

* Linux/BSD: GCC or Clang, CMake 3.25 or newer (and make), SDL3 (3.2 or newer;
  3.4 for the sharp pixel-art scaling, older ones scale nearest-neighbour).
  SDL3 is packaged as `libsdl3-dev` on Debian 13 / Ubuntu 25.04 and newer,
  `SDL3-devel` on Fedora, `sdl3` on Arch. On older distributions build it from
  source (https://github.com/libsdl-org/SDL, CMake).
* Windows: Visual Studio 2022 or its Build Tools, with the C++ workload (it
  includes CMake), and SDL3's development package for Visual Studio:
  download `SDL3-devel-3.4.18-VC.zip` from
  https://github.com/libsdl-org/SDL/releases/tag/release-3.4.18 and unpack it
  next to `CMakeLists.txt`, so that there is a folder `SDL3-3.4.18\` (with
  `cmake\`, `include\` and `lib\` in it). Another version works too: point
  the build at it with `cmake --preset windows -DSDL3_DIR=<its folder>\cmake`.

#### Ubuntu / Debian packages

SDL3 is packaged from Debian 13 (trixie) and Ubuntu 25.04 on; older releases
(e.g. Ubuntu 24.04, Debian 12) need SDL3 built from source.

To compile:

```sh
sudo apt install build-essential cmake libsdl3-dev
```

| Package | For |
|---|---|
| `build-essential` | gcc, make and the C library headers (math, threads) |
| `cmake` | the build (3.25 or newer) |
| `libsdl3-dev` | SDL3's headers and CMake package; pulls in the runtime library |

ENet comes with the repository, nothing else is needed. The ASan build needs no
extra package either (gcc brings its AddressSanitizer library).

To only run a built game on another machine, nothing needs to be installed:
the build copies `libSDL3.so.0` into the game folder, and the game looks for
it there first -- copy the whole folder (the game files too) and start
`./drally` in it. That machine's Linux must not be older than the one the
game was built on (its C library, glibc, must be at least as new), so build
on the oldest system it should run on; otherwise it stops with
``version `GLIBC_2.xx' not found``. This also works on releases without an
SDL3 package (Ubuntu 24.04, Linux Mint 22, Debian 12).

Optional:

```sh
sudo apt install gdb                  # debugging: cd drally && gdb ./drally-debug
sudo apt install p7zip-full           # 7z, to unpack the game's installer (see Installation)
```

The SDL3 these releases ship is 3.2, so the race view's pixel-art scaling falls
back to nearest-neighbour there (see "Optional: picture scaling").

#### Building

One CMake build for both (`CMakeLists.txt`, presets in `CMakePresets.json`).
Every build goes into the game folder, next to the game files (see
"Installation"), `drally/`: Release `drally`, Debug `drally-debug`, ASan
`drally-asan` (`.exe` on Windows), the relay `drrelay`, and a copy of
`libSDL3.so.0` (Linux/BSD) or `SDL3.dll` (Windows).
Configure once, then build:

```sh
cmake --preset unix                     # Linux/BSD; or unix-debug, unix-asan
cmake --build --preset unix-release     # -> drally/drally
cd drally && ./drally                   # start it from its folder
```

On Windows, `build.cmd [Release|Debug|ASan]` does both steps (it finds the
CMake that comes with Visual Studio):

```bat
build.cmd Debug                         &rem -> drally\drally-debug.exe
```

or by hand: `cmake --preset windows` (or `windows-asan`), then
`cmake --build --preset windows-release` / `windows-debug` / `windows-asan`.
The Visual Studio solution is generated as `build/windows/dRally.sln`; Visual
Studio's "Open Folder" (and VS Code's CMake extension) read `CMakeLists.txt`
directly. The build copies `SDL3.dll` into `drally\`. The standalone relay
`drrelay` is built too (see "Network games").

Options (`cmake --preset ... -D<option>=ON/OFF`): `DR_MULTIPLAYER` (network
games, ON), `DR_CDCHECK` (the original disc check, OFF -- only for
installs that include `DR.IDF`), `DR_ASAN` (set by the asan presets),
`DR_RELAY` (build drrelay, ON).

`ASan` is the Debug build with AddressSanitizer, for hunting memory bugs: it
stops with a report at the first out-of-bounds or use-after-free access. It is
built as `drally\drally-asan.exe` (Windows, with its runtime DLL) or
`drally/drally-asan`, and runs slower than the Debug build.

#### Installation - needs original game assets

* [Death Rally registered free windows version CHIP](https://www.chip.de/downloads/Death-Rally-Vollversion_38550689.html)

The game folder is `drally/` (next to `CMakeLists.txt`). On Linux/BSD:

```sh
7z e -o drally DeathRallyWin_10.exe
cd drally && mkdir CINEM && mv ENDANI* CINEM && mv SANIM* CINEM
echo "./CINEM" &> CDROM.INI
```

On Windows, unpack the installer with 7-Zip into `drally\` and arrange it the
same way.

Only versions including the DR.IDF file are able to use `-DDR_CDCHECK=ON`

    drally
    |--CINEM
    |  |--DR.IDF
    |  |--ENDANI.HAF
    |  |--ENDANI0.HAF
    |  |--SANIM.HAF
	|--CDROM.INI        [1]
    |--ENGINE.BPA
    |--IBFILES.BPA
    |--MENU.BPA
    |--MUSICS.BPA
    |--TR[0-9].BPA

    Make sure these file/dir names in the game folder are in uppercase.

    [1] CDROM.INI contains relative location of CINEM directory (./CINEM)

#### Editable graphics: `assets/`

On its first start the game extracts graphics and data from the `.BPA` files
into `assets/` next to the executable. This takes a few seconds and happens
only once. Images are GIFs (animations as one GIF per frame), so you can edit
them by hand:

* `assets/ENGINE/`, `assets/IBFILES/`, `assets/TR0/`... -- everything the race
  shows, at the race's resolution: each original pixel 5 pixels wide and 6
  tall, so the pictures have the proportions you see in the game (the
  original's 320x200 pixels were taller than wide on a 4:3 monitor)
* `assets/MENU/` -- at their original size: the racers' portraits
  (`FACE01`-`FACE20`, `FACEXX`), the event and dealer pictures (`REAPER_X`,
  `EVENT_2`, `SPONS1B`, `DRUGDEAL`, `DEALER2B`), the track maps of the race
  preparation screen (`TSHAPE01`-`TSHAPE19`), and the shop's animations: the
  cars (`KUPLA`, `PICKUP`, `SEDAN`, `CAMARO`, `PORSCHE`, `LOTUS`), the
  engine, tire and armor upgrades per level (`ENGI1`-`4`, `TIRE1`-`4`,
  `ARMOR1`-`4`) and the repair and continue panels (`REPAANI`, `CONTANI`)

The game never overwrites an existing file: an edited GIF stays, and a
deleted one comes back on the next start. Keep each image's size and palette
indices (the colours in the GIF are only a preview; the game uses its own
palette).

To redo the extraction from the command line (the game quits afterwards):

```sh
cd drally                           # Windows: drally.exe --extract-assets ...
./drally --extract-assets           # only what's missing
./drally --extract-assets --force   # everything, overwriting your edits
```

#### Optional: picture scaling

The game's picture is scaled to fill the window (keeping its aspect ratio):
the race with sharp pixels, menus and cinematics smoothly. The race and the
cinematics are shown at 4:3, as their 320x200 screen mode filled a 4:3 monitor
in 1996 (with pixels 1.2 times taller than wide, which the graphics are drawn
for; the race is drawn at 1600x1200 that way). A `DISPLAY.INI` next to the
executable changes the scaling:

```ini
SCALING_RACE=pixelart   # the race; default pixelart
SCALING_MENU=linear     # menus, shop, cinematics; default linear
                        #   pixelart: sharp pixels, only their edges smoothed
                        #   nearest: sharp, some pixels a screen pixel wider
                        #   linear: smooth/blurred
                        # (SCALING= sets both; a SCALING_RACE/_MENU line
                        # after it still overrides it)
INTEGER_SCALE=1     # whole multiples only, with a black border (default 0);
                    # the race view still shrinks to fit a smaller window
FULLSCREEN=1        # start fullscreen (default 0)
```

**Alt+Enter** switches between the window and fullscreen at any time, and
saves the choice as `FULLSCREEN=` in `DISPLAY.INI` (creating the file if
needed; the other lines stay as they are).

#### Keyboard layouts and gamepads

Names and chat type what your keyboard's layout says (German, French, ...),
limited to the characters the game's fonts have (no umlauts or accents). The
driving keys stay where they are on the keyboard, whatever the layout.

Gamepads work everywhere (Xbox, PlayStation, Switch and most others; plug them
in at any time). They cannot type: confirming an empty name box with a gamepad
connected enters "player". Buttons are named by their position on an Xbox pad:

| | in a race | in menus and dialogs |
|---|---|---|
| A / right trigger | accelerate | Enter (A, and Start) |
| B / left trigger | brake / reverse | Esc (B, and Back) |
| d-pad, left stick | steer | cursor keys |
| X | machine gun | N (no) |
| Y | drop mine | Y (yes, e.g. to abort a race) |
| right shoulder | turbo boost | |
| left shoulder | horn | |
| Start | Esc (abort the race?) | Enter |
| Back | F6 (zoom) | Esc |

In a network game where the host has a second player on the keyboard, the
second gamepad drives that player; otherwise all gamepads drive player 1.

#### Optional: customizing a new career

Drop a `NEWGAME.INI` file next to the executable (same directory as `CDROM.INI`
above) to customize what a brand new career starts with, instead of always
starting with a Vagabond, $495 and 0 championship points:

```
CAR=Sentinel
MONEY=5000
POINTS=37
```

Any subset of these keys may be present; anything left out (or the whole file,
if it's missing) keeps the game's usual default for that setting. Lines
starting with `#` or `;` are treated as comments.

* `CAR` — case-insensitive, one of `Vagabond`, `Dervish`, `Sentinel`,
  `Shrieker`, `Wraith`, `Deliverator`. An unrecognized name keeps the default
  (Vagabond).
* `MONEY` — starting cash, clamped to +/-9999999. An invalid (non-numeric)
  value keeps the default (495).
* `POINTS` — starting championship points, clamped to >= 0. An invalid value
  keeps the default (0). The 19 AI racers start with 2-100 points each (best
  to worst), so aim within that range to start ranked among them rather than
  last — rank itself isn't directly configurable, since it's just a display
  number the game recalculates from points on every standings update.

#### Network games

Network multiplayer (up to 4 players, "Network Connection" in the
multiplayer menu) connects all players through a small relay, over
[ENet](https://github.com/lsalzman/enet) (reliable UDP, vendored in
`enet/`). The relay runs inside the game of whoever chooses "Network
Connection" first -- no extra program needed:

* **LAN:** nothing to set up. The first player becomes the relay host; the
  others find it automatically. Let the host's game through the firewall
  (Windows asks the first time). Start the host first, and keep the host
  in network play: if the hosting player chooses "Disconnect Network" or
  quits, everybody else is disconnected.
* **Internet:** the hosting player forwards UDP port 8888 on their router
  (8889, used only for LAN discovery, isn't needed); everybody else puts a
  `NETWORK.INI` next to the executable:

  ```ini
  SERVER=203.0.113.7   # the hosting player's address
  PORT=8888
  ```

`NETWORK.INI` keys: `SERVER=auto` (default: find a relay on the LAN, or
host it), `SERVER=localhost` (this machine), or a host name / IPv4
address; `PORT=` (default 8888; LAN discovery uses PORT+1).

CPU cars: in the "Initialize Game" lobby the host adds a CPU car with the
UP arrow (while there is a free slot) and removes the last one with DOWN; a
player who joins takes a CPU car's place. CPU drivers come from the career
roster and drive the best human car of each race. They race (and can win)
but are not ranked and earn no points or money. A CPU car that falls behind
every player gets a speed boost until it catches up, and one that leads
every player is slowed down a little. The host's game drives them
for everybody, and the host can also start a game with CPU cars only.

A second player on the host's keyboard: W in the same lobby adds
"<host name>2", who drives with WASD (S removes them again; player 1 then
steers with the arrow keys). They're ranked and earn points and money like
any player, but drive a copy of the host's car and don't visit the shop. The
screen follows whichever of the two is ahead. The one behind who drops off
the screen is teleported to just behind the leader, but loses a quarter of
full health for it (enough to wreck a badly damaged car). A joining player
takes a CPU car's place first, then the second player's.

For an always-on relay there's also a standalone one, `drrelay` (source in
`relay/`; built with the game, next to it, or on its own -- e.g. on a server
without SDL3 -- with
`relay\build.cmd` on Windows, `make` in `relay/` on Linux/BSD; usage:
`drrelay [port]`).
