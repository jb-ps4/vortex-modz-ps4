#include "vortex_render.h"

#include <assert.h>
#include <stdio.h>

/* UI hooks are stubbed so this test exercises the real menu and frame model
 * without requiring GoldHEN or a PS4 SDK. */
void vortex_ui_show_menu(void) {}
void vortex_ui_notify_startup(int input_status) { (void)input_status; }
void vortex_ui_notify_input(const char *message) { (void)message; }

int main(void)
{
    vortex_render_frame_t frame;
    size_t i;

    vortex_menu_init();
    assert(vortex_render_build_frame(&frame));
    assert(!frame.visible);
    assert(frame.item_count == 12);
    assert(frame.visible_count == VORTEX_RENDER_VISIBLE_ITEMS);
    assert(frame.selected_item == 0);
    assert(frame.first_item == 0);
    assert(frame.item_names[0] != NULL);
    assert(frame.item_available[0]);

    vortex_menu_toggle();
    assert(vortex_render_build_frame(&frame));
    assert(frame.visible);

    for (i = 0; i < 8; ++i)
        vortex_menu_move(1);
    assert(vortex_render_build_frame(&frame));
    assert(frame.selected_item == 8);
    assert(frame.first_item == 2);
    assert(frame.visible_count == VORTEX_RENDER_VISIBLE_ITEMS);
    assert(frame.item_names[0] != NULL);

    vortex_menu_change_category(1);
    assert(vortex_render_build_frame(&frame));
    assert(frame.category != NULL);
    assert(frame.selected_item == 0);
    assert(frame.first_item == 0);

    puts("VORTEX render-model tests passed");
    return 0;
}
