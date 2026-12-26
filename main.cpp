// ============================================================================
//  Prismatic Butterfly Garden  --  24x24 Pixel Art Gallery Card
//  Programming Fundamentals (C++ & Raylib) Assignment
//
//  Student : Waqas-ul-Hassan
//  Reg No. : 260201086
//  Section : CS07A
//  Label   : PF Gallery Card #01
//
//  Basic PF Concepts Used:
//    - Variables & constants (int, float, bool, string)
//    - 1D parallel arrays (PALETTE, COLOR_NAMES, footer labels/values)
//    - 2D array (ARTWORK[24][24] pixel matrix)
//    - Loops (for loops, nested for loops, main while loop)
//    - Conditions (if / else if / else)
//    - Small, easy-to-read functions
//
//  Controls:
//    - Move mouse over the 24x24 canvas to inspect a pixel
//    - Press [G] to turn grid borders ON / OFF
//    - Press [ESC] or close the window to exit
// ============================================================================

#include "raylib.h"
#include <string>

using namespace std;

// ----------------------------------------------------------------------------
// 1. CONSTANTS & CARD LABELS
// ----------------------------------------------------------------------------
const int SCREEN_WIDTH  = 1180;
const int SCREEN_HEIGHT = 740;

const int ROWS = 24;
const int COLS = 24;
const int TOTAL_CELLS = ROWS * COLS;   // 24 * 24 = 576 pixels
const int NUM_COLORS = 12;             // ID 0 = background, IDs 1..11 = art
const int BG_COLOR_ID = 0;

// Text shown on the gallery card
const string ART_TITLE    = "Prismatic Butterfly Garden";
const string ART_THEME    = "Symmetry in Twilight Bloom  |  24x24 Pixel Art";
const string STUDENT_NAME = "Waqas-ul-Hassan";
const string REG_NUMBER   = "260201086";
const string SECTION_NAME = "CS07A";
const string CARD_LABEL   = "PF Gallery Card #01";

// Positions & sizes of the EXACTLY 5 bordered sections
// Section 1: Outer Frame
const int OUTER_X = 14, OUTER_Y = 14, OUTER_W = 1152, OUTER_H = 712;

// Section 2: Header
const int HEADER_X = 28, HEADER_Y = 26, HEADER_W = 1124, HEADER_H = 66;

// Section 3: Left Panel (24x24 Pixel Art Canvas)
const int LEFT_X = 28, LEFT_Y = 104, LEFT_W = 532, LEFT_H = 550;
const int CELL_SIZE = 20;
const int GRID_X = LEFT_X + (LEFT_W - (COLS * CELL_SIZE)) / 2;   // 54
const int GRID_Y = LEFT_Y + 32;                                  // 136

// Section 4: Right Panel (Color Legend, Stats & Hover Inspector)
const int RIGHT_X = 576, RIGHT_Y = 104, RIGHT_W = 576, RIGHT_H = 550;
const int RIGHT_INNER_X = RIGHT_X + 24;        // 600
const int RIGHT_INNER_W = RIGHT_W - 48;        // 528
const int STATS_LINE_Y  = RIGHT_Y + 366;       // 470
const int INSP_LINE_Y   = STATS_LINE_Y + 127;  // 597

// Section 5: Footer
const int FOOTER_X = 28, FOOTER_Y = 666, FOOTER_W = 1124, FOOTER_H = 48;

// ----------------------------------------------------------------------------
// 2. PARALLEL 1D ARRAYS FOR THE 12 COLORS
//    Same index links the color's name and its RGB color value.
//    Example: index 3 -> "Magenta Pink" and { 255, 64, 156, 255 }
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

const Color PALETTE[NUM_COLORS] = {
    {  25,  31,  74, 255 },  // 0  Midnight Sky (BG)
    {  18,  11,  36, 255 },  // 1  Obsidian Ink
    { 143,  62, 250, 255 },  // 2  Royal Purple
    { 255,  64, 156, 255 },  // 3  Magenta Pink
    { 255, 154, 206, 255 },  // 4  Blush Pink
    {  28, 228, 236, 255 },  // 5  Electric Cyan
    { 255, 126,  46, 255 },  // 6  Sunset Orange
    { 255, 222,  78, 255 },  // 7  Sunlit Yellow
    {  36, 184, 116, 255 },  // 8  Emerald Leaf
    { 120, 244, 166, 255 },  // 9  Mint Spark
    {  92,  42, 150, 255 },  // 10 Violet Indigo
    { 255, 247, 218, 255 }   // 11 Starlight White
};

// ----------------------------------------------------------------------------
// 3. 2D INTEGER ARRAY: 24x24 PIXEL ART MATRIX
//    Each number is a color ID (0 to 11) from the arrays above.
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
// 4. SMALL HELPER FUNCTIONS (Basic Array, Math & Text Logic)
// ----------------------------------------------------------------------------

// Look up a color safely from the PALETTE array
Color getColor(int colorId) {
    if (colorId < 0 || colorId >= NUM_COLORS) {
        return PALETTE[0];
    }
    return PALETTE[colorId];
}

// Convert a number like 3 into "03" (2 digits)
string formatId(int id) {
    if (id < 10) {
        return "0" + to_string(id);
    }
    return to_string(id);
}

// Calculate percentage rounded to 1 decimal place (e.g., 36 of 576 -> "6.3%")
string formatPercent(int count, int total) {
    int tenths = (int)((count * 1000.0) / total + 0.5);
    int whole = tenths / 10;
    int decimal = tenths % 10;
    return to_string(whole) + "." + to_string(decimal) + "%";
}

// Count how many times each color ID appears in the 24x24 array
void countColorPixels(const int art[ROWS][COLS], int counts[NUM_COLORS]) {
    // Step 1: start every count at 0
    for (int i = 0; i < NUM_COLORS; i++) {
        counts[i] = 0;
    }

    // Step 2: visit every cell using nested loops and add 1 to its color count
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            int id = art[r][c];
            if (id >= 0 && id < NUM_COLORS) {
                counts[id]++;
            }
        }
    }
}

// Sum all pixels except the background sky (ID 0)
int countArtworkPixels(int counts[NUM_COLORS]) {
    int total = 0;
    for (int i = 0; i < NUM_COLORS; i++) {
        if (i != BG_COLOR_ID) {
            total += counts[i];
        }
    }
    return total;
}

// Count how many non-background colors appear at least once
int countDistinctColorsUsed(int counts[NUM_COLORS]) {
    int used = 0;
    for (int i = 0; i < NUM_COLORS; i++) {
        if (i != BG_COLOR_ID && counts[i] > 0) {
            used++;
        }
    }
    return used;
}

// Find the largest count in the counts array (used to scale the legend bars)
int findMaxCount(int counts[NUM_COLORS]) {
    int maxVal = 1;
    for (int i = 0; i < NUM_COLORS; i++) {
        if (counts[i] > maxVal) {
            maxVal = counts[i];
        }
    }
    return maxVal;
}

// ----------------------------------------------------------------------------
// 5. SIMPLE FONT & DRAWING HELPERS
// ----------------------------------------------------------------------------

// Try to load a clean system font (Linux or Windows); fall back to default
Font loadGalleryFont(bool wantBold) {
    string candidates[6];
    int loadSize = 28;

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

    for (int i = 0; i < 6; i++) {
        if (FileExists(candidates[i].c_str())) {
            Font font = LoadFontEx(candidates[i].c_str(), loadSize, 0, 0);
            if (font.texture.id > 0) {
                SetTextureFilter(font.texture, TEXTURE_FILTER_BILINEAR);
                return font;
            }
        }
    }
    return GetFontDefault();
}

// Pick neat letter spacing based on text size
float getSpacing(float size) {
    if (size >= 24.0f) {
        return 0.5f;
    }
    if (size <= 13.0f) {
        return 0.25f;
    }
    return 0.4f;
}

// Draw text (.c_str() converts C++ string to C text for Raylib)
void drawText(Font font, string text, int x, int y, float size, Color color) {
    DrawTextEx(font, text.c_str(), { (float)x, (float)y }, size, getSpacing(size), color);
}

// Measure how wide a text string is in pixels (for right-alignment/centering)
int textWidth(Font font, string text, float size) {
    return (int)MeasureTextEx(font, text.c_str(), size, getSpacing(size)).x;
}

// Draw a filled panel with a 2-pixel colored border (used 5 times in main)
void drawSectionPanel(int x, int y, int w, int h, Color fill, Color border) {
    DrawRectangle(x, y, w, h, fill);
    for (int i = 0; i < 2; i++) {
        DrawRectangleLines(x + i, y + i, w - 2 * i, h - 2 * i, border);
    }
}

// ----------------------------------------------------------------------------
// 6. GUI SECTION FUNCTIONS (One Small Function Per Part of the Screen)
// ----------------------------------------------------------------------------

// Section 2 interior: title, theme, accent bars, and edition label
void drawHeader(Font fontBold, Font fontRegular) {
    // Simple array of 5 accent color IDs used for the left strip and top dots
    int accentIds[5] = { 3, 2, 5, 6, 7 };

    for (int i = 0; i < 5; i++) {
        DrawRectangle(HEADER_X + 16, HEADER_Y + 13 + i * 8, 5, 8, getColor(accentIds[i]));
    }

    drawText(fontBold, ART_TITLE, HEADER_X + 34, HEADER_Y + 11, 27.0f, { 255, 247, 218, 255 });
    drawText(fontRegular, ART_THEME, HEADER_X + 35, HEADER_Y + 41, 14.0f, { 160, 204, 242, 255 });

    string editionText = "EXHIBITION EDITION";
    string paletteText = "12-Color Twilight Palette";
    int rightEdge = HEADER_X + HEADER_W - 22;
    int editionW = textWidth(fontBold, editionText, 12.0f);
    int paletteW = textWidth(fontRegular, paletteText, 13.0f);

    drawText(fontBold, editionText, rightEdge - editionW, HEADER_Y + 16, 12.0f, getColor(7));
    drawText(fontRegular, paletteText, rightEdge - paletteW, HEADER_Y + 36, 13.0f, { 202, 188, 236, 255 });

    for (int i = 0; i < 5; i++) {
        int dotX = rightEdge - editionW - 16 - (4 - i) * 12;
        DrawCircle(dotX, HEADER_Y + 22, 3.5f, getColor(accentIds[i]));
    }
}

// Section 3 interior: draw the 24x24 pixel art matrix using nested loops
void drawCanvas(Font fontBold, Font fontRegular, bool showGrid, int hoverRow, int hoverCol) {
    int gridW = COLS * CELL_SIZE;   // 480 px
    int gridH = ROWS * CELL_SIZE;   // 480 px

    drawText(fontBold, "24x24 PIXEL ART CANVAS", GRID_X, LEFT_Y + 10, 13.0f, { 128, 224, 242, 255 });

    string tag = "Symmetrical Butterfly";
    int tagW = textWidth(fontRegular, tag, 12.0f);
    drawText(fontRegular, tag, GRID_X + gridW - tagW, LEFT_Y + 11, 12.0f, { 196, 178, 232, 255 });

    // Draw every square cell from the 2D array
    Color gridColor = { 54, 58, 112, 255 };
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            int px = GRID_X + c * CELL_SIZE;
            int py = GRID_Y + r * CELL_SIZE;
            int colorId = ARTWORK[r][c];

            DrawRectangle(px, py, CELL_SIZE, CELL_SIZE, getColor(colorId));
            if (showGrid) {
                DrawRectangleLines(px, py, CELL_SIZE, CELL_SIZE, gridColor);
            }
        }
    }

    // Thin rim around the whole 24x24 grid
    DrawRectangleLines(GRID_X - 1, GRID_Y - 1, gridW + 2, gridH + 2, { 98, 172, 224, 220 });

    // Highlight the cell under the mouse cursor
    if (hoverRow >= 0 && hoverCol >= 0) {
        int hx = GRID_X + hoverCol * CELL_SIZE;
        int hy = GRID_Y + hoverRow * CELL_SIZE;
        DrawRectangleLines(hx, hy, CELL_SIZE, CELL_SIZE, { 255, 255, 255, 255 });
        DrawRectangleLines(hx - 1, hy - 1, CELL_SIZE + 2, CELL_SIZE + 2, getColor(7));
    }

    // Bottom status hint centered under the grid
    string gridStatus = "ON";
    if (!showGrid) {
        gridStatus = "OFF";
    }
    string hint = "Hover any pixel to inspect   |   [G] Grid: " + gridStatus;
    int hintX = LEFT_X + (LEFT_W - textWidth(fontRegular, hint, 13.0f)) / 2;
    drawText(fontRegular, hint, hintX, GRID_Y + gridH + 12, 13.0f, { 164, 176, 218, 255 });
}

// Section 4 (Part A): 12-row color legend with proportional bars
void drawColorLegend(Font fontBold, Font fontRegular, int counts[NUM_COLORS], int hoverRow, int hoverCol) {
    int cx = RIGHT_INNER_X;
    int cw = RIGHT_INNER_W;

    int hoverId = -1;
    if (hoverRow >= 0 && hoverCol >= 0) {
        hoverId = ARTWORK[hoverRow][hoverCol];
    }
    int maxCount = findMaxCount(counts);

    int y = RIGHT_Y + 18;
    drawText(fontBold, "COLOR LEGEND", cx, y, 16.0f, getColor(7));
    string colHeader = "COUNT    SHARE";
    drawText(fontBold, colHeader, cx + cw - textWidth(fontBold, colHeader, 12.0f), y + 3, 12.0f, { 148, 162, 210, 255 });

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

        // Highlight hovered color row, or lightly shade alternating rows
        if (i == hoverId) {
            DrawRectangle(cx - 6, ry - 2, cw + 12, rowH, { 58, 76, 138, 225 });
        } else if (i % 2 == 1) {
            DrawRectangle(cx - 6, ry - 2, cw + 12, rowH, { 35, 30, 74, 155 });
        }

        // Small color box
        Color swatch = getColor(i);
        DrawRectangle(cx, ry + 3, 16, 16, swatch);
        if (i == 0 || i == 1) {
            DrawRectangleLines(cx, ry + 3, 16, 16, { 112, 124, 180, 225 });
        }

        // Color ID and name
        Color idColor = { 148, 164, 212, 255 };
        Color nameColor = { 238, 242, 255, 255 };
        if (i == hoverId) {
            idColor = getColor(7);
            nameColor = { 255, 255, 255, 255 };
        }
        drawText(fontRegular, formatId(i), cx + 25, ry + 3, 13.0f, idColor);
        drawText(fontRegular, COLOR_NAMES[i], cx + 52, ry + 2, 14.0f, nameColor);

        // Share bar scaled relative to maxCount
        int barW = (counts[i] * barMaxW) / maxCount;
        if (counts[i] > 0 && barW < 4) {
            barW = 4;
        }
        DrawRectangle(barX, ry + 7, barMaxW, 8, { 48, 46, 98, 255 });
        if (i == 0) {
            DrawRectangle(barX, ry + 7, barW, 8, { 78, 94, 168, 255 });
        } else {
            DrawRectangle(barX, ry + 7, barW, 8, swatch);
        }

        // Pixel count and percentage
        string countStr = to_string(counts[i]) + " px";
        string pctStr = formatPercent(counts[i], TOTAL_CELLS);
        drawText(fontRegular, countStr, countRightX - textWidth(fontRegular, countStr, 13.0f), ry + 3, 13.0f, nameColor);
        drawText(fontRegular, pctStr, pctRightX - textWidth(fontRegular, pctStr, 13.0f), ry + 3, 13.0f, { 172, 190, 228, 255 });
    }
}

// Section 4 (Part B): 3 summary numbers calculated from the 24x24 array
void drawPixelStats(Font fontBold, Font fontRegular, int artworkPixels, int colorsUsed) {
    int cx = RIGHT_INNER_X;
    int cw = RIGHT_INNER_W;
    int colW = cw / 3;

    DrawLine(cx, STATS_LINE_Y, cx + cw, STATS_LINE_Y, { 84, 92, 152, 255 });

    int sy = STATS_LINE_Y + 14;
    drawText(fontBold, "PIXEL STATISTICS", cx, sy, 16.0f, getColor(5));
    string liveNote = "Calculated live from 24x24 array";
    drawText(fontRegular, liveNote, cx + cw - textWidth(fontRegular, liveNote, 13.0f), sy + 2, 13.0f, { 156, 170, 218, 255 });

    int lblY = sy + 30;
    int valY = lblY + 15;
    int capY = valY + 38;
    Color lblColor = { 160, 176, 220, 255 };
    Color capColor = { 164, 176, 220, 255 };
    Color divColor = { 76, 84, 142, 255 };

    // Column 1: Total Cells (576)
    drawText(fontBold, "TOTAL CELLS", cx + 4, lblY, 12.0f, lblColor);
    drawText(fontBold, to_string(TOTAL_CELLS), cx + 4, valY, 34.0f, { 255, 247, 218, 255 });
    drawText(fontRegular, "24 x 24 pixel grid", cx + 4, capY, 13.0f, capColor);

    DrawLine(cx + colW, lblY + 2, cx + colW, capY + 16, divColor);

    // Column 2: Artwork Pixels (excluding background ID 0)
    int c2x = cx + colW + 18;
    drawText(fontBold, "ARTWORK PIXELS", c2x, lblY, 12.0f, lblColor);
    drawText(fontBold, to_string(artworkPixels), c2x, valY, 34.0f, getColor(3));
    drawText(fontRegular, formatPercent(artworkPixels, TOTAL_CELLS) + " filled (excl. BG)", c2x, capY, 13.0f, capColor);

    DrawLine(cx + colW * 2, lblY + 2, cx + colW * 2, capY + 16, divColor);

    // Column 3: Distinct Artwork Colors Used
    int c3x = cx + colW * 2 + 18;
    string usedCap = "of " + to_string(NUM_COLORS - 1) + " art (" + to_string(colorsUsed + 1) + " w/ BG)";
    drawText(fontBold, "COLORS USED", c3x, lblY, 12.0f, lblColor);
    drawText(fontBold, to_string(colorsUsed), c3x, valY, 34.0f, getColor(5));
    drawText(fontRegular, usedCap, c3x, capY, 13.0f, capColor);
}

// Section 4 (Part C): live info bar showing the pixel under the mouse
void drawPixelInspector(Font fontRegular, int counts[NUM_COLORS], int hoverRow, int hoverCol) {
    int cx = RIGHT_INNER_X;
    int cw = RIGHT_INNER_W;

    DrawLine(cx, INSP_LINE_Y, cx + cw, INSP_LINE_Y, { 84, 92, 152, 255 });
    int bottomSpace = (RIGHT_Y + RIGHT_H) - INSP_LINE_Y;
    int iy = INSP_LINE_Y + (bottomSpace - 20) / 2;

    if (hoverRow >= 0 && hoverCol >= 0) {
        int id = ARTWORK[hoverRow][hoverCol];
        DrawRectangle(cx, iy, 20, 20, getColor(id));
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

// Section 5 interior: student info printed from two parallel 1D arrays
void drawFooter(Font fontBold, Font fontRegular) {
    string labels[3] = { "STUDENT: ", "REG NO: ", "SECTION: " };
    string values[3] = { STUDENT_NAME, REG_NUMBER, SECTION_NAME };

    int textY = FOOTER_Y + 15;
    int x = FOOTER_X + 24;
    Color keyColor = { 118, 198, 232, 255 };
    Color valColor = { 246, 244, 255, 255 };
    Color sepColor = { 92, 102, 160, 255 };

    for (int i = 0; i < 3; i++) {
        drawText(fontBold, labels[i], x, textY, 14.0f, keyColor);
        x += textWidth(fontBold, labels[i], 14.0f);

        drawText(fontRegular, values[i], x, textY, 14.0f, valColor);
        x += textWidth(fontRegular, values[i], 14.0f);

        if (i < 2) {
            x += 18;
            drawText(fontRegular, "|", x, textY, 14.0f, sepColor);
            x += 22;
        }
    }

    int cardW = textWidth(fontBold, CARD_LABEL, 15.0f);
    drawText(fontBold, CARD_LABEL, FOOTER_X + FOOTER_W - 24 - cardW, textY - 1, 15.0f, getColor(7));
}

// ----------------------------------------------------------------------------
// 7. MAIN PROGRAM
// ----------------------------------------------------------------------------
int main() {
    SetConfigFlags(FLAG_MSAA_4X_HINT);  // Smooth edges on circles and text
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Prismatic Butterfly Garden - 24x24 Pixel Art Gallery Card");
    SetTargetFPS(60);

    Font fontBold = loadGalleryFont(true);
    Font fontRegular = loadGalleryFont(false);

    // Calculate pixel counts and statistics from the 24x24 array once at start
    int colorCounts[NUM_COLORS];
    countColorPixels(ARTWORK, colorCounts);
    int artworkPixels = countArtworkPixels(colorCounts);
    int colorsUsed = countDistinctColorsUsed(colorCounts);

    bool showGrid = true;  // Grid lines start ON

    // Panel background and border colors
    Color windowBg     = {  10,  12,  30, 255 };
    Color outerFill    = {  17,  19,  46, 255 };
    Color panelFill    = {  27,  22,  58, 255 };
    Color outerBorder  = {  64, 178, 214, 210 };
    Color headerBorder = { 142, 102, 240, 220 };
    Color canvasBorder = {  72, 198, 224, 220 };
    Color legendBorder = { 172, 118, 244, 220 };
    Color footerBorder = {  94, 168, 224, 210 };

    // Main loop: keeps running every frame until user closes window or hits ESC
    while (!WindowShouldClose()) {
        // Toggle grid borders when the user presses G
        if (IsKeyPressed(KEY_G)) {
            showGrid = !showGrid;
        }

        // Find which 24x24 cell the mouse is pointing at (-1 means outside)
        int mx = GetMouseX();
        int my = GetMouseY();
        int hoverRow = -1;
        int hoverCol = -1;

        if (mx >= GRID_X && mx < GRID_X + COLS * CELL_SIZE &&
            my >= GRID_Y && my < GRID_Y + ROWS * CELL_SIZE) {
            hoverCol = (mx - GRID_X) / CELL_SIZE;
            hoverRow = (my - GRID_Y) / CELL_SIZE;
        }

        BeginDrawing();
        ClearBackground(windowBg);

        // --- EXACTLY FIVE BORDERED SECTIONS ---
        // 1. Outer Frame
        drawSectionPanel(OUTER_X, OUTER_Y, OUTER_W, OUTER_H, outerFill, outerBorder);

        // 2. Header
        drawSectionPanel(HEADER_X, HEADER_Y, HEADER_W, HEADER_H, panelFill, headerBorder);
        drawHeader(fontBold, fontRegular);

        // 3. Left Panel: 24x24 Pixel Art Canvas
        drawSectionPanel(LEFT_X, LEFT_Y, LEFT_W, LEFT_H, panelFill, canvasBorder);
        drawCanvas(fontBold, fontRegular, showGrid, hoverRow, hoverCol);

        // 4. Right Panel: Color Legend, Pixel Statistics & Inspector
        drawSectionPanel(RIGHT_X, RIGHT_Y, RIGHT_W, RIGHT_H, panelFill, legendBorder);
        drawColorLegend(fontBold, fontRegular, colorCounts, hoverRow, hoverCol);
        drawPixelStats(fontBold, fontRegular, artworkPixels, colorsUsed);
        drawPixelInspector(fontRegular, colorCounts, hoverRow, hoverCol);

        // 5. Footer
        drawSectionPanel(FOOTER_X, FOOTER_Y, FOOTER_W, FOOTER_H, panelFill, footerBorder);
        drawFooter(fontBold, fontRegular);

        EndDrawing();
    }

    // Free loaded fonts and close window
    if (fontBold.texture.id != GetFontDefault().texture.id) {
        UnloadFont(fontBold);
    }
    if (fontRegular.texture.id != GetFontDefault().texture.id) {
        UnloadFont(fontRegular);
    }
    CloseWindow();
    return 0;
}
