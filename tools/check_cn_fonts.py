#!/usr/bin/env python3
"""Verify shipped font records and, optionally, user-local Chinese text coverage."""
import argparse
from pathlib import Path
import struct
import unicodedata

ROOT = Path(__file__).resolve().parents[1]
SIZES = (8, 10, 12, 16)


def read_faces(data):
    assert data[:8] == b'CNGLYPH1', 'font header'
    faces = {}
    expected = 40
    for i, px in enumerate(SIZES):
        offset, count = struct.unpack_from('<II', data, 8 + 8*i)
        stride = 4 + px*((px+7)//8)
        end = offset + count*stride
        assert offset == expected and end <= len(data), f'{px}px record bounds'
        face = {}
        prior = -1
        for pos in range(offset, end, stride):
            cp, width, reserved = struct.unpack_from('<HBB', data, pos)
            assert prior < cp and width <= px and reserved == 0, f'{px}px U+{cp:04X}'
            face[cp] = width, data[pos+4:pos+stride]
            prior = cp
        assert face[ord('A')][0] == px//2 and face[ord('汉')][0] == px
        for ch in 'A?汉字。':
            assert any(face[ord(ch)][1]), f'{px}px empty glyph {ch}'
        faces[px] = face
        expected = end
    assert expected == len(data), 'font trailing data'
    return faces


def required_chars(paths):
    return {ord(ch) for path in paths for ch in path.read_text(encoding='utf-8-sig')
            if unicodedata.category(ch) not in {'Cc', 'Cf', 'Co', 'Cs'}}


def check_coverage(faces, chars, px):
    missing = chars - (faces[px].keys() | faces[16].keys())
    assert not missing, f'{px}px missing: {" ".join(f"U+{cp:04X}" for cp in sorted(missing))}'


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--languages', type=Path, help='optional local HD Data/Languages')
    args = parser.parse_args()
    faces = read_faces((ROOT/'fonts/ladx-glyphs.bin').read_bytes())
    ui = required_chars(ROOT/'runtime'/name for name in
                        ('dual_screen.cpp', 'layout_a.inc', 'player_select.inc', 'settings_v9.inc'))
    for px in SIZES[:-1]:
        check_coverage(faces, ui, px)
    if args.languages:
        paths = [args.languages/name for name in ('chn.lng', 'dialog_chn.lng', 'achieve_chn.lng')]
        check_coverage(faces, required_chars(paths), 16)
    print('Validated font records and glyph coverage: ' + ', '.join(f'{px}px ({len(faces[px])} glyphs)' for px in SIZES))


if __name__ == '__main__':
    main()
