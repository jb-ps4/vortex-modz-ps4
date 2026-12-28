#include <stdio.h>
#include "plugin_common.h"
#include "vortex_menu.h"

void vortex_ui_notify_startup(int input_status)
{
    if (input_status == 0) {
        NotifyStatic(TEX_ICON_SYSTEM, "VORTEX MODZ\nInput hook armed - waiting for controller data");
    } else {
        char message[128];
        snprintf(message, sizeof(message), "VORTEX MODZ\nInput hook setup failed (%d)", input_status);
        NotifyStatic(TEX_ICON_SYSTEM, message);
    }
}

void vortex_ui_notify_input(const char *message)
{
    NotifyStatic(TEX_ICON_SYSTEM, message);
}

void vortex_ui_show_menu(void)
{
    NotifyStatic(TEX_ICON_SYSTEM, "VORTEX MODZ\nMenu input received");
}
