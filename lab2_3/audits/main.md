# Smell Audit — `main` (original code as received)

- **Commit audited:** `6068bd8` (`main`), file `main.cpp` (598 lines, single-player)
- **Skills used:** `detect-code-smells`, calibrated with `review-accuracy-calibration` (C4–C1), C++ lens from `cpp-review-patterns`
- **Mode:** Report only. No code was edited.
- **Confidence key:** C4 certain · C3 high · C2 medium · C1 low (C1 investigated, not reported)

| # | Smell | Category | `file:line` | Confidence | Severity | Note |
|---|-------|----------|-------------|------------|----------|------|
| M1 | **Long Method** — `render()` is ~186 lines and does header, grid, controls panel, and game-over screen | Bloater | `main.cpp:357` | C4 | HIGH | Measurable: one method, one screen's worth of responsibilities |
| M2 | **Duplicate Code** — the cell-symbol `if/else` (head→🐍, body→🔵, food→🍎, else→▒▒) is copy-pasted 7× inside `render()` | Dispensable | `main.cpp:407` | C4 | HIGH | Also at 422, 440, 466, 482, 500, 520 — identical blocks |
| M3 | **Large Class / Divergent Change** — `GameBoard` owns game rules, rendering, input, *and* high-score file I/O | Change Preventer | `main.cpp:279` | C3 | MEDIUM | Four reasons to change one class; rendering + persistence should live elsewhere |
| M4 | **Dead Code** — `if (firstRender || true)` is unconditionally true; the `firstRender` check is unreachable | Dispensable | `main.cpp:363` | C4 | LOW | `|| true` makes the guard meaningless |
| M5 | **Redundant / costly call** — `system("cls")`/`system("clear")` runs *after* `clearScreen()` already cleared, spawning a shell every game-over frame | Dispensable | `main.cpp:367` | C3 | MEDIUM | Duplicates work just done; `system()` is slow and a security smell |
| M6 | **Magic Numbers** — `score += 10`, `sleepMs(250)`, `sleepMs(10)`, and hardcoded row cases (`y < 8`, `y == 10/11`) | Bloater (Primitive Obsession) | `main.cpp:351` | C3 | MEDIUM | Unnamed constants scattered across `update()`, `main()`, `render()` |
| M7 | **Feature Envy** — `render()` and `ensureFoodNotOnSnake()` reach into `Snake`/`Food` through getters far more than they use `GameBoard`'s own state | Coupler | `main.cpp:309` | C2 | LOW | Plausible, but a coordinator touching entities is partly expected — flagged, not blocking |
| M8 | **Comments as deodorant** — `// Row 9`, `// Row 10`, `// Remaining rows (11-19)` narrate `render()` because the method is too long to read | Dispensable | `main.cpp:465` | C2 | LOW | Symptom of M1; comment text would become method/loop names after Extract Method |

## Summary

The original is a single 598-line file with one dominant problem: `render()` at `main.cpp:357` is a bloated method built on the copy-pasted cell block at `main.cpp:407` (M1 + M2), and `GameBoard` at `main.cpp:279` mixes rules, rendering, and persistence (M3). Everything else (M4–M8) is lower-severity and mostly a consequence of those two. Nothing here is a correctness bug — these are maintainability smells.
