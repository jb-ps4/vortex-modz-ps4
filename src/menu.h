#ifndef VORTEX_MENU_H
#define VORTEX_MENU_H

typedef enum {
    MENU_HEIST,
    MENU_VEHICLE,
    MENU_PLAYER,
    MENU_WORLD,
    MENU_SAVE_EDITOR,
    MENU_SETTINGS
} VortexMenuSection;

void vortex_show_menu(void);
void vortex_select_section(VortexMenuSection section);

#endif
