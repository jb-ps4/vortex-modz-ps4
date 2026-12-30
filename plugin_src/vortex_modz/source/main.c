#include <stdint.h>
#include "vortex_menu.h"
#include "vortex_render.h"
#include "vortex_gta_hook.h"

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

VORTEX_EXPORT int32_t plugin_load(int32_t argc, const char *argv[])
{
    (void)argc;
    (void)argv;
    vortex_menu_init();
    const int input_status = vortex_input_init();
    const int render_status = vortex_render_hook_init();
    const int gta_hook_status = vortex_gta_frame_hook_init();
    vortex_ui_notify_startup(input_status);
    if (render_status != 0)
        vortex_ui_notify_input("VORTEX RENDER: flip hook setup failed");
    if (gta_hook_status != 0)
        vortex_ui_notify_input("VORTEX GTA: menu drawing hook unavailable");
    return 0;
}

VORTEX_EXPORT int32_t plugin_unload(int32_t argc, const char *argv[])
{
    (void)argc;
    (void)argv;
    vortex_gta_frame_hook_shutdown();
    vortex_render_hook_shutdown();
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
