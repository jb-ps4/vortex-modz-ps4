# Vortex in-game renderer integration notes

## Current code boundary

`vortex_render_build_frame()` produces a platform-neutral snapshot of the menu. It does not call GNM, allocate GPU resources, or draw anything. This keeps menu state and layout data independent from the eventual PS4 renderer.

## Required integration shape

The PS4 renderer must be a consumer of the frame snapshot and must draw only while GTA V's own graphics frame is active:

1. Obtain the game's current render target / backbuffer and the dimensions and format expected by that target.
2. Build Vortex draw commands against that target without opening a second VideoOut device.
3. Submit work through a path that does not request its own display flip.
4. Preserve and restore any GPU state the game expects after the overlay draw.
5. Skip rendering safely when the target, command context, or frame timing is unavailable.

## Why a standalone OpenGNM sample is not the overlay

OpenGNM's documented sample pipeline opens VideoOut, allocates display buffers, creates a render target, submits commands, and flips a buffer. That is appropriate for a standalone PS4 application, but it would compete with GTA V for display ownership if copied into the plugin.

OpenGNM also documents a submit-only API (`sceGnmSubmitCommandBuffers`) separate from submit-and-flip APIs. That is a useful building block, but it does not by itself provide GTA V's active render target or safe insertion point.

## Next technical milestone

Identify a stable GTA V frame/render hook and a supported way to access the game's current target and command submission context on the target firmware. Then implement a renderer adapter behind this boundary and test it first with a harmless diagnostic panel. Do not enable a renderer that creates its own VideoOut or flips GTA's display buffers.

## Current status

- Menu frame snapshot: implemented.
- Host-side render-model test: added.
- CI workflow: added.
- GTA V render hook / active-target access: not implemented or verified.
- PS4 GNM renderer / visible in-game panel: not implemented.
- PS4 PRX build and console test: not available in this environment; OpenOrbis and GoldHEN SDK paths are not configured here.
