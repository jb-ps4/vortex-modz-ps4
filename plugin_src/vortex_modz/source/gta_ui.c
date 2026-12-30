#include "vortex_render.h"

bool vortex_render_draw_gta_ui(const vortex_gta_ui_api_t *api)
{
    vortex_render_frame_t frame;
    const float center_x = 0.82f;
    const float panel_width = 0.27f;
    const float row_height = 0.043f;
    const float top = 0.115f;
    const float header_y = top + 0.035f;
    const float body_top = 0.195f;
    const float body_height = 0.055f + (float)VORTEX_RENDER_VISIBLE_ITEMS * row_height;

    if (api == NULL || api->draw_rect == NULL || api->draw_text == NULL)
        return false;
    if (!vortex_render_build_frame(&frame) || !frame.visible)
        return true;

    api->draw_rect(api->context, center_x, header_y, panel_width, 0.07f,
                   112, 54, 190, 245);
    api->draw_text(api->context, frame.title, center_x, top + 0.012f,
                   0.48f, 255, 255, 255, 255, true);

    if (frame.submenu) {
        api->draw_rect(api->context, center_x, body_top + 0.09f,
                       panel_width, 0.20f, 12, 10, 20, 230);
        api->draw_text(api->context, frame.category, center_x, body_top + 0.018f,
                       0.30f, 190, 160, 255, 255, true);
        api->draw_text(api->context, frame.selected_name ? frame.selected_name : "",
                       center_x, body_top + 0.065f, 0.31f,
                       255, 255, 255, 255, true);
        api->draw_text(api->context,
                       frame.selected_available ? "Information panel" : "NOT IMPLEMENTED",
                       center_x, body_top + 0.115f, 0.29f,
                       frame.selected_available ? 190 : 255,
                       frame.selected_available ? 230 : 150,
                       frame.selected_available ? 190 : 150, 255, true);
        api->draw_text(api->context, frame.status ? frame.status : "",
                       center_x, body_top + 0.158f, 0.23f,
                       220, 210, 235, 230, true);
        api->draw_text(api->context, "CIRCLE: back",
                       center_x, body_top + 0.205f, 0.25f,
                       220, 220, 220, 220, true);
        return true;
    }

    api->draw_rect(api->context, center_x, body_top + body_height * 0.5f,
                   panel_width, body_height, 12, 10, 20, 215);
    api->draw_text(api->context, frame.category, center_x, body_top + 0.008f,
                   0.34f, 190, 160, 255, 255, true);

    for (size_t i = 0; i < frame.visible_count; ++i) {
        const float y = body_top + 0.055f + (float)i * row_height;
        const bool selected = (frame.first_item + i) == frame.selected_item;
        if (selected) {
            api->draw_rect(api->context, center_x, y + 0.012f,
                           panel_width - 0.012f, row_height,
                           112, 54, 190, 235);
        }
        api->draw_text(api->context, frame.item_names[i],
                       center_x - panel_width * 0.46f, y,
                       0.30f, 255, 255, 255,
                       frame.item_available[i] ? 255 : 145, false);
    }

    api->draw_text(api->context, frame.status ? frame.status : "",
                   center_x, body_top + body_height + 0.012f,
                   0.25f, 220, 210, 235, 230, true);
    api->draw_text(api->context, "X: select | CIRCLE: back | D-pad: move",
                   center_x, body_top + body_height + 0.041f,
                   0.22f, 220, 220, 220, 220, true);
    return true;
}
