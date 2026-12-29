# Torture Mode

A Geometry Dash mod built with Geode for Geometry Dash 2.2091.

## Development status

- **Phase 1 — Engine foundation:** challenge definitions, state tracking, level lifecycle, and active challenge limits.
- **Phase 2 — Catalogue and display:** 60 named challenges and an in-game overlay.
- **Phase 3 — Randomness and timers:** random rounds, 2–5 unique challenges, 8–20 second duration, and an Extreme challenge every fourth round.
- **Phase 4 — Gameplay integration:** PlayLayer lifecycle hookup, Practice Mode exclusion, round timer updates, reset/quit cleanup, and forced in-game death after a detected rule violation.

## Challenge enforcement currently implemented

The current runtime can objectively detect these input rules:

- **Pulsaciones de máximo 1 segundo:** holding jump for more than 1 second fails the challenge.
- **Pulsaciones de máximo 2 segundos:** holding jump for more than 2 seconds fails the challenge.
- **No saltar durante 2 segundos:** pressing jump during the first 2 seconds of that round fails the challenge.

The other catalogue entries are currently selectable and visible in the overlay, but their individual visual effects and failure conditions are not implemented yet. They must not be treated as fully playable challenges until their exact rules are defined and tested.

## Practice Mode and lifecycle

- Practice Mode does not start or run challenge rounds.
- Switching from Practice Mode back to normal mode starts a fresh round.
- Restarting a level resets the round state.
- Leaving the level clears the active round and runtime input state.

## Build

The project targets Geode v6.0.0 and Geometry Dash 2.2091. The GitHub Actions workflow builds an Android64 `.geode` artifact.

**Compatibility note:** Geode v6 is required for the 2.2091 target. Update the Geode Loader on the device before installing this build.

The code has been committed, but it has not yet been compiled or tested inside Geometry Dash. Check the repository's Actions tab for the build result.
