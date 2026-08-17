# Smell Audit — Lab-1 head (`feat/multiplayer`)

- **Commit audited:** `6722b9d` "Add second snake with WASD controls and collision checks", file `main.cpp` (643 lines, two-player)
- **Skills used:** `detect-code-smells`, calibrated with `review-accuracy-calibration` (C4–C1), C++ lens from `cpp-review-patterns`
- **Mode:** Report only. No code was edited.
- **Baseline:** compared against `lab2_3/audits/main.md`. Each row is tagged **introduced** (new in this PR), **untouched** (present in `main` too), or **worsened** (present before, made bigger by this PR).

| # | Smell | Category | `file:line` | Confidence | Severity | vs. main |
|---|-------|----------|-------------|------------|----------|----------|
| L1 | **"How many snakes" is hardcoded everywhere** — `snake1`/`snake2` are handled as separate literals in `ensureFoodNotOnSnake` (322), `update` (352-372), `render` (7 cell blocks), `reset` (589-590). Adding a 3rd snake = editing ~15 sites | Change Preventer (Shotgun Surgery) | `main.cpp:322` | C4 | HIGH | **introduced** |
| L2 | **Parallel data clumps** — `snake1`/`snake2` and `score1`/`score2` always travel and mutate together but are stored as separate scalars | Bloater (Data Clumps) | `main.cpp:292` | C3 | MEDIUM | **introduced** |
| L3 | **Type Code** — `int loser` uses magic values `0/1/2/3` (needs a comment to explain: none/p1/p2/both) instead of an enum | OO Abuser | `main.cpp:296` | C3 | MEDIUM | **introduced** |
| L4 | **Duplicated collision logic** — identical wall-bounds check written once per snake (`head1` at 361, `head2` at 364); self- and cross-checks likewise paired | Dispensable (Duplicate Code) | `main.cpp:361` | C3 | MEDIUM | **introduced** |
| L5 | **Long Method** — `render()` is still ~186 lines, now with a two-snake OR added to every cell test | Bloater | `main.cpp:398` | C4 | HIGH | **worsened** |
| L6 | **Duplicate Code** — the cell-symbol `if/else` block, now `snake1.getHead()==c \|\| snake2.getHead()==c ...`, is copy-pasted 7× | Dispensable | `main.cpp:448` | C4 | HIGH | **worsened** |
| L7 | **Large Class / Divergent Change** — `GameBoard` still mixes rules, rendering, input, and file I/O, now with more state | Change Preventer | `main.cpp:287` | C3 | MEDIUM | **untouched** |
| L8 | **Dead Code** — `if (firstRender || true)` still unconditionally true | Dispensable | `main.cpp:404` | C4 | LOW | **untouched** |
| L9 | **Redundant / costly call** — `system("cls")` after `clearScreen()` on game over | Dispensable | `main.cpp:408` | C3 | MEDIUM | **untouched** |
| L10 | **Magic Numbers** — `score1 += 10`, `sleepMs(250/10)`, spawn offsets `GRID_SIZE/2 ± 4`, row cases | Bloater | `main.cpp:387` | C3 | MEDIUM | **untouched** |

## Summary

The second-snake PR added the feature by duplication, not abstraction. It introduced four new smells (L1–L4), the worst being L1 at `main.cpp:322`: the number of snakes is written implicitly in ~15 places. It also worsened the two pre-existing bloaters at `main.cpp:398` and `main.cpp:448` (L5, L6) by threading a second snake through every duplicated block, and left every other `main` smell untouched (L7–L10 at `main.cpp:287` onward). No pre-existing smell was removed. L1 is the finding that Part D's commit 3 refactor will target.
