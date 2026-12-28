#ifndef VORTEX_MENU_H
#define VORTEX_MENU_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define VORTEX_MENU_CATEGORY_COUNT 5
#define VORTEX_MENU_ITEMS_PER_CATEGORY 4

typedef enum {
    VORTEX_CATEGORY_PLAYER = 0,
    VORTEX_CATEGORY_VEHICLE,
    VORTEX_CATEGORY_WORLD,
    VORTEX_CATEGORY_HEIST,
    VORTEX_CATEGORY_SETTINGS
} vortex_category_t;

typedef struct {
    const char *name;
    bool available;
} vortex_menu_item_t;

typedef struct {
    bool visible;
    uint8_t category;
    uint8_t item;
    const char *status;
} vortex_menu_state_t;

/* Menu state and navigation are platform-independent.
 * A GoldHEN input/render adapter must call these functions. */
void vortex_menu_init(void);
void vortex_menu_toggle(void);
void vortex_menu_close(void);
void vortex_menu_move(int direction);
void vortex_menu_change_category(int direction);
void vortex_menu_activate(void);
vortex_menu_state_t vortex_menu_get_state(void);
const char *vortex_menu_category_name(uint8_t category);
const vortex_menu_item_t *vortex_menu_get_items(uint8_t category, size_t *count);

#endif
