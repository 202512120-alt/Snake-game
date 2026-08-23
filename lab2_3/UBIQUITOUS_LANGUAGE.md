# Ubiquitous Language

Domain glossary for the Snake game. Generated with the `ubiquitous-language` skill
(`--code` run over the repository at the working directory, `main` branch) and then
hand-edited: invented terms removed, drift entries corrected, definitions tightened.
Citations are `file:line` in `main.cpp` as it stands on `main` (single-player).

This is the *design-first* glossary: it is written **before** the second player is added,
so the intended two-player vocabulary is named up front and recorded as *(absent)* in the
Code-drift table until the feature commit introduces it.

## Play field and entities

| Term | Definition | Aliases to avoid | In code |
| --- | --- | --- | --- |
| **Snake** | The player-controlled creature that moves one cell per tick and grows when it eats food | worm, player | `Snake` — `main.cpp:215` |
| **Food** | A single item on the grid that the snake eats to grow and score | apple, fruit, pellet | `Food` — `main.cpp:200` |
| **Grid** | The square play field, `GRID_SIZE`×`GRID_SIZE` cells, that bounds all movement | board, arena, map | `GRID_SIZE` — `main.cpp:21` |
| **Cell** | One integer coordinate on the grid; the unit of position for the snake and food | tile, square, pixel | `Position` — `main.cpp:28` ⚠ |
| **Board** | The whole game session: it owns the snake, the food, the score, and the game state | GameBoard, level, stage | `GameBoard` — `main.cpp:279` |

## Snake anatomy and movement

| Term | Definition | Aliases to avoid | In code |
| --- | --- | --- | --- |
| **Head** | The leading cell of the snake; the only part that eats food or triggers a collision | front | `getHead()` — `main.cpp:260` |
| **Body** | The ordered chain of cells the snake occupies, head to tail | tail, trail | `body` — `main.cpp:217` |
| **Segment** | A single body cell | link, part | `segment` — `main.cpp:271` |
| **Direction** | The heading the snake moves next tick: up, down, left, or right | heading, facing | `Direction` — `main.cpp:25` |
| **Grow** | To keep the tail cell for one tick instead of dropping it, lengthening the snake by one | extend, lengthen | `grow()` — `main.cpp:258` |
| **Tick** | One step of the game loop: read input, move the snake, resolve collisions, redraw | frame, step, turn | `update()` — `main.cpp:330` |

## Player and scoring

| Term | Definition | Aliases to avoid | In code |
| --- | --- | --- | --- |
| **Player** | The human driving the snake with the WASD keys | user, gamer | `handleInput()` — `main.cpp:321` |
| **Score** | Points the player has earned this session; +10 per food eaten | points | `score` — `main.cpp:283` |
| **High Score** | The best score ever recorded, persisted to `highscore.txt` | record, best | `highScore` — `main.cpp:284` |

## Collisions and end states

| Term | Definition | Aliases to avoid | In code |
| --- | --- | --- | --- |
| **Wall collision** | The snake's head leaving the grid bounds — fatal | out of bounds, edge hit | `update()` — `main.cpp:336` |
| **Self-collision** | The snake's head entering its own body — fatal | self-bite | `checkSelfCollision()` — `main.cpp:262` |
| **Game Over** | The terminal state entered when the snake dies; freezes the board until restart/quit | end, death | `gameOver` — `main.cpp:285` |

## Relationships

- A **Board** owns exactly one **Snake**, one **Food**, and one **Score**.
- A **Snake** is an ordered chain of **Segments**; its **Head** is the first, and it moves one **Cell** per **Tick**.
- A **Snake** eats **Food** when its **Head** shares a **Cell** with the food, which makes it **Grow** and adds 10 to the **Score**.
- Either a **Wall collision** or a **Self-collision** on the **Head** ends the game.
- **High Score** is updated from **Score** only at **Game Over**, and only if it is higher.

## Example dialogue

> **Dev:** "When the **Head** moves onto a **Cell** that already holds a **Segment**, what happens?"
> **Domain expert:** "That's a **Self-collision** — the game ends. The only exception is the tail cell it's about to vacate, but this build doesn't special-case that."
> **Dev:** "And eating **Food** — does the **Score** change the same **Tick** the snake **Grow**s?"
> **Domain expert:** "Yes. Same tick: the **Head** lands on the **Food**, the snake **Grow**s, **Score** goes up 10, and a new **Food** spawns off the snake."

## Flagged ambiguities

- **"Snake" means both the class and the human playing it.** Keep **Snake** for the creature and **Player** for the human. This distinction matters the moment a second player exists — see Code drift.
- **"Score" vs "High Score."** Score is this session; High Score is the persisted all-time best. Don't conflate them.

## Code drift

Places where the code's name for a concept is not the canonical term, or a named concept has
no code yet. Reported, not renamed.

| Canonical term | Called in code | Location | Note |
| --- | --- | --- | --- |
| **Cell** | `Position` | `main.cpp:28` | Grid coordinate; "Position" reads as generic geometry, the domain unit is a discrete cell |
| **Board** | `GameBoard` | `main.cpp:287` | Fine, but it is the whole game session, not just the drawn grid |
| **Player 2** | *(absent)* | — | Intended second player (WASD → arrows split). No second snake/score in `main` yet; added in the feature commit |
| **Winner / Loser** | *(absent)* | — | Single-player has no opponent, so no win/lose outcome is modelled; needed once Player 2 exists |
