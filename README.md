# Unreal Gold for PlayStation 5

A PS5 homebrew port of Unreal Gold, including Return to Na Pali. It is built on the
[Unreal Tournament PS5 port](https://github.com/tibelchior/UT99-PS5): the same engine
([ut99dc](https://github.com/Andiweli/UT99-Android)), Vulkan renderer, pad handling and on-screen keyboard. It plays
with the DualSense, at 2560x1440.

It needs a PS5 that already runs homebrew, your own copy of Unreal Gold (the original disc, version 226) and three
files from your own Unreal Tournament (v400).
**No game data, Epic Games source code or Sony software is included in this repository.**

## Status

Tested on one console. "Seen" means it ran there; "computer" means a 64-bit Linux build with the console's file layout.
There is no CI.

| Area | Seen on the console | Only on a computer, or not verified |
| --- | --- | --- |
| Start-up, intro and menus | Boots, plays the intro, the menus work, quits cleanly | The fix for the intro sticking after Preferences |
| Playing | New game, several level changes | The full campaign; the larger HUD; switching items with the D-pad |
| Saving | Save and load | |
| Maps | The first levels of the campaign | All 98 maps start and stay up for a few seconds; the editor-texture and expansion fixes |
| Music | Heard | Every track by ear (all 48 decode) |
| Return to Na Pali | | Not played. Its path code is a new implementation (see below) |
| Multiplayer | | Not tried |

Known limits:

- Colours can look flat compared with what you may remember from a PC. The cause is not known.
- **Show Decals** and **Detail Textures** are off by default (Preferences > Video).
- Some levels start silent or have no music track by design of the map.
- The Return to Na Pali path code (`UPak.PathNodeIterator`, used by the Predator) is new, since the original is
  compiled into the Windows `UPak.dll`. Its routes are checked; how the monster moves in play is not.
- An OldUnreal 227 install cannot be used: its scripts need OldUnreal's own engine.

## Why it also needs files from Unreal Tournament

An Unreal Engine game is two things that have to match: the **engine**, a compiled program, and **script packages**
(`.u` files) that program loads. Unreal Gold's own program is a Windows one, and no source code for its version of the
engine (226) was available to rebuild it for the PS5. What was available is the source of the engine that came a little
later, in **Unreal Tournament** (v400).

Three of the packages are part of the engine rather than the game: `Core.u`, `Engine.u` and `Fire.u`. They describe, to
the byte, objects that the program itself also defines. Tournament's program cannot work with Unreal Gold's versions of
those three, so it gets Tournament's.

Everything that makes it Unreal Gold stays Unreal Gold's: the maps, textures, sounds and music, the monsters, weapons
and rules, the expansion and the menus. Where Unreal's scripts expect something that only its own engine packages had,
the port fills the gap (see [What had to change](#how-it-is-put-together)).

The three files are Epic's, so neither this repository nor the release includes them. Take them from a **v400** Unreal
Tournament, such as the original retail CD. Later versions (436 and newer, as sold by stores) have not been tried and may
not work.

## Install

You need a PS5 that already runs homebrew: an enabler such as etaHEN, ShadowMountPlus (it shows titles in
`/data/homebrew` on the home screen) and an FTP server. Setting that up is not covered here.

1. **Get the title.** Download `UnrealGold-PS5-v1.0.0.zip` from the [latest release](../../releases/latest) and unzip
   it. It holds one folder, `PPSA99791`.
2. **Add Unreal Gold** (not included): copy the folders `System`, `Maps`, `Textures`, `Sounds` and `Music` from the
   original disc into `PPSA99791/Unreal/`. The console's file system is case-sensitive, so give the folders exactly
   these names (the disc has them in capitals). The `.exe` and `.dll` files are not needed.
3. **Add three files from Unreal Tournament** (not included): copy `Core.u`, `Engine.u` and `Fire.u` from the `System`
   folder of Unreal Tournament v400 into `PPSA99791/Unreal/System/`, **replacing** Unreal Gold's files of those names.
4. **Copy the folder to the console** over FTP, so that it becomes `/data/homebrew/PPSA99791/`:

   ```text
   /data/homebrew/PPSA99791/eboot.bin
   /data/homebrew/PPSA99791/sce_sys/...
   /data/homebrew/PPSA99791/sce_module/libc.prx
   /data/homebrew/PPSA99791/licenses/...
   /data/homebrew/PPSA99791/port/System/*.ini
   /data/homebrew/PPSA99791/Unreal/{System,Maps,Textures,Sounds,Music}
   ```
5. **Launch "Unreal Gold"** from the home screen. If the tile does not appear, let ShadowMountPlus rescan.

The first launch creates `PPSA99791/data/` (your settings, saved games and `unreal.log`; the previous run's log is
`unreal.prev.log`). To update, close the game and replace `eboot.bin`, `sce_sys/` and `licenses/`.

## Controls

| DualSense | In play | In menus |
| --- | --- | --- |
| Left stick | Move | Move the selection (cursor in windowed menus) |
| D-pad up / down | Move forward / back | Move the selection |
| D-pad left / right | Previous / next item | Change values |
| Right stick | Look | |
| Cross | Jump | Select |
| Circle | Crouch | Back |
| Square | Use the selected item | Enter |
| Triangle / R1 | Next weapon | Back (triangle) |
| R2 / L2 | Fire / alternate fire | |
| L1 | Translator | |
| R3 | Look straight ahead | |
| Touch pad click | Scores | |
| Options | Menu | Back |

## How it is put together

The engine is Unreal Tournament's, which is newer than Unreal Gold's. It runs Unreal Gold's maps and game scripts with
Tournament's `Core.u`, `Engine.u` and `Fire.u`. The engine source is Epic Games', not mine, and is **not in this
repository**. What is here:

| Path | Does |
| --- | --- |
| `ps5/engine/unreal-ps5.patch` | The changes to the engine source: those of the UT99 port and those for Unreal. A `git diff` against UT99-Android at `4aa596a` |
| `ps5/engine/NVulkanDrv/` | The Vulkan render device |
| `ps5/engine/UPak/` | The expansion's two path node classes |
| `ps5/glue/` | The title's own code: start-up and the log, frames to the display, pad and sound, on-screen keyboard |
| `ps5/patches/sdl2/` | The changes that make SDL2 2.28.5 build for the console |
| `tools/`, `docker/` | The ini generator, release packing, the build steps and image |
| `art/` | The home-screen art (see Licences) |

What had to change for Unreal:

- script members Unreal 226 expects and UT's `Engine.u` lacks (`Weapon.bTossedOut`, `PlayerPawn.NetSpeed`,
  `Console.TimeDemo`, the `TimeDemo` class) are redirected or read as empty;
- the old map format's helper classes no longer lose their object header with modern compilers;
- the map point limit is 65536 (was 30000);
- Unreal's menu map paths (`..\maps\Name.unr`) are reduced to the file name;
- saving no longer crashes on 64-bit (the file's unique ID overran its 16 bytes), and loading no longer fails on the
  `/` in the save's path;
- `IceTexture` has the layout its script expects with every compiler;
- with Unreal's keyboard-style menu open, cross selects and circle goes back;
- the Video page shows the colour depth (32 bit) instead of an empty field;
- `GameInfo.SetGameSpeed` no longer starts a repeating timer (Tournament's does, Unreal's does not), so opening
  Preferences no longer leaves the intro flyby stuck at its start;
- a new `UPak` module provides the expansion's path node iterators;
- maps that use an editor texture load (`Editor.u`'s references to editor-only classes are left unresolved);
- the HUD and on-screen messages are enlarged by a whole number picked from the screen height (3x at 1440p,
  2x at 1080p). To change it, add to `data/System/UnrealTournament.ini`: `[Unreal.HUD]` then `Scale=2`.

## Building

Not reproducible from this repository alone: the engine source has to come from elsewhere (see
[`LICENSING.md`](LICENSING.md)). With it:

1. Check out [UT99-Android](https://github.com/Andiweli/UT99-Android) at `4aa596a`, with the ut99dc source in its
   `third_party/ut99dc` and SDL2 2.28.5 in `third_party/SDL2`, as that project describes. Use a checkout of its own,
   not one already patched for the UT99 port.
2. In that checkout run `git apply /path/to/ps5/engine/unreal-ps5.patch`, then copy `ps5/engine/NVulkanDrv/` and
   `ps5/engine/UPak/` into `third_party/ut99dc/Source/`.
3. For music, unpack [libxmp-lite 4.7.4](https://github.com/libxmp/libxmp/releases) as
   `third_party/ut99dc/Thirdparty/libxmp-lite/` (`libxmp-lite-4.7.4.tar.gz`, SHA-256
   `d4b6108b6e8c7ecc106403bc4bab28fb46686867a7b5247567371ad557634c12`). Without it the build has no music.
4. Set `ENGINE_SRC_REL`, `SDL_SRC_REL`, `UNREAL_DATA_REL` and `UT_DATA_REL` in `tools/pins.env` (paths relative to the
   folder two levels above this one), then, with Docker running:

```bash
./build.sh toolchain  # once, 1 to 2 hours: PS5 SDK, RADV and the signing tool into a Docker volume
./build.sh title      # engine + SDL2 + RADV + glue linked into dist/PPSA99791 (the launcher's own link failing is expected)
./build.sh package    # your game files and the port's ini files into the title
tools/package-release.sh 1.0.0   # dist/UnrealGold-PS5-v1.0.0.zip: the title without game files
```

The PS5 stack (`PS5_Vulkan`, `PS5_Mesa`, `PS5_PayloadSDK`) is pinned in `tools/pins.env`. The `toolchain` step is the
one used by the other ports of this stack; it has not been run from this repository. `BUILD_VOLUME` selects the Docker
volume, so an existing one can be reused.

## Credits

- **Epic Games** and **Digital Extremes** made Unreal; **Legend Entertainment** made Return to Na Pali.
- **The ut99dc project** ported the Unreal Engine 1 source to SDL and Dreamcast, and **Andiweli** (UT99-Android) built
  the Android version these ports started from.
- **Mihawk** ([mihawk-99](https://github.com/mihawk-99)): PS5_Vulkan, PS5_Mesa and the PS5_PayloadSDK fork.
- **Mesa** and its RADV developers; **ps5-payload-dev** for the payload SDK; **SDL**; **libxmp** (Claudio Matsuoka,
  Hipolito Carraro Jr and others).

## Licences

See [`LICENSING.md`](LICENSING.md). Unreal, its engine, its game data and artwork belong to Epic Games.

This is an independent homebrew project, not affiliated with or endorsed by Epic Games or Sony Interactive
Entertainment. Running homebrew needs a modified console, which may void its warranty or breach the platform's terms of
service.
