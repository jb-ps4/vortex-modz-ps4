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

void vortex_ui_show_menu(void)
{
    const vortex_menu_state_t state = vortex_menu_get_state();
    if (!state.visible) {
        vortex_notification_t note;
        memset(&note, 0, sizeof(note));
        snprintf(note.message, sizeof(note.message), "VORTEX MODZ\nMenu closed");
        sceKernelSendNotificationRequest(0, &note, sizeof(note), 0);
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

void vortex_ui_startup_status(int input_status)
{
    vortex_notification_t note;
    memset(&note, 0, sizeof(note));
    if (input_status == 0) {
        snprintf(note.message, sizeof(note.message),
                 "VORTEX MODZ\nPlugin started - controller hook ready");
    } else {
        snprintf(note.message, sizeof(note.message),
                 "VORTEX MODZ\nPlugin started, controller hook FAILED");
    }
    sceKernelSendNotificationRequest(0, &note, sizeof(note), 0);
}
