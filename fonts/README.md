# Embedded bitmap glyphs

`ladx-glyphs.bin` contains only rasterized open-font glyphs, not game data. It
is regenerated from the same fonts used by the `alttp_cn` project:

- [Fusion Pixel](https://github.com/TakWolf/fusion-pixel-font):
  `fusion-pixel-{8,10,12}px-monospaced-zh_hans.ms.bitmap.ttf` (TakWolf, SIL OFL 1.1).
- [GNU Unifont](https://unifoundry.com/unifont/): `unifont-18.0.01.otf` (Roman
  Czyborra, Paul Hardy, Qianqian Fang, Andrew Miller, Johnnie Weaver, David
  Corbett, Ælla Chiana Moskopp, Rebecca Bettencourt, Ho-Seok Ee, et al.; the
  embedded glyphs are distributed under the SIL OFL 1.1 option).

Supply those upstream files with Pillow and fontTools installed:

```sh
python3 tools/bake_cn_fonts.py --font-dir /path/to/fonts
```

Glyph coverage is the source fonts’ BMP character maps; a glyph missing from
Fusion Pixel uses a scaled Unifont glyph, then `?` if unavailable. Each face
has sorted, fixed-length glyph records: UTF-16 code unit, native advance,
reserved byte, and little-endian one-bit rows. The renderer uploads glyphs to
small texture pages on first use. See the license notices in this directory.
