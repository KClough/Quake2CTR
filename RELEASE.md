Quake II for the New Nintendo 3DS with stereoscopic 3D on the top screen (3D slider): a work in progress, based on [masterfeizz/Quake2CTR](https://github.com/masterfeizz/Quake2CTR). **No game data is included.**

You need a New 3DS, New 3DS XL or New 2DS XL with custom firmware and the Homebrew Launcher. The original 3DS / 3DS XL / 2DS has not been tested. For sound you also need `/3ds/dspfirm.cdc` (dumped with DSP1).

You need your own Quake II game data: the `baseq2` folder of the full game (for example from the Steam or GOG release).

There are two versions of the same game; pick one:

- `Quake2CTR.cia` puts Quake II on the HOME menu: install it with FBI
- `Quake2CTR.3dsx` starts from the Homebrew Launcher: copy it to `/3ds/quake2/`

Both need these on the SD card:

- your `baseq2` folder as `/3ds/quake2/baseq2/` (`pak0.pak`, `pak1.pak`, `pak2.pak`, `players/`, `video/`)
- optional music: OGG files named `track02.ogg` … `track11.ogg` in `/3ds/quake2/baseq2/music/` (the newer Quake II release has them in `rerelease/baseq2/music/`)

New in v0.1.1: the CIA. The game itself has not changed.

What has been tested:

- On a New 3DS: an earlier build of the 3D (the version sent upstream as a pull request) looked good. The later fixes in this one (HUD and menus in front of the gun, circle pad dead zone, screen edges in 3D) and this GitHub-built file have only been run in the Azahar emulator.
- In Azahar only: the full game with music.

The 3D depth (`r_stereo_depth`, 0–5) and how far the HUD floats in front (`r_stereo_hud`) are console variables; there is no menu option for them yet. Controls are in the [README](https://github.com/KClough/Quake2CTR/blob/n3ds/Readme.md).
