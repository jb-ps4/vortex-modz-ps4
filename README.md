# VORTEX MODZ — PS4 plugin project

An offline GTA V Story Mode plugin framework for PS4 / GoldHEN.

## Menu structure

- **Player:** health/armour, wanted level, movement, speed, weapons, ammunition, model and outfit options.
- **Vehicle:** vehicle spawn, repair, wash, upgrades, protection, colours, handling, horn boost and local save-slot options.
- **World:** teleport and waypoint, weather, time, gravity, pedestrian/object spawning, cleanup and interiors.
- **Heist:** Story Mode heist replay, outfit/vehicle and mission-information options.
- **Settings:** position, scale, purple theme, controls, notifications and settings-save options.

The option catalogue is inspired by feature names found in the supplied compiled Serendipity plugin. Only offline Story Mode-oriented options are included. No original Serendipity source code was supplied or copied.

## Build requirements

A compatible OpenOrbis PS4 toolchain and GoldHEN SDK are required.

- `OO_PS4_TOOLCHAIN`: OpenOrbis toolchain root
- `GOLDHEN_SDK`: GoldHEN SDK root

Build with:

```sh
make -C plugin_src/vortex_modz -f source/Makefile
```

## Current limitations

The expanded options are currently menu labels/placeholders. They do not yet perform gameplay actions. A live GoldHEN controller-input adapter, in-game renderer, GTA V native-function bindings and on-console testing are still required. L1 + R1 edge-detection logic exists, but is not connected to live PS4 input yet.
