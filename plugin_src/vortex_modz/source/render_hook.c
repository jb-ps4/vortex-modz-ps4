#include <Common.h>
#include <stdint.h>
#include <orbis/_types/video.h>
#include "vortex_render.h"

#define VORTEX_MAX_VIDEO_BUFFERS 16

/* GoldHEN's Detour macros accept a resolved function-pointer variable. */
int32_t (*sceVideoOutRegisterBuffers)(
    int32_t handle, int32_t start_index, void *const *addresses,
    int32_t buffer_count, const OrbisVideoOutBufferAttribute *attribute);

HOOK_INIT(sceVideoOutRegisterBuffers);
HOOK_INIT(sceGnmSubmitAndFlipCommandBuffers);
HOOK_INIT(sceGnmSubmitAndFlipCommandBuffersForWorkload);

int32_t sceGnmSubmitAndFlipCommandBuffers(
    uint32_t count, void *dcb_gpu_addrs[], uint32_t *dcb_sizes_in_bytes,
    void *ccb_gpu_addrs[], uint32_t *ccb_sizes_in_bytes,
    uint32_t video_out_handle, uint32_t buffer_index,
    uint32_t flip_mode, int64_t flip_arg);

int32_t sceGnmSubmitAndFlipCommandBuffersForWorkload(
    uint32_t workload, uint32_t count, void *dcb_gpu_addrs[],
    uint32_t *dcb_sizes_in_bytes, void *ccb_gpu_addrs[],
    uint32_t *ccb_sizes_in_bytes, uint32_t video_out_handle,
    uint32_t buffer_index, uint32_t flip_mode, int64_t flip_arg);

static volatile uint64_t g_standard_flip_count;
static volatile uint64_t g_workload_flip_count;
static volatile uint32_t g_last_buffer_index = UINT32_MAX;
static volatile uint32_t g_last_video_out_handle;
static volatile int32_t g_last_submit_result;
static volatile uint64_t g_registered_buffer_addresses[VORTEX_MAX_VIDEO_BUFFERS];
static volatile uint32_t g_registered_buffer_count;
static volatile uint32_t g_registered_format;
static volatile uint64_t g_register_call_count;
static bool g_videoout_hook_installed;
static bool g_hook_started;
static bool g_first_flip_reported;
static bool g_first_registration_reported;

static void record_flip(uint32_t video_out_handle, uint32_t buffer_index,
                        int32_t submit_result, bool workload_path)
{
    g_last_video_out_handle = video_out_handle;
    g_last_buffer_index = buffer_index;
    g_last_submit_result = submit_result;
    if (workload_path)
        __sync_fetch_and_add(&g_workload_flip_count, 1);
    else
        __sync_fetch_and_add(&g_standard_flip_count, 1);

    if (!g_first_flip_reported) {
        g_first_flip_reported = true;
        vortex_ui_notify_input("VORTEX RENDER: GTA frame-flip hook detected");
    }
}

int32_t sceVideoOutRegisterBuffers_hook(
    int32_t handle, int32_t start_index, void *const *addresses,
    int32_t buffer_count, const OrbisVideoOutBufferAttribute *attribute)
{
    const int32_t result = HOOK_CONTINUE(
        sceVideoOutRegisterBuffers,
        int32_t (*)(int32_t, int32_t, void *const *, int32_t,
                    const OrbisVideoOutBufferAttribute *),
        handle, start_index, addresses, buffer_count, attribute);

    if (result >= 0 && addresses != NULL && buffer_count > 0) {
        const int32_t limit = buffer_count > VORTEX_MAX_VIDEO_BUFFERS
                                  ? VORTEX_MAX_VIDEO_BUFFERS : buffer_count;
        for (int32_t i = 0; i < limit; ++i) {
            const int32_t slot = start_index + i;
            if (slot >= 0 && slot < VORTEX_MAX_VIDEO_BUFFERS)
                g_registered_buffer_addresses[slot] = (uint64_t)(uintptr_t)addresses[i];
        }
        if (start_index >= 0) {
            const uint32_t end = (uint32_t)start_index + (uint32_t)limit;
            if (end > g_registered_buffer_count)
                g_registered_buffer_count = end > VORTEX_MAX_VIDEO_BUFFERS
                                                 ? VORTEX_MAX_VIDEO_BUFFERS : end;
        }
        if (attribute != NULL)
            g_registered_format = (uint32_t)attribute->format;

        __sync_fetch_and_add(&g_register_call_count, 1);
        if (!g_first_registration_reported) {
            g_first_registration_reported = true;
            vortex_ui_notify_input("VORTEX RENDER: GTA display buffers captured");
        }
    }
    return result;
}

int32_t sceGnmSubmitAndFlipCommandBuffers_hook(
    uint32_t count, void *dcb_gpu_addrs[], uint32_t *dcb_sizes_in_bytes,
    void *ccb_gpu_addrs[], uint32_t *ccb_sizes_in_bytes,
    uint32_t video_out_handle, uint32_t buffer_index,
    uint32_t flip_mode, int64_t flip_arg)
{
    const int32_t result = HOOK_CONTINUE(
        sceGnmSubmitAndFlipCommandBuffers,
        int32_t (*)(uint32_t, void **, uint32_t *, void **, uint32_t *,
                    uint32_t, uint32_t, uint32_t, int64_t),
        count, dcb_gpu_addrs, dcb_sizes_in_bytes, ccb_gpu_addrs,
        ccb_sizes_in_bytes, video_out_handle, buffer_index, flip_mode, flip_arg);
    record_flip(video_out_handle, buffer_index, result, false);
    return result;
}

int32_t sceGnmSubmitAndFlipCommandBuffersForWorkload_hook(
    uint32_t workload, uint32_t count, void *dcb_gpu_addrs[],
    uint32_t *dcb_sizes_in_bytes, void *ccb_gpu_addrs[],
    uint32_t *ccb_sizes_in_bytes, uint32_t video_out_handle,
    uint32_t buffer_index, uint32_t flip_mode, int64_t flip_arg)
{
    const int32_t result = HOOK_CONTINUE(
        sceGnmSubmitAndFlipCommandBuffersForWorkload,
        int32_t (*)(uint32_t, uint32_t, void **, uint32_t *, void **,
                    uint32_t *, uint32_t, uint32_t, uint32_t, int64_t),
        workload, count, dcb_gpu_addrs, dcb_sizes_in_bytes, ccb_gpu_addrs,
        ccb_sizes_in_bytes, video_out_handle, buffer_index, flip_mode, flip_arg);
    record_flip(video_out_handle, buffer_index, result, true);
    return result;
}

static int install_videoout_registration_hook(void)
{
    const int32_t module = (int32_t)sceKernelLoadStartModule(
        "libSceVideoOut.sprx", 0, NULL, 0, NULL, NULL);
    if (module <= 0)
        return -1;

    if (sceKernelDlsym(module, "sceVideoOutRegisterBuffers",
                       (void **)&sceVideoOutRegisterBuffers) < 0 ||
        sceVideoOutRegisterBuffers == NULL)
        return -2;

    HOOK32(sceVideoOutRegisterBuffers);
    g_videoout_hook_installed = true;
    return 0;
}

int vortex_render_hook_init(void)
{
    if (g_hook_started)
        return 0;

    g_standard_flip_count = 0;
    g_workload_flip_count = 0;
    g_last_buffer_index = UINT32_MAX;
    g_last_video_out_handle = 0;
    g_last_submit_result = 0;
    g_registered_buffer_count = 0;
    g_registered_format = 0;
    g_register_call_count = 0;
    g_videoout_hook_installed = false;
    g_first_flip_reported = false;
    g_first_registration_reported = false;

    /* Registration capture is optional: keep the existing flip observers alive
       if this title/firmware does not expose the VideoOut export. */
    const int registration_status = install_videoout_registration_hook();
    HOOK32(sceGnmSubmitAndFlipCommandBuffers);
    HOOK32(sceGnmSubmitAndFlipCommandBuffersForWorkload);
    g_hook_started = true;

    if (registration_status != 0)
        vortex_ui_notify_input("VORTEX RENDER: VideoOut buffer hook unavailable");
    return 0;
}

void vortex_render_hook_shutdown(void)
{
    if (!g_hook_started)
        return;
    if (g_videoout_hook_installed) {
        UNHOOK(sceVideoOutRegisterBuffers);
        g_videoout_hook_installed = false;
    }
    UNHOOK(sceGnmSubmitAndFlipCommandBuffers);
    UNHOOK(sceGnmSubmitAndFlipCommandBuffersForWorkload);
    g_hook_started = false;
}

vortex_render_hook_stats_t vortex_render_hook_get_stats(void)
{
    vortex_render_hook_stats_t stats = {0};
    stats.standard_flip_count = g_standard_flip_count;
    stats.workload_flip_count = g_workload_flip_count;
    stats.last_buffer_index = g_last_buffer_index;
    stats.last_video_out_handle = g_last_video_out_handle;
    stats.last_submit_result = g_last_submit_result;
    stats.register_call_count = g_register_call_count;
    stats.registered_buffer_count = g_registered_buffer_count;
    stats.registered_format = g_registered_format;
    stats.videoout_hook_installed = g_videoout_hook_installed;
    for (uint32_t i = 0; i < VORTEX_MAX_VIDEO_BUFFERS; ++i)
        stats.registered_buffer_addresses[i] = g_registered_buffer_addresses[i];
    return stats;
}
