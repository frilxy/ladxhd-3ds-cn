#!/usr/bin/env python3
"""Create a static HOME Menu banner and silent PCM jingle, without HD assets."""
import argparse
from pathlib import Path
import struct
import wave
import zlib

WIDTH, HEIGHT = 256, 128
ROOT = Path(__file__).resolve().parents[1]


def chunk(kind, payload):
    return struct.pack('>I', len(payload)) + kind + payload + struct.pack('>I', zlib.crc32(kind + payload))


def make_banner(path):
    rows = [bytearray(WIDTH * 4) for _ in range(HEIGHT)]

    def rect(x, y, w, h, color):
        scan = bytes((*color, 255)) * w
        for row in rows[y:y+h]:
            row[x*4:(x+w)*4] = scan

    rect(0, 0, WIDTH, HEIGHT, (19, 27, 59))
    rect(4, 4, 248, 120, (193, 147, 72))
    rect(6, 6, 244, 116, (26, 43, 75))
    rect(92, 76, 72, 1, (193, 147, 72))

    glyphs = (ROOT / 'fonts/ladx-glyphs.bin').read_bytes()
    offset, count = struct.unpack_from('<II', glyphs, 24)  # 12 px Fusion Pixel
    face = {}
    for i in range(count):
        cp, advance, _, *bitmap = struct.unpack_from('<HBB12H', glyphs, offset+i*28)
        face[chr(cp)] = advance, bitmap

    def text(label, y, scale, color):
        x = (WIDTH - sum(face[ch][0] for ch in label) * scale) // 2
        for ch in label:
            w, bitmap = face[ch]
            for cy, mask in enumerate(bitmap):
                for cx in range(w):
                    if mask & (1 << cx):
                        rect(x+cx*scale, y+cy*scale, scale, scale, color)
            x += w*scale

    text('LADX HD', 25, 3, (253, 230, 176))
    text('简体中文 3DS', 86, 2, (253, 245, 223))
    pixels = b''.join(b'\0' + row for row in rows)
    path.write_bytes(b'\x89PNG\r\n\x1a\n' + chunk(b'IHDR', struct.pack('>II5B', WIDTH, HEIGHT, 8, 6, 0, 0, 0)) +
                     chunk(b'IDAT', zlib.compress(pixels, 9)) + chunk(b'IEND', b''))


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('output', type=Path)
    args = ap.parse_args()
    args.output.mkdir(parents=True, exist_ok=True)
    make_banner(args.output / 'banner-cn.png')
    with wave.open(str(args.output / 'banner-cn.wav'), 'wb') as wav:
        wav.setparams((1, 2, 32728, 0, 'NONE', 'not compressed'))
        wav.writeframes(bytes(32728//4*2))


if __name__ == '__main__':
    main()
