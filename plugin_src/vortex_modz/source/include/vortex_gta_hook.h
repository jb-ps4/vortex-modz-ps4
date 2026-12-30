#ifndef VORTEX_GTA_HOOK_H
#define VORTEX_GTA_HOOK_H

#ifdef __cplusplus
extern "C" {
#endif

/* Installs the CUSA00411 v1.57 GTA script-thread drawing hook. */
int vortex_gta_frame_hook_init(void);
void vortex_gta_frame_hook_shutdown(void);

#ifdef __cplusplus
}
#endif

#endif
