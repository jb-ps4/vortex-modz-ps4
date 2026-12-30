#include <Common.h>
#include <stdint.h>
#include "vortex_render.h"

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
static bool g_hook_started;
static bool g_first_flip_reported;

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

    /* One notification proves the callback ran without spamming every frame. */
    if (!g_first_flip_reported) {
        g_first_flip_reported = true;
        vortex_ui_notify_input("VORTEX RENDER: GTA frame-flip hook detected");
    }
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

int vortex_render_hook_init(void)
{
    if (g_hook_started)
        return 0;

    g_standard_flip_count = 0;
    g_workload_flip_count = 0;
    g_last_buffer_index = UINT32_MAX;
    g_last_video_out_handle = 0;
    g_last_submit_result = 0;
    g_first_flip_reported = false;

    HOOK32(sceGnmSubmitAndFlipCommandBuffers);
    HOOK32(sceGnmSubmitAndFlipCommandBuffersForWorkload);
    g_hook_started = true;
    return 0;
}

void vortex_render_hook_shutdown(void)
{
    if (!g_hook_started)
        return;
    UNHOOK(sceGnmSubmitAndFlipCommandBuffers);
    UNHOOK(sceGnmSubmitAndFlipCommandBuffersForWorkload);
    g_hook_started = false;
}

vortex_render_hook_stats_t vortex_render_hook_get_stats(void)
{
    vortex_render_hook_stats_t stats;
    stats.standard_flip_count = g_standard_flip_count;
    stats.workload_flip_count = g_workload_flip_count;
    stats.last_buffer_index = g_last_buffer_index;
    stats.last_video_out_handle = g_last_video_out_handle;
    stats.last_submit_result = g_last_submit_result;
    return stats;
}
