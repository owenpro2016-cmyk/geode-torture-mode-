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

## Build

This project follows the official Geode template structure. Build for Android 64-bit with `geode build -p android64` after setting `GEODE_SDK` and installing the Android NDK plus Geode Android64 binaries.

## Status

Early scaffold. The challenge engine and individual challenge implementations are not yet complete.
