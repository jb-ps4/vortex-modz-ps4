# Vortex Modz — Progress

**Overall status: In progress — not ready to install or test on PS4.**

## Completed on main
- Menu state/framework and platform-neutral render model.
- Controller input hook and diagnostic work.
- GTA V GNM frame-flip observer hooks.
- Host-side render-model tests; the latest previously recorded main-branch host test run passed.

## Current development
- [Draft PR #11: GTA V VideoOut buffer registration capture](https://github.com/jb-ps4/vortex-modz-ps4/pull/11)
- The draft adds a pass-through VideoOut registration hook and bounded metadata capture (buffer addresses/count/format).
- This code has **not** been built with the PS4 SDK or tested on a PS4. The host tests do not compile this PS4-specific hook.

## Still required
- Verify the VideoOut hook compiles and installs correctly with the target GoldHEN/OpenOrbis SDKs.
- Confirm GTA V actually calls the hook on the target console.
- Identify a safe in-game render target and synchronization point.
- Implement the actual menu drawing/overlay.
- Build a PS4 PRX and test it in GTA V Story Mode.

## Important
The current graphics code does **not** draw the menu. There is no finished PS4 PRX. Do not install the draft branch as a finished plugin.
