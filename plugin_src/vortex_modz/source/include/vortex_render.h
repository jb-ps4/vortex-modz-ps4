#ifndef VORTEX_RENDER_H
#define VORTEX_RENDER_H

#include "vortex_menu.h"

#ifdef __cplusplus
extern "C" {
#endif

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

/* GTA-native UI bridge. Callbacks must invoke DRAW_RECT and the SET_TEXT /
 * END_TEXT native sequence from a valid GTA script-thread context. */
typedef struct {
    void *context;
    void (*draw_rect)(void *context, float x, float y, float width, float height,
                      uint8_t red, uint8_t green, uint8_t blue, uint8_t alpha);
    void (*draw_text)(void *context, const char *text, float x, float y,
                      float scale, uint8_t red, uint8_t green, uint8_t blue,
                      uint8_t alpha, bool centered);
} vortex_gta_ui_api_t;

bool vortex_render_draw_gta_ui(const vortex_gta_ui_api_t *api);

typedef struct {
    uint64_t standard_flip_count;
    uint64_t workload_flip_count;
    uint32_t last_buffer_index;
    uint32_t last_video_out_handle;
    int32_t last_submit_result;
    uint64_t register_call_count;
    uint64_t registered_buffer_addresses[16];
    uint32_t registered_buffer_count;
    uint32_t registered_format;
    bool videoout_hook_installed;
} vortex_render_hook_stats_t;

/* Pass-through frame-flip observers and VideoOut registration metadata only. */
int vortex_render_hook_init(void);
void vortex_render_hook_shutdown(void);
vortex_render_hook_stats_t vortex_render_hook_get_stats(void);

#ifdef __cplusplus
}
#endif

#endif
