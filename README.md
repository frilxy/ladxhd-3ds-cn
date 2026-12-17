# ladxhd-3ds-cn

本仓库是 [ladxhd-3ds](https://github.com/MBaliver/ladxhd-3ds) 的简体中文分支。下屏使用简中文案并移除了语言选项；上屏优先加载用户自备的 HD 简中语言包。下屏使用 Fusion Pixel 8／10／12 px，上屏 HD 中文对话默认使用 Fusion Pixel 12 px，可在画面设置切换为 GNU Unifont 16 px 大字，详见[字库说明](<fonts/README.md>)。

- 从本仓库的 [GitHub Actions](https://github.com/frilxy/ladxhd-3ds-cn/actions) 下载成功构建的 3DSX 工件，并使用 Homebrew Launcher 启动。
- 自备 HD 2.0.6 的 `Data` 与 `Content`，按下方步骤放到 SD 卡。中文内容依赖 `Data/Languages/chn.lng`、`dialog_chn.lng` 和 `achieve_chn.lng`；有完整简中语言包时默认使用中文，缺少时 HD 内容回退英语，下屏移植文案仍是中文。
- 通用道具、地图、菜单图标沿用基础图集，不随文本语言切换；若自备资源有完整中文标题素材则优先使用。仓库和构建工件不分发 HD 游戏资源。

## 上游说明

**Link's Awakening DS HD** is a native Nintendo 3DS port of *Link's Awakening DX HD*, the fan-made PC remake, rebuilt around two screens:
the game plays on the top screen and the touch screen holds your items, map, quest progress and menus.

**Beta 0.9.1.** Only the **New Nintendo 2DS XL** has been tested so far. See [Compatibility](#compatibility).

**[See the showcase page](https://mbaliver.github.io/ladxhd-3ds/)**

> This repository contains no game data. You need your own copy of *Link's Awakening DX HD* v2.0.6 to play.

## Screens

Every menu was redesigned for the 3DS: the bottom screen is where you act, the top screen shows the details.

| | |
|:---:|:---:|
| <img src="docs/screenshots/01-title.png" width="400" alt="Title screen"> | <img src="docs/screenshots/02-player-select.png" width="400" alt="Player Select"> |
| **Title** | **Player Select**: tap a file to play; the top screen shows the save in detail |
| <img src="docs/screenshots/03-overworld.png" width="400" alt="Overworld with the Items page"> | <img src="docs/screenshots/04-items.png" width="400" alt="Items page"> |
| **Playing**: the full top screen is the game, no HUD clutter | **Items**: drag an item onto a button to equip it |
| <img src="docs/screenshots/05-journey.png" width="400" alt="Journey page"> | <img src="docs/screenshots/06-map.png" width="400" alt="Island map"> |
| **Journey**: instruments, heart pieces, shells, keys and key items | **Map**: the island map, with zoom |
| <img src="docs/screenshots/07-dungeon-map.png" width="400" alt="Dungeon map"> | <img src="docs/screenshots/08-pause.png" width="400" alt="Pause menu"> |
| **Dungeon map**: floors, compass, chests | **Pause**: save, settings and quit |
| <img src="docs/screenshots/09-settings-video.png" width="400" alt="Video settings"> | <img src="docs/screenshots/10-settings-camera.png" width="400" alt="Camera settings"> |
| **Settings**: each option is explained on the top screen | **Camera settings** preview live over the game |

## Features

- The whole HD remake running natively on the console, with no emulation.
- Touch-screen pages for Items, Journey and Map; `SELECT` or the page buttons switch between them.
- Drag and drop to equip items, with all six item buttons (`L`, `R`, `A`, `B`, `X`, `Y`).
- Player Select with four save files, copy, and hold-to-erase with undo.
- Seven settings pages (Game, Redux, Camera, Video, Audio, Controls, Cheats), usable by touch or buttons.
- Top-screen zoom (1x, 2x, 3x, Auto) on `ZL` / `ZR`.
- The languages shipped with the HD remake, including Portuguese.
- An animated 3D banner on the HOME Menu.

## Install

You need:

- A New Nintendo 2DS XL (or New 3DS / New 3DS XL, see [Compatibility](#compatibility)) with [custom firmware](https://3ds.hacks.guide/) (Luma3DS) and FBI.
- Your own copy of **Link's Awakening DX HD v2.0.6** for PC (the folder that holds `Data` and `Content`).
- About 100 MB free on the SD card.

Steps:

1. Download `ladxhd3ds.cia` from the [latest release](../../releases/latest).
2. Build the game folder on your PC. This makes a folder named `sd` with the game data and the
   fast-loading packs the port uses.

   **Windows:** download `prepare_sd.exe` from the same release and drag your *Link's Awakening DX HD*
   folder onto it. Nothing else to install. The `sd` folder appears next to `prepare_sd.exe`.
   Windows may warn that the program is unsigned: choose *More info* > *Run anyway*.

   **Linux / macOS:**

   ```bash
   git clone https://github.com/MBaliver/ladxhd-3ds
   cd ladxhd-3ds
   ./prepare_sd.sh "/path/to/Link's Awakening DX HD v2.0.6"
   ```

   It needs `python3`, `g++`, `pkg-config` and the libpng development package
   (Debian/Ubuntu: `sudo apt install g++ pkg-config libpng-dev python3`).
3. Copy the `sd/3ds` folder to the root of your SD card, merging it with the `3ds` folder already there.
   You should end up with `sdmc:/3ds/ladxhd/Data`, `Content` and `cache`.
4. Install the CIA with FBI. Either copy `ladxhd3ds.cia` to the SD card and install it from there, or open
   FBI > *Remote Install* > *Scan QR Code* and scan this code (the console downloads the latest release over Wi-Fi):

   <img src="docs/screenshots/qr-cia.png" width="180" alt="QR code for FBI: latest ladxhd3ds.cia">
5. Start **Link's Awakening DS HD** from the HOME Menu.

Saves are stored in `sdmc:/3ds/ladxhd/save`.

<details>
<summary>Without the script (untested, slower)</summary>

The port falls back to the original files when a pack is missing, so copying the game's `Data` and `Content`
folders into `sdmc:/3ds/ladxhd/` by hand should also work. Loading is much slower that way, and this setup
has not been tested on a console.
</details>

## Compatibility

| Console | Status |
|---|---|
| New Nintendo 2DS XL | Tested, works |
| New Nintendo 3DS, New Nintendo 3DS XL | Same hardware, expected to work, not tested |
| Nintendo 3DS, 3DS XL, 2DS | Not tested. Performance was tuned for the faster "New" CPU |

If you try it on another model, please open an issue and say what happened.

## Known limitations

- This is a beta. Expect bugs, and keep a backup of `sdmc:/3ds/ladxhd/save` if your progress matters.
- A short pause can happen when the overworld loads.
- Some options of the PC version have no effect on the 3DS and were removed (UI blur, dynamic shadows,
  object lighting, the modifiers page).

## Building from source

You need [devkitPro](https://devkitpro.org/wiki/Getting_Started) with `3ds-dev` and `3ds-libpng`.

```bash
make -f Makefile.3ds -j$(nproc)        # ladxhd3ds.3dsx (Homebrew Launcher build)
make -f Makefile.3ds cia               # ladxhd3ds.cia
```

The CIA target also needs `makerom` and `bannertool` in `tools/3ds-bin/`,
[pycgfx](https://github.com/skyfloogle/pycgfx) in `ref/pycgfx`, and `HD_DATA` pointing at the game's `Data`
folder (the banner is built from it).

A Linux build for development lives in `build/` (`make -C build`, needs SDL2, libpng and libvorbis).

How the source is laid out:

| Folder | What it is |
|---|---|
| `gen/` | The game's C# code translated to C++, with hand edits for the 3DS |
| `runtime/` | A small .NET/XNA replacement on top of citro3d and ndsp, plus the bottom-screen UI |
| `transpiler/` | The C# to C++ translator that produced `gen/` |
| `tools/` | Asset pack generators, the banner builder and development scripts |

## Credits and legal

- 3DS port by MBaliver.
- *Link's Awakening DX HD* is a fan remake developed by Bighead; this port is built on that work.
- *The Legend of Zelda: Link's Awakening* is © Nintendo. This is an unofficial fan project, not affiliated
  with or endorsed by Nintendo. The game's data files are not distributed here: you must supply your own copy.

## License

This port follows the license status of the code it is built on. *Link's Awakening DX HD*
([ladxhd_updated](https://gitlab.com/bighead.0/ladxhd_updated)) has no license file; its README invites
people to fork the code and port it to other platforms, and this project is such a port. Until upstream adopts a
license, this repository has none either: the code is published for reference, building and playing, and the
same terms as upstream apply. If upstream adds a license, this port will adopt the same one.
