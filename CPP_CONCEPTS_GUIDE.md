# C++ Concepts Guide — First-Semester Programming Fundamentals

This guide shows **exactly where** every required C++ concept is used in `game.cpp` and **why** it is genuinely useful (never forced!).

---

## 1. Functions (Modular Design)
- **Why:** Splitting code into small single-purpose functions keeps gameplay rules completely separate from drawing code.
- **Examples in `game.cpp`:**
  - Logic: `CheckCollision()` (`line 1376`), `MoveTaxi()` (`line 1406`), `PickupPassenger()` (`line 1306`), `DropPassenger()` (`line 1334`), `UpdateTimer()` (`line 1620`).
  - Rendering: `DrawGameMap()` (`line 2419`), `DrawBuilding()` (`line 2046`), `DrawVehicleGraphic()` (`line 2290`), `DrawSidebar()` (`line 2545`).
  - Reuse win: `DrawVehicleGraphic()` renders **36px** gameplay cars, **44px** instructions icons, **52px** menu emblems, and **64px** setup previews with zero duplicated code!

---

## 2. Structures (`struct`)
- **Why:** Groups related properties of one object cleanly instead of juggling 5–6 separate parallel arrays.
- **Defined at `lines 161–209`:**
  - `ButtonRect` — `{x, y, w, h}` UI hit-test box.
  - `TrafficCar` — `{row, col, dir, colorIndex, overtakeCooldown, active}`.
  - `Pedestrian` — `{row, col, dir, active}`.
  - `Passenger` — `{row, col, active}`.
  - `PopupMessage` — `{text, x, y, ticks, kind}`.
  - `ScoreEntry` — `{name, score}`.
  - `ShiftStats` — `{obstacleHits, carHits, pedestrianHits, overtakesCount, totalPenaltyPoints}`.

---

## 3. 1D Arrays & 2D Arrays
- **1D Arrays:**
  - `MENU_BUTTONS[4]` (`line 226`), `passengers[MAX_PASSENGERS]`, `trafficCars[MAX_AI_CARS]`, `pedestrians[MAX_PEDESTRIANS]`, `popups[MAX_POPUPS]`.
  - Direction offset tables `dr[4] = {-1, 1, 0, 0}` and `dc[4] = {0, 0, -1, 1}` inside BFS and movement helpers.
  - BFS queues `qRow[400]` and `qCol[400]`.
- **2D Arrays (Both Static & Dynamic!):**
  - **Static `const int CITY_BLOCKS[23][4]`** (`line 255`): stores building rectangles `{startRow, startCol, height, width}`.
  - **Static stack 2D arrays** inside BFS: `bool visited[20][20]` (`line 687`) and `int dist[20][20]` (`line 1499`).
  - **Dynamic heap 2D array `int **board`** (`line 281`): holds the live `20 × 20` city grid cells (`CELL_EMPTY`, `CELL_BUILDING`, `CELL_TREE`, `CELL_BOX`, `CELL_PASSENGER`, `CELL_DROPOFF`).

---

## 4. Pointers (4 Clear, Safe Patterns)
Every pointer in `game.cpp` guards against `nullptr` before dereferencing!

### Pattern A — Bounds-Safe Cell Pointer: `int *getCellPtr(int row, int col)` (`line 576`)
```cpp
int *getCellPtr(int row, int col) {
    if (board == nullptr || !isInsideBoard(row, col)) {
        return nullptr;
    }
    return &board[row][col];
}
```
- **Why:** If code passes `(-1, 0)` or `(20, 5)`, it gets `nullptr` instead of crashing or corrupting memory!

### Pattern B — Pass-by-Pointer Output Parameters
- `UpdateScore(int *scorePtr, int delta)` (`line 905`): called with `&score` so it updates the real `score` variable in memory AND triggers the matching popup.
- `scaleWindowToCanvas(int wx, int wy, int *outGlX, int *outGlY)` (`line 3399`): returns **two** converted coordinate values back to the caller cleanly!
- `computePromptBadgePos(...)` (`line 2207`): returns non-overlapping badge `(px, py)` coordinates via pointers.

### Pattern C — Pointer Arithmetic Over Struct Arrays (`UpdateTraffic`, `line 1043`)
```cpp
TrafficCar *carPtr = trafficCars;
TrafficCar *cur = carPtr + i;   // advances by i * sizeof(TrafficCar) bytes
cur->row += dr[targetD];
```
- Same pattern used for roaming pedestrians in `UpdatePedestrians()` (`line 1155`).

### Pattern D — Pointers to Read-Only Constants (`selectTaxiType`, `line 888`)
```cpp
const int *activeObsPenaltyPtr = &YELLOW_OBS_PENALTY;
const int *activeCarPenaltyPtr = &YELLOW_CAR_PENALTY;
```
- Switching between Yellow and Red Taxi simply re-aims these pointers to `&RED_OBS_PENALTY` (`2`) or `&YELLOW_OBS_PENALTY` (`4`).
- Using `const int *` guarantees collision code can **read** the penalty without ever accidentally **modifying** the constant rule!

---

## 5. Dynamic Memory Allocation (`new` / `new[]` / `delete[]`)
Two heap structures are managed cleanly with zero leaks (verified with **AddressSanitizer / LeakSanitizer**):

1. **Dynamic 2D City Grid (`int **board`)** — `allocateBoard()` (`line 346`) & `freeBoard()` (`line 369`):
   ```cpp
   board = new int*[BOARD_ROWS];
   for (int r = 0; r < BOARD_ROWS; r++) {
       board[r] = new int[BOARD_COLS];
   }
   ```
   Freed in reverse order (each row first, then outer array, then `board = nullptr`).

2. **Dynamic Resizable Leaderboard (`ScoreEntry *leaderboard`)** — `allocateLeaderboard()` (`line 386`), `ensureLeaderboardCapacity()` (`line 405`), `freeLeaderboard()` (`line 430`):
   - Allocates initial capacity `5`.
   - If `highscores.txt` contains more entries than fit, allocates a `2×` larger array, copies existing entries, calls `delete[]` on the old array, and swaps the pointer!

3. **Leak Prevention:**
   - `atexit(cleanupDynamicMemory)` registered on the very first line of `main()` (`line 3903`).
   - `exitGame()` (`line 453`) cleans up explicitly before `exit(0)`.
   - `runSelfTests()` test #15 (`line 3887`) asserts `board == nullptr && leaderboard == nullptr`.

---

## 6. File Handling (`<fstream>` & `<sstream>`)
- **`LoadLeaderboard("highscores.txt")`** (`line 615`): opens `ifstream`, handles missing file cleanly, reads line-by-line via `getline()` + `stringstream` (skipping malformed lines without aborting), dynamically grows array if needed, sorts descending.
- **`SaveLeaderboard("highscores.txt", name, score)`** (`line 649`): reloads existing scores, adds the finished shift score, sorts descending, writes up to Top `5` lines via `ofstream`.
- Backwards-compatible with the existing `highscores.txt` format (`Driver 20`, `waqas -8`).

---

## 7. Loops, Conditionals & Input Handling
- **Loops:** `for` loops iterate grids, entities, menus, buttons, keycaps, sorting, and test trials; `while` loops run BFS queues and file reads.
- **Conditionals:** `if / else if / else` dispatch screen states, collisions, taxi traits, timer color stages (`> 60s` green, `<= 60s` amber, `<= 30s` red), and button hover/click actions.
- **Input Handling:**
  - `NonPrintableKeys()` handles arrow keys across Menu, Setup, and Gameplay.
  - `PrintableKeys()` handles typing driver names, `Enter`, `Tab`, `Backspace`, `SPACE`, `A`, `P`, `R`, `L`, `M`, `ESC`, and `W/S/D`.
  - `MouseMoved()` & `MouseClicked()` handle live hover lighting and clicks on every screen after resizing coordinates properly.
