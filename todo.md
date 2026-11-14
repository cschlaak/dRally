# TODO

## Open

- The netgame browser, `netgames_browser_loop.c`: like the host lobby was, it
  keeps the original stack layout as a local struct because a packet's slot
  byte indexes into it unchecked (`netgames_list[packet[0]]` too). Bounds-check
  those and turn the struct into plain locals.
- `git init` and a first commit (`backups/`, with all snapshot zips and old asset
  trees, stays outside it: git-ignored).

## Ideas

- PNG screenshots (F12) next to the original PCX.
- Gamepad: a button for pause (P); the Configure menu's key bindings for the pad.
- More of MENU.BPA as editable GIFs (like the portraits and shop pictures):
  the images with text in them (for translations), backgrounds and slides, the
  fonts.

## Done

- Cleanup of the decompiled code: typed globals and prototypes, no register
  emulation, menu coordinates (`MENU_XY`), merged duplicate screens, big
  functions split (see CLAUDE.md).
- SDL3 port (video, audio stream following the default device, pixel-art
  scaling with `DISPLAY.INI`), keyboard layouts for typing, fullscreen
  (Alt+Enter), gamepads.
- Warning level 3 with no warnings; the ASan build configuration.
- Sound mixed at 44.1 kHz instead of the original's 22.05 kHz (`SOUND_MIX_RATE`).
- The host lobby (`multiplayer_netgame_host_init.c`) split into helpers, its
  packet reads bounds-checked.
- The racers' portraits, event/dealer pictures, track maps and the shop's
  car pictures and animations from MENU.BPA as editable GIFs in `assets/MENU/`.
- One game folder `dRally/` for every build (Release/Debug/ASan side by side,
  one copy of the game files and settings) instead of `x64/Debug` and
  `x64/Release`; the VS Code tasks (redundant with CMake) removed.
- Repo cleanup: backups gathered in `backups/`, build output out of the source
  folders, leftovers from the decompiler cleanup removed (empty `#if` blocks,
  orphaned comments, commented-out code).
- Linux: built and played with CMake (two GCC-only compile errors fixed); the
  old Makefile removed.
- CMake build for Windows and Linux/BSD (`CMakeLists.txt`, `CMakePresets.json`,
  `build.cmd`), replacing the vcxproj/sln.
