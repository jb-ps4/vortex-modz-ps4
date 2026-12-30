# Vortex Modz — Progress

**Overall status: In progress — not ready to install as a visible in-game menu.**

## Completed
- Menu state/framework and platform-neutral render model.
- Controller input hook and diagnostic work.
- GTA V GNM frame-flip observer hooks.
- VideoOut registration metadata capture hook.
- Host-side tests for menu frame layout and the new GTA-native UI drawing adapter.
- PS4 PRX build for the VideoOut-capture branch completed successfully.

## Current development branch
- [VideoOut buffer capture and GTA UI adapter](https://github.com/jb-ps4/vortex-modz-ps4/tree/feature/videoout-buffer-capture)
- [Draft PR #11](https://github.com/jb-ps4/vortex-modz-ps4/pull/11)

## Rendering direction
The menu's visual layout is expressed as DRAW_RECT and text drawing callbacks suitable for GTA V's own script UI natives. A future adapter must invoke these callbacks from a verified GTA script-thread/frame hook. The current GoldHEN input and GNM flip hooks are not that script-thread hook.

## Still required
- Identify and verify the GTA V build/version and a compatible script-thread hook/native invoker for the user's CUSA00411 installation.
- Connect the UI callbacks to GTA's DRAW_RECT and text natives from that valid game context.
- Confirm the menu renders and controller navigation works in GTA V Story Mode on console.
- Implement and test the actual menu actions; catalogue entries marked unavailable remain placeholders.

## Important
The current PRX does not yet draw a visible menu. The GTA UI adapter is a tested drawing layer only; it is not connected to live GTA native calls. Do not install it expecting an on-screen menu.
