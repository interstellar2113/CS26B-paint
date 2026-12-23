# CS26B Paint Project

**Name:** Ayesha Shifa

**Roll Number:** BSCS26094

**Deadline:** 16 December 2026

---

## About

Build your own paint application in C++. The helper files open a window, show your
`Picture`, and read the mouse and keyboard. Everything else is up to you.
Read `manual/manual.pdf` for the full project description.

## Files

| File | What it is |
|------|------------|
| `picture.h` | The `Picture` struct and the list of functions you must implement. You may change and extend it. |
| `helper.h`, `helper.cpp` | Helper functions for the window, mouse, keyboard and time. **Do not change these.** |
| `paint.cpp` | A small example `main()` that shows how the helpers work. Start your project here. |

## 1. Install raylib (once)

**Windows**
1. Download the raylib installer from https://www.raylib.com (click *Download*; if a donation box appears you can skip it).
2. Run it and keep the default folder `C:\raylib`. It also installs a `g++` compiler (w64devkit).

**macOS**
1. Install Homebrew from https://brew.sh if you do not have it.
2. Run: `brew install raylib`

**Linux**
- Fedora: `sudo dnf install raylib-devel`
- Arch: `sudo pacman -S raylib`
- Ubuntu / Debian / WSL (build from source):
  ```
  sudo apt install build-essential git libasound2-dev libx11-dev libxrandr-dev libxi-dev libgl1-mesa-dev libglu1-mesa-dev libxcursor-dev libxinerama-dev libwayland-dev libxkbcommon-dev
  git clone --depth 1 https://github.com/raysan5/raylib.git
  cd raylib/src
  make PLATFORM=PLATFORM_DESKTOP
  sudo make install
  ```

## 2. Compile and run

**Windows**: open `C:\raylib\w64devkit\w64devkit.exe`, `cd` into your project folder, then:
```
g++ paint.cpp helper.cpp -o paint_app.exe -IC:/raylib/raylib/src -LC:/raylib/raylib/src -lraylib -lopengl32 -lgdi32 -lwinmm
./paint_app.exe
```

**macOS**: open Terminal, `cd` into your project folder, then:
```
g++ -std=c++17 paint.cpp helper.cpp -o paint_app -I$(brew --prefix)/include -L$(brew --prefix)/lib -lraylib
./paint_app
```

**Linux**: open a terminal, `cd` into your project folder, then:
```
g++ -std=c++17 paint.cpp helper.cpp -o paint_app -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
./paint_app
```

If you add your own `.cpp` files, add them to the command, e.g. `g++ paint.cpp helper.cpp shapes.cpp ...`

## Helper functions at a glance

```cpp
bool display(Picture& img, int fps);   // show img; returns false when the window is closed
void close_display();                  // close the window yourself

Position get_mouse_pos();              // mouse .x and .y
bool is_mouse_left_down();             // held   (every frame)
bool is_mouse_left_pressed();          // clicked (once)
bool is_mouse_right_down();
bool is_mouse_right_pressed();

bool is_key_down(int key);             // held   (every frame), e.g. is_key_down('A')
bool is_key_pressed(int key);          // pressed (once),      e.g. is_key_pressed(257) for Enter

double get_time();                     // seconds since the window opened
```
The key code table is at the bottom of `helper.h` and at the end of the manual.

## Tips

- `img.pic[y][x][c]`: **row first, then column**. `(0,0)` is the **top-left** corner. `c` is 0 = red, 1 = green, 2 = blue (0–255).
- Keep your `Picture` variables **global** and pass them to functions **by reference** (`Picture& img`). A picture is about 3 MB.
- Always check that `x` and `y` are inside `0..W-1` and `0..H-1` before writing a pixel. The mouse can be outside the picture.
- Use `is_key_pressed` / `is_mouse_left_pressed` when something should happen **once** per press, and `..._down` when it should keep happening while held.
- Do not use `std::cin` inside the `display` loop. The window freezes while it waits.
- Esc does **not** close the window, so you can use it in your program.
- Test images must be **24-bit `.bmp`** files. To convert an image, use MS Paint *Save as > BMP picture > 24-bit Bitmap*, or GIMP *Export As > .bmp > 24 bits*.

## Common problems

| Problem | Fix |
|---------|-----|
| `raylib.h: No such file or directory` | raylib is not installed, or the `-I`/`-L` paths in the command are wrong. |
| `undefined reference to display(...)` | You forgot `helper.cpp` (or one of your files) in the `g++` command. |
| Program crashes at start | A `Picture` declared inside a function, or passed without `&`. Make it global. |
| Program crashes when clicking near the edge | You are writing outside the picture. Check bounds. |
| One key press does the action many times | Use `is_key_pressed` instead of `is_key_down`. |
| Image is upside-down / slanted / wrong colours | BMP rows are stored bottom-up, rows are padded to a multiple of 4 bytes, and pixels are stored as B, G, R. |

## Submission

Put your roll number in a comment at the very top of **every** file you write (e.g. `// Roll number: 26XXXXX`).
Leave the helper files unchanged; they do not need it. Keep all your source files (`.cpp`/`.h`, including the helper files) and any `.bmp` images you use
in a Git repository and push it to GitHub. **Submit the link to your repository** before the deadline.
Make sure the repository is accessible to the course staff. Do not commit `.exe` or other compiled files.

**Commit frequently.** Your commit history is used to see how your project progressed, and
**regular, meaningful commits carry marks**. A project pushed in one or two commits at the end
will lose these marks.

---

## My Project (fill this in)

**How to use my program (controls):**

- Compile with picture.cpp added to the command, for example `g++ paint.cpp picture.cpp helper.cpp -o paint_app.exe -IC:/raylib/raylib/src -LC:/raylib/raylib/src -lraylib -lopengl32 -lgdi32 -lwinmm`
- When the program starts, type the name of a 24-bit bmp file in the terminal (for example test.bmp) or type new for a white 800 by 600 canvas
- Keys only work while the paint window is selected
- Tools, press the key and then use the mouse: P pen, E eraser, L line, R rectangle, O circle, T triangle, A arc, C crop, W text
- Pen and eraser: hold the left mouse button and move
- Line, rectangle and crop: click two points
- Circle and arc: click the centre, then a point on the edge (the arc is the top half of the circle)
- Triangle: click the three corners
- Text: click where it should start, type letters, digits and spaces in the window, Backspace deletes, Enter draws it
- Changes to the whole picture: G grey, D red, N tint with the current colour, M mirror, B border, F frame, Z scale, X stretch
- B, F, Z and X ask for a number: type it in the window and press Enter, the terminal shows the number as you type
- 1 to 9 pick a colour (black, white, red, green, blue, yellow, orange, purple, brown) and right click picks the colour under the mouse
- Up and down arrows change the brush size, which is also the line thickness and the text size
- U undo, S save to output.bmp, Esc cancel, H show the controls again, Q quit

**Features that work:**

- Opening a 24-bit bmp file or starting with a blank canvas
- All the required functions: stretch, scale, crop, border, frame, mirror, text, shape, rectangle, circle, triangle, arc, line, read_number, tint, grey, red
- shape draws whichever shape tool is picked (line, rectangle, circle, triangle or arc) from the clicked points
- read_number reads a number typed in the window, so the window never freezes
- text uses a 5 by 7 font made of # and . patterns for A to Z and 0 to 9
- border paints the edge of the picture in the current colour, frame makes the picture bigger and puts a brown and gold frame around it
- scale changes the size by a percent and keeps the shape, stretch sets the width and height separately
- grey makes every pixel the average of its red, green and blue, red keeps only the red part, tint mixes every pixel half and half with the current colour

**Extra features (bonus):**

- Undo with U
- Saving the picture as output.bmp with S
- Eraser
- Right click colour picker
- The pen joins the mouse positions with lines, so fast strokes have no gaps
- Esc cancels a shape that is half clicked, a number or a text

**Known problems / things that do not work:**

- Shapes do not show a preview while you click the points, the shape appears after the last click
- Undo only remembers the last change
- Text only has capital letters, digits and spaces
- The picture can not be bigger than 1000 by 1000, so scale, stretch and frame stop at that size
- Only 24-bit bmp files stored bottom-up can be opened, any other file starts a blank canvas
