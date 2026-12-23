# Project Architecture — Rush Hour Taxi

This document explains how all files fit together, how the game runs from `main()`, how data flows through the state machine, and how coordinates map between array indices, logical canvas pixels, and physical window pixels.

---

## 1. File Communication Overview

```
Makefile
 ├── compiles util.cpp (includes util.h -> CImg.h, GL/glew.h, GL/freeglut.h) -> util.o
 ├── compiles game.cpp (includes util.h + standard C++ headers)                -> game.o
 └── links util.o + game.o + OpenGL/GLUT/X11/FreeImage/pthread                 -> ./game

Runtime File I/O:
  ./game  <── reads/writes ──>  highscores.txt  (via ifstream / ofstream)
```

- `util.h` / `util.cpp` / `CImg.h` stay **100% unmodified** from the Department of Computing starter template.
- `game.cpp` is organized into **14 clearly separated sections** so gameplay logic never gets mixed inside OpenGL drawing functions:

| Section | Lines (approx.) | Responsibility |
| --- | --- | --- |
| Easy Viva Config & Palette | `33–120` | Dimensions, timer, penalties, and Midnight Neon RGB `float[3]` arrays |
| Constants & Structs | `122–333` | States, directions, cell codes, collision codes, structs, button geometry |
| Section 1: Dynamic Memory | `336–456` | `allocateBoard`, `freeBoard`, `allocateLeaderboard`, `ensureLeaderboardCapacity`, `cleanupDynamicMemory` |
| Section 2: Helpers | `459–583` | Coordinate conversion, RNG, time formatting, name sanitization, bounds & `getCellPtr` |
| Section 3: Leaderboard I/O | `586–671` | `sortLeaderboardDescending`, `LoadLeaderboard`, `SaveLeaderboard` |
| Section 4: Map & Popups | `674–876` | BFS connectivity, `initializeBoard`, `placeCityBlock`, popup spawning/animation |
| Section 5: Taxi & Entities | `879–995` | `selectTaxiType`, `UpdateScore`, entity counters, `isCellOpenForEntity` |
| Section 6: Traffic & Peds | `998–1189` | `spawnTrafficCar`, `UpdateTraffic`, `spawnPedestrian`, `UpdatePedestrians` |
| Section 7: Passengers | `1192–1366` | `SpawnPassenger`, `spawnDropoffZone`, `PickupPassenger`, `DropPassenger` |
| Section 8: Movement & Timer | `1369–1700` | `CheckCollision`, `MoveTaxi`, `findBestAutoDir`, `stepAutoDrive`, `UpdateTimer`, `startGame` |
| Section 9: UI Primitives | `1703–1973` | Safe rounded rects, opaque `DrawSolid*` helpers, rounded borders, fast circles, measured text, buttons, keycaps |
| Section 10: Map & Vehicles | `1976–2485` | `DrawRoadTile`, `DrawBuilding`, `DrawTree`, `DrawObstacle`, `DrawPassenger`, `DrawPedestrian`, `DrawDropoffMarker`, `DrawActionPrompts`, `DrawVehicleGraphic`, `DrawGameMap` |
| Section 11: HUD & Screens | `2488–3214` | `DrawTopBar`, `DrawSidebar`, `DrawBackdropCity`, `DrawMainMenu`, `DrawSetupScreen`, `DrawLeaderboardScreen`, `DrawInstructionsScreen`, `DrawPauseOverlay`, `DrawEndScreen` |
| Section 12: Callbacks | `3217–3494` | `SetCanvasSize`, `ReshapeWindow`, `GameDisplay`, keys, timer, mouse scaling/clicks |
| Section 13: Self-Tests | `3497–3896` | 15 headless unit & integration tests (`./game --test`) |
| Section 14: `main()` | `3899–3935` | `atexit` registration, `--test` branch, memory init, GLUT setup & `glutMainLoop()` |

---

## 2. How the Game Starts

1. `main()` registers `atexit(cleanupDynamicMemory)` so heap allocations are always freed on exit.
2. If launched as `./game --test`, `runSelfTests()` runs all 15 checks and exits without opening any window.
3. Otherwise:
   - `InitRandomizer()` seeds `rand()` with current time.
   - `allocateBoard()` allocates `20 × 20` heap cells (`int **board`).
   - `allocateLeaderboard(MAX_HIGH_SCORES)` allocates dynamic `ScoreEntry *leaderboard`.
   - `LoadLeaderboard("highscores.txt")` reads existing saved scores.
   - `initializeBoard()` builds the connected 20 × 20 city layout.
   - `glutInit` creates a `1280 × 1054` window mapped onto a `1020 × 840` logical OpenGL canvas (`glOrtho(0, 1020, 0, 840, -2, 2)`).
   - Registers callbacks (`GameDisplay`, `ReshapeWindow`, `NonPrintableKeys`, `PrintableKeys`, `MouseClicked`, `MouseMoved`, `MousePressedAndMoved`, `Timer`).
   - `glutMainLoop()` hands execution to FreeGLUT's event loop.

---

## 3. Screen State Machine (`gameState`)

```
                    ┌──────────────────────────────────────────┐
                    ▼                                          │
              [STATE_MENU (0)]                                 │
          ┌─────┬───────┴────────┬───────────┐                 │
     [1]/Click [2]/Click     [3]/Click   [4]/ESC               │
          │     │                │           └──> exitGame()   │
          ▼     ▼                ▼                             │
   [STATE_SETUP] [LEADERBOARD] [INSTRUCTIONS] ──(M/ESC/Back)───┘
          │                                                    ▲
     Enter/Start Shift                                         │
          ▼                                                    │
   [STATE_PLAYING (4)] <──P/Resume──> [STATE_PAUSED (5)] ──────┤
          │ (timeRemaining == 0)                               │
          ├── score >= 100 ──> [STATE_WIN (6)]  ──(R/L/M)──────┤
          └── score <  100 ──> [STATE_LOSE (7)] ──(R/L/M)──────┘
```

---

## 4. Coordinate Systems (Crucial for Viva!)

The project translates between **three** coordinate systems:

1. **Grid Coordinates `(row, col)`:**
   - Top-left cell is `(0, 0)`. Bottom-left taxi start cell is `(19, 0)`.
   - `row` increases downward (`DIR_UP` is `row - 1`, `DIR_DOWN` is `row + 1`).
2. **Logical OpenGL Canvas `(glX, glY)` (`1020 × 840`):**
   - Bottom-left is `(0, 0)`, top-right is `(1020, 840)`.
   - `colToPixelX(col) = 24 + col * 36`
   - `rowToPixelY(row) = 24 + (19 - row) * 36`
   - Notice `z` range is `[-2, 2]` so `DrawString()` / `DrawTextAt()` at `z = 1` never clips!
3. **Physical Window Mouse Coordinates `(wx, wy)` (e.g., `1280 × 1054` or resized fullscreen):**
   - Origin `(0, 0)` is top-left of window.
   - `scaleWindowToCanvas()` maps mouse clicks cleanly to logical coordinates:
     - `glX = (wx * WINDOW_WIDTH) / currentWinW`
     - `glY = WINDOW_HEIGHT - ((wy * WINDOW_HEIGHT) / currentWinH)`

---

## 5. Painter's Render Order (`GameDisplay`)

During `STATE_PLAYING` / `STATE_PAUSED`, layers draw back-to-front so nothing hides critical prompts:

1. `DrawGameMap()` — neon border, asphalt road tiles, curbs/crosswalks, buildings, trees, obstacles, waiting passengers, Green Flag, roaming pedestrians.
2. `DrawTrafficCar()` — all active colorful AI traffic vehicles.
3. `DrawTaxi()` — player's Yellow or Red Taxi.
4. `DrawActionPrompts()` — smart `"SPACE"` / `"DROP!"` pills placed away from the taxi so they are never covered.
5. `DrawFloatingPopups()` — rising `+10 DROP!`, `+1 PASS`, `-4 pts` pills.
6. `DrawTopBar()` — header bar, compass direction objective, mode indicator.
7. `DrawSidebar()` — driver card, score bar, timer bar, 2×2 stats, passenger status, penalties breakdown, clickable Mode button, keycaps, Pause/Menu buttons.
8. `DrawPauseOverlay()` — dimmed translucent modal when paused.

---

## 6. Safe `DrawRoundRect` & Opaque `DrawSolid*` Notes

- In the unmodified `util.cpp` (`line 253`), `DrawRoundRect` calls `glColor4fv(color)` (expecting **4** floats: R, G, B, A). Passing a `float[3]` color array directly would read 1 garbage float out of bounds for alpha! Our helper `DrawFilledRoundRect()` in `game.cpp` (`line 1711`) always constructs a safe `float rgba[4]` array and clamps the corner radius before calling `DrawRoundRect()`.
- On **Mesa Intel UHD 620** (`Mesa 26.0.8`), mixing `glColor4f(..., alpha < 1.0f)` with `util.cpp`'s `glColor3fv()` (`DrawRectangle`, `DrawLine`, `DrawTriangle`) in the same GL batch caused `glColor3fv()` to inherit the preceding draw's alpha (making asphalt roads and building windows look patchy/dim). Our helpers `DrawSolidRect()` (`line 1729`), `DrawSolidLine()` (`line 1748`), and `DrawSolidTriangle()` (`line 1763`) pass explicit `glColor4f(..., 1.0f)`, and every alpha helper resets `glColor4f(1.0f, 1.0f, 1.0f, 1.0f)` upon exit.
