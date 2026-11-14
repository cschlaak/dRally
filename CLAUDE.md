# dRally — CLAUDE.md

Guidance for Claude (and other agents) working in this repository.

## What this project is

dRally is a from-scratch reimplementation of **Death Rally (1996)**, the Apogee/Remedy
Entertainment DOS racing game, ported to run natively on Linux, BSD and Windows. It is not a wrapper or emulator: the game's original x86 logic has been
decompiled and rewritten as portable C, with SDL3 replacing the original DOS VGA/sound/DOS4G
calls. The project does **not** ship any of the original game's copyrighted assets — at runtime
it loads graphics, sound and level data from the user's own legally-obtained copy of Death Rally
(`.BPA`/`.BPK` files), which must be placed next to the executable.

License: MIT (`LICENSE`), Copyright (c) 2019 Neomalius (urxp).

Git: since 2026-11-14 this working copy is a git repository: `origin` = the user's fork
`https://github.com/cschlaak/dRally`, `upstream` = the original `urxp/dRally` (inactive since
2023, last commit `920d85a`). The user's own history starts with 9 commits from Jan/Feb 2026 on
top of it (`742ff53`); everything before git was tracked by the zip snapshots in `backups/`,
which stay. Commit and push only when the user asks.

## Build & run

One **CMake** build for Windows and Linux/BSD: `CMakeLists.txt` + `CMakePresets.json`
(snapshot before it replaced the vcxproj/sln: `src_backup_1021_pre_cmake.zip`).

- **Presets:** configure `windows` / `windows-asan` (Visual Studio 17 2022 generator, x64,
  `build/windows*`), `unix` / `unix-debug` / `unix-asan` (Unix Makefiles, `build/unix*`); build
  presets `windows-release`/`-debug`/`windows-asan`, `unix-release`/`-debug`/`-asan`.
  ```sh
  cmake --preset unix && cmake --build --preset unix-release   # -> drally/drally
  cd drally && ./drally           # the game runs from its folder (it reads its files from the cwd)
  cd drally && gdb ./drally-debug # Debug build (unix-debug preset) under gdb
  build.cmd [Release|Debug|ASan]  # Windows: finds VS's bundled cmake, configures + builds
  ```
  **Every build goes into the one game folder `drally/`** (`DR_GAME_DIR`; all lower case on every
  system since 2026-10-29 -- it was `dRally/` with `dRally*.exe` on Windows), which also holds the
  user's game files, settings and `assets/`: Release `drally`, Debug `drally-debug`, ASan
  `drally-asan` (`.exe` on Windows), `drrelay(-debug)`; on Windows SDL3.dll copied there
  (`TARGET_RUNTIME_DLLS`), on Linux/BSD a copy of `libSDL3.so.0` (POST_BUILD, from
  `SDL3::SDL3-shared`), which the game finds through its `BUILD_RPATH` `$ORIGIN` first -- so the
  folder runs on a machine without SDL3 whose glibc is at least as new as the build machine's.
  The CMake project and target are still named `dRally` (`build/windows/dRally.sln`); only the
  output names are lower case.
  (Until 2026-10-22 the game folders were `x64/Debug` and
  `x64/Release`; the latter, with its different .BPA set, is in `backups/x64_Release_gamefolder/`.)
  The generated solution is
  `build/windows/dRally.sln`. The `drrelay` target (source `relay/drrelay.c`) is built too, next to
  the game (`DR_RELAY`, not in ASan) -- not into `relay/`, which stays source only.
- **Sources:** every `src/*.c` (glob with `CONFIGURE_DEPENDS` -- a new file needs no build-file
  edit); `enet/*.c` as a static library `enet` (its `unix.c`/`win32.c` are `#ifdef`ed), built
  without `-Werror`; on Linux with ENet's `HAS_*` feature defines.
- **Options = the old preprocessor defines:** `DR_MULTIPLAYER` (ON), `DR_CDCHECK` (OFF),
  `DR_ASAN`, `DR_RELAY`. Change them only there. (`DR_LETTERBOX`, a 320x240 letterbox for the
  320x200 screens, is gone: the aspect correction below replaced it.)
- **SDL3:** `find_package(SDL3 CONFIG)`: the development package in `SDL3-3.4.18/` on Windows
  (`SDL3_DIR` defaults to its `cmake/`; not in git -- `SDL3-devel-3.4.18-VC.zip` from SDL's
  releases, unpacked there, see README; CMake stops with that hint when it's missing), the
  system's elsewhere (`libsdl3-dev` etc.).
- **MSVC:** warning level 3, `/wd5287`, `_CRT_SECURE_NO_WARNINGS=` (defined empty to match ENet's
  own define) and `_WINSOCK_DEPRECATED_NO_WARNINGS`. All configurations compile with no warnings --
  keep it that way (a new narrowing gets an explicit cast of the same conversion). **ASan**:
  `/fsanitize=address`, `/RTC1` and incremental linking removed, output `drally/drally-asan.exe`
  with `clang_rt.asan_*dynamic-x86_64.dll` copied there.
  GCC/Clang: `-Werror -Wno-unused-result` on the game's code, `-fsanitize=address` for ASan.
- **Linux:** the CMake flow builds and runs there (tried by the user, 2026-10-23); the old root
  `Makefile` is gone. GCC caught what MSVC let through: `0x15e-79` is one (invalid) preprocessing
  number to GCC (`e-` is an exponent even in a hex literal) -- write `0x15e - 79`; and the
  `#if !defined(_WIN32)` branches only ever compile there, so check them by eye on Windows.
- **`relay/`** is the standalone network-game relay `drrelay` (own `Makefile` / `build.cmd`),
  the same relay the game otherwise runs itself — see Multiplayer below.

The game will not run without original asset files. `README.md` documents how to extract them
from the free Windows re-release installer (`DeathRallyWin_10.exe`) into the game folder
containing `ENGINE.BPA`, `IBFILES.BPA`, `MENU.BPA`, `MUSICS.BPA`, `TR[0-9].BPA`, a `CINEM/`
folder, and a `CDROM.INI` pointing at it. Filenames must be uppercase. Only installs that
include `DR.IDF` support building with `-DDR_CDCHECK=ON`.

There is no test suite and no CI configuration in the repo — verification is manual play
testing (start the game from its folder, `drally/`).

## Directory layout

```
src/                 ~300 .c/.h files, ~52.7k lines — all game logic (see below)
tools/                bpa.py — standalone Python script to inspect/extract/repack
                       .BPA archives and decode/encode .BPK compressed assets outside the game
enet/                 Vendored ENet 1.3.18 (MIT) — reliable UDP for network play
relay/                Standalone network-game relay drrelay, source only (also a CMake target;
                       own Makefile/build.cmd for building it alone, without SDL3)
SDL3-3.4.18/          SDL3 development package (Windows build; downloaded, git-ignored)
CMakeLists.txt,
CMakePresets.json     The build (Windows and Linux/BSD); build.cmd wraps it on Windows
build/                CMake build trees, one per configure preset (git-ignored)
drally/               The game folder: the user's game files, settings, assets/ and every
                       build (drally, drally-debug, drally-asan, drrelay -- .exe on Windows;
                       git-ignored)
docs/                 screenshot.png for the README (the game's art: not MIT, credited there)
todo.md                Short list of known in-progress cleanup items
backups/              All snapshots (git-ignored): the src_backup_*.zip / src*.zip named in this
                       file (one before every step; take a new one the same way), the original
                       Camaro GIFs, and old asset trees (assets_backup_classic/ = the classic
                       .BPA set, assets_scaled_native*/ = the old 2x sets, ENGINE.BPA_dir/ =
                       a bpa.py extraction, assets_race4x_1023/ = the game's last
                       assets/ extraction at the old 4x4 race scale)
```

## Architecture

The codebase is organized as one function (or a very small cluster of related functions) per
`.c` file — a style consistent with mechanically-split decompiler output. Broad subsystems,
identified by filename prefix:

- **Entry / lifecycle:** `drally.c` (`main`), `game_main_entry.c` (`game_init`),
  `game_startup_sequence.c`, `sdl_system.c` / `system_exit_callback_state.c`
  (SDL init, exit-callback registry emulating DOS `atexit`-style cleanup chains).
- **Platform shims:**
  - `dos.h` — all that's left of the DOS interface: `struct dostime_t` / `_dos_gettime()`
    (defined in `sdl_system.c`). The interrupt/port stubs (`int386x`, `inp_`/`outp_`,
    `__STOSB`, ...) had no callers any more and are gone (as are `dos.c` and the rest of `dos.h`),
    and `DPMI_GET_FREE_MEMORY_INFORMATION()` (a constant) lives in `memory_requirements_check.c`.
  - `sdl_display.c` (was `drally_linux_c.c`; `sdl_system.c` was `system_linux_c.c` -- both are the
    platform layer for Windows and Linux alike) — SDL3-backed display/timing/window layer standing in for the original
    VGA mode-13h / VESA framebuffer and the DOS INT 8h timer ISR (`__GET_FRAME_COUNTER`,
    `__VRETRACE_WAIT_*`, `__PRESENTSCREEN__`). `__GET_FRAME_COUNTER` runs the emulated ISR (and so the
    installed timer callback) once per *elapsed* 70 Hz tick, capped at `TIMER_CATCHUP_MAX`; the
    race's logic rate depends on that (one physics step per queued tick), so a slow frame must
    never swallow ticks. `__PRESENTSCREEN__` converts the 8-bit screen with SDL's blitter straight into one
    cached streaming texture (`SDL_LockTextureToSurface`); don't go back to creating a texture per frame.
    **Aspect correction** (always on, no option): the 320x200-based modes (VGA13 = cinematics,
    RACE_VGA13 = the race view) are presented at 4:3 -- logical size `RS_X(320)`x`RS_X(240)` for the
    `RS_X(320)`x`RS_Y(200)` texture (`vga13_mode_set()`; for the race at 5 x 6 the two are the same,
    so only the cinematics are stretched), i.e. each pixel 1.2 times taller than wide,
    as mode 13h on a 4:3 CRT and as the art is drawn (square pixels made the cars squat). VESA101
    (the 640x480 menus) had square pixels and stays 1:1. Snapshot before: `src_backup_1023_pre_aspect.zip`.
    The car sprites are drawn for it (a car is 1.2x longer pointing sideways than up, in pixels), the
    HUD art is not (the 32x32 place tiles show 1.2x tall) -- as on the original CRT; the user chose to
    keep the HUD that way (2026-10-23), so don't counter-scale it.
    How it is scaled to the window comes from the optional `DISPLAY.INI` (`display_config_read.c`):
    the texture's scale mode per screen -- `SCALING_RACE=` for the race view (`RACE_VGA13`, default
    `pixelart` = `SDL_SCALEMODE_PIXELART`), `SCALING_MENU=` for everything else (menus, cinematics;
    default `linear`), `SCALING=` both; values `pixelart`/`nearest`/`linear` -- and `INTEGER_SCALE=1`
    for whole multiples only -- `logical_presentation_update()` falls back to letterboxing (shrinking)
    while the picture is bigger than the window (the race view), since SDL would crop it instead.
  - `watcom106.c`/`.h` — reimplementations of OpenWatcom C runtime helpers the original binary
    used (`rand`/`srand` with the exact Watcom LCG constants, `itoa`/`utoa`, `strupr`/`strlwr`),
    needed for bit-exact behavior (e.g. reproducible RNG streaks).
  - `drmemory.c` — a DOS4G-style allocator wrapping `malloc`/`free` with a fixed-size handle
    table, kept for structural parity with the original engine. `dRMemory_resize()` deliberately
    leaves the block as it is: its callers (the sound loaders) shrink-to-fit and most ignore the
    result, so a real `realloc()` that moved the block would leave them with dangling pointers.
  - `drmath.c` — math wrappers (`dRMath_*`); `util.c` — `MULSHIFT()` (16.16 multiply) and
    file helpers. The FPU-stack emulation (`fpu.c`) and the `___idiv32`/`___imul32` register
    helpers went unused and are gone.
- **Menu screen coordinates:** the menus draw into the 640x480 `VESA101_*` buffers; a pixel's byte
  offset is written `MENU_XY(x, y)` (`drally_globals.h`, with `MENU_W`/`MENU_H`), sizes as `MENU_W*rows`
  -- not `0x280*y+x` or a folded literal like `0x27a30` (`MENU_XY(432, 253)`); all ~470 of those were
  converted, checked to compute the same values (snapshot before: `src_backup_1016_pre_menuxy.zip`).
  The race view has its own stride (`RACE_BB_STRIDE`, `RACE_SCREEN_W`).
- **Rendering/UI primitives:** `gfx.c`, `pxl.c`/`pxl.h` (blit primitives), `menu_blit.c`
  (`menu_blit()`/`menu_blit_transparent()`: a w x h image onto the 640-wide menu screen -- use
  these instead of another private copy loop), `pal.c`/`palx.c`/
  `palette_*` (VGA palette fades/cycling), `fonts.c`/`font_*` (bitmap font metrics/rendering),
  `ui_*` (dialog frames, text input), `menu_box_draw.c`, `cursor_*`.
- **Assets & compression:** `assets.c`/`.h`, `bpa.c`/`.h`, `bpk.c`/`.h`.
  - **BPA** is the original game's flat archive format: a fixed 255-entry FAT (13-byte
    obfuscated name + 4-byte size) followed by concatenated entry data; names are
    XOR/offset-"encoded" (see `BPA_decodeEntryName` in `bpa.c`; the game only reads BPAs).
  - **BPK** is a custom LZW-style bitstream compression used for individual assets inside
    BPA archives (`bpk_decode2_safe`/`bpk_decode4_safe`, dictionary in `bpk.c`).
  - `tools/bpa.py` is an independent Python re-implementation of both formats — BPA container
    plus BPK encode/decode — for offline inspection/extraction/repacking (not used by the game
    binary itself). Not every BPK asset can be safely repacked: some (car/engine/tire/armor
    icon sheets, REPAANI.BPK/CONTANI.BPK) are located by a per-frame byte-length table baked
    into the game's .exe rather than stored in the BPA, which `bpa.py`'s encoder can't
    reproduce; it deliberately leaves those untouched on pack rather than emit a byte-valid
    but in-game-corrupt file (see the `bpk_anim_png_norepack` handling in `bpa.py`).
- **Game flow:** `menu_*` (main menu, attract mode, credits, hall of fame, keyboard
  config), `shop_*` (garage: repairs/upgrades), `market_*`/`underground_market_*`/
  `loanshark_*`/`sabotage_event_apply.c` (black-market items, loans, sabotage), `signup_*`/
  `final_challenge_signup.c` (race sign-up screens), `career_*`, `savegame_*`,
  `standings_flow.c`, `records_screen_draw.c`, `top_racers_screen_show.c`.
  Variants of one screen are one function with a parameter, not copies: `race_results_points_apply(difficulty, ...)`
  (the easy/medium/hard points screens), `market_item_panel_draw(MARKET_MINES/_SPIKED_BUMPERS/_ROCKET_FUEL)`,
  `pcx_screenshot_save(screen, w, h)` (menu and race screenshots), `shop_upgrade_panel_draw(UPGRADE_ENGINE/
  _TIRE/_ARMOR, installed)`; `str_trim_inplace()` (`util.c`) trims .INI lines; palette fades go through
  `palette_scaled_set(pal, first, end, scale)` / `palette_color_scale()` (`palette_upload_full.c`, 16.16 scale,
  0x640000 = as is) instead of a private copy -- only `standings_flow.c` keeps its own (the original's double
  rounding there differs). Text in the race's native 6x6 font: `race_text6x6_draw(dst, stride, text)`
  (`backbuffer_text6x6_draw.c`; HUD names, pickup popups, race messages, the F1 screen). Snapshots before
  merging: `src_backup_1016_pre_dups.zip`, `_pre_dups2.zip`, `_pre_dups3.zip`.
- **Racing/simulation:** `race_main.c` is the per-race top-level loop; `race_physics_engine.c`,
  `race_collision_detection.c`, `race_ai_control.c`, `race_pickups_logic.c`/
  `race_machine_gun_*`/`race_mines_*`/`race_rocket_fuel_effects.c` (weapons/pickups),
  `race_render_*`/`race_left_panel_render.c`/`race_hud_status_panel.c` (HUD & world
  rendering), `race_results_*`/`race_result_*` (post-race scoring/events), `car_data.c`
  (car stats/definitions).
- **Audio:** `sound.c`/`sound2-4.c`, `sound_api.c`, `sound_thread.c`/`sound_thread_switches.c`,
  `sound_cb.c`, `mod_s3m.*`/`mod_xm.*` (S3M/XM module playback), `draudio.c`/`.h`,
  `drencryption.c` (`dREncryption_decodeCMF` — decodes the original's obfuscated CMF music);
  `sound_internal.h` holds their shared types and globals. The mixer runs at `SOUND_MIX_RATE`
  (44100, `drally_functions.h`; the original used 22050 and allowed up to 44100): note
  frequencies stay in 22050-Hz units and `SampleRateMultiplier` scales the mixing step; the
  device buffer is still requested as the ~12 ms SDL2 had (256 samples at 22050).
- **Input:** `keyboard.c`, `controls_*`, `input_poll_key()`/`input_poll_char()` (what the
  menus poll; they were `input_poll_key_or_gamepad`/`_char_or_gamepad`). The original's DOS
  game-port joystick (port 0x201) was never ported and is gone (its code too): the Configure menu has no gamepad entries, and `DR.CFG` keeps its gamepad fields (the file
  layout) with the original default values (`config_file.c`).
  Typed characters (`LAST_CHAR`) follow the keyboard layout (`key_char()` in `keyboard.c`, SDL's
  keymap; printable ASCII only), while `kmap[]`/`LAST_KEY` stay physical-key DR scancodes.
  **Gamepads** (SDL3, `gamepad.c`/`gamepad.h`, hot-plugged, 4 slots): outside a race they press
  the game's keys (`dRally_Keyboard_padMake/_padBreak()`; `kmap[]` is up once neither keyboard
  nor pad holds a key) -- cursor keys, Enter, Esc, Y, N; in a race (`gamepad_race_mode(1)` in
  `race_main()`, switched off again by `race_pause_dialog_show/_hide()` for their prompts)
  `race_input_capture()` merges `gamepad_drive()`'s state into the car's controls (slot 2 drives
  the host's second player when there is one) and only Start (Esc) / Back (F6) press keys.
  **Alt+Enter** (`IO_Loop()`, not passed on as Enter) toggles fullscreen and saves `FULLSCREEN=`
  in `DISPLAY.INI` (`display_config_fullscreen_save()`).
- **Multiplayer/networking:** gated behind `DR_MULTIPLAYER`.
  - The original ran network play on Novell IPX. That is gone: `net_transport.c`/`.h` is a small
    message transport over one reliable, ordered ENet connection to a **relay** (`net_relay.c`)
    that every player connects to. Every message goes to all other players, tagged with a
    channel (the old IPX socket: `NET_CHANNEL_LOBBY`+`mp_channel_base`+`mp_net_session_id` —
    session 0 is the lobby, where game announcements go) and the sender's 10-byte player id,
    which the relay assigns and stamps (it is the old IPX address format, because the lobby
    exchanges these ids — `multiplayer_slot_sync_broadcast()` → `net_player_ids` — and the
    race demultiplexes by them). Players never get their own messages and only receive their
    channel. The game-side layer on top: `multiplayer_net_init/_disconnect.c` (per session;
    joining/hosting switches sessions with disconnect+init while the connection stays up),
    `multiplayer_net_send_receive.c` (`net_send_page`/`net_recv_page` netpage streams),
    `multiplayer_net_receive_packets.c` (race: per-player pages), `multiplayer_net_broadcast_state.c`
    (announcements), `multiplayer_send_race_event.c`. Messages are delivered strictly in arrival
    order (the IPX version processed a batch in reverse) and at most 16 per receive call.
  - Connecting (`multiplayer_net_connect.c` → `net_transport_connect()`, from "Network
    Connection") reads `NETWORK.INI` (`network_config_read.c`): `SERVER=auto` (default) asks
    the LAN for a relay (UDP broadcast on PORT+1 with ENet's socket API, answered by `net_relay.c`) and
    otherwise **starts the relay inside this game** on its own SDL thread (its data is separate);
    `localhost` starts it unless one runs here
    already; an address joins that relay. "Disconnect Network" and quitting call
    `net_transport_disconnect()`, which also stops a hosted relay — that disconnects everyone.
    `relay/drrelay.c` runs the same relay standalone. Player setup is in `README.md`
    ("Network games"). The ENet client connection is serviced **all the time** by a thread in
    `net_transport.c` (queueing our channel's messages; sends take the same lock): the game
    only polls the network on some screens, and an unserviced ENet peer is dropped after
    10–30 s — which ended network games after a race before that thread existed.
  - `netpage*.c` implement a simple ring-buffered byte-stream protocol (`NetPage`) used to
    exchange game-state packets; `multiplayer_*.c` (many still named after their original
    binary address, since renamed after their functions, e.g. `multiplayer_wait_for_tick.c`) implement
    lobby/host/join flow, `race_multiplayer_state_send.c`/`_receive.c` sync per-frame race
    state. The original's serial/modem connection UI (dial/answer modem, serial port
    config) was legacy-only dead weight even before this port — `CONNECTION_TYPE` never
    actually took the serial/modem values anywhere in the code, and the menu entries that
    would have set them were already unimplemented stubs — so it, and the "Serial
    Connection"/"Dial Modem"/"Answer Modem"/"Serial/COM Options" menu entries that drove it,
    have been removed; `Network Connection` (the relay above) is the only connection method
    now, so `CONNECTION_TYPE` is only ever 0 (not connected) or 2. The branches for the other
    types are gone too (the per-player send rates, the serial race start, the join/host waits),
    as is `multiplayer_netpage_sync_wait()` (it waited for the IPX send queue; ENet sends at once),
    and the serial/modem settings (COM port, modem strings, tone/pulse dialing): `DR.CFG` keeps
    their fields with the original defaults (`config_file.c`). The menu tables (`menu_data.c`) are
    down to boxes 0..6 -- box 7 (serial options) and 8 (gamepad definitions) went.
  - Some original multiplayer functions were never decompiled into C: their body is a
    `printf("TODO ...")` + `exit()` stub with the original assembly in a comment. Calling one
    ends the game. The two that network play reaches have been written from that assembly:
    `standings_flow_run()` (the "Multiplayer Ranking" screen after every network race, with
    `standings_table_draw()` — was `___39634h`) and
    `multiplayer_answer_received()` (the abort-race answer check, was misnamed
    `car_usage_streak_clear`). The stubs nothing could reach any more are deleted, with their
    assembly: `multiplayer_reset_to_menu` (packet type 9, only ever sent on a serial link),
    `multiplayer_peer_left_cleanup`, `multiplayer_handle_event_code` (no callers), and the
    serial-only `multiplayer_remote_player_wait`/`multiplayer_net_remote_player_wait`. Grep for
    `TODO` before wiring up a new multiplayer path.
  - **CPU cars in network games** (`multiplayer_cpu_cars.c`/`multiplayer_cpu.h`): the host adds them
    in its lobby (`multiplayer_netgame_host_init.c`, UP/DOWN; a joining player replaces one); the
    "started" announcement carries `mp_cpu_count` and their roster entries (bytes 3..6). They take
    race slots `mp_player_count`..`+mp_cpu_count-1` (racers_table and car setups), are race-only
    (ranking/points/money cover the first `mp_player_count` slots) and use `MP_CPU_DIFFICULTY`. All
    "wait for all players" syncs count `mp_player_count`, never `NUM_OF_CARS`. In the race the host
    (`mp_cpu_host`) runs their AI on a private random stream (`rand_watcom106_state()` save/restore,
    so the shared stream -- pickups -- stays in step) and sends their control byte per tick and
    state packet per send tick on **sub-stream** car+1 of the session channel
    (`NET_CHANNEL_SUB()`, `net_transport_receive_sub()`); the others put those into the car's
    receive page and drive it like a remote player's. `net_transport_receive()` drops sub-streams.
    Rubber band: `multiplayer_cpu_catch_up()` (every machine, each frame, network races only) boosts a
    CPU car behind every player still racing and slows one ahead of all of them, with
    `race_difficulty_adjustment()`'s values.
  - **The host's second local player** (W/S in the lobby, `mp_local_count`, start announcement
    byte 7): "<host>2" on WASD, **ranked** like a network player but with a copy of the host's car
    (`multiplayer_local_racer_car()`, no shop). Race slots: the ranked players first —
    `multiplayer_ranked_count()` = network players + this one, at `mp_local_racer_idx`, which the
    ranking sort moves among them (`standings_flow.c`'s `racers_swap()` tracks it) — then the CPU
    cars. Use `multiplayer_ranked_count()` for ranking/scoring/result screens and `mp_player_count`
    only for network syncs. The players' syncs carry `MP_RACERS_PAYLOAD_SIZE` (own record + the
    second player's, `multiplayer_racers_payload_build()/_apply()`), so every machine gets its
    record from the host. In the race it is a host car like a CPU car (`multiplayer_host_car()`:
    sub-stream, state packets, no answers to the abort question), driven on the host through
    `EXTRA_LOCAL_PLAYER_CAR_IDX[0]` (WASD capture, leader-following camera, teleport), player 1 forced
    onto the arrow keys for the race.
    **Teleport** (`race_local_players_teleport.c`, every tick after `race_lap_position_update()`): a
    local player behind the camera's car whose centre is 20 px past the view's edge is put down
    36+ px back on the leader's recorded path of the last 64 ticks (in view, clear of other cars),
    with the leader's heading, speed, `ImgIndex` and `Lap`/`LapSegment` from then, and loses
    0x400*25 health (a quarter of full; can wreck it); 70 ticks' cooldown. It replaced a "leash"
    that pulled the car along a flow field of the track (snapshot before: `src_backup_1028_pre_teleport.zip`).
  - The former "Local 2/3/4-Player Race" menu entries (a career-free race on one keyboard) are
    gone, their code too. The shared-keyboard
    machinery stays for the host's second player: `EXTRA_LOCAL_PLAYER_CAR_IDX`, the WASD/TFGH/IJKL
    schemes in `race_input_capture.c` (only WASD in use), the leader-following camera and the teleport.
    The multiplayer menu (box 2 in `menu_data.c`) is down to 4 rows: Initialize, Join, Network
    Connection, Previous Menu.

## Race render scale (`RACE_SCALE_X`/`_Y`) — read first; supersedes the "2x"/"doubling" wording below for the race view

The race view (track, cars, HUD, weapons, pause dialog, transitions, drug effect, F1 info
screen, F12 screenshots) renders at `RACE_SCALE_X` x `RACE_SCALE_Y` times the original 320x200 —
**5 x 6** (1600x1200), set in `src/race_scale.h`. Menu/career screens are unaffected (the
original 640x480 at classic size). 5 x 6 makes each classic pixel 1.2 times taller than wide, as
mode 13h on a 4:3 CRT and as the race's art is drawn: the race view is already 4:3, so the display
doesn't stretch it, and the loose GIFs look in an image editor as in the game (the user's reason for
it). It was 4 x 4 (1280x800, stretched by the display) until 2026-10-23; the switch went in three
steps: `RS()` split into `RS_X()`/`RS_Y()` at all 426 uses (snapshot before:
`src_backup_1023_pre_rs_xy.zip`), the screen transitions, which mix rows and columns
(`race_screen_transition.c`: the squeezes' column count from a row, `SQUEEZE_COLS()`, and the exit
spin, stepped per axis; `_pre_transition_xy.zip`), then the factors (`_pre_5x6.zip`).

- **Convention:** world/physics values stay classic; every pixel-space use site is written as
  `RS_X(classic)` (column, width, row stride), `RS_Y(classic)` (row, height) or `RS2(classic)`
  (byte size of a 2D region, or a whole-row offset into one), using the *classic* constant the
  original game used (e.g. `RACE_BB_STRIDE*RS_Y(row) + RS_X(col + CURRENT_VIEWPORT_X)`), never a
  pre-multiplied native literal. (`start_lights_anim_y`/`finish_flag_y` are columns despite the
  names: those pictures slide in sideways.) `race_scale.h` also defines
  `RACE_BB_STRIDE`/`RACE_BB_MARGIN` (BACKBUFFER row stride / left margin), `RACE_SCREEN_W/H`,
  `RACE_CAR_SPIN_PIXEL()`/`RACE_CAR_SPIN_W/H` (the shared car-sprite collision sampler, frame
  size), `race_scale_blit_upscale()` (nearest-neighbor upscale of classic-resolution sources), and
  `PICKUP_STATE_STRIDE` (see below). `drally.h` includes it, so it's available everywhere.
- The race's loose asset files are extracted by the game itself at `RACE_SCALE_X` x `_Y` (see "Loose GIF
  asset loading" below); the marker file records the scale, and the loose loader fatal-errors
  on any GIF dimension mismatch, which is how a stale extraction shows up. The asset table holds
  **classic** sizes; the loaders scale them.
- Things that are not simple `2*x -> RS_X(x)/RS_Y(x)` substitutions (already handled, keep in mind when
  editing): the speedometer (`race_left_panel_render.c`) was rewritten from 8/16-bit register
  emulation to plain int math, since the original only fits the classic/2x gauge size; the
  pickup background snapshot (`pickup_slot_t.snapshot`, `race_pickup_paint.c`) is now full native
  size, so `pickups_state` entries are `PICKUP_STATE_STRIDE` bytes (was a hardcoded `0x120`
  in 7 files — no network code depends on it); the pause/race-over dialog is fully native (native
  message box + font) and shown at half size: the 969 particles fly to a half-size box with the
  original centre and each draws its 4x4-classic block as an RS_X(2) x RS_Y(2) block (every second native
  pixel); the particle physics itself is unchanged classic 16.16; the enter/exit
  screen transitions evaluate the original squeeze/spin formulas per native pixel over native
  snapshots of the view (`race_screen_transition.c`); the drug effect works on
  one-classic-pixel cells; the F1 info screen loads `KEYCOM3.BPK`/`INFO2.BPK` from loose GIFs
  and saves the screen into its own allocation (it no longer fits in `bpk_entry_temp_buf`).
- **Zoom (F6 in a race: 1x / 1.5x / 2x, `src/race_view.c`).** The world is rendered onto a
  *virtual screen* of `WORLD_SCREEN_W x WORLD_SCREEN_H` classic pixels (320x200 times the zoom)
  using `WORLD_VIEW_X/W/H/CX/CY` — world-drawing code must use those, never `CURRENT_VIEWPORT_*`
  or the literals `0x140`/`0xc8`, which are the classic *screen layout* (side panel, TAB slide)
  and stay classic for the HUD. The HUD (left panel, top-left box, start lights, finish flag) is
  drawn between `race_view_hud_panel_begin()/_end()`, which point `BACKBUFFER` at
  `RACE_HUD_PANEL_BUFFER` (same coordinates as before). `race_view_compose_world()` scales the
  world down to the window (one fixed-ratio loop per zoom level -- it touches every screen pixel
  each frame, so keep it cheap), then `race_view_compose_hud()` overlays the HUD layer at **half
  size**: panel/box in the top-left corner, start lights/finish flag in the top-right (palette
  index `RACE_HUD_TRANSPARENT` = 255 = transparent, unused by all HUD art). F7 toggles a
  frames-per-second counter, drawn into the same layer's middle strip and shown at half size,
  top centre (`race_view_fps_*`); while it is on, the console also prints a per-section
  ms/frame breakdown of the race loop once a second (`race_prof_mark()` calls in `race_main.c`). There is no
  full-size HUD layer any more; a new full-size HUD element would need one again.
  The world view always spans the full width (`WORLD_VIEW_X` = 0); `CURRENT_VIEWPORT_X/W` now
  only drive the TAB slide and panel-vs-box choice. The drug effect, pause dialog and transitions
  (now full-width, no separate panel strip) work on that composed
  screen. `RACE_BB_STRIDE` is sized for the max zoom. Zoom levels a track is too small for are
  skipped.
- Pre-4x source snapshot: `src_backup_0929_pre4x.zip` (in `backups/`).

## Graphics scaling (GFXSCALE) — gone from the engine; lessons kept

An earlier effort rendered menus at 2x from upscaled assets. It is gone: `GFXSCALE.INI` /
`GFX_SCALE` are no longer read (the reader is gone; its last consumer,
`dRally_Assets_loadDecodeScaled()`, had no callers), so a `GFXSCALE.INI` next to the
executable is ignored. Menu/career/shop screens draw the original 640x480 assets at their classic
size; only the race view is scaled (`RACE_SCALE_X`/`_Y`, from the loose GIFs below).

- **`tools/bpa.py --scale-dir --src-dir <classic> --dst-dir <out> [--scale-factor 2]`** still
  makes an upscaled `.BPA` set (keeping the per-entry PNGs). The race's loose-asset extractor
  accepts such a set (it tells classic from 2x per entry by the decoded size); the menu loaders
  decode at classic sizes, so it's no use for `MENU.BPA`. Assets that must never be scaled are
  listed in `bpa.py`'s `SCALE_EXCLUDED_BPK_NAMES`/`SCALE_EXCLUDED_TRACK_SUFFIXES`: data read at a
  fixed world-space resolution (per-track `-MAS`/`-VAI`/`-LR1` collision/AI grids) and anything
  a consumer decodes at a fixed classic byte size (`POSNUM2.BPK`).
- **Multi-variant BPKs** (`SMALLBAR.BPK`/`DAM-*.BPK`/`BOARDS.BPK`: several car- or flag-specific
  sub-blocks in one decoded stream) scale as one flat image, so a sub-block selected by a
  classic byte offset must scale that offset by the area factor (`RS2()` in the race code) --
  forgetting it reads the right size from the wrong bytes (a sheared or garbled sub-image, no
  crash). Verify with a byte-level decode against the classic source (`bpa.decode_bpk()`).
- **Scaling code by hand** (the `RS_X()`/`RS_Y()` convention above): keep world/game-logic values classic,
  scale at each pixel-space use site; a missed literal gives a plausible-looking but wrong
  picture (a bar column base left unscaled once left a sliver exposed in
  `race_left_panel_render.c`'s damage bars). In effects that mix pixel-space and
  resolution-independent quantities (angles, trig-table indexes) only the pixel-space ones scale
  -- `race_drug_effect_distortion.c`, where one loop counter is both a row and a table index.

## Loose GIF asset loading (the race, and some menu pictures) — no `.BPA`/LZW involved at load time

For the race-gameplay subsystem (`race_assets_load.c`, `race_track_info_load.c`,
`race_info_screen_controls.c` — `ENGINE.BPA`, `IBFILES.BPA`, per-track `<track>.BPA`), the engine
doesn't read `.BPA`/`.BPK` when loading a race. It reads loose files from `assets/` next to
the executable — images as GIFs at `RACE_SCALE_X` x `_Y` (one per frame for sprite sheets), everything
else as plain files — which **the game extracts from the `.BPA`s itself**. This exists so
hand-editing a graphic is "edit the GIF, relaunch", and GIF was chosen over PNG because it's
natively palette-indexed and its LZW needs no vendored library.
**Some `MENU.BPA` pictures go the same way, at classic size** (no `LOOSE_SCALED`; `assets/MENU/`,
snapshot before: `src_backup_1022_pre_menu_gifs.zip`): the portraits `FACE01-20`/`FACEXX`
(`menu_assets_bundle.c`), the event/dealer pictures `REAPER_X`/`EVENT_2`/`SPONS1B`/`DRUGDEAL`/
`DEALER2B` and the shop's 96x64 animation sheets: the car pictures `KUPLA`/`PICKUP`/`SEDAN`/`CAMARO`/
`PORSCHE`/`LOTUS` (64 frames; not ENGINE.BPA's race sprites of the same names), `ENGI1-4`/`TIRE1-4`/`ARMOR1-4`/`REPAANI`/`CONTANI`
(`career_assets_load.c`; `race_loose_image_alloc()`/`race_loose_frames_alloc()`), the track maps
`TSHAPE01-19` (`race_prepare_to_race.c`'s `track_snapshot_draw()`). The animation sheets are
held decoded and drawn with `frame96_blit()`; in the `.BPA` each frame is its own BPK stream, so
the extractor decodes them frame by frame with the original exe's per-frame encoded-size tables
(`race_loose_asset_t.frame_enc` = `car_enc_table[]`, `engine_enc_table[]`, `tires_enc_table[]`,
`armor_enc_table[]`, `repair_anim_enc[]`, `continue_anim_enc[]`) -- the reason `bpa.py` can't repack
them is gone for the GIFs. (The old per-frame decoder `bpk_frame96_decode_blit()` and its scratch
buffer `career_buf_1` went with the cars, snapshot before: `src_backup_1022_pre_car_gifs.zip`.) **The rest of the menus/career/shop/credits/splash
(`MENU.BPA`, `assets.c`'s loaders) and sound (`MUSICS.BPA`, `sound_api.c`) still read the `.BPA`**;
so do the F1 screen's palettes (`KEYCOM3.PAL`/`INFO2.PAL`).

- **`race_loose_assets[]`** (`race_loose_assets.c/.h`) is the one description of every loose
  asset — archive, entry, kind, flags, **classic** frame size, frame count — used by both the
  loaders and the extractor; loaders name assets by id (`RL_BLOWI`, `RL_TRACK_IMA`, …), never by
  file name or size. A track's assets (`archive` NULL) are `<track><entry>` in `<track>.BPA`,
  the current `track_name` when loading. One file name per kind (`race_loose_path()`):
  `LOOSE_RAW` "<entry>" (as stored: .TAB/.DAT/.BIN/.PAL), `LOOSE_DATA` "<entry>.data" (a BPK's
  decoded bytes: -SHA/-SCE), `LOOSE_IMAGE` "<entry>.gif", `LOOSE_FRAMES` "<entry>.frameNNN.gif",
  `LOOSE_TRACK_IMAGE` "<entry>.gif" at the track's size from `-INF.BIN` (full or `LOOSE_QUARTER`),
  plus "<entry>.rawpal" with `LOOSE_RAWPAL`. `LOOSE_SCALED` images are at `RACE_SCALE_X` x `_Y`, the rest
  classic (the world-space `-MAS`/`-VAI`/`-LR1` grids, and `POSNUM2.BPK`, decoded into a dead,
  classic-sized buffer — see `race_assets_load.c`'s `track_vehicle_sprite`). Loaders:
  `race_loose_read()` (exact size, fatal otherwise), `race_loose_read_alloc()`,
  `race_loose_rawpal_read()`, `race_loose_image_load()`, `race_loose_frames_load(id, dst, first,
  count)`. A selectable variant inside one file is a frame range: the damage strip
  `DAM-*.BPK` is 24 frames, 6 per race slot; `SMALLBAR.BPK` one frame per slot (+4 without
  weapons). `BOARDS.BPK` is one flat image and pieces are picked by classic byte offsets scaled by
  `RS2()` — its full stream covers every car/flag variant (sizing it off a narrower buffer was a
  real bug once).
- **Extraction** (`race_loose_extract.c`): BPK entries decoded, images cut into their frames,
  nearest-neighbour resampled, written as GIFs (`gif_indexed_encode.c`, the counterpart of
  `gif_indexed_decode.c`: single image, 256-colour global table, not interlaced — the colours are
  only for image editors: ENGINE.BPA's `<name>.PAL` or `INFO2.PAL`, a track image its own).
  **An existing file is never overwritten** (hand edits survive; a deleted file comes back), except
  with `--force`. It runs: at the start (`race_loose_assets_prepare()` from `game_init()`) until it
  has succeeded once, recorded in `assets/EXTRACTED.TXT` (format + scale; `LOOSE_FORMAT` is bumped
  when assets are added -- 2 = the menu pictures, 3 = the shop's cars -- so the next start extracts just the new files; a different scale
  is a fatal error telling the user to move the tree away); for one asset whenever a loader finds
  a file missing; and from `dRally --extract-assets [--force]` (then quits). It works from classic
  `.BPA`s and from ones already at 2x (`bpa.py --scale-dir`), telling them apart per
  entry by the decoded size (`>= 4x` the classic frames' bytes = 2x); a classic-only asset in a 2x
  set is resampled down. The old `tools/bpa.py --extract-loose` mode is gone.
- **`src/gif_indexed_decode.c`** is a minimal decoder for exactly that GIF variant — not a
  general-purpose GIF reader; it discards the colour table (only the index bytes matter) and
  fatal-errors on anything else (a local colour table, interlacing — e.g. a GIF re-saved by an
  editor that interlaces). The engine's runtime VGA palette swaps (car colours, damage tiers)
  depend on specific index values, so an edit must keep the palette's indices, not remap them.

## Naming & reverse-engineering conventions — read before renaming anything

This code originates from decompiling the original DOS binary, so you'll see two
generations of naming coexisting:

- **Legacy/raw names**: names after the original binary's addresses (`___24e4d0h`) are gone
  from the code -- the last address-named files were renamed after their functions (e.g.
  `multiplayer_wait_for_tick.c`, `cdcheck_data_file_validate.c`), and `drally.h`'s
  `#define ___<hexaddr>h <Name>` mapping table went once nothing used it. A few comments still
  name the original address of a function (`// ___56774h`), for reference.
- **Renamed/cleaned files**: most of `src/` has already been split into descriptively-named,
  single-purpose files (e.g. `race_pickup_spawn_cycle.c`, `menu_hall_of_fame.c`). No file is
  named after an address any more, and the register-by-register decompiler output (`reg_eax`…
  `reg_ebp` locals, `L()`/`H()` byte-register accessors, `stack_buf` byte arrays standing in for
  the stack frame, gotos) has been rewritten into plain C everywhere (snapshot before that pass:
  `src_backup_1003_pre_regcleanup.zip`). The original assembly listings that were kept in
  comments are gone too (last ones: `src_backup_1008_pre_gamepad.zip`). Those
  rewrites kept behaviour identical — including the order of `rand_watcom106()` calls, signed vs
  unsigned comparisons and 8-bit truncations — and a few deliberately keep an original quirk
  (marked "(sic)" or with a comment); one network screen keeps its original stack layout as a
  commented local struct because packet bytes index into it unchecked (`netgames_browser_loop.c`).
  The host lobby (`multiplayer_netgame_host_init.c`) had one too; it is split into helpers now and
  bounds-checks what it reads from packets (slot number, joiner name) -- identical for valid
  packets (snapshot before: `src_backup_1021_pre_hostlobby.zip`). New code should not
  reintroduce that style. Check `todo.md` before assuming a "legacy" code path is dead.
- Many structs use `#pragma pack(1)` and manually-annotated byte offsets (see
  `drally_structs_fixed.h`: `config_s`, `racer_s`, `saved_game_s`) because their layout must
  stay byte-for-byte compatible with the original DOS save files / config file (`dr.cfg`) —
  **do not reorder or resize these fields** without also handling old save/config
  compatibility.
- The per-car race structs in `drally_structs_free.h` (`car_state_t` = `racers[]`, `car_param_t`
  = `car_params[]`, `car_setup_t` = `car_setup[]`) have descriptive field names derived from their
  use (offset in each field comment; a few unclear ones keep `__XXX`) plus compile-time size
  guards. The arrays themselves have those types (`car_state_t racers[4]`, `car_param_t
  car_params[4]`, `car_setup_t car_setup[4]`, declared in that header; `racer_t racers_table[20]`,
  the career racers, in `drally_structs_fixed.h`), so it's `racers[n].Speed`,
  `car_params[n].Health`, `car_setup[n].Damage`, `racers_table[k].points` -- no casts, no
  `CAR_PARAM()`/`CAR_SETUP()` macros (gone), no raw `D(car_params+0x94*n+0x18)`-style offsets
  (snapshot before the retyping: `src_backup_1013_pre_cartables.zip`). Pickup slots likewise: `pickup_slot_t` / `PICKUP_SLOT(n)` (same
  header) over `pickups_state[]`, with the track-bitmap paint/snapshot helpers in
  `race_pickup_paint.c`. The same header has the types files used to redefine each on their own
  (as `x655_t`/`xc50_t`/`x2c_t`, named after their size): `palette_rgb_t` (a palette entry,
  one channel per DWORD), `track_object_t` (`track_3d_objects[]`, -SCE.BPK) and
  `track_texture_t` (`track_textures[]`) -- don't typedef them locally again.
- `S(s,type,offset)`, `D()/W()/Q()/P()`/`F32()` macros in `drally.h` are raw pointer-cast
  accessors standing in for the original's segment:offset memory access patterns. The
  decompiler declared most globals as `extern __BYTE__ name[];` in every file and read them
  through these (`D(mp_player_count)`). That is being undone: **`drally_globals.h`** (included
  by `drally.h`) declares globals once with their real type, and code uses them directly
  (`mp_player_count`). Done: every scalar global (`__DWORD__`, `int` for `MY_CAR_IDX`/
  `NUM_OF_CARS`, `float` for the physics' `car_lateral_vel`/`car_drift_vx`/`_vy`, `__BYTE__`
  flags), the small `__DWORD__` arrays read as `D(name+4*k)` (now `name[k]`), and
  `race_palette_fixed` (`palette_rgb_t[0x100]`) -- snapshot before: `src_backup_1012_pre_globals.zip`.
  Globals only one file uses are `static` in that file, not in `bss.c`/`data.c` (68 moved, e.g.
  the race settings, the screen-transition and pause-dialog state, `race_palette_fixed`;
  snapshot before: `src_backup_1015_pre_static.zip`) -- keep new ones that way.
  The menu tables too: `menubox_t menu_boxes[7]`, `menu_row_enabled[7][9]`,
  `menu_row_labels[7][9][50]` (`drally_globals.h`), so `menu_boxes[3].row_i`,
  `menu_row_enabled[1][4]`, `menu_row_labels[2][1]` -- never raw offsets like
  `D(menu_boxes+0x6c)`; and the mines, `mine_t mines_state[MINES_MAX]` (`drally_structs_free.h`).
  Single-byte access is plain indexing everywhere (`p[i]`, `frame.slot_state[k]`,
  `bpk_faces[face][0x40*j+i]`): `B()`, `read_b()`/`write_b()` and the register/segment helpers
  (`__EAX()`, `L()`/`H()`, `rEAX`, ...) are gone (snapshot before: `src_backup_1013_pre_byteindex.zip`).
  What's left through `D()/W()/Q()/P()/F32()` (a handful) is multi-byte data inside genuine byte
  buffers: packet bytes (`multiplayer_netgame_host_init.c`), the cheat-code key buffer
  (`shop_main.c`), a 4-pixel screen copy. The network lobby's game list is
  `netgame_entry_t netgames_list[4]` (`drally_structs_free.h`), the speedometer arc tables
  `int track_panel_x/y_pos[]`, `armor_damage_scale` a `float[7]`.
  Batches 4/5 moved every other plainly-typed global there too (the `bpk_*` asset pointers,
  byte tables, `CONNECTION_TYPE`, the track object/shadow vertex tables, `exit_flag` & co. --
  which `sdl_display.c` used to read as a DWORD although it is a byte; `IRQ0_TimerISR()` keeps
  what that read did), and the font property
  tables are `const font_props_t font_props_big/_small/_medium/_solid` in `drally_fonts.h`
  (`&font_props_small`, `font_props_small.props[c-0x20]`) along with `font_render_text()`'s
  prototype (snapshots before: `src_backup_1013_pre_globals4.zip`, `_pre_globals5.zip`).
  Batch 6 retyped the globals `bss.c` defined as byte arrays although they are structs, and
  declares each with its type's header: `drally_structs_free.h` (`palette_active`/`_original`,
  `track_3d_objects`, `track_textures`, `spectators`, `track_palette`/`race_palette` (`pal256_t`),
  the transition palettes, `dialog_anim_particles`, `chatbox`, `car_spin_sprites`,
  `career_buf_1`, the trig tables, `const cardata_t car_data_table[6]`, `kb_control`),
  `drally_structs_fixed.h` (`hall_of_fame[10]`, `race_records[6][18]` = per car, per track),
  `netpage.h` (`NetPage * net_recv_page`/`net_send_page`/`net_player_recv_pages[4]`). The types
  files used to redefine each (`rgb24_t`, `pal256_t`, `rgbf_t`, `spectator_t`,
  `dialog_particle_t`, `img96x64_t`, `font16x16_t`, `chatbox_t`) live in `drally_structs_free.h`
  now. Raw loaded asset buffers stay `__POINTER__` (`bpk_*`, `pal_copper`/`pal_bgcop`/
  `pal_carcol` -- `.PAL` files, cast to `rgb24_t *` where viewed as one). The sound player has
  its own header, **`sound_internal.h`** (its packed types `samplelib_t`, `music_t`, `sound_t`,
  `s3m_position_t`, ... and globals). Snapshots before: `src_backup_1013_pre_globals6.zip`,
  `_pre_sound.zip`. **No `.c` file declares a global variable locally any more** -- when adding
  one, declare it in `drally_globals.h` (or the header of its struct type).
- **Function prototypes** are declared once too: **`drally_functions.h`** (included by `drally.h`)
  has every function other files call, copied from its definition and grouped by the defining
  file; subsystems keep their own headers (`bpa.h`, `bpk.h`, `drmemory.h`, `watcom106.h`,
  `net_transport.h`, `race_loose_assets.h`, `multiplayer_cpu.h`, `drally_fonts.h`, `dos.h`
  (`_dos_gettime`), `drencryption.h` (the saved-game coding), `sound_internal.h` (the module
  loaders), `pcx.h` (new: the PCX header types and the screenshot helpers)). The ~1370 local
  prototypes the decompiler left in every `.c` file are gone (snapshot before:
  `src_backup_1015_pre_protos.zip`); 116 of them disagreed with the definition (mostly
  `int`/`__DWORD__`, a few `()`, one with a parameter too few), none in a way that changed what
  was passed. Only `static` functions' forward declarations stay local. When a function gets
  called from another file, put its prototype in `drally_functions.h` under its file (or in
  its subsystem's header) -- never a local prototype.
- Types: use the project's fixed-width aliases from `types.h` (`__BYTE__`, `__WORD__`,
  `__DWORD__`, `__SIGNED_DWORD__`, `__POINTER__`, `__BOOL__`, …) rather than raw
  `int`/`char`/`unsigned` in this codebase, for consistency with the rest of the source.

## Working in this repo

- The snapshot zips in `backups/` are not build inputs — don't treat them as a source of truth
  over `src/`. Keep them (the user wants them kept), even once git history exists.
- Dead code is deleted, not parked: the former `src_unused/` folder (never-ported multiplayer
  stubs with their assembly, the DOS joystick, the local multi-player race, the GFXSCALE reader,
  `dos.c`/`fpu.c`) was removed on 2026-10-22 without a backup, at the user's request.
- Build defines matter a lot for which code paths are even compiled: `DR_MULTIPLAYER` gates
  essentially all networking code, `DR_CDCHECK` gates the original disc-check routine
  (`cdcheck_data_file_validate.c`). They are CMake options (`CMakeLists.txt`), the same on both
  platforms.
- `.gitignore` already excludes build output (`build/`, the game folder `drally/`, `backups/`),
  `*.o`/`*.obj`, and — notably — real game asset files (`*.BPA*`, `*.haf`/`*.HAF`, `*.INI`,
  `*.CFG`) and generated/derived source (`*_asm.c`, `*_ok.c`, `*_32b.c`) so they're never
  accidentally committed.
