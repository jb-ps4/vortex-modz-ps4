#include <stdio.h>
#include "menu.h"

void vortex_show_menu(void)
{
    printf("\n");
    printf("================================\n");
    printf("       VORTEX MODZ v0.1\n");
    printf("================================\n");
    printf("  1. Heist\n");
    printf("  2. Vehicle\n");
    printf("  3. Player\n");
    printf("  4. World\n");
    printf("  5. Save Editor\n");
    printf("  6. Settings\n");
    printf("================================\n");
}

void vortex_select_section(VortexMenuSection section)
{
    printf("Selected section: %d\n", section);
}
