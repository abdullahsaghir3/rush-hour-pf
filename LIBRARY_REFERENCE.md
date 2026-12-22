# Library & Header Reference

Every external library, header file, and linker flag used by **Rush Hour Taxi** — explained in plain English.

---

## 1. Local Project Headers & Files

| File | Role | Modified? |
| --- | --- | --- |
| `util.h` | Declares `colors[]`, `ColorNames`, `KEY_ESC`, `Num2Str()`, `InitRandomizer()`, and OpenGL drawing helpers (`DrawRectangle`, `DrawSquare`, `DrawTriangle`, `DrawLine`, `DrawRoundRect`, `DrawCircle`, `DrawString`) | **No** (unchanged teacher file) |
| `util.cpp` | Implements the functions declared in `util.h` | **No** (unchanged teacher file) |
| `CImg.h` | Image loading library included internally by `util.h` for `ReadImage()` (not directly used by gameplay rendering; accounts for compiler warnings inside `CImg.h` under GCC 15) | **No** (unchanged teacher file) |

### Important `util.cpp` Quirks Handled by `game.cpp`
1. **`DrawRoundRect()` expects `float[4]` RGBA:** `util.cpp` line `253` calls `glColor4fv(color)`. Always use `DrawFilledRoundRect()` in `game.cpp` instead of passing a `float[3]` color array directly to `DrawRoundRect()`.
2. **`DrawString()` draws at `z = 1`:** `util.cpp` line `195` uses `glRasterPos3f(x, y, 1)`. That is why `SetCanvasSize()` uses `glOrtho(0, width, 0, height, -2, 2)` instead of `(-1, 1)` so text never disappears.
3. **`DrawCircle()` uses `722` segments:** Fine for 1–2 big shapes, but slow if called dozens of times per frame. `game.cpp` provides `DrawFastCircle()` (`20` segments) for crisp, fast indicators and lights.
4. **`DrawRectangle()` subtracts `1` from width/height:** Always pass `width >= 1` and `height >= 1`.
5. **Alpha state persistence with `glColor3fv()` on Mesa Intel UHD 620:** Calling `util.cpp`'s `DrawRectangle()`/`DrawLine()`/`DrawTriangle()` after `glColor4f(..., alpha < 1.0f)` leaked the stale alpha value into opaque roads and building windows. `game.cpp` uses `DrawSolidRect()` / `DrawSolidLine()` / `DrawSolidTriangle()` with explicit `glColor4f(..., 1.0f)` and resets `glColor4f(1, 1, 1, 1)` after every semi-transparent primitive.

---

## 2. C++ Standard Library Headers (in `game.cpp`)

| Header | What We Use From It |
| --- | --- |
| `<cmath>` | `abs()`, `cosf()`, `sinf()` for Manhattan distance and circle/rounded-border math |
| `<cstdio>` | `remove()` inside `runSelfTests()` to clean up temporary leaderboard test files |
| `<cstdlib>` | `rand()`, `exit()`, `atexit()` |
| `<fstream>` | `ifstream` (`LoadLeaderboard`) and `ofstream` (`SaveLeaderboard`) for `highscores.txt` |
| `<iostream>` | `cout` / `endl` for headless self-test output |
| `<sstream>` | `stringstream` for robust line-by-line leaderboard parsing (skips malformed lines) |
| `<string>` | `string`, `.empty()`, `.size()`, `.pop_back()` for driver name, menus, status text |

---

## 3. System Graphics Libraries (`Makefile` `LIBS` flags)

Installed once via `bash install-libraries.sh` (`make freeglut3-dev glew-utils libglew-dev libfreeimage-dev`).

| Linker Flag | Library | Role in Game |
| --- | --- | --- |
| `-lglut` | FreeGLUT | Creates window, runs `glutMainLoop()`, handles keyboard/mouse/reshape/timer callbacks, renders bitmap fonts (`glutBitmapCharacter`, `glutBitmapWidth`) |
| `-lGLU` | OpenGL Utility Library | Helper companion library required by the starter `Makefile` |
| `-lGL` | OpenGL | Draws all 2D primitives (`glBegin`, `glEnd`, `glVertex2f`, `glColor4f`, `glOrtho`, `glViewport`, alpha blending) |
| `-lX11` | X Window System | Linux windowing backend used by FreeGLUT |
| `-lfreeimage` | FreeImage | Linked by starter `Makefile` for `util.cpp`'s `ReadImage()` |
| `-pthread` | POSIX Threads | Threading support required by system graphics/FreeImage libs |

---

## 4. FreeGLUT Bitmap Fonts Used

| Font Constant | Approximate Height | Where Used |
| --- | --- | --- |
| `GLUT_BITMAP_TIMES_ROMAN_24` | 24 px | Hero screen titles (`RUSH HOUR TAXI`, `DRIVER & TAXI SETUP`, `VICTORY!`), big end-screen stats, driver name input box |
| `GLUT_BITMAP_HELVETICA_18` | 18 px | Subtitles, menu buttons, score/timer readouts, leaderboard rows, card titles |
| `GLUT_BITMAP_HELVETICA_12` | 12 px | Top compass objective, sidebar labels, popups, descriptions, instructions rows |
| `GLUT_BITMAP_HELVETICA_10` | 10 px | Keycap labels, `"SPACE"`/`"DROP!"` prompts, mini stat labels, `SELECTED`/`VICTORY` badges |

---

## 5. Compiler Warnings Note

Running `make` compiles `game.cpp` with **zero warnings in `game.cpp` itself**. The verbose warnings shown in the terminal come from the unmodified teacher files `util.h` (`M_PI` redefined, unused `colors[]`) and `CImg.h` (older C++ template code compiled under GCC 15). Do not edit `CImg.h` or `util.h`.
