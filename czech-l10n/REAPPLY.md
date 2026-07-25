# Czech (CS) L10n — re-apply after a firmware update

After updating yoRadio firmware (which overwrites tracked source files), Czech
display support must be re-applied. `myoptions.h` and `locale/displayL10n_cs.h`
are user/new files and survive an update — no action needed for those.

This directory contains everything needed to re-apply quickly:

- `czech-l10n.patch` — unified diff of the 4 modified tracked files (auto path)
- `REAPPLY.md` — this file (manual fallback with copy-paste blocks)

## Quick path (try first)

From the repo root, on a freshly-updated tree (Czech changes NOT yet present):

```bash
git apply czech-l10n/czech-l10n.patch
```

If it applies cleanly, skip to **Post-apply** below. If it fails (upstream
changed the same lines), do the **Manual fallback** and resolve by hand.

## Manual fallback

### 1) `yoRadio/src/displays/tools/l10n.h`

Add a `CS` define + a `CS` branch in the language selector. The file currently
has:

```c
namespace LANG{
//==================================================
#if L10N_LANGUAGE==RU
  #define L10N_PATH "../../../locale/displayL10n_ru.h"
#else
  #define L10N_PATH "../../../locale/displayL10n_en.h"
#endif
```

Change to:

```c
namespace LANG{
//==================================================
#ifndef CS
  #define CS 3
#endif
#if L10N_LANGUAGE==RU
  #define L10N_PATH "../../../locale/displayL10n_ru.h"
#elif L10N_LANGUAGE==CS
  #define L10N_PATH "../../../locale/displayL10n_cs.h"
#else
  #define L10N_PATH "../../../locale/displayL10n_en.h"
#endif
```

### 2) `yoRadio/src/core/audiohandlers.h`

Replace the whole `printable()` function with a full UTF-8 validator (accepts
mixed ASCII + diacritics like "Rádio Česko", rejects binary garbage in ICY
metadata). Find:

```c
bool printable(const char *info) {
  if(L10N_LANGUAGE!=RU) return true;
  bool p = true;
  for (int c = 0; c < strlen(info); c++)
  {
    if ((uint8_t)info[c] > 0x7e || (uint8_t)info[c] < 0x20) p = false;
  }
  if (!p) p = (uint8_t)info[0] >= 0xC2 && (uint8_t)info[1] >= 0x80 && (uint8_t)info[1] <= 0xBF;
  return p;
}
```

Replace with:

```c
bool printable(const char *info) {
  #ifndef CS
    #define CS 3
  #endif
  if(L10N_LANGUAGE!=RU && L10N_LANGUAGE!=CS) return true;
  // Validate the whole string as printable ASCII and/or well-formed UTF-8.
  // Unlike the old first-byte-only heuristic, this also accepts mixed strings
  // such as "Rádio Česko" (ASCII lead + diacritics) while still rejecting
  // binary garbage that some streams put in ICY metadata.
  size_t len = strlen(info);
  if (!len) return false;
  for (size_t c = 0; c < len; ) {
    uint8_t b = (uint8_t)info[c];
    if (b >= 0x20 && b <= 0x7e) { c++; continue; }        // printable ASCII
    int nb;                                              // expected continuation bytes
    if      (b >= 0xC2 && b <= 0xDF) nb = 1;             // 2-byte
    else if (b == 0xE0)              nb = 2;             // 3-byte (2nd >= 0xA0)
    else if (b >= 0xE1 && b <= 0xEC) nb = 2;
    else if (b == 0xED)              nb = 2;             // 3-byte (2nd <= 0x9F, no surrog)
    else if (b >= 0xEE && b <= 0xEF) nb = 2;
    else if (b == 0xF0)              nb = 3;             // 4-byte (2nd >= 0x90)
    else if (b >= 0xF1 && b <= 0xF3) nb = 3;
    else if (b == 0xF4)              nb = 3;             // 4-byte (2nd <= 0x8F)
    else return false;                                   // bare continuation / invalid lead / control
    if (c + nb >= len) return false;                     // truncated sequence
    for (int i = 1; i <= nb; i++) {
      uint8_t cb = (uint8_t)info[c + i];
      if (cb < 0x80 || cb > 0xBF) return false;
    }
    c += nb + 1;
  }
  return true;
}
```

### 3) `yoRadio/src/displays/tools/utf8Rus.cpp`

Insert three Czech branches (`0xC3`/`0xC4`/`0xC5`) into the `utf8Rus()` if-chain,
between the `0xD1` block and the final `else { // ASCII }`. Anchor — find:

```c
      }
    } else {                              // ASCII
```

(the `}` that closes the `0xD1` block, then `} else { // ASCII`).

Replace with:

```c
      }
    }
#if !defined(DSP_LCD)
    // Czech (and Slovak-compatible) diacritics -> font glyphs at 0x80-0x9D
    // (see yoRadio/fonts/glcdfont.c). Glyphs live in glcdfont.c, which only
    // applies to GFX displays, hence the !DSP_LCD guard.
    else if (c == 0xC3 && str[i+1]) {
      uint8_t n = (uint8_t)str[++i];
      switch (n) {
        case 0x81: out[outPos++] = 0x8F; break;                          // Á
        case 0x89: out[outPos++] = 0x92; break;                          // É
        case 0x8D: out[outPos++] = 0x94; break;                          // Í
        case 0x93: out[outPos++] = 0x96; break;                          // Ó
        case 0x9A: out[outPos++] = 0x9A; break;                          // Ú
        case 0x9D: out[outPos++] = 0x9C; break;                          // Ý
        case 0xA1: out[outPos++] = uppercase ? 0x8F : 0x80; break;       // á
        case 0xA9: out[outPos++] = uppercase ? 0x92 : 0x83; break;       // é
        case 0xAD: out[outPos++] = uppercase ? 0x94 : 0x85; break;       // í
        case 0xB3: out[outPos++] = uppercase ? 0x96 : 0x87; break;       // ó
        case 0xBA: out[outPos++] = uppercase ? 0x9A : 0x8B; break;       // ú
        case 0xBD: out[outPos++] = uppercase ? 0x9C : 0x8D; break;       // ý
        default: break;                                                  // non-Czech: skip
      }
    } else if (c == 0xC4 && str[i+1]) {
      uint8_t n = (uint8_t)str[++i];
      switch (n) {
        case 0x8C: out[outPos++] = 0x90; break;                          // Č
        case 0x8E: out[outPos++] = 0x91; break;                          // Ď
        case 0x9A: out[outPos++] = 0x93; break;                          // Ě
        case 0x8D: out[outPos++] = uppercase ? 0x90 : 0x81; break;       // č
        case 0x8F: out[outPos++] = uppercase ? 0x91 : 0x82; break;       // ď
        case 0x9B: out[outPos++] = uppercase ? 0x93 : 0x84; break;       // ě
        default: break;
      }
    } else if (c == 0xC5 && str[i+1]) {
      uint8_t n = (uint8_t)str[++i];
      switch (n) {
        case 0x87: out[outPos++] = 0x95; break;                          // Ň
        case 0x98: out[outPos++] = 0x97; break;                          // Ř
        case 0xA0: out[outPos++] = 0x98; break;                          // Š
        case 0xA4: out[outPos++] = 0x99; break;                          // Ť
        case 0xAE: out[outPos++] = 0x9B; break;                          // Ů
        case 0xBD: out[outPos++] = 0x9D; break;                          // Ž
        case 0x88: out[outPos++] = uppercase ? 0x95 : 0x86; break;       // ň
        case 0x99: out[outPos++] = uppercase ? 0x97 : 0x88; break;       // ř
        case 0xA1: out[outPos++] = uppercase ? 0x98 : 0x89; break;       // š
        case 0xA5: out[outPos++] = uppercase ? 0x99 : 0x8A; break;       // ť
        case 0xAF: out[outPos++] = uppercase ? 0x9B : 0x8C; break;       // ů
        case 0xBE: out[outPos++] = uppercase ? 0x9D : 0x8E; break;       // ž
        default: break;
      }
    }
#endif
    else {                              // ASCII
```

### 4) `yoRadio/fonts/glcdfont.c`

Replace the 30 glyphs at font codepoints **0x80–0x9D** (the block starting at
the 128th glyph, i.e. the line after the `0x00, 0x04, 0x04, 0x04, 0x00,` glyph
that precedes the `0xFF, 0xFF, 0xFF, 0xFF, 0xFF,` full-block) with these 30
lines (one glyph per line, 5 column-bytes each, UTF-8 char in the `//` comment):

```
0x20, 0x54, 0x54, 0xD4, 0xF8, // á
0x38, 0xC4, 0x44, 0xC4, 0x48, // č
0x38, 0xC4, 0x44, 0xC8, 0x7F, // ď
0x38, 0x54, 0x54, 0xD4, 0x98, // é
0x38, 0xD4, 0x54, 0xD4, 0x18, // ě
0x00, 0x44, 0x7D, 0xC0, 0x80, // í
0x7C, 0x88, 0x04, 0x84, 0x78, // ň
0x38, 0x44, 0x44, 0xC4, 0xB8, // ó
0x7C, 0x88, 0x04, 0x84, 0x08, // ř
0x48, 0xD4, 0x54, 0xD4, 0x24, // š
0x04, 0xBF, 0x44, 0xC0, 0x20, // ť
0x3C, 0x40, 0x40, 0xA0, 0xFC, // ú
0x3C, 0x40, 0xC0, 0x20, 0x7C, // ů
0x0C, 0x50, 0x50, 0xD0, 0xBC, // ý
0x44, 0xE4, 0x54, 0xCC, 0x44, // ž
0x7C, 0x12, 0x11, 0x92, 0xFC, // Á
0x3E, 0xC1, 0x41, 0xC1, 0x22, // Č
0x7F, 0xC1, 0x41, 0xA2, 0x1C, // Ď
0x7F, 0x49, 0x49, 0xC9, 0xC1, // É
0x7F, 0xC9, 0x49, 0xC9, 0x41, // Ě
0x00, 0x41, 0x7F, 0xC1, 0x80, // Í
0x7F, 0x84, 0x08, 0x90, 0x7F, // Ň
0x3E, 0x41, 0x41, 0xC1, 0xBE, // Ó
0x7F, 0x89, 0x19, 0xA9, 0x46, // Ř
0x46, 0xC9, 0x49, 0xC9, 0x31, // Š
0x03, 0x81, 0x7F, 0x81, 0x03, // Ť
0x3F, 0x40, 0x40, 0xC0, 0xBF, // Ú
0x3F, 0x40, 0xC0, 0x40, 0x3F, // Ů
0x07, 0x08, 0x70, 0x88, 0x87, // Ý
0x61, 0xD1, 0x49, 0xC5, 0x43, // Ž
```

To locate the block programmatically: it is glyphs index 0x80..0x9D, i.e. bytes
[640..789] of the 1280-byte `font[]` array (each glyph = 5 bytes). The font
must remain exactly 1280 bytes after the edit.

Glyph design: diacritic in row 0 (font reserves row 0 — all needed base
letters have row 0 empty), base letter rows 1–6 unchanged. Marks:
čárka `...##`, háček `.#.#.`, kroužek `..#..`.

## Post-apply (on the BUILD machine)

1. Copy `yoRadio/fonts/glcdfont.c` into the installed **Adafruit_GFX_Library**
   (overwriting its `glcdfont.c`). Without this, the build uses the library's
   default font which has no 0x80–0x9D Czech glyphs.
2. Compile + flash the sketch.

## Files that need NO action after update (they survive)

- `yoRadio/myoptions.h` — `#define CS 3` + `#define L10N_LANGUAGE CS`
- `yoRadio/locale/displayL10n_cs.h` — Czech UI strings (new file)

## Scope / limitations

- Works on **GFX displays** (ILI9341 and similar). LCD (LC1602/2004) and Nextion
  have separate font paths and won't render Czech diacritics without extra work.
- Russian is ignored in this build; Cyrillic glyphs at 0xC0–0xFF are left
  intact but unused.