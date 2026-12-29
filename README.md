# Torture Mode

A Geometry Dash mod built with Geode.

## Development status

- **Phase 1 — Engine foundation:** challenge definitions, state tracking, level lifecycle, and active challenge limits.
- **Phase 2 — Catalogue and display:** 60 named challenges registered across four difficulty groups, plus an in-game overlay that lists the currently active challenges.
- **Phase 3 — Randomness and timers:** pending.
- **Phase 4 — Gameplay integration and final build:** pending.

## Challenge catalogue

- 20 Easy
- 20 Hard
- 10 Extreme
- 10 Absurd

The in-game list is placed near the upper-left corner. It currently shows a waiting message until the round-selection system activates challenges in Phase 3.

## Build

Requires a configured Geode SDK through the `GEODE_SDK` environment variable. The project uses C++20.

The repository has not yet been compiled or tested in Geometry Dash. The overlay and catalogue are implementation work in progress.
