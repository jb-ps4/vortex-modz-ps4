#ifndef VORTEX_RENDER_H
#define VORTEX_RENDER_H

#include "vortex_menu.h"

#define VORTEX_RENDER_VISIBLE_ITEMS 7

/* Stable, platform-neutral description of one menu frame.
 * A PS4 graphics backend consumes this model and draws it into the game's
 * existing frame; this module deliberately does not own VideoOut or flip buffers. */
typedef struct {
    bool visible;
    const char *title;
    const char *category;
    const char *status;
    size_t item_count;
    size_t first_item;
    size_t visible_count;
    size_t selected_item;
    const char *item_names[VORTEX_RENDER_VISIBLE_ITEMS];
    bool item_available[VORTEX_RENDER_VISIBLE_ITEMS];
} vortex_render_frame_t;

/* Build a read-only frame snapshot from the current menu state. */
bool vortex_render_build_frame(vortex_render_frame_t *out);

#endif
