#include "vortex_menu.h"

static vortex_menu_state_t g_state;
static bool g_menu_combo_was_down;
static volatile uint32_t g_pending_action;

/* Seren-inspired catalogue, filtered for offline Story Mode.
 * Entries marked unavailable are labels/placeholders until native bindings exist. */
static const vortex_menu_item_t g_player_items[] = {
    {"Player information", true}, {"God mode", true},
    {"Restore health and armour", true}, {"Wanted level control", true},
    {"Super jump", true}, {"Infinite stamina", false},
    {"Movement / no-clip", false}, {"Faster run and swim", true},
    {"Give weapons", false},
    {"Infinite ammunition", false}, {"Remove all weapons", false},
    {"Change player model", false}, {"Outfit options", false}
};
static const vortex_menu_item_t g_vehicle_items[] = {
    {"Vehicle information", true}, {"Spawn vehicle by name", false},
    {"Repair current vehicle", true}, {"Wash current vehicle", true},
    {"Max vehicle upgrades", true}, {"Vehicle god mode", true},
    {"Custom vehicle colours", false}, {"Rainbow vehicle", false},
    {"F1 wheels (Open Wheel)", true}, {"Benny's Original wheels", true},
    {"Benny's Bespoke wheels", true}, {"Vehicle handling / speed", false},
    {"Horn boost", false}, {"Save favourite vehicle", false},
    {"Spawn favourite vehicle", false}, {"Clear favourite vehicle", false}
};
static const vortex_menu_item_t g_world_items[] = {
    {"World information", true}, {"Teleport locations", false},
    {"Custom waypoint teleport", false}, {"Weather control", false},
    {"Time of day", false}, {"Gravity options", false},
    {"Pedestrian options", false}, {"Spawn object", false},
    {"Spawn pedestrian", false}, {"Clear spawned entities", false},
    {"Interior locations", false}, {"World time scale", false}
};
static const vortex_menu_item_t g_story_mode_items[] = {
    {"Story Mode overview", true},
    {"Money drop (Story Mode)", false},
    {"Switch character", false}, {"Story mission replay", false},
    {"Strangers and Freaks", false}, {"Random events", false},
    {"Properties and businesses", false}, {"Collectibles checklist", false},
    {"Stock market options", false}, {"Story progress", false},
    {"Director Mode", false}
};
static const vortex_menu_item_t g_heist_items[] = {
    {"Story Mode heist information", true}, {"Replay available heists", false},
    {"Heist outfit options", false}, {"Heist vehicle options", false},
    {"Crew / approach information", false}, {"Mission state information", false}
};
static const vortex_menu_item_t g_outfit_items[] = {
    {"Badsport 1 (Female)", false}, {"Snow (Male)", false},
    {"DEVIL (Male)", false}, {"DITTY (Male)", false},
    {"Superior - White (Male)", false}, {"Superior - Blue (Male)", false},
    {"Superior - Green (Male)", false}, {"Superior - Orange (Male)", false},
    {"Superior - Purple (Male)", false}, {"Superior - Red (Male)", false},
    {"Open outfit gallery website", false}
};
static const vortex_menu_item_t g_settings_items[] = {
    {"Menu position", false}, {"Menu scale", false}, {"Purple theme", true},
    {"Button layout", false}, {"Notifications", false},
    {"Save menu settings", false}, {"About VORTEX MODZ", true}
};

static const char *const g_category_names[VORTEX_MENU_CATEGORY_COUNT] = {
    "PLAYER", "VEHICLE", "WORLD", "STORY MODE", "HEIST", "SETTINGS", "OUTFITS"
};

void vortex_menu_init(void)
{
    g_state.visible = false;
    g_state.submenu = false;
    g_state.category = VORTEX_CATEGORY_PLAYER;
    g_state.item = 0;
    g_state.status = "VORTEX MODZ ready - Story Mode";
    g_menu_combo_was_down = false;
    g_pending_action = 0;
}

void vortex_menu_toggle(void)
{
    g_state.visible = !g_state.visible;
    if (!g_state.visible) g_state.submenu = false;
    g_state.status = g_state.visible ? "Menu opened" : "Menu closed";
    vortex_ui_show_menu();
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
    g_state.submenu = false;
    g_state.status = "Menu closed";
}

void vortex_menu_back(void)
{
    if (g_state.submenu) {
        g_state.submenu = false;
        g_state.status = "Back to menu";
    } else {
        vortex_menu_close();
        return;
    }
    if (g_state.visible) vortex_ui_show_menu();
}

void vortex_menu_move(int direction)
{
    size_t count = 0;
    if (g_state.submenu) return;
    (void)vortex_menu_get_items(g_state.category, &count);
    if (count == 0 || direction == 0) return;
    if (direction > 0) g_state.item = (uint8_t)((g_state.item + 1) % count);
    else g_state.item = (uint8_t)((g_state.item + count - 1) % count);
    if (g_state.visible) vortex_ui_show_menu();
}

void vortex_menu_change_category(int direction)
{
    if (direction == 0 || g_state.submenu) return;
    if (direction > 0)
        g_state.category = (uint8_t)((g_state.category + 1) % VORTEX_MENU_CATEGORY_COUNT);
    else
        g_state.category = (uint8_t)((g_state.category + VORTEX_MENU_CATEGORY_COUNT - 1) % VORTEX_MENU_CATEGORY_COUNT);
    g_state.item = 0;
    if (g_state.visible) vortex_ui_show_menu();
}

void vortex_menu_activate(void)
{
    size_t count = 0;
    const vortex_menu_item_t *items = vortex_menu_get_items(g_state.category, &count);
    if (g_state.submenu || !items || g_state.item >= count) return;

    if (!items[g_state.item].available) {
        g_state.submenu = true;
        g_state.status = "Not implemented yet - no game action was run";
        vortex_ui_show_menu();
        return;
    }
    /* Queue actions here; GTA natives execute later from the game thread. */
    if (g_state.category == VORTEX_CATEGORY_PLAYER) {
        switch (g_state.item) {
            case 1: g_pending_action = 1; break;
            case 2: g_pending_action = 2; break;
            case 3: g_pending_action = 3; break;
            case 4: g_pending_action = 4; break;
            case 7: g_pending_action = 5; break;
            default: g_pending_action = 0; break;
        }
    } else if (g_state.category == VORTEX_CATEGORY_VEHICLE) {
        switch (g_state.item) {
            case 2: g_pending_action = 10; break;
            case 3: g_pending_action = 11; break;
            case 4: g_pending_action = 12; break;
            case 5: g_pending_action = 13; break;
            case 8: g_pending_action = 14; break;
            case 9: g_pending_action = 15; break;
            case 10: g_pending_action = 16; break;
            default: g_pending_action = 0; break;
        }
    }
    if (g_pending_action) {
        g_state.status = "Action queued - applying in Story Mode";
        g_state.submenu = false;
    } else {
        g_state.submenu = true;
        g_state.status = "Information panel - no game changes";
    }
    vortex_ui_show_menu();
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
        case VORTEX_CATEGORY_STORY_MODE: items = g_story_mode_items; n = sizeof(g_story_mode_items)/sizeof(g_story_mode_items[0]); break;
        case VORTEX_CATEGORY_HEIST: items = g_heist_items; n = sizeof(g_heist_items)/sizeof(g_heist_items[0]); break;
        case VORTEX_CATEGORY_SETTINGS: items = g_settings_items; n = sizeof(g_settings_items)/sizeof(g_settings_items[0]); break;
        case VORTEX_CATEGORY_OUTFITS: items = g_outfit_items; n = sizeof(g_outfit_items)/sizeof(g_outfit_items[0]); break;
        default: break;
    }
    if (count) *count = n;
    return items;
}

uint32_t vortex_menu_take_action(void)
{
    const uint32_t action = g_pending_action;
    g_pending_action = 0;
    return action;
}

void vortex_menu_set_status(const char *status)
{
    if (status) g_state.status = status;
    if (g_state.visible) vortex_ui_show_menu();
}
