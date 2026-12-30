#include "vortex_render.h"

#include <string.h>

bool vortex_render_build_frame(vortex_render_frame_t *out)
{
    vortex_menu_state_t state;
    const vortex_menu_item_t *items;
    size_t count = 0;
    size_t first = 0;
    size_t i;

    if (out == NULL)
        return false;

    memset(out, 0, sizeof(*out));
    state = vortex_menu_get_state();
    out->visible = state.visible;
    out->submenu = state.submenu;
    out->title = "VORTEX MODZ";
    out->category = vortex_menu_category_name(state.category);
    out->status = state.status;

    items = vortex_menu_get_items(state.category, &count);
    out->item_count = count;
    if (count == 0 || items == NULL)
        return true;

    out->selected_item = state.item < count ? state.item : 0;
    out->selected_name = items[out->selected_item].name;
    out->selected_available = items[out->selected_item].available;
    if (count > VORTEX_RENDER_VISIBLE_ITEMS &&
        out->selected_item >= VORTEX_RENDER_VISIBLE_ITEMS)
        first = out->selected_item - VORTEX_RENDER_VISIBLE_ITEMS + 1;

    out->first_item = first;
    out->visible_count = count - first;
    if (out->visible_count > VORTEX_RENDER_VISIBLE_ITEMS)
        out->visible_count = VORTEX_RENDER_VISIBLE_ITEMS;

    for (i = 0; i < out->visible_count; ++i) {
        const vortex_menu_item_t *item = &items[first + i];
        out->item_names[i] = item->name;
        out->item_available[i] = item->available;
    }

    return true;
}
