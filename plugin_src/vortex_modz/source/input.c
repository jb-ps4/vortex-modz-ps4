#include <Common.h>
#include <Patcher.h>
#include "pad_compat.h"
#include "vortex_menu.h"

/* Match the official GoldHEN gamepad_helper hook flow. */
HOOK_INIT(scePadRead);
HOOK_INIT(scePadReadState);

static Patcher *g_read_patcher;
static Patcher *g_state_patcher;
static bool g_input_started;
static uint32_t g_previous_buttons;

static void vortex_process_pad(ScePadData *pad)
{
    if (!pad) return;

    const uint32_t buttons = pad->buttons;
    vortex_menu_handle_buttons(buttons);

    const vortex_menu_state_t state = vortex_menu_get_state();
    if (!state.visible) {
        g_previous_buttons = buttons;
        return;
    }

    const uint32_t pressed = buttons & ~g_previous_buttons;
    if (pressed & 0x00000010U) vortex_menu_move(-1);             /* D-pad up */
    if (pressed & 0x00000040U) vortex_menu_move(1);              /* D-pad down */
    if (pressed & 0x00000020U) vortex_menu_change_category(1);   /* D-pad right */
    if (pressed & 0x00000080U) vortex_menu_change_category(-1);  /* D-pad left */
    if (pressed & 0x00004000U) vortex_menu_activate();           /* Cross */
    if (pressed & 0x00002000U) vortex_menu_close();              /* Circle */

    g_previous_buttons = buttons;
}

/* GoldHEN's gamepad_helper calls the patched Ext entry point from its hook. */
static int32_t scePadRead_hook(int32_t handle, ScePadData *data, int32_t count)
{
    const int32_t result = scePadReadExt(handle, data, count);
    if (result > 0 && data) {
        for (int32_t i = 0; i < result; ++i)
            vortex_process_pad(&data[i]);
    }
    return result;
}

static int32_t scePadReadState_hook(int32_t handle, ScePadData *data)
{
    const int32_t result = scePadReadStateExt(handle, data);
    if (result == 0 && data)
        vortex_process_pad(data);
    return result;
}

int vortex_input_init(void)
{
    if (g_input_started) return 0;

    char module_path[256];
    int module_handle = 0;

    /* sceKernelGetFsSandboxRandomWord() returns the sandbox name string.
       This follows the official GoldHEN gamepad_helper implementation. */
    snprintf(module_path, sizeof(module_path), "/%s/common/lib/libScePad.sprx",
             sceKernelGetFsSandboxRandomWord());
    if (sys_dynlib_load_prx(module_path, &module_handle) < 0)
        return -1;

    g_read_patcher = (Patcher *)malloc(sizeof(Patcher));
    g_state_patcher = (Patcher *)malloc(sizeof(Patcher));
    if (!g_read_patcher || !g_state_patcher)
        goto fail;

    Patcher_Construct(g_read_patcher);
    Patcher_Construct(g_state_patcher);

    const uint8_t clear_ecx[5] = {0x31, 0xC9, 0x90, 0x90, 0x90};
    const uint8_t clear_edx[5] = {0x31, 0xD2, 0x90, 0x90, 0x90};
    Patcher_Install_Patch(g_read_patcher, (uint64_t)scePadReadExt,
                          clear_ecx, sizeof(clear_ecx));
    Patcher_Install_Patch(g_state_patcher, (uint64_t)scePadReadStateExt,
                          clear_edx, sizeof(clear_edx));

    HOOK32(scePadRead);
    HOOK32(scePadReadState);
    g_previous_buttons = 0;
    g_input_started = true;
    return 0;

fail:
    if (g_read_patcher) {
        free(g_read_patcher);
        g_read_patcher = NULL;
    }
    if (g_state_patcher) {
        free(g_state_patcher);
        g_state_patcher = NULL;
    }
    return -1;
}

void vortex_input_shutdown(void)
{
    if (!g_input_started) return;
    UNHOOK(scePadRead);
    UNHOOK(scePadReadState);
    Patcher_Destroy(g_read_patcher);
    Patcher_Destroy(g_state_patcher);
    free(g_read_patcher);
    free(g_state_patcher);
    g_read_patcher = NULL;
    g_state_patcher = NULL;
    g_input_started = false;
    g_previous_buttons = 0;
}
