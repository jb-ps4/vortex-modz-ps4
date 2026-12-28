#include <stdint.h>
#include "plugin_common.h"
#include "vortex_menu.h"

int vortex_input_init(void);
void vortex_input_shutdown(void);

attr_public const char *g_pluginName = "VORTEX MODZ";
attr_public const char *g_pluginDesc = "Offline GTA V Story Mode menu framework";
attr_public const char *g_pluginAuth = "VORTEX MODZ";
attr_public uint32_t g_pluginVersion = 0x00000100;

int32_t attr_public plugin_load(int32_t argc, const char *argv[])
{
    (void)argc;
    (void)argv;
    final_printf("[GoldHEN] %s Plugin Started.\\n", g_pluginName);
    vortex_menu_init();
    const int input_status = vortex_input_init();
    vortex_ui_notify_startup(input_status);
    return 0;
}

int32_t attr_public plugin_unload(int32_t argc, const char *argv[])
{
    (void)argc;
    (void)argv;
    vortex_input_shutdown();
    vortex_menu_close();
    final_printf("[GoldHEN] %s Plugin Ended.\\n", g_pluginName);
    return 0;
}

s32 attr_module_hidden module_start(s64 argc, const void *args)
{
    (void)argc;
    (void)args;
    return 0;
}

s32 attr_module_hidden module_stop(s64 argc, const void *args)
{
    (void)argc;
    (void)args;
    return 0;
}
