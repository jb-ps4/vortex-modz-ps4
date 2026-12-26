
#include <stdio.h>
#include <stddef.h>
#include <stdint.h>

#include "plugin_common.h"

attr_public const char *g_pluginName = "VORTEX MODZ";
attr_public const char *g_pluginDesc = "VORTEX MODZ PS4 Plugin";
attr_public const char *g_pluginAuth = "VORTEX MODZ";
attr_public uint32_t g_pluginVersion = 0x00000100;

int32_t attr_public plugin_load(int32_t argc, const char* argv[])
{
    final_printf("[VORTEX MODZ] Plugin Started.\n");
    final_printf("[VORTEX MODZ] Version 1.00\n");

    NotifyStatic(TEX_ICON_SYSTEM, "VORTEX MODZ Loaded!");

    return 0;
}

int32_t attr_public plugin_unload(int32_t argc, const char* argv[])
{
    final_printf("[VORTEX MODZ] Plugin Unloaded.\n");
    return 0;
}

s32 attr_module_hidden module_start(s64 argc, const void *args)
{
    return 0;
}

s32 attr_module_hidden module_stop(s64 argc, const void *args)
{
    return 0;
}
