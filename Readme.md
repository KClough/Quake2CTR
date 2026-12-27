# Quake2CTR (stereo 3D for New 3DS)

This fork adds stereoscopic 3D on the top screen (3D slider) for the New 3DS, New 3DS XL and New 2DS XL. It is a work in progress.

**Download** from the [Releases page](https://github.com/KClough/Quake2CTR/releases), one of two versions of the same game: `Quake2CTR.cia` (from v0.1.1) goes on the HOME menu, install it with FBI; `Quake2CTR.3dsx` goes in `sdmc:/3ds/quake2/` and starts from the Homebrew Launcher. Neither contains game data: put your own Quake II `baseq2` folder in `sdmc:/3ds/quake2/baseq2/`. Sound needs `sdmc:/3ds/dspfirm.cdc`. Details are in [RELEASE.md](RELEASE.md).

**Build:** `git submodule update --init` (picaGL with stereo support), then `make` with devkitARM (the CI uses the `devkitpro/devkitarm:20260610` container). picaGL is built first. Add `ROMFS=<folder>` to embed game data in the .3dsx for your own use; the releases never do. `cia/build.sh` then makes `Quake2CTR.cia` (needs `makerom` from [Project_CTR](https://github.com/3DSGuy/Project_CTR)). Its banner (`cia/banner.bnr`) and icon use a model and a menu sound from Quake II, by id Software; they are not covered by the GPL.

# Original Quake2CTR README
Quake2CTR is a free, unofficial port of Quake for the Nintendo 3DS based on q2dos

## Default keybinds
- L Trigger: Jump
- R Trigger: Shoot
- Dpad Up: Use Item
- Dpad Down: Drop Item
- Dpad Left: Previous Item
- Dpad Right: Next Item
- ABXY: Camera controls
- CirclePad: Movement
- C-Button: Camera controls (N3DS only)
- T1: Next Weapon
- T2: Inventory
- T5: Crouch

## Playing the full game
The released version of Quake2CTR only includes the demo. To play the full game you must copy the baseq2 folder from the full release of the game and place it in sdmc:/3ds/quake2/

## CD Audio
To playback the soundtrack ingame, create a new folder named "music" inside sdmc:/3ds/quake2/baseq2 and place your OGG files in there.

## Thanks to
Id Software
All developers of the q2dos port.