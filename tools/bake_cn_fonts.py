#!/usr/bin/env python3
"""Bake embedded 1-bit glyphs from SIL OFL fonts; requires Pillow and fontTools.

No game assets are needed. See fonts/README.md for source files and licensing.
"""
import argparse
from pathlib import Path
import struct
import unicodedata

from fontTools.ttLib import TTFont
from PIL import ImageFont

ROOT = Path(__file__).resolve().parents[1]
SIZES = (8, 10, 12, 16)


def bake(path, px):
    with TTFont(path) as source:
        chars = sorted(source.getBestCmap())
    font = ImageFont.truetype(str(path), px, layout_engine=ImageFont.Layout.BASIC)
    out = bytearray()
    rowbytes = (px + 7) // 8
    for cp in chars:
        if cp > 0xffff or unicodedata.category(chr(cp)) in {'Cc', 'Cf', 'Co', 'Cs'}:
            continue
        ch = chr(cp)
        mask, (left, top) = font.getmask2(ch, mode='1', anchor='la')
        w, h = mask.size
        pixels = bytes(mask)
        # Half-width Latin and symbols keep their native advance; full-width
        # glyphs use the source size. Combining marks can have zero advance.
        advance = max(0, min(px, round(font.getlength(ch))))
        out += struct.pack('<HBB', cp, advance, 0)
        rows = [0] * px
        for y in range(max(0, -top), min(h, px - top)):
            for x in range(max(0, -left), min(w, px - left)):
                if pixels[y*w+x]:
                    rows[y+top] |= 1 << (x+left)
        for row in rows:
            out += row.to_bytes(rowbytes, 'little')
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--font-dir', required=True, type=Path)
    ap.add_argument('--check', action='store_true')
    args = ap.parse_args()
    records = []
    header = bytearray(b'CNGLYPH1')
    offset = len(header) + 8 * len(SIZES)
    for px in SIZES:
        filename = 'unifont-18.0.01.otf' if px == 16 else f'fusion-pixel-{px}px-monospaced-zh_hans.ms.bitmap.ttf'
        rows = bake(args.font_dir / filename, px)
        stride = 4 + px * ((px + 7) // 8)
        count = len(rows) // stride
        header += struct.pack('<II', offset, count)
        records.append(rows)
        offset += len(rows)
        print(f'{px}px: {count} glyphs')
    data = bytes(header) + b''.join(records)
    target = ROOT / 'fonts' / 'ladx-glyphs.bin'
    if args.check:
        if target.read_bytes() != data:
            raise SystemExit(f'{target.name}: regenerate using the documented font sources')
    else:
        target.write_bytes(data)
    print(f'{target.name}: {len(data):,} bytes')


if __name__ == '__main__':
    main()
