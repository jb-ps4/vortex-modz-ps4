# VORTEX MODZ build status

Platform: PS4 / GoldHEN
Target: GTA V Story Mode, offline only
Plugin format: PRX target
Toolchain: OpenOrbis + GoldHEN SDK

## Implemented in source
- Native plugin lifecycle scaffold and exported metadata.
- Platform-independent menu state and navigation.
- Five categories: Player, Vehicle, World, Heist, Settings.
- L1 + R1 rising-edge chord handler (still needs a live controller-input adapter).
- Expanded Seren-inspired offline Story Mode option catalogue:
  - Player: health/armour, wanted level, movement, speed, weapons, ammunition, model and outfit labels.
  - Vehicle: spawn, repair, wash, upgrades, protection, colours, handling, horn boost and local save-slot labels.
  - World: teleport, waypoint, weather, time, gravity, pedestrian/object spawn, cleanup and interior labels.
  - Heist: Story Mode replay, outfit, vehicle, crew/approach and mission-information labels.
  - Settings: position, scale, theme, controls, notifications and save-settings labels.
- GitHub Actions build workflow and OpenOrbis Makefile.

## Not implemented / not verified
- Every new gameplay option is currently a menu catalogue entry, not a working game action.
- GoldHEN controller input registration and live button mapping.
- In-game menu rendering / drawing.
- GTA V native-function bindings and version-specific addresses.
- Persistence for settings or vehicle slots.
- Compilation, loading, and on-console testing of this expanded revision.

## Reference and safety scope
The supplied Serendipity ZIP contained a compiled Seren.prx binary only; no original source code was present. The catalogue was recreated from visible embedded feature strings and filtered for offline Story Mode. Online-player manipulation, online recovery/money features, and remote-player functions are excluded.

Status: Expanded menu framework; not yet a functional in-game mod menu.
