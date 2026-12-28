#include <stdint.h>
#include <stdio.h>
#include "plugin_common.h"
#include "vortex_menu.h"

/* Use GoldHEN's supported notification helper instead of calling the
 * kernel notification syscall with a hand-built request structure. */
static void vortex_ui_notify(const char *message)
{
    NotifyStatic(TEX_ICON_SYSTEM, message);
}

void vortex_ui_notify_startup(int input_status)
{
    if (input_status == 0) {
        vortex_ui_notify("VORTEX MODZ\nPlugin started - controller hook installed");
    } else {
        vortex_ui_notify("VORTEX MODZ\nPlugin started - controller hook FAILED");
    }
}

void vortex_ui_show_menu(void)
{
    const vortex_menu_state_t state = vortex_menu_get_state();
    if (!state.visible) {
        vortex_ui_notify("VORTEX MODZ\nMenu closed");
        return;
    }

    size_t count = 0;
    const vortex_menu_item_t *items = vortex_menu_get_items(state.category, &count);
    const char *selected = (items && state.item < count) ? items[state.item].name : "(none)";
    char message[256];
    snprintf(message, sizeof(message),
        "VORTEX MODZ  |  STORY MODE\n%s\n> %s\nL1+R1 close | D-pad select | L/R category",
        vortex_menu_category_name(state.category), selected);
    vortex_ui_notify(message);
}
