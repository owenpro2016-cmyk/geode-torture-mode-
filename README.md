# Torture Mode

A Geometry Dash mod built with Geode.

## Development status

- **Phase 1 — Engine foundation:** challenge definitions, state tracking, level lifecycle, and active challenge limits.
- **Phase 2 — Catalogue and display:** 60 named challenges and an in-game overlay.
- **Phase 3 — Randomness and timers:** implemented in the engine; gameplay lifecycle hookup and practice-mode exclusion are reserved for Phase 4.
- **Phase 4 — Gameplay integration and final build:** pending.

## Challenge catalogue

- 20 Easy
- 20 Hard
- 10 Extreme
- 10 Absurd

## Phase 3 rules

- Each round selects 2–5 unique challenges.
- Each round lasts a random 8–20 seconds.
- A new random round is selected when the timer expires.
- Every fourth round includes at least one Extreme challenge.
- Absurd challenges remain eligible in every round, including Extreme rounds.
- The active round and timer reset when the level state is reset.

## Build

Requires a configured Geode SDK through the `GEODE_SDK` environment variable. The project uses C++20.

The project has not yet been compiled or tested in Geometry Dash. Phase 4 will connect the engine to the correct gameplay lifecycle, exclude Practice Mode, enforce challenge conditions, and produce the Android build.
