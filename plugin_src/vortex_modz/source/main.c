#include <stdint.h>
#include "vortex_menu.h"

int vortex_input_init(void);
void vortex_input_shutdown(void);
void vortex_ui_startup_status(int input_status);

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

/* GoldHEN-compatible plugin lifecycle entry points. */
VORTEX_EXPORT int32_t plugin_load(int32_t argc, const char *argv[])
{
    (void)argc;
    (void)argv;
    vortex_menu_init();
    int status = vortex_input_init();
    vortex_ui_startup_status(status);
    return status;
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
    vortex_menu_init();
    return vortex_input_init();
}

VORTEX_HIDDEN s32 module_stop(s64 argc, const void *args)
{
    (void)argc;
    (void)args;
    vortex_input_shutdown();
    vortex_menu_close();
    return 0;
}
