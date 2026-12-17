#!/usr/bin/env python3
"""Builds the 3D HOME Menu banner scene as a .glb for pycgfx.

Compact 3-layer transparent-background diorama built 100% from real HD intro
sprites (Data/Intro/intro.png + waves.png):
  Layer 1 (Z = -1.5): Mt. Tamaranch + cloud ring + intact pixel-art Wind Fish's Egg
  Layer 2 (Z =  0.0): Koholint shore (palms, sand, surf waves) + Link & Marin
  Layer 3 (Z = +1.5): THE LEGEND OF ZELDA — LINK'S AWAKENING logo + "DS HD" (the port's name)

usage: make_scene.py <HD Data/Intro dir> <out.glb> [preview_dark.png] [preview_light.png]
"""
import io, json, math, struct, sys
from PIL import Image

INTRO, OUT = sys.argv[1], sys.argv[2]
PREVIEW_DARK = sys.argv[3] if len(sys.argv) > 3 else None
PREVIEW_LIGHT = sys.argv[4] if len(sys.argv) > 4 else None

CAM_Z, CAM_Y, TAN = 44.786, 1.0, math.tan(math.radians(15))
ASPECT = 5 / 3

def half_h(z): return (CAM_Z - z) * TAN
def half_w(z): return half_h(z) * ASPECT

atlas = Image.open(f"{INTRO}/intro.png").convert("RGBA")
waves_im = Image.open(f"{INTRO}/waves.png").convert("RGBA")
def sub(x, y, w, h): return atlas.crop((x, y, x + w, y + h))

WHITE = (248, 248, 248, 255)
BLUE  = (104, 96, 248, 255)
DARK_OUT = (20, 24, 38, 255)
CREAM_TXT = (248, 244, 232, 255)

def pow2(n):
    p = 8
    while p < n: p *= 2
    return p

def pad(im):
    """Paste into a power-of-two canvas; returns (canvas, u1, v1) of the used area."""
    W, H = min(256, pow2(im.width)), min(256, pow2(im.height))
    if im.width > W or im.height > H:
        s = min(W / im.width, H / im.height)
        im = im.resize((int(im.width * s), int(im.height * s)), Image.NEAREST)
    c = Image.new("RGBA", (W, H), (0, 0, 0, 0))
    c.paste(im, (0, 0))
    return c, im.width / W, im.height / H

def add_outline(im, outline_col, only_near=None):
    """Add a 1 px cardinal outline around opaque pixels (optionally filtered by color)."""
    w, h = im.size
    out = Image.new("RGBA", (w + 2, h + 2), (0, 0, 0, 0))
    out.paste(im, (1, 1))
    px = out.load()
    to_paint = []
    for y in range(1, h + 1):
        for x in range(1, w + 1):
            if px[x, y][3] == 0:
                continue
            if only_near is not None and not only_near(px[x, y]):
                continue
            for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                if px[x + dx, y + dy][3] == 0:
                    to_paint.append((x + dx, y + dy))
    for x, y in to_paint:
        px[x, y] = outline_col
    return out

def recolor_dark_to_light(im, light_col=CREAM_TXT):
    """Replace near-black pixels with light_col and surround with a 1 px dark outline."""
    out = im.copy()
    px = out.load()
    for y in range(out.height):
        for x in range(out.width):
            r, g, b, a = px[x, y]
            if a > 0 and r + g + b < 80:
                px[x, y] = light_col
    return add_outline(out, DARK_OUT)

# ---------------------------------------------------------------- layer 1: Mt. Tamaranch + Egg (intact!)

def mountain_art():
    # intro_background: 255,1,160,207 — keep pixel-art Wind Fish's Egg completely untouched!
    bg = sub(255, 1, 160, 207)
    w, h = bg.size
    px = bg.load()

    # Flood-fill white sky above clouds -> transparent
    stack = [(x, 0) for x in range(w) if px[x, 0] == WHITE]
    seen = set()
    while stack:
        x, y = stack.pop()
        if (x, y) in seen or not (0 <= x < w and 0 <= y < h):
            continue
        seen.add((x, y))
        if px[x, y] != WHITE:
            continue
        px[x, y] = (0, 0, 0, 0)
        stack += [(x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)]

    # Flood-fill outer blue sky (left/right edges outside cloud ring) -> transparent;
    # the enclosed sky inside the cloud ring behind the Egg stays intact.
    stack = [(0, y) for y in range(h)] + [(w - 1, y) for y in range(h)]
    seen.clear()
    while stack:
        x, y = stack.pop()
        if (x, y) in seen or not (0 <= x < w and 0 <= y < h):
            continue
        seen.add((x, y))
        if px[x, y] != BLUE:
            continue
        px[x, y] = (0, 0, 0, 0)
        stack += [(x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)]

    # Crop tightly around the peak + slopes (y=48..154), tapering cleanly inward at the bottom
    # so the mountain rests neatly behind the 160 px shore without sticking out.
    bg = bg.crop((0, 48, w, 154))
    w, h = bg.size
    px = bg.load()
    for y in range(h):
        for x in range(w):
            # Taper outer 14 px smoothly on the lower half
            if y > 68:
                cut = (y - 68) * 14 // (h - 68)
                if x < cut or x >= w - cut:
                    px[x, y] = (0, 0, 0, 0)

    # Crisp 1 px dark outline around outer cloud pixels & slopes so it pops on light & dark themes.
    bg = add_outline(bg, DARK_OUT, only_near=lambda c: c == WHITE or (c[0] < 32 and c[1] < 60 and c[2] < 80))
    return bg.crop(bg.getbbox())

# ---------------------------------------------------------------- layer 2: Koholint shore + Link & Marin

def shore_art():
    # waves.png: palms/trees + sand at y=324..376, surf foam waves at y=294..304
    palms = waves_im.crop((0, 324, 32, 374))   # 32x50
    surf  = waves_im.crop((0, 294, 32, 305))   # 32x11 (compact surf strip)

    tiles = 5
    W = tiles * 32   # 160 px wide, aligned with Mt. Tamaranch
    H = 59
    out = Image.new("RGBA", (W, H), (0, 0, 0, 0))
    for i in range(tiles):
        out.paste(palms, (i * 32, 0), palms)
        out.paste(surf, (i * 32, 46), surf)

    # Soft rounded island ends (keep palm silhouettes clean at the top, curve bottom waterline).
    px = out.load()
    for y in range(H):
        for x in range(W):
            # Bottom waterline arch at ends
            if y >= 48:
                dx = max(0, 12 - x, x - (W - 13))
                if dx > 0 and y >= H - (dx * dx) // 18 - 1:
                    px[x, y] = (0, 0, 0, 0)
            # Round outer edge of sand/trees gently
            if x < 4 or x >= W - 4:
                edge_d = 4 - x if x < 4 else x - (W - 5)
                if y < edge_d * 2 or y >= H - edge_d * 2:
                    px[x, y] = (0, 0, 0, 0)

    # Genuine Link & Marin sprites standing on the golden sand
    link = sub(5, 97, 15, 16)
    marin = sub(5, 120, 16, 15)
    out.alpha_composite(link, (64, 29))
    out.alpha_composite(marin, (82, 30))

    out = add_outline(out, DARK_OUT)
    return out.crop(out.getbbox())

# ---------------------------------------------------------------- layer 3: ZELDA Link's Awakening DS HD logo

# The port is named "Link's Awakening DS HD": the gold X of the HD's "DX" badge
# (x 14-29, y 0-17 of the 44x38 sprite) is replaced by this S, drawn in the same
# style (a = black outline, b = gold, c = shade). The HD box below starts at y 19.
S_GLYPH = """
....aaaaaaaaa...
...abbbbbbbbbaa.
..abbbbaaaacbbba
.abbba.....acbba
.abbba......abba
.abbbba......aa.
..abbbbbaa......
...acbbbbbaaa...
....aacbbbbbbaa.
......aaacbbbbba
.........acbbbba
.aa........abbba
abba.......abbba
abbca.....acbbba
abbbcaaaaacbbba.
.abbbbbbbbbbbba.
..aabbbbbbbbaa..
....aaaaaaaa....
""".split()

def dx_to_ds(dx):
    pal = {}
    for y in range(18):
        for x in range(14, 30):
            p = dx.getpixel((x, y))
            if p[3]:
                k = "a" if p[:3] == (0, 0, 0) else ("b" if sum(p[:3]) > 450 else "c")
                pal.setdefault(k, p)
    out = dx.copy()
    out.paste((0, 0, 0, 0), (14, 0, 30, 18))
    for y, row in enumerate(S_GLYPH):
        for x, ch in enumerate(row):
            if ch != ".":
                out.putpixel((14 + x, y), pal[ch])
    return out

def logo_art():
    zelda = sub(1, 1, 126, 56)
    text = sub(128, 1, 126, 56)
    dx = dx_to_ds(sub(682, 282, 44, 38))

    rows = [y for y in range(text.height) if any(text.getpixel((x, y))[3] for x in range(text.width))]
    split = next(y for a, y in zip(rows, rows[1:]) if y - a > 3)
    top = text.crop((0, rows[0], 126, split)); top = top.crop(top.getbbox())
    bot = text.crop((0, split, 126, rows[-1] + 1)); bot = bot.crop(bot.getbbox())

    # Convert black title text to crisp cream with 1 px dark outline so it reads cleanly
    # on BOTH dark and light HOME Menu themes.
    top_l = recolor_dark_to_light(top)
    bot_l = recolor_dark_to_light(bot)
    # Keep DX and HD in their original gold/white + black outline; only make the tiny TM
    # glyph legible on dark themes.
    dx_l = dx.copy()
    tm = recolor_dark_to_light(dx.crop((30, 0, dx.width, 14)))
    dx_l.paste((0, 0, 0, 0), (30, 0, dx.width, 14))
    dx_o = Image.new("RGBA", (dx.width + 2, dx.height + 2), (0, 0, 0, 0))
    dx_o.paste(dx_l, (1, 1))
    dx_o.alpha_composite(tm, (30, 0))

    W = max(zelda.width, top_l.width, bot_l.width) + 4
    H = top_l.height + 2 + zelda.height + 2 + bot_l.height
    out = Image.new("RGBA", (W + dx_o.width, max(H, 64)), (0, 0, 0, 0))
    y = 0
    out.paste(top_l, ((W - top_l.width) // 2, y), top_l); y += top_l.height + 2
    out.paste(zelda, ((W - zelda.width) // 2, y), zelda); y += zelda.height + 2
    out.paste(bot_l, ((W - bot_l.width) // 2, y), bot_l)
    out.paste(dx_o, (W - 4, H - dx_o.height - 2), dx_o)
    return out.crop(out.getbbox())

# ---------------------------------------------------------------- glTF builder

class Glb:
    def __init__(s):
        s.bin = bytearray(); s.j = {"asset": {"version": "2.0"}, "scene": 0, "scenes": [{"nodes": []}],
                                    "nodes": [], "meshes": [], "materials": [], "textures": [], "images": [],
                                    "samplers": [{"magFilter": 9728, "minFilter": 9728, "wrapS": 33071, "wrapT": 33071}],
                                    "accessors": [], "bufferViews": [], "buffers": [], "animations": []}
    def view(s, data, target=None):
        while len(s.bin) % 4: s.bin.append(0)
        bv = {"buffer": 0, "byteOffset": len(s.bin), "byteLength": len(data)}
        if target: bv["target"] = target
        s.bin += data; s.j["bufferViews"].append(bv); return len(s.j["bufferViews"]) - 1
    def acc(s, vals, typ, comp=5126, target=34962):
        n = {"SCALAR": 1, "VEC2": 2, "VEC3": 3, "VEC4": 4}[typ]
        flat = [v for t in vals for v in (t if n > 1 else (t,))]
        fmt = {5126: "f", 5123: "H"}[comp]
        a = {"bufferView": s.view(struct.pack(f"<{len(flat)}{fmt}", *flat), target),
             "componentType": comp, "count": len(vals), "type": typ}
        if typ == "VEC3" or (typ == "SCALAR" and comp == 5126):
            cols = list(zip(*vals)) if n > 1 else [vals]
            a["min"] = [min(c) for c in cols]; a["max"] = [max(c) for c in cols]
        s.j["accessors"].append(a); return len(s.j["accessors"]) - 1
    def image(s, im, name):
        b = io.BytesIO(); im.save(b, "PNG")
        s.j["images"].append({"name": name, "mimeType": "image/png", "bufferView": s.view(b.getvalue())})
        s.j["textures"].append({"source": len(s.j["images"]) - 1, "sampler": 0})
        return len(s.j["textures"]) - 1
    def material(s, name, tex, opaque=False):
        m = {"name": name, "doubleSided": False,
             "pbrMetallicRoughness": {"baseColorTexture": {"index": tex}, "metallicFactor": 0, "roughnessFactor": 1.0}}
        if not opaque:
            m["alphaMode"] = "MASK"
            m["alphaCutoff"] = 0.5
        s.j["materials"].append(m); return len(s.j["materials"]) - 1
    def mesh(s, pos, nrm, uv, idx, mat, name=None, col=None):
        cols = col if col is not None else [(1.0, 1.0, 1.0, 1.0)] * len(pos)
        attrs = {"POSITION": s.acc(pos, "VEC3"), "NORMAL": s.acc(nrm, "VEC3"), "TEXCOORD_0": s.acc(uv, "VEC2"),
                 "COLOR_0": s.acc(cols, "VEC4")}
        s.j["meshes"].append({"primitives": [{"attributes": attrs,
            "indices": s.acc(idx, "SCALAR", 5123, 34963), "material": mat}], "name": name or s.j["materials"][mat]["name"]})
        return len(s.j["meshes"]) - 1
    def node(s, name, mesh=None, t=(0, 0, 0)):
        n = {"name": name, "translation": list(t)}
        if mesh is not None: n["mesh"] = mesh
        s.j["nodes"].append(n); i = len(s.j["nodes"]) - 1
        s.j["scenes"][0]["nodes"].append(i)
        return i
    def save(s, path):
        while len(s.bin) % 4: s.bin.append(0)
        s.j["buffers"] = [{"byteLength": len(s.bin)}]
        for k in [k for k, v in s.j.items() if v == []]: del s.j[k]
        js = json.dumps(s.j).encode()
        while len(js) % 4: js += b" "
        body = struct.pack("<II", len(js), 0x4E4F534A) + js + struct.pack("<II", len(s.bin), 0x004E4942) + bytes(s.bin)
        open(path, "wb").write(struct.pack("<III", 0x46546C67, 2, 12 + len(body)) + body)

g = Glb()
previews = []

RIM_TEX = g.image(Image.new("RGBA", (8, 8), (255, 255, 255, 255)), "rim")
RIM_MAT = g.material("rim", RIM_TEX, opaque=True)
RIM_MAX_DIM = 56

def sprite_mat(name, im):
    tex_im, u1, v1 = pad(im)
    return g.material(name, g.image(tex_im, name)), u1, v1

def build_rim(im, cx, cy, hw, hh, z0, z1, flip_x):
    """Build merged solid silhouette walls between z0 and z1 with baked directional shading."""
    scale = min(1.0, RIM_MAX_DIM / max(im.width, im.height))
    rw = max(1, round(im.width * scale))
    rh = max(1, round(im.height * scale))
    rim_im = im.resize((rw, rh), Image.NEAREST)
    if flip_x:
        rim_im = rim_im.transpose(Image.FLIP_LEFT_RIGHT)
    px = rim_im.load()
    sol = [[px[x, y][3] >= 128 for x in range(rw)] for y in range(rh)]

    def wx(gx): return cx - hw + (2.0 * hw * gx) / rw
    def wy(gy): return cy + hh - (2.0 * hh * gy) / rh
    def shade(c, k):
        # Quantize slightly to merge runs cleanly while keeping palette hues crisp
        r = ((c[0] >> 4) << 4) / 255.0 * k
        g_ = ((c[1] >> 4) << 4) / 255.0 * k
        b = ((c[2] >> 4) << 4) / 255.0 * k
        return (round(r, 3), round(g_, 3), round(b, 3), 1.0)

    pos, nrm, uv, col, idx = [], [], [], [], []
    def add_quad(p0, p1, p2, p3, n, c):
        base = len(pos)
        pos.extend((p0, p1, p2, p3))
        nrm.extend((n, n, n, n))
        uv.extend(((0.5, 0.5), (0.5, 0.5), (0.5, 0.5), (0.5, 0.5)))
        col.extend((c, c, c, c))
        idx.extend((base, base + 1, base + 2, base, base + 2, base + 3))

    # Horizontal boundary runs (top y=gy, bottom y=gy+1)
    for y in range(rh):
        for dy, ny, fy, k in ((-1, 1.0, y, 0.78), (1, -1.0, y + 1, 0.42)):
            wy_val = wy(fy)
            x = 0
            while x < rw:
                edge = sol[y][x] and (y + dy < 0 or y + dy >= rh or not sol[y + dy][x])
                if not edge:
                    x += 1
                    continue
                c = shade(px[x, y], k)
                x0 = x
                x += 1
                while x < rw:
                    e2 = sol[y][x] and (y + dy < 0 or y + dy >= rh or not sol[y + dy][x])
                    if not e2 or shade(px[x, y], k) != c:
                        break
                    x += 1
                xl, xr = wx(x0), wx(x)
                add_quad((xl, wy_val, z0), (xr, wy_val, z0), (xr, wy_val, z1), (xl, wy_val, z1), (0.0, ny, 0.0), c)

    # Vertical boundary runs (left x=gx, right x=gx+1)
    for x in range(rw):
        for dx, nx, fx, k in ((-1, -1.0, x, 0.58), (1, 1.0, x + 1, 0.58)):
            wx_val = wx(fx)
            y = 0
            while y < rh:
                edge = sol[y][x] and (x + dx < 0 or x + dx >= rw or not sol[y][x + dx])
                if not edge:
                    y += 1
                    continue
                c = shade(px[x, y], k)
                y0 = y
                y += 1
                while y < rh:
                    e2 = sol[y][x] and (x + dx < 0 or x + dx >= rw or not sol[y][x + dx])
                    if not e2 or shade(px[x, y], k) != c:
                        break
                    y += 1
                yt, yb = wy(y0), wy(y)
                add_quad((wx_val, yb, z0), (wx_val, yt, z0), (wx_val, yt, z1), (wx_val, yb, z1), (nx, 0.0, 0.0), c)

    return g.mesh(pos, nrm, uv, idx, RIM_MAT, col=col) if idx else None

def extruded_slab(name, im, mat_info, cx, cy, z_center, height, depth, flip_x=False, preview=True):
    """3D extruded 'bolacha': front face, readable back face, and solid colored rim."""
    mat, u1, v1 = mat_info
    w = height * im.width / im.height
    hw, hh = w / 2, height / 2
    z0, z1 = z_center - depth / 2, z_center + depth / 2

    uL, uR = (u1, 0.0) if flip_x else (0.0, u1)
    pos = [
        (cx - hw, cy - hh, z1), (cx + hw, cy - hh, z1), (cx + hw, cy + hh, z1), (cx - hw, cy + hh, z1),
        (cx - hw, cy - hh, z0), (cx + hw, cy - hh, z0), (cx + hw, cy + hh, z0), (cx - hw, cy + hh, z0),
    ]
    nrm = [(0, 0, 1)] * 4 + [(0, 0, -1)] * 4
    uv = [(uL, v1), (uR, v1), (uR, 0), (uL, 0)] * 2
    idx = [0, 1, 2, 0, 2, 3, 4, 6, 5, 4, 7, 6]

    face_mesh = g.mesh(pos, nrm, uv, idx, mat, name=name)
    g.node(name, face_mesh)

    rim_mesh = build_rim(im, cx, cy, hw, hh, z0, z1, flip_x)
    if rim_mesh is not None:
        g.node(f"{name}_rim", rim_mesh)

    if preview:
        previews.append((z_center, im, cx - hw, cy + hh, w, height))

# Center core (Z = 0.0, spans [-1.00, +1.00]): Mt. Tamaranch + cloud ring + intact Wind Fish's Egg
mt = mountain_art()
mt_mat = sprite_mat("mountain", mt)
extruded_slab("mountain", mt, mt_mat, 0.0, CAM_Y + 2.8, 0.0, 12.4, 2.0, flip_x=False, preview=True)

# Symmetric front & back Shore (meet solidly at Z=0, spanning [-2.35, +2.35]): palms, sand, waves, Link & Marin
sh = shore_art()
sh_mat = sprite_mat("shore", sh)
extruded_slab("shore_f", sh, sh_mat, 0.0, CAM_Y - 4.7,  1.15, 5.8, 2.4, flip_x=False, preview=True)
extruded_slab("shore_b", sh, sh_mat, 0.0, CAM_Y - 4.7, -1.15, 5.8, 2.4, flip_x=True,  preview=False)

# Symmetric front & back Logo (touches shore/mountain at ±2.30..±3.40): readable both sides
lg = logo_art()
lg_mat = sprite_mat("logo", lg)
extruded_slab("logo_f", lg, lg_mat, 0.0, CAM_Y - 0.45,  2.85, 6.2, 1.1, flip_x=False, preview=True)
extruded_slab("logo_b", lg, lg_mat, 0.0, CAM_Y - 0.45, -2.85, 6.2, 1.1, flip_x=True,  preview=False)

g.save(OUT)

def write_preview(path, bg_col):
    W, H = 400, 240
    pv = Image.new("RGBA", (W, H), bg_col)
    def proj(x, y, z):
        s = 1 / (half_h(z) * 2) * H
        return W / 2 + x * s, H / 2 - (y - CAM_Y) * s, s
    for z, im, x0, y0, w, h in sorted(previews, key=lambda p: p[0]):
        px, py, s = proj(x0, y0, z)
        pv.alpha_composite(im.resize((max(1, round(w * s)), max(1, round(h * s))), Image.NEAREST), (round(px), round(py)))
    pv.save(path)

if PREVIEW_DARK:
    write_preview(PREVIEW_DARK, (24, 28, 44, 255))
if PREVIEW_LIGHT:
    write_preview(PREVIEW_LIGHT, (236, 238, 242, 255))
print("ok", OUT)
