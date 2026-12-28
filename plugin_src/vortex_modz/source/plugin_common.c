#include <string.h>
#include "plugin_common.h"

/* GoldHEN Plugins Repository notification helper pattern. */
void NotifyStatic(const char *icon_uri, const char *message)
{
    OrbisNotificationRequest request;
    memset(&request, 0, sizeof(request));
    request.type = NotificationRequest;
    request.unk3 = 0;
    request.useIconImageUri = 1;
    request.targetId = -1;
    strncpy(request.message, message, sizeof(request.message) - 1);
    strncpy(request.iconUri, icon_uri, sizeof(request.iconUri) - 1);
    sceKernelSendNotificationRequest(0, &request, sizeof(request), 0);
}
