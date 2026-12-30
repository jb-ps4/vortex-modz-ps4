#include "vortex_render.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

static unsigned rect_count;
static unsigned text_count;
static bool saw_title;

static void test_draw_rect(void *context, float x, float y, float width, float height,
                           uint8_t red, uint8_t green, uint8_t blue, uint8_t alpha)
{
    (void)context; (void)x; (void)y; (void)width; (void)height;
    (void)red; (void)green; (void)blue; (void)alpha;
    ++rect_count;
}

static void test_draw_text(void *context, const char *text, float x, float y,
                           float scale, uint8_t red, uint8_t green, uint8_t blue,
                           uint8_t alpha, bool centered)
{
    (void)context; (void)x; (void)y; (void)scale;
    (void)red; (void)green; (void)blue; (void)alpha; (void)centered;
    ++text_count;
    if (text && strcmp(text, "VORTEX MODZ") == 0) saw_title = true;
}

void vortex_ui_show_menu(void) {}
void vortex_ui_notify_startup(int input_status) { (void)input_status; }
void vortex_ui_notify_input(const char *message) { (void)message; }

int main(void)
{
    vortex_render_frame_t frame;
    const vortex_gta_ui_api_t api = {
        .context = NULL,
        .draw_rect = test_draw_rect,
        .draw_text = test_draw_text
    };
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
    assert(vortex_render_draw_gta_ui(&api));
    assert(rect_count == 0 && text_count == 0);

    vortex_menu_toggle();
    assert(vortex_render_build_frame(&frame));
    assert(frame.visible);
    assert(vortex_render_draw_gta_ui(&api));
    assert(rect_count >= 3);
    assert(text_count >= 4);
    assert(saw_title);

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

    vortex_menu_change_category(1); /* WORLD */
    vortex_menu_change_category(1); /* STORY MODE */
    assert(vortex_render_build_frame(&frame));
    assert(strcmp(frame.category, "STORY MODE") == 0);
    assert(frame.item_count == 10);
    assert(strcmp(frame.item_names[0], "Story Mode overview") == 0);
    assert(frame.item_available[0]);
    assert(!frame.item_available[1]);

    puts("VORTEX render-model and GTA UI adapter tests passed");
    return 0;
}
