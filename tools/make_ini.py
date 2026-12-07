#!/usr/bin/env python3
"""Writes the port's settings from Unreal Gold's stock ones.
usage: make_ini.py <disc SYSTEM dir> <game dir on the target> <out dir> [renderer]
Writes UnrealTournament.ini + Default.ini (the engine keeps the UT name) and User.ini + DefUser.ini."""
import os, sys

system, game, out = sys.argv[1:4]
renderer = sys.argv[4] if len(sys.argv) > 4 else "NVulkanDrv.NVulkanRenderDevice"


def load(name):
    """[(section, [lines])] in file order."""
    sections = [("", [])]
    with open(os.path.join(system, name), encoding="latin-1", newline="") as f:
        for line in f.read().replace("\r\n", "\n").split("\n"):
            if line.startswith("[") and line.rstrip().endswith("]"):
                sections.append((line.strip()[1:-1], []))
            else:
                sections[-1][1].append(line)
    return sections


def put(sections, name, values):
    """Sets key=value in [name], adding the section or key when missing."""
    for sec, lines in sections:
        if sec.lower() == name.lower():
            break
    else:
        lines = []
        sections.append((name, lines))
    for key, value in values.items():
        for i, line in enumerate(lines):
            if line.split("=")[0].strip().lower() == key.lower() and "=" in line:
                lines[i] = f"{key}={value}"
                break
        else:
            lines.insert(0, f"{key}={value}")


def replace(sections, name, body):
    sections[:] = [(s, l) for s, l in sections if s.lower() != name.lower()]
    sections.append((name, body + [""]))


def save(sections, *names):
    text = ""
    for sec, lines in sections:
        if sec:
            text += f"[{sec}]\n"
        text += "".join(line + "\n" for line in lines)
    for name in names:
        with open(os.path.join(out, name), "w", encoding="latin-1") as f:
            f.write(text.rstrip("\n") + "\n")
        print("wrote", os.path.join(out, name))


os.makedirs(out, exist_ok=True)

ini = load("Default.ini")
put(ini, "Engine.Engine", {
    "GameRenderDevice": renderer, "WindowedRenderDevice": renderer, "RenderDevice": renderer,
    "AudioDevice": "Audio.GenericAudioSubsystem", "ViewportManager": "NSDLDrv.NSDLClient"})
# Absolute paths into the read-only game folder; save and cache stay relative to the writable working directory.
paths = ["System/*.u", "Maps/UPak/*.unr", "Maps/*.unr", "Textures/UPak/*.utx", "Textures/*.utx",
         "Music/UPak/*.umx", "Music/*.umx", "Sounds/*.uax", "Sounds/int/*.uax"]
for sec, lines in ini:
    if sec == "Core.System":
        keep = [l for l in lines if not l.startswith(("Paths=", "SavePath=", "CachePath="))]
        lines[:] = ["SavePath=../Save", "CachePath=../Cache"] + [f"Paths={game}/{p}" for p in paths] + keep
put(ini, "Engine.GameEngine", {"CacheSizeMegs": "4", "UseSound": "True"})
# No master servers: they are long gone.
for sec, lines in ini:
    if sec == "Engine.GameEngine":
        lines[:] = [l for l in lines if "UdpServerUplink" not in l]
replace(ini, "NSDLDrv.NSDLClient", [
    "WindowedViewportX=1920", "WindowedViewportY=1080", "WindowedColorBits=32",
    "FullscreenViewportX=1920", "FullscreenViewportY=1080", "FullscreenColorBits=32",
    "Brightness=0.500000", "MipFactor=1.000000", "SlowVideoBuffering=False", "StartupFullscreen=False",
    "CurvedSurfaces=False", "CaptureMouse=True", "LowDetailTextures=False", "ScreenFlashes=True", "NoLighting=False",
    "DeadZoneXYZ=True", "DeadZoneRUV=False", "InvertVertical=False", "ScaleXYZ=1000.0", "ScaleRUV=2000.0",
    "MinDesiredFrameRate=30.0"])
for section in ("UWindow.UWindowRootWindow", "UMenu.UMenuRootWindow"):
    put(ini, section, {"GUIScale": "2.000000", "LookAndFeelClass": "UMenu.UMenuUGLookAndFeel"})
put(ini, "Engine.PlayerPawn", {"DefaultFOV": "95.000000", "DesiredFOV": "95.000000"})
replace(ini, "Audio.GenericAudioSubsystem", [
    "UseFilter=True", "UseSurround=False", "UseStereo=True", "UseCDMusic=False", "UseDigitalMusic=True",
    "UseSpatial=False", "UseReverb=False", "Use3dHardware=False", "LowSoundQuality=False", "ReverseStereo=False",
    "Latency=40", "OutputRate=44100Hz", "Channels=32", "MusicVolume=192", "SoundVolume=224", "AmbientFactor=0.700000"])
save(ini, "UnrealTournament.ini", "Default.ini")

# The pad code (NSDLViewport, UT99_PS5_PAD) sends keys: sticks/d-pad = arrows, R2/L2 = left/right mouse,
# cross Space, circle C, square Enter, triangle and R1 Slash, L1 Q, R3 End, touch pad F1, options Escape.
# Unreal's stock bindings cover all of them but these two.
user = load("DefUser.ini")
put(user, "Engine.Input", {"RightMouse": "AltFire", "Q": "ActivateTranslator"})
save(user, "User.ini", "DefUser.ini")
