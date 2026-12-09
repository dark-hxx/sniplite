#!/usr/bin/env python3
"""Generate pics/icon.png and res/sniplite.ico from the CapGo Scheme 6 design.

Dev-only offline generator matching res/app-icon.svg geometry using Pillow (PIL).
Usage:
    python tools/gen_app_icon.py
"""
from __future__ import annotations

import io
import os
import struct
from pathlib import Path

from PIL import Image, ImageDraw

ROOT = Path(__file__).resolve().parent.parent
PNG_OUT = ROOT / "pics" / "icon.png"
ICO_OUT = ROOT / "res" / "sniplite.ico"

ICO_SIZES = [16, 20, 24, 32, 48, 256]
SUPERSAMPLE = 8

COLOR_BORDER = (0xE2, 0xE8, 0xF0, 0xFF)
COLOR_BG = (0xF8, 0xFA, 0xFC, 0xFF)
COLOR_CORNER = (0x0F, 0x17, 0x2A, 0xFF)
COLOR_TRIANGLE = (0x25, 0x63, 0xEB, 0xFF)


def render_master() -> Image.Image:
    """Render the canonical 256x256 vector geometry at 8x supersampling."""
    s = SUPERSAMPLE
    size = 256 * s
    img = Image.new("RGBA", (size, size), (0, 0, 0, 0))
    draw = ImageDraw.Draw(img)

    # Outer border squircle + inner light fill matching rect(10,10,236,236,rx=54,stroke=4)
    draw.rounded_rectangle([8 * s, 8 * s, 248 * s - 1, 248 * s - 1], radius=56 * s, fill=COLOR_BORDER)
    draw.rounded_rectangle([12 * s, 12 * s, 244 * s - 1, 244 * s - 1], radius=52 * s, fill=COLOR_BG)

    # Top-left viewfinder corner: M68 140 V76 C68 71.58 71.58 68 76 68 H140, stroke-width=24, square cap
    draw.rectangle([56 * s, 76 * s, 80 * s - 1, 152 * s - 1], fill=COLOR_CORNER)
    draw.rectangle([76 * s, 56 * s, 152 * s - 1, 80 * s - 1], fill=COLOR_CORNER)
    draw.rounded_rectangle([56 * s, 56 * s, 96 * s - 1, 96 * s - 1], radius=20 * s, fill=COLOR_CORNER)
    draw.rectangle([80 * s, 80 * s, 96 * s - 1, 96 * s - 1], fill=COLOR_BG)

    # Bottom-right forward triangle: M118 118 L184 152 L118 186 Z
    draw.polygon([(118 * s, 118 * s), (184 * s, 152 * s), (118 * s, 186 * s)], fill=COLOR_TRIANGLE)
    return img


def encode_bmp_dib(img: Image.Image) -> bytes:
    """Encode an RGBA image as a 32bpp bottom-up BMP DIB + 1bpp AND mask for Win32 ICO."""
    w, h = img.size
    px = img.load()

    header = struct.pack(
        "<IIIHHIIIIII",
        40,          # biSize
        w,           # biWidth
        h * 2,       # biHeight (XOR + AND)
        1,           # biPlanes
        32,          # biBitCount
        0,           # biCompression (BI_RGB)
        w * h * 4,   # biSizeImage
        0, 0, 0, 0,
    )

    xor_rows = bytearray()
    and_stride = ((w + 31) // 32) * 4
    and_rows = bytearray()

    for y in range(h - 1, -1, -1):
        and_row = bytearray(and_stride)
        for x in range(w):
            r, g, b, a = px[x, y]
            xor_rows.extend((b, g, r, a))
            if a == 0:
                and_row[x // 8] |= 1 << (7 - (x % 8))
        and_rows.extend(and_row)

    return header + bytes(xor_rows) + bytes(and_rows)


def encode_png(img: Image.Image) -> bytes:
    buf = io.BytesIO()
    img.save(buf, format="PNG", optimize=True)
    return buf.getvalue()


def write_ico(path: Path, frames: list[tuple[int, bytes]]) -> None:
    count = len(frames)
    offset = 6 + count * 16
    entries = bytearray()
    payloads = bytearray()

    for sz, data in frames:
        dim = 0 if sz >= 256 else sz
        entries.extend(struct.pack("<BBBBHHII", dim, dim, 0, 0, 1, 32, len(data), offset))
        payloads.extend(data)
        offset += len(data)

    out = struct.pack("<HHH", 0, 1, count) + bytes(entries) + bytes(payloads)
    path.write_bytes(out)


def main() -> None:
    master = render_master()
    frames: list[tuple[int, bytes]] = []
    icon_256: Image.Image | None = None

    for sz in ICO_SIZES:
        resized = master.resize((sz, sz), Image.Resampling.LANCZOS)
        if sz == 256:
            icon_256 = resized
            frames.append((sz, encode_png(resized)))
        else:
            frames.append((sz, encode_bmp_dib(resized)))

    assert icon_256 is not None
    os.makedirs(PNG_OUT.parent, exist_ok=True)
    os.makedirs(ICO_OUT.parent, exist_ok=True)
    icon_256.save(PNG_OUT, format="PNG", optimize=True)
    write_ico(ICO_OUT, frames)
    print(f"Wrote {PNG_OUT} and {ICO_OUT} ({len(frames)} ICO entries)")


if __name__ == "__main__":
    main()
