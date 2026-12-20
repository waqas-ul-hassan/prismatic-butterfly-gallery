// ============================================================================
//  Prismatic Butterfly Garden  --  24x24 Pixel Art Gallery Card
//  Programming Fundamentals (C++ & Raylib) Assignment
//
//  Student : Waqas-ul-Hassan
//  Reg No. : 260201086
//  Section : CS07A
//  Label   : PF Gallery Card #01
//
//  Controls:
//    - Move mouse over the 24x24 canvas to inspect coordinates & color info
//    - Press [G] to toggle grid borders on/off
//    - Press [ESC] or close the window to exit
// ============================================================================

#include "raylib.h"
#include <string>

using namespace std;

// ----------------------------------------------------------------------------
// 1. CONSTANTS & GALLERY METADATA
// ----------------------------------------------------------------------------
const int SCREEN_WIDTH  = 1180;
const int SCREEN_HEIGHT = 740;

const int ROWS = 24;
const int COLS = 24;
const int TOTAL_CELLS = ROWS * COLS;
const int NUM_COLORS = 12;          // ID 0 = background sky, IDs 1-11 = art colors
const int BG_COLOR_ID = 0;          // Excluded from "Artwork Pixels" count

// Editable card labels
const string ART_TITLE    = "Prismatic Butterfly Garden";
const string ART_THEME    = "Symmetry in Twilight Bloom  |  24x24 Pixel Art";
const string STUDENT_NAME = "Waqas-ul-Hassan";
const string REG_NUMBER   = "260201086";
const string SECTION_NAME = "CS07A";
const string CARD_LABEL   = "PF Gallery Card #01";

// Layout geometry for the EXACTLY FIVE bordered sections
// Section 1: Outer Frame
const int OUTER_X = 14;
const int OUTER_Y = 14;
const int OUTER_W = 1152;
const int OUTER_H = 712;

// Section 2: Header
const int HEADER_X = 28;
const int HEADER_Y = 26;
const int HEADER_W = 1124;
const int HEADER_H = 66;

// Section 3: Left Panel (24x24 Pixel Art Canvas)
const int LEFT_X = 28;
const int LEFT_Y = 104;
const int LEFT_W = 532;
const int LEFT_H = 550;

const int CELL_SIZE = 20;
const int GRID_X = LEFT_X + (LEFT_W - (COLS * CELL_SIZE)) / 2;   // 54
const int GRID_Y = LEFT_Y + 32;                                  // 136

// Section 4: Right Panel (Color Legend & Pixel Statistics)
const int RIGHT_X = 576;
const int RIGHT_Y = 104;
const int RIGHT_W = 576;
const int RIGHT_H = 550;

// Section 5: Footer
const int FOOTER_X = 28;
const int FOOTER_Y = 666;
const int FOOTER_W = 1124;
const int FOOTER_H = 48;

// ----------------------------------------------------------------------------
// 2. COLOR NAMES (1D String Array)
// ----------------------------------------------------------------------------
const string COLOR_NAMES[NUM_COLORS] = {
    "Midnight Sky (BG)",
    "Obsidian Ink",
    "Royal Purple",
    "Magenta Pink",
    "Blush Pink",
    "Electric Cyan",
    "Sunset Orange",
    "Sunlit Yellow",
    "Emerald Leaf",
    "Mint Spark",
    "Violet Indigo",
    "Starlight White"
};

// ----------------------------------------------------------------------------
// 3. ORIGINAL 24x24 PIXEL ART MATRIX (2D Integer Array)
//    A large symmetrical butterfly with pink, purple, cyan, orange, and yellow
//    wings surrounded by colorful flowers, emerald leaves, and starlight.
// ----------------------------------------------------------------------------
const int ARTWORK[ROWS][COLS] = {
    { 11,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  7 },
    {  0,  0,  0,  0,  0,  0,  0, 11,  1,  0,  0,  0,  0,  0,  0,  1, 11,  0,  0,  0,  0,  0,  0,  0 },
    {  0,  1,  1,  1,  1,  0,  0,  0,  0,  1,  0,  0,  0,  0,  1,  0,  0,  0,  0,  1,  1,  1,  1,  0 },
    {  1, 10, 10, 11,  2,  1,  1,  0,  0,  0,  1,  0,  0,  1,  0,  0,  0,  1,  1,  2, 11, 10, 10,  1 },
    {  1, 10,  2,  3,  3,  2,  1,  0,  0,  0,  0,  1,  1,  0,  0,  0,  0,  1,  2,  3,  3,  2, 10,  1 },
    {  1, 10,  2,  3,  4,  3,  2,  2,  1,  0,  0,  1,  1,  0,  0,  1,  2,  2,  3,  4,  3,  2, 10,  1 },
    {  0,  1, 11,  2,  3,  4,  3,  3,  2,  2,  2,  1,  1,  2,  2,  2,  3,  3,  4,  3,  2, 11,  1,  0 },
    {  0,  1, 10,  2,  3,  5,  5,  3,  2,  2,  7,  1,  1,  7,  2,  2,  3,  5,  5,  3,  2, 10,  1,  0 },
    {  0,  1, 10,  2,  5,  5,  2,  6,  6,  6,  7,  1,  1,  7,  6,  6,  6,  2,  5,  5,  2, 10,  1,  0 },
    {  5,  0,  1, 10, 10,  2,  6,  6,  6,  7,  7,  1,  1,  7,  7,  6,  6,  6,  2, 10, 10,  1,  0,  0 },
    {  0,  0,  0,  1,  1,  1,  2,  6,  6,  6,  7,  1,  1,  7,  6,  6,  6,  2,  1,  1,  1,  0,  0, 11 },
    {  0,  0,  1, 10,  2,  2,  3,  6,  6,  7,  7,  1,  1,  7,  7,  6,  6,  3,  2,  2, 10,  1,  0,  0 },
    {  0,  0,  1,  2,  3,  5,  5,  6,  6,  6,  7,  1,  1,  7,  6,  6,  6,  5,  5,  3,  2,  1,  0,  0 },
    {  0,  0,  1,  2,  3,  4,  5,  5,  2,  2,  7,  1,  1,  7,  2,  2,  5,  5,  4,  3,  2,  1,  0,  0 },
    {  7,  0,  1, 11, 10,  2,  3,  3,  3,  2,  2,  1,  1,  2,  2,  3,  3,  3,  2, 10, 11,  1,  0,  4 },
    {  0,  0,  0,  1,  1, 10,  2,  2,  2,  3,  1,  0,  0,  1,  3,  2,  2,  2, 10,  1,  1,  0,  0,  0 },
    {  0,  0,  0,  0,  1,  1,  1,  1,  1,  1,  0,  0,  0,  0,  1,  1,  1,  1,  1,  1,  0,  0,  0,  0 },
    {  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0 },
    {  8,  0,  4,  3,  4,  0,  0,  0,  0,  0,  0,  4,  4,  0,  0,  0,  0,  0,  0,  7,  6,  7,  0,  8 },
    {  8,  9,  3,  7,  3,  0,  0,  0,  0,  0,  2,  7,  7,  2,  0,  0,  0,  0,  0,  6, 11,  6,  9,  8 },
    {  0,  9,  8,  3,  0,  8,  0,  6,  0,  9,  0, 10, 10,  0,  9,  0,  5,  0,  8,  0,  6,  8,  9,  0 },
    {  8,  8,  8,  8,  8,  8,  6,  7,  6,  9,  8,  8,  8,  8,  9,  5, 11,  5,  8,  8,  8,  9,  8,  8 },
    {  8,  4,  8,  8,  8,  8,  8,  8,  8,  8,  8,  8,  8,  8,  8,  8,  8,  8,  8,  8,  8,  8,  5,  8 },
    {  8,  8,  9,  8,  8,  8,  9,  8,  8,  8,  8,  8,  8,  8,  8,  8,  8,  8,  8,  8,  9,  8,  8,  8 }
};

// ----------------------------------------------------------------------------
// 4. SIMPLE HELPER FUNCTIONS (No Classes, No Structs, No Pointers, No STL)
// ----------------------------------------------------------------------------

// Map each integer ID in the matrix to a vibrant Raylib Color using switch
Color getColor(int colorId) {
    switch (colorId) {
        case 0:  return {  25,  31,  74, 255 }; // Midnight Sky (BG)
        case 1:  return {  18,  11,  36, 255 }; // Obsidian Ink
        case 2:  return { 143,  62, 250, 255 }; // Royal Purple
        case 3:  return { 255,  64, 156, 255 }; // Magenta Pink
        case 4:  return { 255, 154, 206, 255 }; // Blush Pink
        case 5:  return {  28, 228, 236, 255 }; // Electric Cyan
        case 6:  return { 255, 126,  46, 255 }; // Sunset Orange
        case 7:  return { 255, 222,  78, 255 }; // Sunlit Yellow
        case 8:  return {  36, 184, 116, 255 }; // Emerald Leaf
        case 9:  return { 120, 244, 166, 255 }; // Mint Spark
        case 10: return {  92,  42, 150, 255 }; // Violet Indigo
        case 11: return { 255, 247, 218, 255 }; // Starlight White
        default: return {  25,  31,  74, 255 };
    }
}

// Load a crisp system sans-serif TTF if available; fall back to Raylib default
Font loadGalleryFont(bool wantBold) {
    const int candidateCount = 6;
    string candidates[candidateCount];
    int loadSize = 28; // Close to 13-15px UI text for crisp downscaling

    if (wantBold) {
        loadSize = 36;
        candidates[0] = "/usr/share/fonts/truetype/noto/NotoSans-Bold.ttf";
        candidates[1] = "/usr/share/fonts/truetype/ubuntu/Ubuntu-B.ttf";
        candidates[2] = "/usr/share/fonts/truetype/liberation/LiberationSans-Bold.ttf";
        candidates[3] = "/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf";
        candidates[4] = "C:/Windows/Fonts/segoeuib.ttf";
        candidates[5] = "C:/Windows/Fonts/arialbd.ttf";
    } else {
        candidates[0] = "/usr/share/fonts/truetype/noto/NotoSans-Regular.ttf";
        candidates[1] = "/usr/share/fonts/truetype/ubuntu/Ubuntu-R.ttf";
        candidates[2] = "/usr/share/fonts/truetype/liberation/LiberationSans-Regular.ttf";
        candidates[3] = "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf";
        candidates[4] = "C:/Windows/Fonts/segoeui.ttf";
        candidates[5] = "C:/Windows/Fonts/arial.ttf";
    }

    int i = 0;
    while (i < candidateCount) {
        if (FileExists(candidates[i].c_str())) {
            Font font = LoadFontEx(candidates[i].c_str(), loadSize, 0, 0);
            if (font.texture.id > 0) {
                SetTextureFilter(font.texture, TEXTURE_FILTER_BILINEAR);
                return font;
            }
        }
        i++;
    }

    return GetFontDefault();
}

// Draw clean text using the loaded gallery font
void drawText(Font font, string text, int x, int y, float size, Color color) {
    float spacing = 0.4f;
    if (size >= 24.0f) {
        spacing = 0.5f;
    } else if (size <= 13.0f) {
        spacing = 0.25f;
    }
    DrawTextEx(font, text.c_str(), { (float)x, (float)y }, size, spacing, color);
}

// Measure text width in pixels for exact right-alignment & centering
int textWidth(Font font, string text, float size) {
    float spacing = 0.4f;
    if (size >= 24.0f) {
        spacing = 0.5f;
    } else if (size <= 13.0f) {
        spacing = 0.25f;
    }
    return (int)MeasureTextEx(font, text.c_str(), size, spacing).x;
}

// Draw one bordered GUI section panel (used strictly 5 times in the whole GUI)
void drawSectionPanel(int x, int y, int w, int h, Color fill, Color border, int thickness) {
    DrawRectangle(x, y, w, h, fill);
    for (int i = 0; i < thickness; i++) {
        DrawRectangleLines(x + i, y + i, w - 2 * i, h - 2 * i, border);
    }
}

// Format a percentage with 1 decimal place using simple integer math
string formatPercent(int count, int total) {
    int tenths = (count * 1000 + total / 2) / total;
    int whole = tenths / 10;
    int frac = tenths % 10;
    return to_string(whole) + "." + to_string(frac) + "%";
}

// Format a color ID as 2 digits (e.g., 00, 01, ... 11)
string formatId(int id) {
    if (id < 10) {
        return "0" + to_string(id);
    }
    return to_string(id);
}

// Dynamically count how many cells belong to each color ID (0..NUM_COLORS-1)
void countColorPixels(const int art[ROWS][COLS], int counts[NUM_COLORS]) {
    int i = 0;
    while (i < NUM_COLORS) {
        counts[i] = 0;
        i++;
    }

    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            int id = art[r][c];
            if (id >= 0 && id < NUM_COLORS) {
                counts[id]++;
            }
        }
    }
}

// Sum all non-background artwork pixels dynamically
int countArtworkPixels(int counts[NUM_COLORS]) {
    int total = 0;
    for (int id = 0; id < NUM_COLORS; id++) {
        if (id != BG_COLOR_ID) {
            total += counts[id];
        }
    }
    return total;
}

// Count distinct non-background colors actually present in the artwork
int countDistinctColorsUsed(int counts[NUM_COLORS]) {
    int used = 0;
    for (int id = 0; id < NUM_COLORS; id++) {
        if (id != BG_COLOR_ID && counts[id] > 0) {
            used++;
        }
    }
    return used;
}

// Draw the Header content (Section 2 interior)
void drawHeaderContent(Font fontBold, Font fontRegular) {
    // Small decorative palette accent bar on the left inside edge
    Color barColors[5];
    barColors[0] = getColor(3); // Magenta Pink
    barColors[1] = getColor(2); // Royal Purple
    barColors[2] = getColor(5); // Electric Cyan
    barColors[3] = getColor(6); // Sunset Orange
    barColors[4] = getColor(7); // Sunlit Yellow

    for (int i = 0; i < 5; i++) {
        DrawRectangle(HEADER_X + 16, HEADER_Y + 13 + i * 8, 5, 8, barColors[i]);
    }

    // Main title and theme subtitle
    Color titleColor = { 255, 247, 218, 255 };
    Color themeColor = { 160, 204, 242, 255 };
    drawText(fontBold, ART_TITLE, HEADER_X + 34, HEADER_Y + 11, 27.0f, titleColor);
    drawText(fontRegular, ART_THEME, HEADER_X + 35, HEADER_Y + 41, 14.0f, themeColor);

    // Right-aligned edition label and decorative color dots
    string editionLine = "EXHIBITION EDITION";
    string paletteLine = "12-Color Twilight Palette";
    int rightPadX = HEADER_X + HEADER_W - 22;

    int ew = textWidth(fontBold, editionLine, 12.0f);
    int pw = textWidth(fontRegular, paletteLine, 13.0f);
    drawText(fontBold, editionLine, rightPadX - ew, HEADER_Y + 16, 12.0f, getColor(7));
    drawText(fontRegular, paletteLine, rightPadX - pw, HEADER_Y + 36, 13.0f, { 202, 188, 236, 255 });

    for (int i = 0; i < 5; i++) {
        int dotX = rightPadX - ew - 16 - (4 - i) * 12;
        DrawCircle(dotX, HEADER_Y + 22, 3.5f, barColors[i]);
    }
}

// Draw the 24x24 pixel art canvas using nested loops (Section 3 interior)
void drawCanvasContent(Font fontBold, Font fontRegular, bool showGrid, int hoverRow, int hoverCol) {
    // Top canvas caption
    string label = "24x24 PIXEL ART CANVAS";
    drawText(fontBold, label, GRID_X, LEFT_Y + 10, 13.0f, { 128, 224, 242, 255 });

    string symmetryTag = "Symmetrical Butterfly";
    int sw = textWidth(fontRegular, symmetryTag, 12.0f);
    drawText(fontRegular, symmetryTag, GRID_X + COLS * CELL_SIZE - sw, LEFT_Y + 11, 12.0f, { 196, 178, 232, 255 });

    // Nested loops rendering each pixel cell of the 24x24 matrix
    Color gridLineColor = { 54, 58, 112, 255 };
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            int colorId = ARTWORK[r][c];
            int px = GRID_X + c * CELL_SIZE;
            int py = GRID_Y + r * CELL_SIZE;

            DrawRectangle(px, py, CELL_SIZE, CELL_SIZE, getColor(colorId));

            if (showGrid) {
                DrawRectangleLines(px, py, CELL_SIZE, CELL_SIZE, gridLineColor);
            }
        }
    }

    // Crisp outer rim hugging the 24x24 pixel grid
    DrawRectangleLines(GRID_X - 1, GRID_Y - 1, COLS * CELL_SIZE + 2, ROWS * CELL_SIZE + 2, { 98, 172, 224, 220 });

    // Highlight hovered cell cleanly if mouse is inside the canvas
    if (hoverRow >= 0 && hoverCol >= 0) {
        int hx = GRID_X + hoverCol * CELL_SIZE;
        int hy = GRID_Y + hoverRow * CELL_SIZE;
        DrawRectangleLines(hx, hy, CELL_SIZE, CELL_SIZE, { 255, 255, 255, 255 });
        DrawRectangleLines(hx - 1, hy - 1, CELL_SIZE + 2, CELL_SIZE + 2, getColor(7));
    }

    // Bottom hint line
    string gridStatus = "ON";
    if (!showGrid) {
        gridStatus = "OFF";
    }
    string hint = "Hover any pixel to inspect   |   [G] Grid: " + gridStatus;
    int hw = textWidth(fontRegular, hint, 13.0f);
    int hintX = LEFT_X + (LEFT_W - hw) / 2;
    drawText(fontRegular, hint, hintX, GRID_Y + ROWS * CELL_SIZE + 12, 13.0f, { 164, 176, 218, 255 });
}

// Draw the Color Legend, Pixel Statistics, and Inspector (Section 4 interior)
// Uses spacing and thin divider lines only (no extra bordered sub-boxes!)
void drawLegendAndStats(Font fontBold, Font fontRegular, int counts[NUM_COLORS],
                        int artworkPixels, int colorsUsed, int hoverRow, int hoverCol) {
    int cx = RIGHT_X + 24;
    int cw = RIGHT_W - 48; // 528 px inner content width

    // Determine hovered color ID for live legend highlight
    int hoverId = -1;
    if (hoverRow >= 0 && hoverCol >= 0) {
        hoverId = ARTWORK[hoverRow][hoverCol];
    }

    // Find max count so share bars scale clearly across all 12 palette rows
    int maxCount = 1;
    for (int i = 0; i < NUM_COLORS; i++) {
        if (counts[i] > maxCount) {
            maxCount = counts[i];
        }
    }

    // --- Part A: Color Legend ---
    int y = RIGHT_Y + 18;
    drawText(fontBold, "COLOR LEGEND", cx, y, 16.0f, getColor(7));
    string colHeader = "COUNT    SHARE";
    int chw = textWidth(fontBold, colHeader, 12.0f);
    drawText(fontBold, colHeader, cx + cw - chw, y + 3, 12.0f, { 148, 162, 210, 255 });

    y += 26;
    DrawLine(cx, y, cx + cw, y, { 84, 92, 152, 255 });
    y += 10;

    int rowH = 25;
    int barX = cx + 224;
    int barMaxW = 166;
    int countRightX = cx + cw - 68;
    int pctRightX = cx + cw;

    for (int i = 0; i < NUM_COLORS; i++) {
        int ry = y + i * rowH;

        // Subtle row tint when hovered or alternating rows for readability
        if (i == hoverId) {
            DrawRectangle(cx - 6, ry - 2, cw + 12, rowH, { 58, 76, 138, 225 });
        } else if (i % 2 == 1) {
            DrawRectangle(cx - 6, ry - 2, cw + 12, rowH, { 35, 30, 74, 155 });
        }

        // Color swatch chip
        Color swatchColor = getColor(i);
        DrawRectangle(cx, ry + 3, 16, 16, swatchColor);
        if (i == 0 || i == 1) {
            // Subtle rim only on dark swatches so they remain visible on dark panel
            DrawRectangleLines(cx, ry + 3, 16, 16, { 112, 124, 180, 225 });
        }

        // ID and Color Name from 1D string array
        Color idColor = { 148, 164, 212, 255 };
        Color nameColor = { 238, 242, 255, 255 };
        if (i == hoverId) {
            idColor = getColor(7);
            nameColor = { 255, 255, 255, 255 };
        }
        drawText(fontRegular, formatId(i), cx + 25, ry + 3, 13.0f, idColor);
        drawText(fontRegular, COLOR_NAMES[i], cx + 52, ry + 2, 14.0f, nameColor);

        // Mini proportional fill bar
        int barW = (counts[i] * barMaxW) / maxCount;
        if (counts[i] > 0 && barW < 4) {
            barW = 4;
        }
        DrawRectangle(barX, ry + 7, barMaxW, 8, { 48, 46, 98, 255 });
        if (i == 0) {
            DrawRectangle(barX, ry + 7, barW, 8, { 78, 94, 168, 255 });
        } else {
            DrawRectangle(barX, ry + 7, barW, 8, swatchColor);
        }

        // Dynamic pixel count & share percentage
        string countStr = to_string(counts[i]) + " px";
        string pctStr = formatPercent(counts[i], TOTAL_CELLS);
        int cntW = textWidth(fontRegular, countStr, 13.0f);
        int pW = textWidth(fontRegular, pctStr, 13.0f);
        drawText(fontRegular, countStr, countRightX - cntW, ry + 3, 13.0f, nameColor);
        drawText(fontRegular, pctStr, pctRightX - pW, ry + 3, 13.0f, { 172, 190, 228, 255 });
    }

    // --- Part B: Dynamically Calculated Pixel Statistics ---
    int statsLineY = y + NUM_COLORS * rowH + 12; // ~470
    DrawLine(cx, statsLineY, cx + cw, statsLineY, { 84, 92, 152, 255 });

    int sy = statsLineY + 14;
    drawText(fontBold, "PIXEL STATISTICS", cx, sy, 16.0f, getColor(5));
    string liveNote = "Calculated live from 24x24 array";
    int lnw = textWidth(fontRegular, liveNote, 13.0f);
    drawText(fontRegular, liveNote, cx + cw - lnw, sy + 2, 13.0f, { 156, 170, 218, 255 });

    // Three clean vertical stat columns separated by thin hairlines (no boxes!)
    int colW = cw / 3;
    int lblY = sy + 30;
    int valY = lblY + 15;
    int capY = valY + 38;

    // Column 1: Total Cells
    string totalStr = to_string(TOTAL_CELLS);
    drawText(fontBold, "TOTAL CELLS", cx + 4, lblY, 12.0f, { 160, 176, 220, 255 });
    drawText(fontBold, totalStr, cx + 4, valY, 34.0f, { 255, 247, 218, 255 });
    drawText(fontRegular, "24 x 24 pixel grid", cx + 4, capY, 13.0f, { 164, 176, 220, 255 });

    // Vertical divider 1
    DrawLine(cx + colW, lblY + 2, cx + colW, capY + 16, { 76, 84, 142, 255 });

    // Column 2: Artwork Pixels (excluding sky backdrop ID 0)
    int c2x = cx + colW + 18;
    string artStr = to_string(artworkPixels);
    string artShare = formatPercent(artworkPixels, TOTAL_CELLS) + " filled (excl. BG)";
    drawText(fontBold, "ARTWORK PIXELS", c2x, lblY, 12.0f, { 160, 176, 220, 255 });
    drawText(fontBold, artStr, c2x, valY, 34.0f, getColor(3));
    drawText(fontRegular, artShare, c2x, capY, 13.0f, { 164, 176, 220, 255 });

    // Vertical divider 2
    DrawLine(cx + colW * 2, lblY + 2, cx + colW * 2, capY + 16, { 76, 84, 142, 255 });

    // Column 3: Distinct Artwork Colors Used
    int c3x = cx + colW * 2 + 18;
    string usedStr = to_string(colorsUsed);
    string usedCap = "of " + to_string(NUM_COLORS - 1) + " art (" + to_string(colorsUsed + 1) + " w/ BG)";
    drawText(fontBold, "COLORS USED", c3x, lblY, 12.0f, { 160, 176, 220, 255 });
    drawText(fontBold, usedStr, c3x, valY, 34.0f, getColor(5));
    drawText(fontRegular, usedCap, c3x, capY, 13.0f, { 164, 176, 220, 255 });

    // --- Part C: Live Hover Pixel Inspector ---
    int inspLineY = capY + 30;
    DrawLine(cx, inspLineY, cx + cw, inspLineY, { 84, 92, 152, 255 });

    int bottomSpace = (RIGHT_Y + RIGHT_H) - inspLineY;
    int iy = inspLineY + (bottomSpace - 20) / 2;
    if (hoverRow >= 0 && hoverCol >= 0) {
        int id = ARTWORK[hoverRow][hoverCol];
        Color hc = getColor(id);
        DrawRectangle(cx, iy, 20, 20, hc);
        if (id == 0 || id == 1) {
            DrawRectangleLines(cx, iy, 20, 20, { 146, 158, 214, 255 });
        }
        string info = "Cell (" + to_string(hoverRow) + ", " + to_string(hoverCol) + ")   |   ID "
                    + formatId(id) + "  -  " + COLOR_NAMES[id]
                    + "   (" + to_string(counts[id]) + " px, " + formatPercent(counts[id], TOTAL_CELLS) + ")";
        drawText(fontRegular, info, cx + 30, iy + 2, 14.0f, { 255, 247, 218, 255 });
    } else {
        for (int i = 0; i < 6; i++) {
            DrawCircle(cx + 6 + i * 13, iy + 10, 4.0f, getColor(i + 2));
        }
        drawText(fontRegular, "Inspector: Move cursor over the 24x24 canvas to inspect a pixel",
                 cx + 90, iy + 2, 13.0f, { 164, 180, 222, 255 });
    }
}

// Draw Footer metadata (Section 5 interior)
void drawFooterContent(Font fontBold, Font fontRegular) {
    int textY = FOOTER_Y + 15;
    Color keyColor = { 118, 198, 232, 255 };
    Color valColor = { 246, 244, 255, 255 };
    Color sepColor = { 92, 102, 160, 255 };

    int x = FOOTER_X + 24;

    drawText(fontBold, "STUDENT: ", x, textY, 14.0f, keyColor);
    x += textWidth(fontBold, "STUDENT: ", 14.0f);
    drawText(fontRegular, STUDENT_NAME, x, textY, 14.0f, valColor);
    x += textWidth(fontRegular, STUDENT_NAME, 14.0f) + 18;

    drawText(fontRegular, "|", x, textY, 14.0f, sepColor);
    x += 22;

    drawText(fontBold, "REG NO: ", x, textY, 14.0f, keyColor);
    x += textWidth(fontBold, "REG NO: ", 14.0f);
    drawText(fontRegular, REG_NUMBER, x, textY, 14.0f, valColor);
    x += textWidth(fontRegular, REG_NUMBER, 14.0f) + 18;

    drawText(fontRegular, "|", x, textY, 14.0f, sepColor);
    x += 22;

    drawText(fontBold, "SECTION: ", x, textY, 14.0f, keyColor);
    x += textWidth(fontBold, "SECTION: ", 14.0f);
    drawText(fontRegular, SECTION_NAME, x, textY, 14.0f, valColor);

    // Right-aligned Card Label
    int lw = textWidth(fontBold, CARD_LABEL, 15.0f);
    drawText(fontBold, CARD_LABEL, FOOTER_X + FOOTER_W - 24 - lw, textY - 1, 15.0f, getColor(7));
}

// ----------------------------------------------------------------------------
// 5. MAIN PROGRAM LOOP
// ----------------------------------------------------------------------------
int main() {
    SetConfigFlags(FLAG_MSAA_4X_HINT);
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Prismatic Butterfly Garden - 24x24 Pixel Art Gallery Card");
    SetTargetFPS(60);

    Font fontBold = loadGalleryFont(true);
    Font fontRegular = loadGalleryFont(false);

    // Dynamically calculate pixel counts and summary statistics once from ARTWORK
    int colorCounts[NUM_COLORS];
    countColorPixels(ARTWORK, colorCounts);
    int artworkPixels = countArtworkPixels(colorCounts);
    int colorsUsed = countDistinctColorsUsed(colorCounts);

    bool showGrid = true; // Grid borders ON by default

    // Theme colors for the gallery card panels
    Color windowBg      = {  10,  12,  30, 255 }; // Deep midnight outer margin
    Color outerFill     = {  17,  19,  46, 255 }; // Midnight navy-indigo frame
    Color panelFill     = {  27,  22,  58, 255 }; // Subtle plum-tinted interior
    Color outerBorder   = {  64, 178, 214, 210 }; // Soft cyan accent frame
    Color headerBorder  = { 142, 102, 240, 220 }; // Soft violet-lavender accent
    Color canvasBorder  = {  72, 198, 224, 220 }; // Crisp cyan accent around canvas
    Color legendBorder  = { 172, 118, 244, 220 }; // Soft purple-magenta accent
    Color footerBorder  = {  94, 168, 224, 210 }; // Calm museum-card border

    while (!WindowShouldClose()) {
        // Handle keyboard toggle for grid borders
        if (IsKeyPressed(KEY_G)) {
            showGrid = !showGrid;
        }

        // Detect which 24x24 cell the mouse is hovering over
        int mx = GetMouseX();
        int my = GetMouseY();
        int hoverRow = -1;
        int hoverCol = -1;

        if (mx >= GRID_X && mx < GRID_X + COLS * CELL_SIZE &&
            my >= GRID_Y && my < GRID_Y + ROWS * CELL_SIZE) {
            hoverCol = (mx - GRID_X) / CELL_SIZE;
            hoverRow = (my - GRID_Y) / CELL_SIZE;
        }

        // Begin drawing frame
        BeginDrawing();
        ClearBackground(windowBg);

        // --- EXACTLY FIVE BORDERED SECTIONS ---
        // 1. Outer Frame and Margins
        drawSectionPanel(OUTER_X, OUTER_Y, OUTER_W, OUTER_H, outerFill, outerBorder, 2);

        // 2. Header (Title & Theme)
        drawSectionPanel(HEADER_X, HEADER_Y, HEADER_W, HEADER_H, panelFill, headerBorder, 2);
        drawHeaderContent(fontBold, fontRegular);

        // 3. Left Side: 24x24 Pixel Art Canvas with Grid Borders
        drawSectionPanel(LEFT_X, LEFT_Y, LEFT_W, LEFT_H, panelFill, canvasBorder, 2);
        drawCanvasContent(fontBold, fontRegular, showGrid, hoverRow, hoverCol);

        // 4. Right Side: Color Legend & Dynamically Calculated Pixel Statistics
        drawSectionPanel(RIGHT_X, RIGHT_Y, RIGHT_W, RIGHT_H, panelFill, legendBorder, 2);
        drawLegendAndStats(fontBold, fontRegular, colorCounts, artworkPixels, colorsUsed, hoverRow, hoverCol);

        // 5. Footer (Student Name, Reg No, Section & Card Label)
        drawSectionPanel(FOOTER_X, FOOTER_Y, FOOTER_W, FOOTER_H, panelFill, footerBorder, 2);
        drawFooterContent(fontBold, fontRegular);

        EndDrawing();
    }

    if (fontBold.texture.id != GetFontDefault().texture.id) {
        UnloadFont(fontBold);
    }
    if (fontRegular.texture.id != GetFontDefault().texture.id) {
        UnloadFont(fontRegular);
    }
    CloseWindow();
    return 0;
}
