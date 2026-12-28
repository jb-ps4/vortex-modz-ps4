#include "vortex_menu.h"

static vortex_menu_state_t g_state;
static bool g_menu_combo_was_down;

static const vortex_menu_item_t g_player_items[] = {
    {"Player information", true},
    {"Restore player state", false},
    {"Movement options", false},
    {"Defence options", false}
};
static const vortex_menu_item_t g_vehicle_items[] = {
    {"Vehicle information", true},
    {"Repair current vehicle", false},
    {"Vehicle options", false},
    {"Spawn vehicle", false}
};
static const vortex_menu_item_t g_world_items[] = {
    {"World information", true},
    {"Time and weather", false},
    {"World options", false},
    {"Map options", false}
};
static const vortex_menu_item_t g_heist_items[] = {
    {"Heist information", true},
    {"Heist setup options", false},
    {"Crew options", false},
    {"Replay options", false}
};
static const vortex_menu_item_t g_settings_items[] = {
    {"Menu position", false},
    {"Menu scale", false},
    {"Purple theme", true},
    {"About VORTEX MODZ", true}
};

static const char *const g_category_names[VORTEX_MENU_CATEGORY_COUNT] = {
    "PLAYER", "VEHICLE", "WORLD", "HEIST", "SETTINGS"
};

void vortex_menu_init(void)
{
    g_state.visible = false;
    g_state.category = VORTEX_CATEGORY_PLAYER;
    g_state.item = 0;
    g_state.status = "VORTEX MODZ ready";
    g_menu_combo_was_down = false;
}

void vortex_menu_toggle(void)
{
    g_state.visible = !g_state.visible;
    g_state.status = g_state.visible ? "Menu opened" : "Menu closed";
}

void vortex_menu_handle_buttons(uint32_t buttons)
{
    const bool combo_down = (buttons & VORTEX_BUTTON_MENU_COMBO) == VORTEX_BUTTON_MENU_COMBO;
    if (combo_down && !g_menu_combo_was_down)
        vortex_menu_toggle();
    g_menu_combo_was_down = combo_down;
}

void vortex_menu_close(void)
{
    g_state.visible = false;
    g_state.status = "Menu closed";
}

void vortex_menu_move(int direction)
{
    size_t count = 0;
    (void)vortex_menu_get_items(g_state.category, &count);
    if (count == 0 || direction == 0) return;
    if (direction > 0) g_state.item = (uint8_t)((g_state.item + 1) % count);
    else g_state.item = (uint8_t)((g_state.item + count - 1) % count);
}

void vortex_menu_change_category(int direction)
{
    if (direction == 0) return;
    if (direction > 0)
        g_state.category = (uint8_t)((g_state.category + 1) % VORTEX_MENU_CATEGORY_COUNT);
    else
        g_state.category = (uint8_t)((g_state.category + VORTEX_MENU_CATEGORY_COUNT - 1) % VORTEX_MENU_CATEGORY_COUNT);
    g_state.item = 0;
}

void vortex_menu_activate(void)
{
    size_t count = 0;
    const vortex_menu_item_t *items = vortex_menu_get_items(g_state.category, &count);
    if (!items || g_state.item >= count) return;
    if (!items[g_state.item].available) {
        g_state.status = "Not implemented yet";
        return;
    }
    g_state.status = "Information option selected";
}

vortex_menu_state_t vortex_menu_get_state(void)
{
    return g_state;
}

const char *vortex_menu_category_name(uint8_t category)
{
    if (category >= VORTEX_MENU_CATEGORY_COUNT) return "UNKNOWN";
    return g_category_names[category];
}

const vortex_menu_item_t *vortex_menu_get_items(uint8_t category, size_t *count)
{
    const vortex_menu_item_t *items = NULL;
    size_t n = 0;
    switch (category) {
        case VORTEX_CATEGORY_PLAYER: items = g_player_items; n = sizeof(g_player_items)/sizeof(g_player_items[0]); break;
        case VORTEX_CATEGORY_VEHICLE: items = g_vehicle_items; n = sizeof(g_vehicle_items)/sizeof(g_vehicle_items[0]); break;
        case VORTEX_CATEGORY_WORLD: items = g_world_items; n = sizeof(g_world_items)/sizeof(g_world_items[0]); break;
        case VORTEX_CATEGORY_HEIST: items = g_heist_items; n = sizeof(g_heist_items)/sizeof(g_heist_items[0]); break;
        case VORTEX_CATEGORY_SETTINGS: items = g_settings_items; n = sizeof(g_settings_items)/sizeof(g_settings_items[0]); break;
        default: break;
    }
    if (count) *count = n;
    return items;
}
