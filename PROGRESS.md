# Vortex Modz — Progress

**Overall status: In progress — not yet verified on a PS4 console.**

## Completed in the development branch
- Menu state/framework and platform-neutral render model.
- Controller input hook and diagnostic work.
- GTA V GNM frame-flip observer hooks.
- VideoOut registration metadata capture hook.
- GTA-native UI layout using DRAW_RECT and text callbacks.
- CUSA00411 v1.57 native-call bridge and GET_PLAYER_PED script-thread hook implementation.
- Plugin lifecycle now initializes and removes the GTA hook.
- Build system now compiles the C++ native bridge alongside the C sources.

## Current development branch
- [GTA native bridge development branch](https://github.com/jb-ps4/vortex-modz-ps4/tree/feature/videoout-buffer-capture)
- [Draft PR #11](https://github.com/jb-ps4/vortex-modz-ps4/pull/11)

## Verification still required
- Confirm the latest PS4 PRX build succeeds with the native bridge included.
- Review hook/native ABI and exact CUSA00411 v1.57 address assumptions.
- Verify the hook actually runs on the game's script thread on console.
- Confirm the purple Vortex menu appears and controller navigation works in GTA V Story Mode.
- Implement and test actual menu actions; entries marked unavailable remain placeholders.

## Important
The script-thread hook and native drawing bridge are now implemented in source, but they are not yet proven on-console. A successful compiler build does not prove the menu appears or that native calls are safe on the target console. Do not treat this as a finished menu until the on-console checks pass.
