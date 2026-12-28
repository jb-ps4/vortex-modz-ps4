# VORTEX MODZ build status

Platform: PS4
Target: GTA V Story Mode, offline only
Plugin format: PRX library (GoldHEN-compatible target)
Toolchain: OpenOrbis
SDK: GoldHEN

## Implemented in source
- Native plugin lifecycle entry points and exported metadata.
- Platform-independent menu state.
- Five menu categories: Player, Vehicle, World, Heist, Settings.
- Category navigation, item navigation, open/close state, and selection status.
- Build Makefile and GitHub Actions workflow.

## Not implemented / not verified
- GoldHEN controller input registration and button mapping.
- In-game menu rendering / drawing.
- GTA V native-function bindings.
- Functional game-changing actions; listed actions are placeholders.
- Compilation, loading, and on-console testing.

Status: Early source framework. No working PRX/SPRX artifact has been produced or tested.
