#include "plugin_common.h"
#include <orbis/libkernel.h>

typedef struct {
    int32_t type, reqId, priority, msgId, targetId, userId, unk1, unk2, appId, errorNum, unk3;
    unsigned char useIconImageUri;
    char message[1024];
    char iconUri[1024];
    char unk[1024];
} VehicleSpawnerNotification;

void NotifyStatic(const char* IconUri, const char* text) {
    VehicleSpawnerNotification Buffer;
    memset(&Buffer, 0, sizeof(Buffer));
    Buffer.type = 0;
    Buffer.unk3 = 0;
    Buffer.useIconImageUri = 1;
    Buffer.targetId = -1;
    strncpy(Buffer.message, text, sizeof(Buffer.message) - 1);
    strncpy(Buffer.iconUri, IconUri, sizeof(Buffer.iconUri) - 1);
    sceKernelSendNotificationRequest(0, (void*)&Buffer, sizeof(Buffer), 0);
}

void Notify(const char* IconUri, const char *FMT, ...) {
    OrbisNotificationRequest Buffer;
    memset(&Buffer, 0, sizeof(Buffer));
    va_list args;
    va_start(args, FMT);
    vsnprintf(Buffer.message, sizeof(Buffer.message), FMT, args);
    va_end(args);
    Buffer.type = NotificationRequest;
    Buffer.unk3 = 0;
    Buffer.useIconImageUri = 1;
    Buffer.targetId = -1;
    strncpy(Buffer.iconUri, IconUri, sizeof(Buffer.iconUri) - 1);
    sceKernelSendNotificationRequest(0, &Buffer, sizeof(Buffer), 0);
}
