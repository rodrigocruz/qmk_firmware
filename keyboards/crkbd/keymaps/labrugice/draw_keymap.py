#!/usr/bin/env python3
"""Render keymap.json (layers) and keymap.c (combos) into keymap.svg (and keymap.png if rsvg-convert is available).

Usage: python3 draw_keymap.py
"""
import json
import re
import shutil
import subprocess
from html import escape
from pathlib import Path

HERE = Path(__file__).resolve().parent
SRC_JSON = HERE / "keymap.json"
SRC_C = HERE / "keymap.c"
MACROS = {}  # QK_MACRO_n -> name, read from the "notes" field of keymap.json
MODS = {"LALT": "Alt", "RALT": "Alt", "LGUI": "Cmd", "RGUI": "Cmd", "LSFT": "Shift", "RSFT": "Shift", "LCTL": "Ctrl", "RCTL": "Ctrl"}

LAYER_NAMES = {
    0: "Base",
    1: "Navigation",
    2: "Numbers",
    3: "Symbols",
    4: "Code",
    5: "Media",
    6: "Function",
}

LABELS = {
    # custom keycodes
    "KC_MOUSE": "Mouse\n⌘⇧G", "KC_GPT": "GPT\n⌃⌘G", "W_MENU": "Menu\n⌃⌘M", "THINGS": "Things\n⌘⇧N",
    "SOURCE": "Source\n⌘⇧Spc", "ALFRED": "Alfred\n⌥Spc", "W_EURO": "€",
    "ARR_ONE": "->", "ARR_TWO": "=>", "D_DOT": "::",
    "W_CUT": "Cut", "W_COPY": "Copy", "W_PASTE": "Paste", "W_UNDO": "Undo",
    "W_LEFT": "Win ←", "W_RIGHT": "Win →", "W_CENTER": "Win Max", "W_QTRL": "Win ¼L", "W_QTRR": "Win ¼R",
    # basics
    "KC_SPC": "Space", "KC_ENT": "Enter", "KC_ESC": "Esc", "KC_TAB": "Tab", "KC_BSPC": "Bksp",
    "KC_LEFT": "←", "KC_RIGHT": "→", "KC_UP": "↑", "KC_DOWN": "↓", "KC_PGUP": "PgUp", "KC_PGDN": "PgDn",
    "KC_LALT": "Alt", "KC_LGUI": "Cmd", "KC_LSFT": "Shift", "KC_LCTL": "Ctrl",
    "KC_COMM": ",", "KC_DOT": ".", "KC_SLSH": "/", "KC_SCLN": ";", "KC_GRV": "`", "KC_PDOT": ".",
    "KC_ASTR": "*", "KC_PAST": "*", "KC_PLUS": "+", "KC_MINS": "-", "KC_AMPR": "&", "KC_LCBR": "{",
    "KC_RCBR": "}", "KC_CIRC": "^", "KC_DLR": "$", "KC_LPRN": "(", "KC_RPRN": ")", "KC_EQL": "=",
    "KC_PIPE": "|", "KC_PERC": "%", "KC_HASH": "#", "KC_LBRC": "[", "KC_RBRC": "]", "KC_UNDS": "_",
    "KC_TILD": "~", "KC_COLN": ":", "KC_DQUO": "\"", "KC_QUOT": "'", "KC_BSLS": "\\",
    "KC_MPLY": "Play", "KC_MPRV": "Prev", "KC_MNXT": "Next", "KC_VOLU": "Vol+", "KC_VOLD": "Vol-",
    "KC_MUTE": "Mute", "QK_BOOT": "Boot", "US_CCED": "ç",
}

LAYER_COLORS = {1: "#3b82f6", 2: "#10b981", 3: "#f59e0b", 4: "#8b5cf6", 5: "#ef4444", 6: "#06b6d4"}


def label(kc):
    """Return (tap, hold, kind) for a keycode string."""
    kc = kc.strip()
    if kc in ("XXXXXXX", "KC_NO"):
        return "", "", "none"
    if kc in ("_______", "KC_TRNS"):
        return "▽", "", "trans"
    if kc in MACROS:
        kc = MACROS[kc]
    m = re.fullmatch(r"(\w+)_T\((\w+)\)", kc)
    if m and m.group(1) in MODS:
        return label(m.group(2))[0], MODS[m.group(1)], "hrm"
    m = re.fullmatch(r"MO\((\d+)\)", kc)
    if m:
        n = int(m.group(1))
        return LAYER_NAMES.get(n, f"L{n}"), "hold", f"layer{n}"
    m = re.fullmatch(r"LT\((\d+),\s*(\w+)\)", kc)
    if m:
        n = int(m.group(1))
        return label(m.group(2))[0], LAYER_NAMES.get(n, f"L{n}"), f"layer{n}"
    if kc in LABELS:
        return LABELS[kc], "", "key"
    m = re.fullmatch(r"KC_(F\d+|[A-Z0-9])", kc)
    if m:
        return m.group(1), "", "key"
    return kc.replace("KC_", ""), "", "key"


def parse_layers(keymap):
    MACROS.update({f"QK_MACRO_{n}": name for n, name in re.findall(r"(\d+)=(\w+)", keymap.get("notes", ""))})
    layers = dict(enumerate(keymap["layers"]))
    assert all(len(keys) == 42 for keys in layers.values())
    return layers


def parse_combos(text):
    arrays = {n: [label(k)[0] for k in ks.split(",") if "COMBO_END" not in k]
              for n, ks in re.findall(r"(\w+)\[\]\s*=\s*\{([^}]*)\}", text)}
    out = []
    for arr, kc in re.findall(r"COMBO\((\w+),\s*(\w+)\)", text):
        if arr in arrays:
            out.append((" + ".join(a.strip() for a in arrays[arr]), label(kc)[0]))
    return out


# ---- geometry ----
U, GAP = 64, 6           # key size, gap
STAGGER = [0.35, 0.15, 0, 0.12, 0.22, 0.25]  # per-column vertical offset (in U), outer→inner
HALF_GAP = 70
PAD = 28
TITLE_H = 34


def key_positions():
    """Return list of 42 (x, y, rot, cx, cy) in keymap order."""
    pos = []
    right_x0 = 6 * (U + GAP) + HALF_GAP
    rows = []
    for r in range(3):
        left = [(c * (U + GAP), (r + STAGGER[c]) * (U + GAP)) for c in range(6)]
        right = [(right_x0 + c * (U + GAP), (r + STAGGER[5 - c]) * (U + GAP)) for c in range(6)]
        rows.append(left + right)
    for row in rows:
        pos.extend((x, y, 0) for x, y in row)
    ty = 3.35 * (U + GAP)
    # thumbs: left 3 then right 3, slight fan
    for i, (dx, rot) in enumerate([(3.0, -8), (4.0, 0), (5.05, 10)]):
        pos.append((dx * (U + GAP), ty + (0.15 if i == 2 else 0) * U, rot))
    for i, (dx, rot) in enumerate([(0, -10), (1.05, 0), (2.05, 8)]):
        pos.append((right_x0 + dx * (U + GAP) - 0.05 * U, ty + (0.15 if i == 0 else 0) * U, rot))
    return pos


BOARD_W = 12 * (U + GAP) + HALF_GAP - GAP
BOARD_H = 3.35 * (U + GAP) + U * 1.2


def render_key(x, y, rot, tap, hold, kind):
    cx, cy = x + U / 2, y + U / 2
    fill, stroke, fg = "#ffffff", "#cbd5e1", "#0f172a"
    if kind == "none":
        fill, stroke = "#f1f5f9", "#e2e8f0"
    elif kind == "trans":
        fill, fg = "#f8fafc", "#94a3b8"
    elif kind == "hrm":
        fill = "#fefce8"
        stroke = "#eab308"
    elif kind.startswith("layer"):
        n = int(kind[5:])
        stroke = LAYER_COLORS.get(n, "#64748b")
        fill = stroke + "22"
    parts = [f'<g transform="rotate({rot} {cx} {cy})">',
             f'<rect x="{x}" y="{y}" width="{U}" height="{U}" rx="9" fill="{fill}" stroke="{stroke}" stroke-width="1.6"/>']
    lines = tap.split("\n")
    main = lines[0]
    size = 20 if len(main) <= 2 else 15 if len(main) <= 4 else 12 if len(main) <= 8 else 10
    sub = lines[1] if len(lines) > 1 else ""
    ty = cy + size * 0.35 - (6 if sub or hold else 0)
    parts.append(f'<text x="{cx}" y="{ty}" font-size="{size}" font-weight="600" fill="{fg}" text-anchor="middle">{escape(main)}</text>')
    if sub:
        parts.append(f'<text x="{cx}" y="{cy + 18}" font-size="10" fill="#64748b" text-anchor="middle">{escape(sub)}</text>')
    if hold:
        col = LAYER_COLORS.get(int(kind[5:]), "#64748b") if kind.startswith("layer") else "#a16207"
        parts.append(f'<text x="{cx}" y="{y + U - 8}" font-size="10" font-weight="600" fill="{col}" text-anchor="middle">{escape(hold)}</text>')
    parts.append("</g>")
    return "".join(parts)


def main():
    layers = parse_layers(json.loads(SRC_JSON.read_text()))
    combos = parse_combos(SRC_C.read_text())
    pos = key_positions()

    cols = 2
    cell_w = BOARD_W + 2 * PAD
    cell_h = BOARD_H + TITLE_H + 2 * PAD
    n_cells = len(layers) + 1  # + legend/combos panel
    rows = (n_cells + cols - 1) // cols
    W, H = cols * cell_w, rows * cell_h + 60

    out = [f'<svg xmlns="http://www.w3.org/2000/svg" width="{W}" height="{H}" viewBox="0 0 {W} {H}" '
           'font-family="-apple-system, Helvetica Neue, Helvetica, Arial, sans-serif">',
           f'<rect width="{W}" height="{H}" fill="#ffffff"/>',
           f'<text x="{PAD}" y="42" font-size="26" font-weight="700" fill="#0f172a">crkbd · labrugice</text>']

    for i, (n, keys) in enumerate(sorted(layers.items())):
        ox = (i % cols) * cell_w + PAD
        oy = (i // cols) * cell_h + PAD + 60
        color = LAYER_COLORS.get(n, "#0f172a")
        out.append(f'<text x="{ox}" y="{oy + 20}" font-size="18" font-weight="700" fill="{color}">'
                   f'{n} · {escape(LAYER_NAMES.get(n, ""))}</text>')
        for (x, y, rot), kc in zip(pos, keys):
            tap, hold, kind = label(kc)
            out.append(render_key(ox + x, oy + TITLE_H + y, rot, tap, hold, kind))

    # legend + combos panel
    i = len(layers)
    ox = (i % cols) * cell_w + PAD
    oy = (i // cols) * cell_h + PAD + 60
    out.append(f'<text x="{ox}" y="{oy + 20}" font-size="18" font-weight="700" fill="#0f172a">Combos</text>')
    y = oy + 56
    for keys, result in combos:
        out.append(f'<text x="{ox}" y="{y}" font-size="15" fill="#0f172a"><tspan font-weight="600">{escape(keys)}</tspan>'
                   f'  →  {escape(result)}</text>')
        y += 26
    y += 24
    out.append(f'<text x="{ox}" y="{y}" font-size="18" font-weight="700" fill="#0f172a">Legend</text>')
    y += 22
    legend = [("#fefce8", "#eab308", "Home-row mod: tap = letter, hold = modifier"),
              ("#3b82f622", "#3b82f6", "Layer key: tap = key, hold = layer (colour = layer)"),
              ("#f8fafc", "#cbd5e1", "▽ Transparent (held layer key)"),
              ("#f1f5f9", "#e2e8f0", "Unused")]
    for fill, stroke, txt in legend:
        out.append(f'<rect x="{ox}" y="{y}" width="22" height="22" rx="5" fill="{fill}" stroke="{stroke}" stroke-width="1.6"/>'
                   f'<text x="{ox + 32}" y="{y + 16}" font-size="14" fill="#334155">{escape(txt)}</text>')
        y += 30
    y += 10
    for note in ["Layer 5 = hold Space (Nav) + right Numbers key",
                 "Both Shifts → Caps Word · Tapping term 175 ms"]:
        out.append(f'<text x="{ox}" y="{y}" font-size="14" fill="#334155">{escape(note)}</text>')
        y += 22

    out.append("</svg>")
    svg_path = HERE / "keymap.svg"
    svg_path.write_text("\n".join(out))
    print("wrote", svg_path)
    if shutil.which("rsvg-convert"):
        png = HERE / "keymap.png"
        subprocess.run(["rsvg-convert", "-z", "1.5", "-o", str(png), str(svg_path)], check=True)
        print("wrote", png)


if __name__ == "__main__":
    main()
