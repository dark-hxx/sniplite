<div align="center">

<img src="../pics/icon.png" width="96" alt="sniplite icon">

# sniplite

**A tiny, fast screenshot and pin tool, with its core written in assembly**

[![English](https://img.shields.io/badge/English-1677e5?style=flat-square)](README.en.md) [![简体中文](https://img.shields.io/badge/%E7%AE%80%E4%BD%93%E4%B8%AD%E6%96%87-eaeef2?style=flat-square)](../README.md) [![繁體中文](https://img.shields.io/badge/%E7%B9%81%E9%AB%94%E4%B8%AD%E6%96%87-eaeef2?style=flat-square)](README.zh-TW.md) [![日本語](https://img.shields.io/badge/%E6%97%A5%E6%9C%AC%E8%AA%9E-eaeef2?style=flat-square)](README.ja.md) [![한국어](https://img.shields.io/badge/%ED%95%9C%EA%B5%AD%EC%96%B4-eaeef2?style=flat-square)](README.ko.md) [![Français](https://img.shields.io/badge/Fran%C3%A7ais-eaeef2?style=flat-square)](README.fr.md) [![Deutsch](https://img.shields.io/badge/Deutsch-eaeef2?style=flat-square)](README.de.md) [![Español](https://img.shields.io/badge/Espa%C3%B1ol-eaeef2?style=flat-square)](README.es.md)

[![version](https://img.shields.io/github/v/tag/dark-hxx/sniplite?sort=date&label=version&style=flat-square&color=1677e5)](https://github.com/dark-hxx/sniplite/releases) [![system](https://img.shields.io/badge/system-Windows%2010%20%2F%2011-3b82f6?style=flat-square)](#download) [![license](https://img.shields.io/badge/license-MIT-3b82f6?style=flat-square)](../LICENSE)

[**Download**](#download) | [Default shortcuts](#default-shortcuts) | [FAQ](#faq)

<img src="../pics/demo-edit.png" alt="Select an area and draw circles, arrows, text and numbers right on it" width="66%">
<br>
<img src="../pics/demo-select.png" alt="Before a capture, the window or control under the mouse is found for you; the magnifier shows pixels and colors" width="32.5%"> <img src="../pics/demo-pin.png" alt="Pin a screenshot or text on top of the screen; the wheel zooms" width="32.5%">
<br>
<img src="../pics/demo-ocr.png" alt="Read the text of what you select; a table keeps its columns" width="66%">
<br>
<img src="../pics/demo-long.png" alt="Scroll a page and it is stitched into one long screenshot" width="66%">

</div>

## Features

- **Fast**: press F1 and the screenshot is there, sooner than in 99% of screenshot tools
- **Light**: about 500 KB, nothing else to install; the capture and drawing core is written in assembly
- **Pins**: pin a screenshot on top of every other window, so it stays in view while you work
- **Curved arrows** let you point around code or text. Select an arrow and drag its two inner control points to shape a cubic Bézier curve. Double-click the curve to straighten it. Choose a solid or dashed stroke in the property bar. Lines and arrows share the Gradient stroke toggle. Each stroke runs from cyan through blue, magenta and coral to orange.
- **Complete**: screenshots, pins, arrows, text, mosaic, spotlight, magnifier: it is all there
- **Measure**: a screen ruler measures the distance, size and angle between two points; Shift snaps to 0°/45°/90°, Alt measures from the centre, Enter copies the readout; an edge ruler keeps ticks along the top and left edges, and a crosshair follows the mouse with a coordinate box when it stops and a pixel loupe — the two run and switch independently in the tray menu
- **Text recognition**: read the text in a capture, tables included; an optional module that runs entirely on your computer
- **Long screenshots**: scroll down to extend the capture, or scroll back up to trim the bottom
- **Record**: select an area and press Ctrl+Shift+R for MP4 (H.264) or Ctrl+Shift+G (GIF in the More menu) for GIF, with pause/resume support; the tray menu, or a hotkey you set on the Hotkeys page of Settings, starts a recording straight after you pick the area
- **Clean**: no ads, open source, no logs, no data collected
- **Multilingual**: 8 languages, following Windows unless you pick one

## Download

Get the latest installer from [Releases](https://github.com/dark-hxx/sniplite/releases/latest).

There are two portable versions too, with nothing to install: `sniplite_<version>_portable_x64.exe`, and `sniplite_<version>_portable_with_OCR_x64.exe`, which carries the text recognition module.

> [!TIP]
> The icon is at the right end of the taskbar; click the small arrow there if you do not see it. To keep it in view, search Windows Settings for "Other system tray icons" and turn sniplite on.

## Default shortcuts

| Key | What it does |
| --- | --- |
| **F1** | Capture |
| **Shift+F1** | Quick capture: the screen under the mouse straight into a file (the folder is set in Settings) |
| **F2** | Color picker: click to copy the color and keep picking; Shift switches HEX / RGB; Esc or right click closes |
| **R** (in the picker or the ruler) | Switch between the color picker and the screen ruler |
| **C** (while capturing) | Copy the color under the cursor |
| **F3** | Pin the copied image or text to the screen |
| **Shift+F3** | Hide / show all pins |
| **F4** | Capture and read the text (with the text recognition module) |
| **Shift+F4** | Capture and copy the text |
| **Enter** | Copy the capture |
| **Ctrl+S** | Save the capture |
| **Ctrl+T** | Pin the capture to the screen |
| **Middle click** | Pin the capture to the screen |
| **Ctrl+O** | Recognize the text of the selection |
| **Ctrl+Shift+O** | Privacy screenshot |
| **Ctrl+Shift+C** | Copy the text of the selection |
| **Ctrl+L** | Long screenshot: scroll the page manually to stitch |
| **Ctrl+R** | Type in the selection's position and size, or pick a preset |
| **Ctrl+Shift+G** | Record the selection as a GIF; click the stop button or press Esc to finish |
| **Ctrl+Shift+R** | Record the selection as an MP4 video; click the stop button or press Esc to finish |
| **Pause button** | Pause or resume the recording; the paused time is left out of the video |
| **Esc** | Cancel the capture |
| **Arrow keys**, **W A S D** | Move the cursor or the selection by one pixel; with Shift, by ten |
| **Wheel** | Capturing: pick a bigger or smaller window; annotating: adjust stroke/text size continuously (within bounds); on a pin: zoom |
| **Double-click** | Close a pin |

A click on the size label above a selection opens the same box: the position and size in pixels, as `sniplite capture --rect` takes them, and presets such as 1920 × 1080.

With no tool chosen, anything drawn on a capture can be dragged to another place; with the text tool, a click on a text types into it and a drag moves it.

Choose Mosaic (Ctrl+7), select **Gaussian blur** in its property bar, and drag a rectangle. Hover over a blurred region and scroll up to strengthen the blur or down to soften it. Ctrl+Z undoes the adjustment.

Rectangle and ellipse have **Outline**, **Solid fill**, and **Gradient outline** buttons at the right of the property bar. Choose a style before drawing, or select a shape to change it; color and fill changes can be undone. The **+ color swatch** opens a custom color dialog. The **eyedropper** beside it picks a color from the captured screen: click a pixel to use it for the selected annotation and the next drawing, or press Esc / right click to cancel without losing the capture.

Drag with Rectangle to draw a rectangle, or hold Shift to draw a square. Select it to resize with the outer handles. Drag the round handle inside the upper-right corner left to round the corners, or right to make them square again. In the Spotlight property bar, choose **Area highlighter**, pick a color and drag over text. You can move, resize and round the translucent highlight.

While typing a text, the arrow keys, Home, End and a click move the caret; Shift or a drag selects, and what you type replaces the selection.

Capture and copy has no key until you set one on the Hotkeys page of Settings: with it, a selection is copied as soon as the mouse lets go of it, with no tool bar in between. The color picker has no key either until you set one there; it is also in the tray menu, and `sniplite pick` opens it. A click copies the color under the cursor as #RRGGBB, Shift switches between that and R, G, B, and Esc or a right click closes it.

## FAQ

**How big is it?**

Tiny: under 1 MB.

**Why is it so fast?**

The parts that have to be fast (capture, composition, drawing and the capture overlay) are written in x86-64 assembly and the rest in C, with no C runtime. A screenshot is read straight from the graphics card and handed to Windows to compose on the GPU, which is much faster than the usual ways of capturing the screen on Windows.

**How does it compare with other tools?**

| Tool | Download | Memory when idle | Hotkey to ready |
| --- | --- | --- | --- |
| **sniplite** | 0.4 MB | 11 MB | 12 ms |
| Snipaste 2.11.3 | 19 MB | 50 MB | 121 ms |
| PixPin 3.6.6 | 66 MB | 31 MB | 142 ms |
| Greenshot 1.3.328 | 4 MB | 16 MB | 252 ms |
| Flameshot 15.0.0 | 18 MB | 6 MB | not measured |
| ShareX 22.4.0 | 139 MB | 58 MB | not measured |

<sub>This is an informal test, for reference only.</sub>

**How do I get the text out of a screenshot?**

Select an area and click the text button (Ctrl+O): the text appears in a panel beside the selection, where you can select, edit and copy it. A table keeps its columns and pastes into a spreadsheet as cells, or as Markdown if you prefer. Ctrl+Shift+C copies the text straight away. It needs the text recognition module (12 MB; PaddleOCR PP-OCRv6 models on ONNX Runtime, running entirely on your computer): install it on the OCR page of Settings, tick it in the installer, or use the portable version with OCR. Until it is installed, the text buttons are not shown. F4 and Shift+F4 start a capture that reads or copies the text right away.

Choose Privacy screenshot from the tray, or select a chat and press Ctrl+Shift+O. With the local OCR module installed, sniplite pixelates avatars, group sender names and, by default, only sensitive values such as phone numbers, @mentions and names in Chinese introductions in WeChat and QQ direct and group chats. Review the selection, undo individual masks or add more with the mosaic tool before copying, saving or pinning. HTTP(S) links alone do not trigger a mask. In Settings → Capture → Privacy screenshot, select Whole line to cover the entire matching line.

**How do I take a long screenshot?**

Select the area, press Ctrl+L, and scroll the page yourself: sniplite stitches it together as you go. A strip beside the area shows the result so far. Enter copies it and Esc cancels; you can also save it, pin it or read its text.

**How do I record the screen?**

Select the area and press Ctrl+Shift+R (or the Record button) for MP4, or Ctrl+Shift+G (GIF in the More menu) for GIF: a bar styled to match the screenshot toolbar appears with format, FPS, audio, cursor, countdown and start controls; while recording, it shows elapsed time, pause and stop buttons. Click stop or press Esc to finish, and the file is saved to the recording location, with a notice. Settings → Capture has a separate **Recording save location** (leave it empty to use the default save location); the folder is created when it is gone. Click pause (or press Ctrl+Shift+P) to pause, and the paused time is left out of the video; the mouse pointer is recorded too. Recording uses the graphics card (DXGI Desktop Duplication and Media Foundation), needs Windows 10 or 11 and covers one monitor at a time; content protected by the hardware (some players, DRM video) shows as black. The recording bar is kept out of the video.

**How do I pick a color?**

Press F2 (or run `sniplite pick`): the color picker opens over the screen with the magnifier. Click to copy the color and keep picking; Shift switches between `#RRGGBB` and `R, G, B`; Esc or a right click closes it. While capturing normally, C copies the color under the cursor too.

**How do I measure something on screen?**

Click the sniplite icon in the tray and choose **Screen ruler**, or run `sniplite ruler`. Drag from one point to the other: the readout shows width × height, the distance in pixels and the angle. Hold Shift to snap to 0°, 45° or 90°; hold Alt to measure outward from where you pressed, both ways. The arrow keys nudge the end by one pixel (ten with Shift). Enter or C copies the readout, R switches to the color picker, and Esc closes it. For a ruler that stays on screen, run `sniplite ruler --edge` (or choose **Edge ruler** in the tray menu): ticks run along the top and left of the monitor under the mouse, follow its DPI, take no focus or clicks, and stay out of screenshots. The **Crosshair** is a separate switch: it follows the mouse and hides when it leaves that monitor; when the mouse stops, a small box shows its coordinates and a pixel loupe with a grid and the center pixel marked appears below it. Both entries in the tray menu keep their own check mark, so either can be on alone. Set the crosshair and box color with `cross_color=RRGGBB` under `[sniplite]` in `sniplite.ini` (default `00D6F5`), then restart sniplite. Run `sniplite ruler --edge --hide` to close the edge ruler, `sniplite ruler --cross` / `--cross-hide` for the crosshair, or use the same entries in the tray menu.

**Where are my captures saved?**

Ctrl+S opens the save dialog in the folder you last saved to; the first time, or if that folder is gone, in the default save location if you changed it, else in `Downloads\sniplite\Screenshots`. Quick captures (Shift+F1) go straight into the default save location, which is `Downloads\sniplite\Screenshots` until you change it on the Capture page of Settings; recordings without a location of their own go to `Downloads\sniplite\Recordings`. Missing folders are created. Tick "Also save each capture as a file" there, and every capture you copy or pin goes into that folder too. Under File name format, on the same page, you pick how the files are named, from a few patterns with the date and time. Tick "Start the file name with:" below it, and each name begins with the program whose window you captured, as in `Obsidian_sniplite_2026-12-03_10-15-00.png`, or with that window's title, as you choose in the list under it.

**What if the hotkeys get in the way of a game?**

On the Hotkeys page of Settings, tick "Leave the hotkeys to full-screen apps (like games)": while a program that fills its screen is in front, sniplite lets go of its hotkeys and the keys reach that program; they come back when you switch away. Programs that do not run full screen can be added under "Leave the hotkeys to": enter file names such as `game.exe`, separate multiple programs with `|`, then click Apply. Or choose Disable hotkeys in the tray menu: every hotkey is let go until you choose it again.

**How much memory does it use?**

About 50 MB most of the time, nearly all of it held by the graphics driver, and a little more right after a capture. To use less, choose Low memory on the Capture page of Settings: about 2 MB, with slower captures.

**Can it open straight into a capture, like QQ, and quit afterwards?**

Tick "Capture on opening, quit when done" on the General page of Settings. Then opening sniplite starts a capture at once, and sniplite quits when it is done (after its pins are closed). Started with Windows, it still stays in the tray; hold Shift while opening it for Settings. `sniplite capture --once` does the same from the command line.

**What does it leave on my computer?**

It needs no administrator rights and does not touch the registry. Changing a setting, or saving through the save dialog (it remembers the folder), creates one settings file; delete it to get the defaults back.

**How do I change the language?**

sniplite follows the language of Windows. To use another, open Settings from the tray icon and pick it under Language.

**How do I update?**

Once a day sniplite asks GitHub whether there is a newer version. If there is, a notification appears at the bottom right, and one click updates. Only the version number is checked and nothing is uploaded; you can turn this off in Settings. The portable versions do not look for updates: get the new one from [Releases](https://github.com/dark-hxx/sniplite/releases/latest). The portable versions can still turn on **Start with Windows** on the General page of Settings: it puts a shortcut to the current EXE in the Startup folder, so turn it on again after moving the EXE.

**How do I uninstall it?**

Click "Uninstall sniplite" in the sniplite folder of the Start menu. The program, its settings and its shortcuts are removed.

**Is there a command line?**

Yes. Run `sniplite help` to see it.


## Online translation

Open Translate from the tray to type or paste text, or click Translate in a screenshot or pinned image’s OCR panel. Read the original and translation side by side and copy the result explicitly. Text translation works without the OCR module.

Settings → Translate manages the built-in free Google service and custom Chat Completions / HTTP JSON services. Enter the URL, model and authentication, then save, test and set the default. Text is sent only on submission, with no automatic provider fallback. Keys in `translate.ini` are encrypted for the current Windows user and must be entered again on another computer. Screenshot translation, the toolbar’s “文/A” and OCR’s “Translate” keep the capture open: the translated image covers the selection, and a floating card beside it switches languages and services, toggles original/translated, and copies the text, copies the image, pins or saves. Moving or resizing the selection translates it again. Background sampling and fitted text work best on plain backgrounds; if text will not fit, the text result remains available and no clipped image is exported. Select Offline (Bergamot), choose explicit source/target languages and install the required language packs. Models are optional downloads, excluded from the base installer; offline requests never fall back online.

Image translation groups OCR lines locally with line2para. The portable edition with OCR includes the model. Other editions download about 3 MB on first use with an online service. For offline use, copy the model into `ocr/` beforehand. [Model and offline setup](line2para.md)

After selecting a capture region, choose Translate selection from the toolbar’s More menu. If OCR is missing, the action opens the module installation settings.

Translate clipboard text or a screen region from the tray, with three optional shortcuts in Hotkeys (unbound by default). CLI: `sniplite translate --text "Hello" --to zh-CN --json`; also supports `--clipboard`, UTF-8 `--stdin`, `--image` (requires OCR), `--list`, and Ctrl+C cancellation. `--window` / `--capture` only launch the GUI workflow.

## Settings

The default toolbar shows Rectangle, Ellipse, Line, Arrow, Pen, Highlighter, Mosaic and Text, followed by Undo, Pin, OCR (when installed), Long screenshot, Record, More, Save, Cancel and Copy. Redo and secondary tools/actions are in More. Save stays immediately before Cancel; Copy uses the two-page icon. Turning off toolbar folding shows all enabled items, including Redo. Existing custom layouts are preserved; reset the Capture page to apply the new default visible items.

Under **Settings → Capture → Annotation toolbar**, select a tool such as Rectangle or Ellipse and move it up or down, or turn it off. Changes apply on the next capture. Moving a tool preserves its shortcut, and turning it off disables its shortcut as well.

Settings now has a sidebar with ten pages: General, Capture, Pins, Recording, Color picker, OCR, Translate, Hotkeys, Update and About. Light, dark and system themes apply to the window. Recording settings include MP4/GIF, frame rate, audio, countdown, cursor and click highlights. The tray menu shows a Pins submenu only when pins exist, and pause/resume/stop actions during recording. Ruler, edge ruler and crosshair controls share the ruler submenu; Update and About are in Settings. Use `sniplite settings record` to open Recording directly; `capture`, `pin`, `picker`, `hotkeys`, `ocr`, `translate`, `update` and `about` also work.

## Build it yourself

Install [w64devkit](https://github.com/skeeto/w64devkit) (or another MinGW-w64), add its `bin` folder to PATH and run `build.bat`; the programs appear in the `build` folder. The source is in `src`: the fast parts are assembly files (`.S`), assembled by gcc with the GNU assembler, the rest is C (`.c`). No C runtime is linked, only the system libraries that come with Windows.

## Publishing a release

Push a version tag such as `v1.6.3` to trigger [the release workflow](../.github/workflows/release.yml). The tag must match `SNIPLITE_VERSION` in `src/common.h` and both the numeric and string versions in `res/sniplite.rc` and `res/setup.rc`; a mismatch stops the release.

After committing the version changes and workflow, publish the tag:

```sh
git tag v1.6.3
git push origin v1.6.3
```

GitHub Actions builds on Windows with MinGW-w64, downloads the unchanged OCR archives from the upstream `ocr-2` release, and runs `pack.bat /published-ocr`. This reuses the original ZIP bytes and checks their sizes against `src/ocr_get.c`. The workflow uploads the installer and both portable executables to a draft release, then publishes it as the latest release once all uploads succeed. A failed upload leaves a draft that can be completed by rerunning the workflow. Published releases are not overwritten. The workflow uses the built-in `GITHUB_TOKEN`; no extra secret is required. Enable GitHub Actions in the fork if it is disabled.

Application updates and download links use `dark-hxx/sniplite`. OCR downloads continue to use the upstream `MrTangLuyao/sniplite` repository's fixed `ocr-2` release, independently of application releases.

## License

[MIT](../LICENSE)

## Third-party open source

sniplite itself uses nothing but the system libraries of Windows. The optional text recognition module is the work of others, passed on unchanged with their licenses (they, or links to them, are in the module's `ocr` folder and on the [module's release page](https://github.com/MrTangLuyao/sniplite/releases/tag/ocr-2)):

- [ONNX Runtime](https://github.com/microsoft/onnxruntime) 1.26.0, Copyright (c) Microsoft Corporation, MIT License
- The [Microsoft Visual C++](https://learn.microsoft.com/cpp/windows/redistributing-visual-cpp-files) runtime 14.51.36247 that ONNX Runtime needs (`msvcp140.dll`, `msvcp140_1.dll`, `vcruntime140.dll`, `vcruntime140_1.dll`), Copyright (c) Microsoft Corporation, not open source: redistributed under Microsoft's [license terms](https://visualstudio.microsoft.com/license-terms/)
- The PP-OCRv6 models of [PaddleOCR](https://github.com/PaddlePaddle/PaddleOCR), Copyright (c) PaddlePaddle Authors, Apache License 2.0
- Their ONNX form comes from [RapidOCR](https://github.com/RapidAI/RapidOCR), Apache License 2.0
