# Lab 2_3 — Binary Souls

---

## 1. Tool and install route — [3]

| | |
|---|---|
| Agent used for run 2 | Claude Code (Opus 4.8) |
| `ubiquitous-language` install route | `~/.claude/skills` (copied from course repo) |
| `refactoring/` pack install route | `~/.claude/skills` (contents of `skills/refactoring/` copied in) |

If anything would not install, say what failed here. The paste fallback is a documented
route and costs no marks.

All skills installed cleanly to `~/.claude/skills/`; no paste fallback was needed. The
course content was cloned to `it643-content/`; the lab template and checker live at
`it643-content/docs/labs/lab2_3/` (not `lab2_3/` as in the assignment's example command),
so paths were adapted accordingly. Installed skills: `ubiquitous-language`, plus the
refactoring pack — `detect-code-smells`, `review-accuracy-calibration`, `cpp-review-patterns`,
`refactoring-decision-matrix`, and the `refactor-*` family. No orchestrator tool was found
upstream, so none was used.

---

## 2. What I changed in the glossary — [4]

We ran the skill on the `main` code and then read through what it produced. The changes we made:

- It invented terms that aren't in the code at all — Level, Obstacle, Lives, Power-up. This Snake has none of those, so we deleted them.
- It had put Position and GameBoard down as domain terms, but those are just the code's class names. We moved them into the Code-drift table (as Cell and Board) instead of treating the code's names as the real vocabulary.
- It missed two gaps: there's no Player type and no Winner in the code — right now a "player" is just the snake, and single-player has no opponent to win against. We marked both as (absent) since the second player comes later.
- We cut every definition down to one line and split the word "snake", which was being used both for the class and for the person playing it.

---

## 3. Smell delta — [6]

Reports: `lab2_3/audits/main.md` (the code as you received it) and `lab2_3/audits/lab1-head.md`
(after your Lab-1 PR).

Lab-1 head audited is `feat/multiplayer` (commit `6722b9d`, "Add second snake with WASD
controls and collision checks") — the PR that adds the second player.

| | count | representative site (`file:line`) |
|---|---|---|
| Smells my Lab-1 PR **introduced** | 4 | `main.cpp:322` — `ensureFoodNotOnSnake` hardcodes `snake1`/`snake2` (L1) |
| Smells my Lab-1 PR **left untouched** | 6 | `main.cpp:398` — `render()` still ~186-line Long Method (L5) |
| Smells my Lab-1 PR **removed** | 0 | — |

Introduced (L1–L4): hardcoded snake count / shotgun surgery, parallel `snake*/score*` data
clumps, `int loser` type code (0/1/2/3), duplicated per-snake collision logic. Left untouched
(L5–L10): Long Method `render()`, the 7× duplicated cell-symbol block, Large Class `GameBoard`,
dead `firstRender || true`, redundant `system("cls")`, magic numbers — two of these (L5, L6)
were *worsened* (a second snake threaded through the existing duplication). The removed row is
zero, and that is the point: adding the feature by duplication removed no debt, only added it.

---

## 4. Rejected candidates — [6]

At least three things the agent reported that are *not* real findings on this codebase.

| smell reported | `file:line` | why it does not hold |
|---|---|---|
| Duplicate Code — platform functions (`clearScreen`, `kbhit`, `getArrowKey`…) defined twice | `main.cpp:38` and `main.cpp:134` | The two definitions are inside mutually-exclusive `#ifdef _WIN32 / #else`; only one compiles per OS. That is a platform abstraction, not duplication — merging them is impossible. |
| Data Class — `Position` is just fields plus `operator==` | `main.cpp:28` | It is a legitimate immutable value object (a grid coordinate). Value types with equality are the correct design here; adding "behavior" would be over-engineering, not a fix. |
| Code smell — `using namespace std;` at file scope | `main.cpp:18` | This is a style/convention preference, not a Fowler code smell. Per `review-accuracy-calibration`, style never rises above NIT and is not a reportable finding in a single-file program. |
| Performance — `checkSelfCollision()` does a linear scan of the body each tick | `main.cpp:262` | The body is bounded by the grid (≤400 cells) and the loop runs ~4×/second. No measurable impact (calibration heuristic 4: performance findings need a concrete cost model); flagging it is speculative. |

---

## 5. Commit map — [7]

Run `lab2_3/check-lab2_3.sh` and paste the table it prints.

| # | sha | subject | what it is |
|---|---|---|---|
| 1 | 9fafbf2 | lab2_3: add ubiquitous-language glossary | glossary |
| 2 | 915ccfc | lab2_3: add smell audit of main (report only) | smell report |
| 3 | c519fa5 | refactor: centralize the snake roster in one place (no behavior change) | **the refactor, alone** |
| 4 | e8b33d3 | feat: add second player (arrows for P1, WASD for P2) | **the feature, alone** |

(SHAs are the first four commits on `main..lab2_3/design-first`; a fifth commit adds this
report, the lab1-head audit, and the checker. Re-run `check-lab2_3.sh` after that commit for
the authoritative table — the first four SHAs above are stable.)

---

## 6. Two-run measurement — [4]

Run 1 is your Lab-1 branch — the numbers you already reported. Run 2 is commit 4 alone.

| | Run 1 (Lab 1) | Run 2 (commit 4) |
|---|---|---|
| Smells introduced | 4 (L1–L4) | 0 structural |
| Lines changed, `git diff --shortstat -w` | 96+ / 52− | 50+ / 21− |
| Lines changed, **raw** (no `-w`) | 99+ / 55− | 51+ / 22− |
| Functions reached | ~13 methods | 7 methods |
| Prompts to working code | 2 | 1 |
| Wall-clock time | not recorded (2-prompt session, per `LLM-LOG.md`) | one session; first-compile clean |

Commit 3 (the refactor) on its own: **81+ / 111− lines `-w`**, **108+ / 138− raw** (net negative
— the refactor deleted more than it added, by removing the 7× duplicated cell block).

Run 1 numbers are `git diff --shortstat[-w] main feat/multiplayer`; Run 2 and commit 3 numbers
are printed by `check-lab2_3.sh`. "Smells introduced, Run 2 = 0 structural": commit 4 avoided
all four smells the Lab-1 PR added (L1–L4); the only residual is that the score *display* still
names P1/P2 — presentation-level, not game logic. "Prompts to working code" counts implementation
passes that compiled (both runs compiled first try); it does not count the design-first setup
prompts (glossary, audit, refactor), which have no Run-1 equivalent.

`check-lab2_3.sh` prints the four line-count numbers for run 2. Use them — they are measured
the same way for every group, which is what makes the class comparison mean anything.

---

## 7. Analysis Q1–Q2 — [5]

**Q1. Which smell did commit 3 fix? What was expensive before, what now?**

The **Shotgun Surgery** smell — "how many snakes" hardcoded (L1 in §3), plus its render form, the
7× **Duplicate Code** cell block (M2/L6). Before, the single `snake`/`score` was named in ~10
places, so adding a snake meant editing all of them — the Lab-1 PR touched ~13 methods. After,
the roster lives only in `spawnPlayers()` and everything iterates `players`; the seven blocks
became one `cellSymbol()`. "Add a snake" fell from ~13 edits to one line.

**Q2. Compare commit 4 to your Lab-1 diff — same feature, same base.**

Lab-1: 99+/55− raw, ~13 methods, four new smells (L1–L4). Commit 4: 51+/22− raw, 7 methods, zero
new structural smells. Cheaper: board rendering needed no change (`cellSymbol()` already iterates
the roster, where Lab-1 threaded `|| snake2` through seven blocks); collision and scoring
generalized; "who lost" is a `deadPlayers` vector, not a magic `int loser` type code. Unchanged:
the irreducible wiring — arrow codes I/K/J/L, input routing, death and cross-collision. Not
improved: `render()` is still a Long Method and the score display still names P1/P2. Net: the
diff halved and avoided four smells, for one up-front refactor commit.

---

## 8. Analysis Q3–Q4 — [5]

**Q3. Did the Lab-1 `LLM-LOG.md` assistant ever suggest restructuring before the feature?**

No. Prompt 2 — "create two versions with divided work to keep modular structure of code" — asked
for modular *output*, and the model went straight to `snake1`/`snake2`, `score1`/`score2` and a
`loser` code, no refactor step; both files compiled first try with "no revisions". What would
have triggered it: a prompt like "before adding the second snake, refactor so the snake count
lives in one place, then add the player" — the design-first instruction this lab enforces.

**Q4. How do you know commit 3 did not change behaviour?**

Honestly, we don't fully know. It compiles clean under `g++ -Wall`, and by construction the
single-player path is preserved — `spawnPlayers` pushes one snake at the same spot, the
parameterized `Snake` constructor defaults to the original spawn, every loop runs once,
`cellSymbol` tests heads-before-bodies in order, `saveHighScore` reduces to `score > highScore`.
That is an argument, not a proof. We ran no test — the game is an interactive loop with no
harness. To actually know we'd need a scriptable mode with a fixed key sequence and RNG seed
dumping each tick's frame, diffed byte-for-byte across the two binaries, or unit tests over the
state transitions.

---

Sections 7 and 8 together: **500 words maximum.**

## If you did not finish

All parts complete: skills installed (§1), glossary generated and hand-edited (§2), both smell
audits with the delta table and four rejected candidates (§3–4), four ordered commits with the
refactor isolated from the feature (§5), the two-run measurement (§6), and the analysis (§7–8).
`check-lab2_3.sh` passes with no failures.
