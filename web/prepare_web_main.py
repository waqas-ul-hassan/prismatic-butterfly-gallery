#!/usr/bin/env python3
"""Wrap the pure PF-compliant main.cpp for Emscripten/WebAssembly builds.

Leaves main.cpp completely untouched on disk while generating build_web/web_main.cpp
with emscripten_set_main_loop() and optional preloaded Noto Sans web fonts.
"""
from pathlib import Path
import sys

ROOT = Path(__file__).resolve().parent.parent
SRC = ROOT / "main.cpp"
OUT = Path(sys.argv[1]) if len(sys.argv) > 1 else ROOT / "build_web" / "web_main.cpp"

code = SRC.read_text(encoding="utf-8")

# 1. Include Emscripten header
anchor_inc = '#include "raylib.h"'
assert anchor_inc in code, "Could not find raylib.h include"
code = code.replace(anchor_inc, '#include "raylib.h"\n#include <emscripten/emscripten.h>', 1)

# 2. Check preloaded web fonts first (mounted at assets/ in Emscripten MEMFS)
old_bold = 'candidates[0] = "/usr/share/fonts/truetype/noto/NotoSans-Bold.ttf";'
new_bold = 'candidates[0] = "assets/NotoSans-Bold.ttf";'
old_reg = 'candidates[0] = "/usr/share/fonts/truetype/noto/NotoSans-Regular.ttf";'
new_reg = 'candidates[0] = "assets/NotoSans-Regular.ttf";'
assert old_bold in code and old_reg in code, "Font candidate anchors not found"
code = code.replace(old_bold, new_bold, 1).replace(old_reg, new_reg, 1)

# 3. Extract the frame loop from main() into updateDrawFrame() for Emscripten
main_marker = "int main() {"
assert main_marker in code, "main() anchor not found"
before_main, main_block = code.split(main_marker, 1)

while_marker = "    while (!WindowShouldClose()) {"
assert while_marker in main_block, "while (!WindowShouldClose()) not found"
loop_start = main_block.index(while_marker)

# Find the matching closing brace of the while loop
brace_pos = main_block.index("{", loop_start)
depth = 1
pos = brace_pos + 1
while pos < len(main_block) and depth > 0:
    if main_block[pos] == "{":
        depth += 1
    elif main_block[pos] == "}":
        depth -= 1
    pos += 1
loop_body = main_block[brace_pos + 1 : pos - 1]
after_loop = main_block[pos:]

# Strip SetTargetFPS(60); (Emscripten uses requestAnimationFrame timing)
setup_part = main_block[:loop_start].replace("    SetTargetFPS(60);\n", "")

# Promote loop-used locals to file-scope globals inside the generated web copy
globals_block = """
// --- Auto-generated Emscripten frame state (web build only) ---
Font gWebFontBold;
Font gWebFontRegular;
int gWebColorCounts[NUM_COLORS];
int gWebArtworkPixels = 0;
int gWebColorsUsed = 0;
bool gWebShowGrid = true;

Color gWebWindowBg;
Color gWebOuterFill;
Color gWebPanelFill;
Color gWebOuterBorder;
Color gWebHeaderBorder;
Color gWebCanvasBorder;
Color gWebLegendBorder;
Color gWebFooterBorder;

void webUpdateDrawFrame() {
"""

# Rewrite locals inside setup_part and loop_body to use globals
replacements = [
    ("Font fontBold =", "gWebFontBold ="),
    ("Font fontRegular =", "gWebFontRegular ="),
    ("int colorCounts[NUM_COLORS];\n", ""),
    ("countColorPixels(ARTWORK, colorCounts);", "countColorPixels(ARTWORK, gWebColorCounts);"),
    ("int artworkPixels =", "gWebArtworkPixels ="),
    ("countArtworkPixels(colorCounts)", "countArtworkPixels(gWebColorCounts)"),
    ("int colorsUsed =", "gWebColorsUsed ="),
    ("countDistinctColorsUsed(colorCounts)", "countDistinctColorsUsed(gWebColorCounts)"),
    ("bool showGrid =", "gWebShowGrid ="),
    ("Color windowBg", "gWebWindowBg"),
    ("Color outerFill", "gWebOuterFill"),
    ("Color panelFill", "gWebPanelFill"),
    ("Color outerBorder", "gWebOuterBorder"),
    ("Color headerBorder", "gWebHeaderBorder"),
    ("Color canvasBorder", "gWebCanvasBorder"),
    ("Color legendBorder", "gWebLegendBorder"),
    ("Color footerBorder", "gWebFooterBorder"),
]

for old, new in replacements:
    assert old in setup_part, f"Missing setup anchor: {old}"
    setup_part = setup_part.replace(old, new, 1)

body_replacements = [
    ("showGrid", "gWebShowGrid"),
    ("windowBg", "gWebWindowBg"),
    ("outerFill", "gWebOuterFill"),
    ("panelFill", "gWebPanelFill"),
    ("outerBorder", "gWebOuterBorder"),
    ("headerBorder", "gWebHeaderBorder"),
    ("canvasBorder", "gWebCanvasBorder"),
    ("legendBorder", "gWebLegendBorder"),
    ("footerBorder", "gWebFooterBorder"),
    ("fontBold", "gWebFontBold"),
    ("fontRegular", "gWebFontRegular"),
    ("colorCounts", "gWebColorCounts"),
    ("artworkPixels", "gWebArtworkPixels"),
    ("colorsUsed", "gWebColorsUsed"),
]
for old, new in body_replacements:
    loop_body = loop_body.replace(old, new)

after_loop = after_loop.replace("fontBold", "gWebFontBold").replace("fontRegular", "gWebFontRegular")

generated = (
    before_main
    + globals_block
    + loop_body
    + "}\n\nint main() {"
    + setup_part
    + "    emscripten_set_main_loop(webUpdateDrawFrame, 0, 1);\n"
    + after_loop
)

OUT.parent.mkdir(parents=True, exist_ok=True)
OUT.write_text(generated, encoding="utf-8")
print(f"Generated Emscripten wrapper: {OUT} ({len(generated)} bytes)")
