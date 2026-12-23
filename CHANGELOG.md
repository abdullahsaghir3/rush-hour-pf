# Changelog — Rush Hour Taxi (Midnight Neon City Edition)

All changes built inside `/home/waqasulhassan/Desktop/Abddullah game` starting from a copy of `/home/waqasulhassan/Desktop/Starter-Code.` (original `Starter-Code.` left untouched).

---

## Visual & UI/UX Redesign (Midnight Neon City)
- Applied the complete **Midnight Neon City** palette (`#111827` background, `#0F172A` panel, `#1E293B` elevated cards, `#263449` buildings, `#64748B` slate roads, `#CBD5E1` lane markings, `#06B6D4` cyan, `#C084FC` legible neon violet, `#F59E0B` amber passenger beacon, `#22C55E` emerald success, `#EF4444` warning red).
- Added safe rounded-UI primitives: `DrawFilledRoundRect()` (4-float RGBA wrapper preventing out-of-bounds `glColor4fv` reads in `util.cpp`), `DrawRoundBorder()` (matching corner geometry), `DrawFastCircle()` (20-segment smooth circle), `getBitmapTextWidth()` (exact centering/right-alignment via `glutBitmapWidth`), `DrawPanelCard()`, `DrawKeyCap()`, and hover-reactive `DrawButton()`.
- Redesigned **all 8 screens**:
  1. **Main Menu:** Animated skyline/highway backdrop, dual taxi crest flanking `20 x 20` badge, info pills, 4 interactive cards, rule summary strip.
  2. **Driver & Taxi Setup:** Blinking cursor input box, character counter, **live 64px top-down previews** of Yellow (Fast) and Red (Armored) taxis with Speed/Armor bars, `SELECTED` badge, clickable `Main Menu (ESC)` button, and `START SHIFT (ENTER)`.
  3. **Gameplay Map:** Merged multi-cell building blocks with neon roof trims and varied glowing windows, asphalt curbs, straight lane dashes, 4-way intersection crosswalks, planter trees, hazard X crates, pulsing amber waving passengers, distinct pink strolling pedestrians, emerald waving destination flag, and sleek rounded vehicles (armored steel bumpers on Red Taxi, checkered roof strip & status beacon on both taxis).
  4. **Top Header Bar & Modern Sidebar HUD:** Live destination compass (`DROP: NE (12 cells)` / `PASSENGER NEAR!`), driver/taxi card, score & timer bars, 2×2 stats (`Delivered`, `Other Cars`, `Waiting`, `Walking Peds`), passenger status banner, live **Penalties** hit breakdown (`Obs`, `Car`, `Ped`, total lost pts), clickable `MODE` toggle, keycap Controls card, and clickable `PAUSE [P]` / `MENU [M]` buttons.
  5. **Pause Overlay:** Semi-transparent dimmed modal with score/time snapshot and 3 clickable buttons.
  6. **Instructions & Rules:** Clean 2-column layout with keycaps, mini taxi previews, color-coded scoring table, win rule, and tips.
  7. **Leaderboard:** Top-5 table with rank colors (`#1` gold, `#2` silver, `#3` bronze), `VICTORY`/`SHIFT` status pills, and open-slot placeholders.
  8. **Victory & Game Over:** Banner header, driver/taxi preview strip, 2×2 summary stat cards, and 3 clickable buttons (`Restart`, `Leaderboard`, `Main Menu`).

## Gameplay & Architecture Upgrades
- Added **roaming street pedestrians** (`MAX_PEDESTRIANS = 2`, `UpdatePedestrians()`, `DrawPedestrian()`) with `-5` penalty, safe-zone protection, and Auto-Drive avoidance.
- Added **`ShiftStats` penalty & overtake tracking** (`obstacleHits`, `carHits`, `pedestrianHits`, `overtakesCount`, `totalPenaltyPoints`) surfaced live in the sidebar and end screens.
- Added **top-layer `DrawActionPrompts()`** that places `"SPACE"` / `"DROP!"` badges on the opposite side of the passenger/flag from the player taxi so prompts are never occluded or clipped.
- Separated `CheckCollision()` cleanly from `MoveTaxi()` and `PickupPassenger()`/`DropPassenger()` from `performSpaceAction()`.
- Added **real dynamic memory allocation** (`int **board` and resizable `ScoreEntry *leaderboard`) with `cleanupDynamicMemory()` registered via `atexit()` and zero leaks.
- Introduced beginner-friendly **structs** (`ButtonRect`, `TrafficCar`, `Pedestrian`, `Passenger`, `PopupMessage`, `ScoreEntry`, `ShiftStats`) while keeping code modular and easy to explain.
- Added clickable **hover/click support on every screen**, including zero-window-size division guards in `scaleWindowToCanvas()`.
- Updated `Makefile` with explicit `util.o` / `game.o` header dependencies while keeping `util.h`, `util.cpp`, `CImg.h`, and `install-libraries.sh` unmodified.

## Visual QA Fixes (From Screenshot Inspection)
1. Caught square corners poking outside rounded cards — replaced `DrawBoxOutline` with `DrawRoundBorder` inside `DrawPanelCard`, `DrawButton`, `DrawKeyCap`, and `DrawActionPrompts`.
2. Caught `"SPACE"` prompt occluded underneath player taxi when positioned north of passenger — moved to dedicated `DrawActionPrompts()` top pass with smart opposite-side placement.
3. Caught floating neon streak overlapping bottom card edges — moved highway ribbons into outer top (`y = 794`) and bottom (`y = 22`) margins with subtle dashed markings.
4. Tuned purple accent `#A855F7` → `#C084FC` for higher contrast on dark `#1E293B` cards, smoothed intersection asphalt & lane dashes flanking setup taxi previews.

## Review & Bug-Fix Pass
1. **Fixed Mesa immediate-mode alpha leak on opaque geometry:** Added `DrawSolidRect()`, `DrawSolidLine()`, and `DrawSolidTriangle()` using explicit `glColor4f(..., 1.0f)`, updated `DrawTextAt()` to use `glColor4f(..., 1.0f)`, and reset `glColor4f(1.0f, 1.0f, 1.0f, 1.0f)` at the end of every semi-transparent primitive. Eliminated patchy 25%–80% darkened roads and dimmed building windows across the entire 20×20 city map (confirmed uniform `(100,116,139)` / `(93,109,131)` asphalt via pixel audit).
2. **Fixed edge-row prompt overlap onto player taxi:** Added `rectOverlapsCell()`, `computePromptBadgePos()`, and `drawPromptBadgeAt()` so `"SPACE"` / `"DROP!"` badges shift cleanly sideways when vertical clamping collides with the player taxi (e.g. passenger on row `19`, player on row `18`).
3. **Fixed 16 remaining square outlines on rounded elements:** Replaced `DrawBoxOutline` with matching `DrawRoundBorder` on `TopBar`, `Sidebar`, `MainMenu` pills/crest, `TaxiPreviewCard` `SELECTED` badge, `SetupScreen` input box, `Leaderboard` status pills, `Obstacle`, `DropoffMarker`, `FloatingPopups`, `GameMap` frame, and `DrawVehicleGraphic()` chassis.
4. **Fixed End Screen header strip overflow:** Widened card from `520px` to `640px` and centered vehicle + driver string dynamically so 12 wide chars (`WWWWWWWWWWWW`) fit with generous margins.
5. **Fixed empty Setup name input UX & low-contrast badges:** Displays muted `"Type name (default: Driver)"` when `playerName` is empty instead of `"Driver_"` beside `0 / 12 chars`, updated hint to include `Space`, and changed `SELECTED` / `VICTORY` badge text to crisp `COL_TEXT`.
6. **Fixed `sanitizePlayerName()`, `LoadLeaderboard()`, and `addPopup()` edge cases:** Trims outer whitespace, collapses internal runs to `'_'`, defaults whitespace-only input to `"Driver"`, parses leaderboard lines via `getline` + `stringstream` (skipping malformed lines instead of aborting), and evicts the oldest popup slot when all `8` slots are full.
7. **Eliminated hardcoded rule strings in UI:** Main Menu, Setup cards, Sidebar, Instructions, and End Screen now format rewards, penalties, win score, time limit, safe radius, and max traffic dynamically from `EASY VIVA CONFIG` constants.
8. **Synced documentation & expanded self-tests:** Updated all 8 docs to exact `game.cpp` line numbers and expanded `runSelfTests()` from `14` to **`15` passing test groups**.

## Verification & Documentation
- Compiled cleanly with `make clean && make` (**zero warnings in `game.cpp`**).
- Ran `make test` (`./game --test`): **`15 passed, 0 failed`**.
- Ran **AddressSanitizer + UndefinedBehaviorSanitizer** (`-fsanitize=address,undefined`) on the final `game.cpp` + `util.cpp`: **`15 passed, 0 failed`**, zero leaks, zero UB, zero warnings in `game.cpp`.
- Visually captured and inspected all screens (`Menu`, `Setup` empty & 12-char, `Leaderboard` empty & full, `Instructions`, `Gameplay` edge-row prompt & onboard/popups, `Paused`, `Victory`, `Game Over`) via temporary `glReadPixels` harness (removed cleanly afterward).
- Authored and verified all 8 documentation guides: `README.md`, `PROJECT_ARCHITECTURE.md`, `FUNCTION_REFERENCE.md`, `LIBRARY_REFERENCE.md`, `CPP_CONCEPTS_GUIDE.md`, `GAMEPLAY_RULES.md`, `VIVA_PREPARATION.md`, and `CHANGELOG.md`.
