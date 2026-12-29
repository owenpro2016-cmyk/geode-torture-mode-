# Torture Mode

A Geometry Dash mod for Geode that rotates randomized gameplay challenges during normal levels.

## Planned rules

- 60 challenge slots, grouped into Easy, Hard, Extreme, and Absurd.
- 2–5 active challenges per round.
- Round duration and active challenge count are randomized.
- Extreme challenges are scheduled every fourth round.
- Absurd challenges may appear alongside Extreme challenges.
- Failing an active challenge causes an in-game death.
- Practice Mode is excluded.
- Active challenges are cleared when a level ends; a new level starts with a fresh selection.

## Development phases

1. **Engine and structure:** challenge types, definitions, lifecycle, and active-state management.
2. **Challenge catalogue and display:** add all 60 names and show active challenges in an on-screen list.
3. **Timer and randomness:** randomized round duration and selection rules.
4. **Integration:** connect challenge behavior to gameplay, enforce failures, handle Practice Mode and level transitions, then build and test the mod.

## Phase 1 status

The initial engine scaffold is in place:

- Challenge difficulty and state types.
- Challenge definition registry.
- Level lifecycle management.
- Validation for 2–5 unique active challenge IDs.
- State transitions for active, completed, and failed challenges.
- Clearing active state when a level ends.

The Phase 1 engine deliberately does not implement the timer, random selection, UI, gameplay checks, or instant-death hook yet. Those are reserved for later phases.

## Build

This project follows the Geode CMake template structure. Build for Android 64-bit with `geode build -p android64` after setting `GEODE_SDK` and installing the Android NDK plus Geode Android64 binaries.

## Status

Early development. Phase 1 source scaffold is committed; a full Android build has not yet been run.
