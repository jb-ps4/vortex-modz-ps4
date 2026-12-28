#include <stdint.h>
#include <pthread.h>
#include <unistd.h>
#include "vortex_menu.h"

int vortex_input_init(void);
void vortex_input_shutdown(void);

#if defined(__clang__) || defined(__GNUC__)
#define VORTEX_EXPORT __attribute__((visibility("default")))
#define VORTEX_HIDDEN __attribute__((visibility("hidden")))
#else
#define VORTEX_EXPORT
#define VORTEX_HIDDEN
#endif

typedef int32_t s32;
typedef int64_t s64;

VORTEX_EXPORT const char *g_pluginName = "VORTEX MODZ";
VORTEX_EXPORT const char *g_pluginDesc = "Offline GTA V Story Mode menu framework";
VORTEX_EXPORT const char *g_pluginAuth = "VORTEX MODZ";
VORTEX_EXPORT uint32_t g_pluginVersion = 0x00000100;

static int g_startup_input_status;

static void *vortex_delayed_startup_notice(void *unused)
{
    (void)unused;
    /* GoldHEN posts its own "Loaded plugin(s)" toast immediately after
     * plugin_load returns. Delay ours so it is not overwritten. */
    sleep(2);
    vortex_ui_notify_startup(g_startup_input_status);
    return NULL;
}

/* GoldHEN calls plugin_load/plugin_unload for plugin-specific setup.
 * Keep the PRX module entry points inert, as in official GoldHEN plugins. */
VORTEX_EXPORT int32_t plugin_load(int32_t argc, const char *argv[])
{
    (void)argc;
    (void)argv;
    vortex_menu_init();
    g_startup_input_status = vortex_input_init();

    pthread_t notice_thread;
    if (pthread_create(&notice_thread, NULL, vortex_delayed_startup_notice, NULL) == 0) {
        pthread_detach(notice_thread);
    } else {
        /* Keep a fallback diagnostic if thread creation is unavailable. */
        vortex_ui_notify_startup(g_startup_input_status);
    }
    return 0;
}

VORTEX_EXPORT int32_t plugin_unload(int32_t argc, const char *argv[])
{
    (void)argc;
    (void)argv;
    vortex_input_shutdown();
    vortex_menu_close();
    return 0;
}

VORTEX_HIDDEN s32 module_start(s64 argc, const void *args)
{
    (void)argc;
    (void)args;
    return 0;
}

VORTEX_HIDDEN s32 module_stop(s64 argc, const void *args)
{
    (void)argc;
    (void)args;
    return 0;
}
