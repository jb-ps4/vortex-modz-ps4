# Vortex Modz — Progress

**Overall status: In progress — not ready to install or test on PS4.**

## Completed
- Menu state/framework and platform-neutral render model.
- Controller input hook and diagnostic work.
- GTA V GNM frame-flip observer hooks.
- Host-side render-model tests and GitHub Actions workflow (latest recorded run passed).

## Still in progress
- Verify and capture GTA V VideoOut buffer registration safely.
- Identify a usable in-game render target and rendering point.
- Implement the actual menu drawing/overlay.
- Build a PS4 PRX with the required OpenOrbis and GoldHEN SDK toolchains.
- Test the PRX in GTA V on a PS4.

## Important
The current graphics hook only observes frame-flip submissions. It does **not** draw the menu. No final PS4 PRX has been built or console-tested. Do not treat the current source as a finished in-game menu.

This file will be updated as milestones are completed.