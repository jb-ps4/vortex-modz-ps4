# VORTEX MODZ — PS4 plugin project

An offline GTA V Story Mode plugin framework for PS4 / GoldHEN. The repository currently contains a native plugin lifecycle scaffold and a platform-independent menu state/navigation core.

## Menu structure

- Player
- Vehicle
- World
- Heist
- Settings

The menu core currently supports visibility state, category navigation, item navigation, and selection/status handling. It deliberately does not call GTA V game functions yet.

## Build requirements

A compatible OpenOrbis PS4 toolchain and GoldHEN SDK are required. The Makefile expects:

- `OO_PS4_TOOLCHAIN`: OpenOrbis toolchain root
- `GOLDHEN_SDK`: GoldHEN SDK root

Then run:

```sh
make -C plugin_src/vortex_modz -f source/Makefile
```

The expected output is under `bin/plugins/prx_final/`.

## Important limitations

This project does not yet include a GoldHEN controller-input hook, an on-screen renderer, GTA V native-function bindings, or tested gameplay actions. Menu navigation functions are ready for an input/render adapter, but the menu is not yet visible or controllable in-game. No compiled or tested SPRX/PRX is included.
