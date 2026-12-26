#include <stdio.h>

/*
 * VORTEX MODZ
 * Native PS4 plugin starter
 * Offline Story Mode project
 *
 * This is a source scaffold, not a compiled PS4 plugin.
 */

#define VORTEX_NAME "VORTEX MODZ"
#define VORTEX_VERSION "0.1.0"

int vortex_init(void)
{
    printf("%s v%s starting...\n",
           VORTEX_NAME,
           VORTEX_VERSION);

    return 0;
}

void vortex_shutdown(void)
{
    printf("VORTEX MODZ shutting down...\n");
}
