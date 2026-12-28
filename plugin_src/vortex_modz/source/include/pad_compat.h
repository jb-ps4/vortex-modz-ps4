#ifndef VORTEX_PAD_COMPAT_H
#define VORTEX_PAD_COMPAT_H
#include <stdbool.h>
#include <stdint.h>

typedef struct { uint8_t x, y; } ScePadAnalogStick;
typedef struct { uint8_t l2, r2, padding[2]; } ScePadAnalogButtons;
typedef struct { float x, y, z, w; } SceFQuaternion;
typedef struct { float x, y, z; } SceFVector3;
typedef struct {
    uint16_t x, y;
    uint8_t id;
    uint8_t reserve[3];
} ScePadTouch;
typedef struct {
    uint8_t touchNum;
    uint8_t reserve[3];
    uint32_t reserve1;
    ScePadTouch touch[2];
} ScePadTouchData;
typedef struct {
    uint32_t extensionUnitId;
    uint8_t reserve[1];
    uint8_t dataLength;
    uint8_t data[10];
} ScePadExtensionUnitData;

typedef struct ScePadData {
    uint32_t buttons;
    ScePadAnalogStick leftStick;
    ScePadAnalogStick rightStick;
    ScePadAnalogButtons analogButtons;
    SceFQuaternion orientation;
    SceFVector3 acceleration;
    SceFVector3 angularVelocity;
    ScePadTouchData touchData;
    bool connected;
    uint64_t timestamp;
    ScePadExtensionUnitData extensionUnitData;
    uint8_t connectedCount;
    uint8_t reserve[2];
    uint8_t deviceUniqueDataLen;
    uint8_t deviceUniqueData[12];
} ScePadData;

int scePadRead(int32_t handle, ScePadData *data, int32_t count);
int scePadReadState(int32_t handle, ScePadData *data);
int scePadReadExt(int32_t handle, ScePadData *data, int32_t count);
int scePadReadStateExt(int32_t handle, ScePadData *data);
#endif
