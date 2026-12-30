# Vortex Modz — Progress

**Overall status: In progress — not ready to install or test on PS4.**

## Completed
- Menu state/framework and platform-neutral render model.
- Controller input hook and diagnostic work.
- GTA V GNM frame-flip observer hooks.
- Host-side render-model tests and GitHub Actions workflow (latest recorded main-branch run passed).
- Added a VideoOut registration-hook implementation on the current development branch. It resolves the VideoOut export, forwards the original registration call, and records bounded buffer-address/format metadata.

## Current development branch
- [VideoOut buffer capture work](https://github.com/jb-ps4/vortex-modz-ps4/tree/feature/videoout-buffer-capture)
- This change has **not yet been built or tested** against the PS4 SDK or on console. It is a code milestone, not proof that GTA V registration is being captured at runtime.

## Still in progress
- Verify the VideoOut hook compiles and installs correctly with the target GoldHEN/OpenOrbis SDKs.
- Confirm the hook receives GTA V buffer registrations on the target console.
- Identify a safe, valid in-game render target and rendering point.
- Implement the actual menu drawing/overlay.
- Build a PS4 PRX and test it in GTA V Story Mode.

## Important
The current graphics work does **not** draw the menu. No final PS4 PRX has been built or console-tested. Do not install this development branch as a finished menu.
