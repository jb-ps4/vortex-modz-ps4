#ifndef VORTEX_MENU_H
#define VORTEX_MENU_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define VORTEX_MENU_CATEGORY_COUNT 7
#define VORTEX_MENU_ITEMS_PER_CATEGORY 4

/* DualShock 4 ScePadData button bits. */
#define VORTEX_BUTTON_L1 UINT32_C(0x00000400)
#define VORTEX_BUTTON_R1 UINT32_C(0x00000800)
#define VORTEX_BUTTON_MENU_COMBO (VORTEX_BUTTON_L1 | VORTEX_BUTTON_R1)

typedef enum {
    VORTEX_CATEGORY_PLAYER = 0,
    VORTEX_CATEGORY_VEHICLE,
    VORTEX_CATEGORY_WORLD,
    VORTEX_CATEGORY_STORY_MODE,
    VORTEX_CATEGORY_HEIST,
    VORTEX_CATEGORY_SETTINGS,
    VORTEX_CATEGORY_OUTFITS
} vortex_category_t;

typedef struct {
    const char *name;
    bool available;
} vortex_menu_item_t;

typedef struct {
    bool visible;
    bool submenu;
    uint8_t category;
    uint8_t item;
    const char *status;
} vortex_menu_state_t;

/* Menu state and navigation are platform-independent.
 * A GoldHEN input/render adapter must call these functions. */
void vortex_menu_init(void);
void vortex_ui_show_menu(void);
void vortex_ui_notify_startup(int input_status);
void vortex_ui_notify_input(const char *message);
void vortex_menu_toggle(void);
void vortex_menu_close(void);
void vortex_menu_back(void);
void vortex_menu_move(int direction);
void vortex_menu_change_category(int direction);
void vortex_menu_activate(void);
uint32_t vortex_menu_take_action(void);
void vortex_menu_set_status(const char *status);
/* A rising L1+R1 chord toggles the menu once per press. */
void vortex_menu_handle_buttons(uint32_t buttons);
vortex_menu_state_t vortex_menu_get_state(void);
const char *vortex_menu_category_name(uint8_t category);
const vortex_menu_item_t *vortex_menu_get_items(uint8_t category, size_t *count);

#ifdef __cplusplus
}
#endif

#endif
