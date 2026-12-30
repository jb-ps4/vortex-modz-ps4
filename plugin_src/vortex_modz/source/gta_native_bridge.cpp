#include "vortex_gta_hook.h"
#include "vortex_render.h"
#include "vortex_menu.h"

#include <sys/types.h>
typedef unsigned short u_short;
typedef unsigned int u_int;
#include <Detour.h>
#include <orbis/libkernel.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>

/*
 * CUSA00411 v1.57 native bridge.
 *
 * These RVAs are specific to the supported GTA V eboot. Native calls and
 * drawing are only made from the game's script thread, reached through the
 * GET_PLAYER_PED native implementation hook.
 */
namespace {
static const uint64_t kGetPlayerPedRva = 0xAA9310;
static const uint64_t kGetFrameCountRva = 0x9F6430;
static const uint64_t kDrawRectRva = 0x9CCAC0;
static const uint64_t kSetTextFontRva = 0x9E19F0;
static const uint64_t kSetTextScaleRva = 0x9E18D0;
static const uint64_t kSetTextColourRva = 0x9E18F0;
static const uint64_t kSetTextCentreRva = 0x9E1930;
static const uint64_t kBeginTextRva = 0x9E0690;
static const uint64_t kAddTextRva = 0x9E08F0;
static const uint64_t kEndTextRva = 0x9E06C0;

struct NativeContext {
    void *return_data;
    uint32_t argument_count;
    void *argument_data;
    uint32_t data_count;
    void *script_vectors[4];
    uint8_t result_vectors[4][16];
};

struct NativeSetup : NativeContext {
    uint8_t buffer[256];

    NativeSetup() {
        memset(buffer, 0, sizeof(buffer));
        return_data = buffer;
        argument_data = buffer;
        argument_count = 0;
        data_count = 0;
        memset(script_vectors, 0, sizeof(script_vectors));
        memset(result_vectors, 0, sizeof(result_vectors));
    }

    template <typename T>
    void push(T value) {
        if (argument_count >= 32) return;
        uint8_t *slot = buffer + (argument_count * 8);
        memset(slot, 0, 8);
        memcpy(slot, &value, sizeof(T) < 8 ? sizeof(T) : 8);
        ++argument_count;
    }

    template <typename T>
    T result() const {
        T value{};
        memcpy(&value, buffer, sizeof(T));
        return value;
    }
};

/* RAGE native implementations return through the context buffer; the
 * implementation function itself has a void return ABI. The detoured
 * GET_PLAYER_PED entry point below is a separate int64_t-returning function. */
typedef void (*NativeHandler)(NativeContext *);
static uintptr_t g_eboot_base;
static Detour g_frame_detour;
static bool g_hook_installed;
static int g_last_frame = -1;
static bool g_first_frame_reported;
static bool g_player_godmode;
static bool g_super_jump;
static bool g_fast_move;
static bool g_vehicle_godmode;

template <typename R, typename... Args>
R native_call(uint64_t rva, Args... args) {
    NativeSetup context;
    (context.push(args), ...);
    if (!g_eboot_base) return R{};
    NativeHandler handler = reinterpret_cast<NativeHandler>(g_eboot_base + rva);
    handler(&context);
    return context.result<R>();
}

void gta_draw_rect(void *, float x, float y, float width, float height,
                   uint8_t red, uint8_t green, uint8_t blue, uint8_t alpha) {
    native_call<int32_t>(kDrawRectRva, x, y, width, height,
                         static_cast<int>(red), static_cast<int>(green),
                         static_cast<int>(blue), static_cast<int>(alpha), false);
}

void gta_draw_text(void *, const char *text, float x, float y, float scale,
                   uint8_t red, uint8_t green, uint8_t blue, uint8_t alpha,
                   bool centered) {
    if (!text) return;
    native_call<int32_t>(kSetTextFontRva, 0);
    native_call<int32_t>(kSetTextScaleRva, 1.0f, scale);
    native_call<int32_t>(kSetTextColourRva, static_cast<int>(red),
                         static_cast<int>(green), static_cast<int>(blue),
                         static_cast<int>(alpha));
    native_call<int32_t>(kSetTextCentreRva, centered);
    native_call<int32_t>(kBeginTextRva, "STRING");
    native_call<int32_t>(kAddTextRva, text);
    native_call<int32_t>(kEndTextRva, x, y, 0);
}


static void apply_menu_action(uint32_t action, int32_t ped) {
    if (!g_eboot_base) return;
    int32_t player = native_call<int32_t>(0xAAAFC0);
    int32_t vehicle = 0;
    if (ped && native_call<bool>(0xA8FF40, ped, false))
        vehicle = native_call<int32_t>(0xA90E80, ped, false);

    switch (action) {
        case 1:
            g_player_godmode = !g_player_godmode;
            if (ped) native_call<int32_t>(0x9B5D20, ped, g_player_godmode);
            vortex_menu_set_status(g_player_godmode ? "Player god mode: ON" : "Player god mode: OFF");
            break;
        case 2:
            if (ped) {
                int32_t max_health = native_call<int32_t>(0xA94900, ped);
                native_call<int32_t>(0x9B5D00, ped, max_health);
                native_call<int32_t>(0xA90930, ped, 100);
                vortex_menu_set_status("Health and armour restored");
            } else vortex_menu_set_status("Player ped not available");
            break;
        case 3:
            native_call<int32_t>(0xAA97A0, player, 0, false);
            native_call<int32_t>(0xAA9880, player, true);
            vortex_menu_set_status("Wanted level cleared");
            break;
        case 4:
            g_super_jump = !g_super_jump;
            vortex_menu_set_status(g_super_jump ? "Super jump: ON" : "Super jump: OFF");
            break;
        case 5:
            g_fast_move = !g_fast_move;
            vortex_menu_set_status(g_fast_move ? "Fast run and swim: ON" : "Fast run and swim: OFF");
            break;
        case 10:
            if (vehicle) {
                native_call<int32_t>(0xB22410, vehicle);
                native_call<int32_t>(0xB22480, vehicle);
                vortex_menu_set_status("Vehicle repaired");
            } else vortex_menu_set_status("Get into a vehicle first");
            break;
        case 11:
            if (vehicle) {
                native_call<int32_t>(0xB21250, vehicle, 0.0f);
                vortex_menu_set_status("Vehicle cleaned");
            } else vortex_menu_set_status("Get into a vehicle first");
            break;
        case 12:
            if (vehicle) {
                native_call<int32_t>(0xB26830, vehicle, 0);
                for (int slot = 11; slot <= 16; ++slot) {
                    int count = native_call<int32_t>(0xB27210, vehicle, slot);
                    if (count > 0) native_call<int32_t>(0xB26F80, vehicle, slot, count - 1, false);
                }
                native_call<int32_t>(0xB27380, vehicle, 18, true);
                vortex_menu_set_status("Maximum performance upgrades fitted");
            } else vortex_menu_set_status("Get into a vehicle first");
            break;
        case 13:
            if (vehicle) {
                g_vehicle_godmode = !g_vehicle_godmode;
                native_call<int32_t>(0x9B5D20, vehicle, g_vehicle_godmode);
                vortex_menu_set_status(g_vehicle_godmode ? "Vehicle god mode: ON" : "Vehicle god mode: OFF");
            } else vortex_menu_set_status("Get into a vehicle first");
            break;
        case 14:
        case 15:
        case 16:
            if (vehicle) {
                const int wheel_type = action == 14 ? 10 : (action == 15 ? 8 : 9);
                native_call<int32_t>(0xB269D0, vehicle, wheel_type);
                vortex_menu_set_status(action == 14 ? "Open Wheel / F1 wheels selected" :
                    (action == 15 ? "Benny's Original wheels selected" : "Benny's Bespoke wheels selected"));
            } else vortex_menu_set_status("Get into a vehicle first");
            break;
        default:
            break;
    }
}

static void feature_tick(int32_t ped) {
    const int32_t player = native_call<int32_t>(0xAAAFC0);
    if (ped && g_player_godmode)
        native_call<int32_t>(0x9B5D20, ped, true);
    if (g_super_jump)
        native_call<int32_t>(0x9FAB20, player);
    if (g_fast_move) {
        native_call<int32_t>(0xAAB800, player, 1.5f);
        native_call<int32_t>(0xAAB7A0, player, 1.5f);
    }
    if (ped && g_vehicle_godmode && native_call<bool>(0xA8FF40, ped, false)) {
        const int32_t vehicle = native_call<int32_t>(0xA90E80, ped, false);
        if (vehicle) native_call<int32_t>(0x9B5D20, vehicle, true);
    }
    const uint32_t action = vortex_menu_take_action();
    if (action) apply_menu_action(action, ped);
}

void draw_vortex_menu() {
    vortex_gta_ui_api_t api{};
    api.draw_rect = gta_draw_rect;
    api.draw_text = gta_draw_text;
    vortex_render_draw_gta_ui(&api);
}

typedef void (*NativeFunction)(NativeContext *);
static void get_player_ped_hook(NativeContext *context) {
    /* Run the original native first; its return value is written to return_data. */
    Detour_Stub(&g_frame_detour, NativeFunction, context);
    const int32_t ped = (context && context->return_data)
        ? *static_cast<int32_t *>(context->return_data) : 0;
    const int frame = native_call<int>(kGetFrameCountRva);
    if (frame != g_last_frame) {
        g_last_frame = frame;
        if (!g_first_frame_reported) {
            g_first_frame_reported = true;
            vortex_ui_notify_input("VORTEX GTA: script-thread hook active");
        }
        draw_vortex_menu();
        feature_tick(ped);
    }
}
} // namespace

extern "C" int vortex_gta_frame_hook_init(void) {
    if (g_hook_installed) return 0;

    OrbisKernelModuleInfo info;
    memset(&info, 0, sizeof(info));
    info.size = sizeof(info);
    /* OpenOrbis exposes this through a generic kernel stub. */
    typedef int (*GetModuleInfoFn)(int, OrbisKernelModuleInfo *);
    GetModuleInfoFn get_module_info =
        reinterpret_cast<GetModuleInfoFn>(&sceKernelGetModuleInfo);
    if (get_module_info(0, &info) != 0 || info.segmentCount == 0) {
        vortex_ui_notify_input("VORTEX GTA: cannot resolve game image");
        return -1;
    }

    g_eboot_base = reinterpret_cast<uintptr_t>(info.segmentInfo[0].address);
    if (!g_eboot_base) {
        vortex_ui_notify_input("VORTEX GTA: invalid game image base");
        return -2;
    }

    Detour_Construct(&g_frame_detour, DetourMode_x64);
    void *stub = Detour_DetourFunction(
        &g_frame_detour,
        static_cast<uint64_t>(g_eboot_base + kGetPlayerPedRva),
        reinterpret_cast<void *>(&get_player_ped_hook));
    if (!stub) {
        g_eboot_base = 0;
        vortex_ui_notify_input("VORTEX GTA: script-thread hook failed");
        return -3;
    }

    g_last_frame = -1;
    g_first_frame_reported = false;
    g_hook_installed = true;
    vortex_ui_notify_input("VORTEX GTA: script-thread hook installed");
    return 0;
}

extern "C" void vortex_gta_frame_hook_shutdown(void) {
    if (!g_hook_installed) return;
    Detour_Destroy(&g_frame_detour);
    g_hook_installed = false;
    g_eboot_base = 0;
    g_last_frame = -1;
    g_first_frame_reported = false;
}
