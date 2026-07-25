# Czech (CS) localization for ёRadio / yoRadio

An **additive** Czech-language add-on for the [yoRadio](https://github.com/e2002/yoradio)
ESP32 internet-radio firmware. It adds a Czech UI translation and **real Czech
diacritical glyphs** on GFX displays (á č ď é ě í ň ó ř š ť ú ů ý ž + capitals),
without touching your hardware config.

This directory is a **patch + docs** package. It does **not** modify the core
source tree by itself — you apply the patch to your working copy. The only new
file it ships that lives inside the tree is the locale header
`yoRadio/locale/displayL10n_cs.h` (also included here for reference).

> Licensed under GPLv3, same as yoRadio. Czech glyphs and mapping © the
> contributors of this add-on.

## What you get

- Czech translation of all UI strings (days, months in genitive, wind
  directions, player states, AP setup texts, weather).
- Real diacritical glyphs in the Adafruit 5×7 `glcdfont.c` at codepoints
  `0x80`–`0x9D` (30 glyphs: 15 lowercase + 15 capitals).
- A UTF-8 → font remap in `utf8Rus.cpp` (`0xC3`/`0xC4`/`0xC5` branches).
- A proper UTF-8 validator in `audiohandlers.h` `printable()` so stream
  metadata like "Rádio Česko" survives while binary garbage is dropped.

## Scope / limitations

- Works on **GFX displays** (ILI9341, ST7789, ILI9488, …). LCD (LC1602/2004)
  and Nextion use separate font paths and won't render the diacritics without
  extra work.
- Russian (Cyrillic `0xC0`–`0xFF`) is left intact but unused in a CS-only build.

## How to apply

1. From the repo root, on a clean working tree:
   ```bash
   git apply czech-l10n/czech-l10n.patch
   ```
   If it fails (upstream changed the same lines), follow the manual steps in
   [`REAPPLY.md`](REAPPLY.md).

2. Copy `yoRadio/fonts/glcdfont.c` into your installed **Adafruit_GFX_Library**
   (overwriting its `glcdfont.c`). Without this, the build uses the library's
   default font, which has no `0x80`–`0x9D` Czech glyphs.

3. In your `myoptions.h` (next to `yoRadio.ino`), enable Czech:
   ```c
   #define CS 3
   #define L10N_LANGUAGE CS
   ```
   (`CS` already falls back to `3` via `#ifndef CS #define CS 3` in the patch,
   so the `#define CS 3` line is optional — but explicit is better.)

4. Compile + flash in Arduino IDE (arduino-esp32 core ≥ 2.0.0).

## Files in this package

| File | Purpose |
|------|---------|
| `README.md` | this file |
| `czech-l10n.patch` | unified diff of the 4 modified tracked files |
| `REAPPLY.md` | manual fallback (copy-paste blocks) for when `git apply` fails |
| `displayL10n_cs.h` | reference copy of the Czech locale header (installed at `yoRadio/locale/`) |

## Re-applying after a firmware update

yoRadio updates overwrite the tracked source files. Re-apply with
`git apply czech-l10n/czech-l10n.patch` (or the manual steps in `REAPPLY.md`).
`myoptions.h` and `yoRadio/locale/displayL10n_cs.h` survive an update, so no
action is needed for those.

See [`REAPPLY.md`](REAPPLY.md) for full details.