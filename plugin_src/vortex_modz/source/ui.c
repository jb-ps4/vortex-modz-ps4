#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "vortex_menu.h"

/* PS4 system notification request used as a safe first UI surface.
 * This is a transient toast, not a persistent in-game graphics renderer. */
typedef struct {
    char reserved[45];
    char message[3075];
} vortex_notification_t;

extern int32_t sceKernelSendNotificationRequest(int32_t device,
    vortex_notification_t *request, size_t size, int32_t flags);

static void vortex_ui_notify(const char *message)
{
    vortex_notification_t note;
    memset(&note, 0, sizeof(note));
    snprintf(note.message, sizeof(note.message), "%s", message);
    sceKernelSendNotificationRequest(0, &note, sizeof(note), 0);
}

void vortex_ui_notify_startup(int input_status)
{
    if (input_status == 0) {
        vortex_ui_notify("VORTEX MODZ\nInput hook armed - waiting for controller data");
    } else {
        char message[128];
        snprintf(message, sizeof(message), "VORTEX MODZ\nInput hook setup failed (%d)", input_status);
        vortex_ui_notify(message);
    }
}

void vortex_ui_notify_input(const char *message)
{
    vortex_ui_notify(message);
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
    vortex_notification_t note;
    memset(&note, 0, sizeof(note));
    snprintf(note.message, sizeof(note.message),
        "VORTEX MODZ  |  STORY MODE\n%s\n> %s\nL1+R1 close | D-pad select | L/R category",
        vortex_menu_category_name(state.category), selected);
    sceKernelSendNotificationRequest(0, &note, sizeof(note), 0);
}
