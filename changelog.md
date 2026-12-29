# Changelog

## v0.2.0 - Phase 4 integration
- Connected randomized rounds and timers to the PlayLayer update lifecycle.
- Disabled challenge rounds in Practice Mode and restarted cleanly when returning to normal mode.
- Added cleanup on level restart and exit.
- Added instant in-game failure for detected jump-input violations: 1-second hold limit, 2-second hold limit, and the 2-second no-jump window.
- Added an Android64 GitHub Actions build workflow.
- The remaining catalogue entries are registered and displayed, but their individual effects and rule evaluators are still pending.

## v0.1.0 - Engine and catalogue
- Added the challenge manager and 60 named challenge definitions.
- Added randomized round selection and 8–20 second round timers.
- Added an Extreme challenge every fourth round.
