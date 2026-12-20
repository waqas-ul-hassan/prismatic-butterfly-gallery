# Prismatic Butterfly Garden — 24×24 Pixel Art Gallery Card

A beginner-friendly **C++ & Raylib** Pixel Art Gallery Card built for Programming Fundamentals.

**Live Web Demo (C++ Raylib compiled to WebAssembly):** https://waqas-ul-hassan.github.io/prismatic-butterfly-gallery/

![Prismatic Butterfly Garden Preview](docs/preview.png)

## Features

- **Original 24×24 symmetrical butterfly** surrounded by colorful flowers, emerald leaves, and starlight sparkles on a midnight twilight sky (`12` palette entries: `0` = background sky, `1`–`11` = `11` distinct vibrant artwork colors).
- **Exactly five bordered GUI sections:**
  1. Outer Frame and Margins
  2. Header (title, theme subtitle, and edition tag)
  3. Left Panel — 24×24 Pixel Art Canvas with visible grid borders
  4. Right Panel — Color Legend (with proportional bars) & dynamically calculated Pixel Statistics
  5. Footer — Student Name (`Waqas-ul-Hassan`), Registration Number (`260201086`), Section (`CS07A`), and Card Label (`PF Gallery Card #01`)
- **Interactive polish:**
  - Hover any cell on the 24×24 canvas to highlight it, inspect `(row, col)`, ID, color name, count, and share %, and highlight its row in the Color Legend.
  - Press **`G`** to toggle grid borders on/off (starts **ON**).
  - Press **`ESC`** to close.
- **Cross-platform typography:** Automatically tries common modern system sans-serif fonts on Linux and Windows, with graceful fallback to Raylib's built-in font.

## PF Assignment Constraints Satisfied

- **Used:** Variables, `std::string`, 1D & 2D arrays, `for` / `while` loops, `if` / `else`, `switch`, simple helper functions.
- **Avoided:** Classes/OOP, custom structs, pointers, recursion, `std::vector`, and advanced STL containers.
- **Dynamic stats:** Total Cells (`576`), Artwork Pixels (`394`), Colors Used (`11` artwork colors / `12` including background), and per-color counts/percentages are computed dynamically by looping over the `24×24` array.

## Build & Run

### Linux (GCC + installed Raylib)

```bash
g++ -std=c++17 -O2 -Wall -Wextra main.cpp -o gallery_card $(pkg-config --cflags --libs raylib) -lGL -lm -lpthread -ldl -lrt -lX11
./gallery_card
```

If Raylib was built locally in a folder (e.g. `RAYLIB_DIR`):

```bash
g++ -std=c++17 -O2 -Wall -Wextra main.cpp -I"$RAYLIB_DIR/include" -L"$RAYLIB_DIR/lib" -lraylib -lGL -lm -lpthread -ldl -lrt -lX11 -o gallery_card
./gallery_card
```

### Windows (MinGW / Raylib default installer at `C:\raylib`)

```bat
g++ -std=c++17 -O2 main.cpp -o gallery_card.exe -IC:\raylib\include -LC:\raylib\lib -lraylib -lopengl32 -lgdi32 -lwinmm
gallery_card.exe
```

### Windows (VS Code / Code::Blocks / Dev-C++)

Add `main.cpp` to your Raylib C++ project template and click **Build & Run**. No external assets are required!
