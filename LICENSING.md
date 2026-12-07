# Licences

The port's own code and scripts are free for anyone to use, change and share. The author claims ownership of this work,
but does not attach a licence that restricts it.

That only covers what the author wrote. Everything below belongs to its owners and stays under their terms.

## What this repository contains

| Path | Is | Terms |
| --- | --- | --- |
| `ps5/glue/`, `tools/`, `docker/`, `build.sh`, `ps5/patches/sdl2/` | Code of this port, most of it carried over from the UT99 PS5 port; parts of the build scripts follow the other PS5 ports using the same stack | Free to use; no restrictions from the author |
| `ps5/engine/NVulkanDrv/`, `ps5/engine/UPak/`, `ps5/engine/unreal-ps5.patch` | A render device, a new implementation of two classes of the Return to Na Pali expansion, and the changes to the UT99-Android / ut99dc source. They are built against Unreal Engine 1 and the patch quotes lines of its source | The author's changes are free; the engine code around them is Epic's |
| `art/`, `ps5/title/`, the icon and pictures in a built title | Home-screen art showing Unreal's artwork | Epic's artwork; kept as the title's artwork |

## What is not here, and where it comes from

| Part | Project | Licence |
| --- | --- | --- |
| The engine (Unreal Engine 1 as in Unreal Tournament v400) | Epic Games, through the ut99dc source and UT99-Android | Epic's. The source is not part of this repository |
| The Vulkan driver | RADV from [PS5_Mesa](https://github.com/mihawk-99/PS5_Mesa), linked by [PS5_Vulkan](https://github.com/mihawk-99/PS5_Vulkan) | MIT (Mesa); the stack's tools GPL-3.0 |
| The platform layer and SDK | [PS5_PayloadSDK](https://github.com/mihawk-99/PS5_PayloadSDK) | GPL-3.0 |
| SDL2 2.28.5 | libsdl.org | zlib |
| libxmp-lite 4.7.4 (module music player) | [libxmp](https://github.com/libxmp/libxmp) | MIT; a built title carries its notice in `licenses/libxmp-lite.txt` |
| Unreal Gold's data, and `Core.u`, `Engine.u`, `Fire.u` from Unreal Tournament | Epic Games | Never part of this repository or a release; each player adds their own copy |

## The release zip

The release zip holds a built `eboot.bin` so that players do not have to build anything. It contains the compiled code
and links the GPL-3.0 platform layer, whose source is the PS5_PayloadSDK project linked above. It also holds four
settings files made from Unreal Gold's stock ones. It contains no other game files. If Epic or another rights holder
objects to it, the release is withdrawn.
