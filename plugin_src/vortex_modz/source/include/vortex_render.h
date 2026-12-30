#ifndef VORTEX_RENDER_H
#define VORTEX_RENDER_H

#include "vortex_menu.h"

#define VORTEX_RENDER_VISIBLE_ITEMS 7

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

bool vortex_render_build_frame(vortex_render_frame_t *out);

typedef struct {
    uint64_t standard_flip_count;
    uint64_t workload_flip_count;
    uint32_t last_buffer_index;
    uint32_t last_video_out_handle;
    int32_t last_submit_result;
} vortex_render_hook_stats_t;

/* Installs pass-through frame-flip observers. These collect telemetry only;
 * they do not modify command buffers, render targets, or display flips. */
int vortex_render_hook_init(void);
void vortex_render_hook_shutdown(void);
vortex_render_hook_stats_t vortex_render_hook_get_stats(void);

#endif
