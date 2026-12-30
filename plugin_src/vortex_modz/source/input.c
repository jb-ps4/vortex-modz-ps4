#include <Common.h>
#include <Patcher.h>
#include "pad_compat.h"
#include "vortex_menu.h"

HOOK_INIT(scePadRead);
HOOK_INIT(scePadReadState);

static Patcher *g_read_patcher;
static Patcher *g_state_patcher;
static bool g_input_started;
static bool g_first_pad_reported;
static uint32_t g_previous_buttons;
static uint8_t g_up_hold_ticks;
static uint8_t g_down_hold_ticks;
static uint8_t g_left_hold_ticks;
static uint8_t g_right_hold_ticks;

/* First move is immediate; held directions repeat only after a pause. */
#define VORTEX_REPEAT_DELAY 18U
#define VORTEX_REPEAT_INTERVAL 6U

static bool vortex_repeat_direction(uint32_t buttons, uint32_t previous,
                                    uint32_t mask, uint8_t *hold_ticks)
{
    if ((buttons & mask) == 0) {
        *hold_ticks = 0;
        return false;
    }
    if ((previous & mask) == 0) {
        *hold_ticks = 0;
        return true;
    }
    if (*hold_ticks < VORTEX_REPEAT_DELAY) {
        ++(*hold_ticks);
        return false;
    }
    ++(*hold_ticks);
    if (((*hold_ticks - VORTEX_REPEAT_DELAY) % VORTEX_REPEAT_INTERVAL) == 0)
        return true;
    return false;
}

/* Emit a second, independent diagnostic only after a real pad callback. */
static void vortex_process_pad(ScePadData *pad)
{
    if (!pad) return;
    if (!g_first_pad_reported) {
        g_first_pad_reported = true;
        vortex_ui_notify_input("VORTEX INPUT: controller data received");
    }

    const uint32_t buttons = pad->buttons;
    vortex_menu_handle_buttons(buttons);
    const vortex_menu_state_t state = vortex_menu_get_state();
    if (!state.visible) {
        g_previous_buttons = buttons;
        return;
    }

    const uint32_t pressed = buttons & ~g_previous_buttons;
    if (vortex_repeat_direction(buttons, g_previous_buttons, 0x00000010U, &g_up_hold_ticks))
        vortex_menu_move(-1);
    if (vortex_repeat_direction(buttons, g_previous_buttons, 0x00000040U, &g_down_hold_ticks))
        vortex_menu_move(1);
    if (vortex_repeat_direction(buttons, g_previous_buttons, 0x00000020U, &g_left_hold_ticks))
        vortex_menu_change_category(1);
    if (vortex_repeat_direction(buttons, g_previous_buttons, 0x00000080U, &g_right_hold_ticks))
        vortex_menu_change_category(-1);
    if (pressed & 0x00004000U) vortex_menu_activate();
    if (pressed & 0x00002000U) vortex_menu_close();
    g_previous_buttons = buttons;
}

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
    /* scePadReadState uses zero for success, matching GoldHEN gamepad_helper. */
    if (result == 0 && data)
        vortex_process_pad(data);
    return result;
}

int vortex_input_init(void)
{
    if (g_input_started) return 0;
    char module_path[256];
    int module_handle = 0;
    const char *sandbox = sceKernelGetFsSandboxRandomWord();
    if (!sandbox || !sandbox[0]) return -1;

    snprintf(module_path, sizeof(module_path), "/%s/common/lib/libScePad.sprx", sandbox);
    if (sys_dynlib_load_prx(module_path, &module_handle) < 0) return -2;

    g_read_patcher = (Patcher *)malloc(sizeof(Patcher));
    g_state_patcher = (Patcher *)malloc(sizeof(Patcher));
    if (!g_read_patcher || !g_state_patcher) goto fail_alloc;

    Patcher_Construct(g_read_patcher);
    Patcher_Construct(g_state_patcher);
    const uint8_t clear_ecx[5] = {0x31, 0xC9, 0x90, 0x90, 0x90};
    const uint8_t clear_edx[5] = {0x31, 0xD2, 0x90, 0x90, 0x90};
    Patcher_Install_Patch(g_read_patcher, (uint64_t)scePadReadExt, clear_ecx, sizeof(clear_ecx));
    Patcher_Install_Patch(g_state_patcher, (uint64_t)scePadReadStateExt, clear_edx, sizeof(clear_edx));

    HOOK32(scePadRead);
    HOOK32(scePadReadState);
    g_previous_buttons = 0;
    g_up_hold_ticks = g_down_hold_ticks = 0;
    g_left_hold_ticks = g_right_hold_ticks = 0;
    g_first_pad_reported = false;
    g_input_started = true;
    return 0;

fail_alloc:
    free(g_read_patcher);
    free(g_state_patcher);
    g_read_patcher = NULL;
    g_state_patcher = NULL;
    return -3;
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
    g_first_pad_reported = false;
    g_previous_buttons = 0;
    g_up_hold_ticks = g_down_hold_ticks = 0;
    g_left_hold_ticks = g_right_hold_ticks = 0;
}
