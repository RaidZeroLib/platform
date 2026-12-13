// Filesystem Access
#pragma once

#include <v5/sdk/common.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum FRESULT : uint8_t {
    FR_OK = 0,
    FR_DISK_ERR = 1,
    FR_INT_ERR = 2,
    FR_NOT_READY = 3,
    FR_NO_FILE = 4,
    FR_NO_PATH = 5,
    FR_INVALID_NAME = 6,
    FR_DENIED = 7,
    FR_EXIST = 8,
    FR_INVALID_OBJECT = 9,
    FR_WRITE_PROTECTED = 10,
    FR_INVALID_DRIVE = 11,
    FR_NOT_ENABLED = 12,
    FR_NO_FILESYSTEM = 13,
    FR_MKFS_ABORTED = 14,
    FR_TIMEOUT = 15,
    FR_LOCKED = 16,
    FR_NOT_ENOUGH_CORE = 17,
    FR_TOO_MANY_OPEN_FILES = 18,
    FR_INVALID_PARAMETER = 19,
} FRESULT;

typedef void FIL;

V5_SDK_FUNCTION FRESULT vexFileMountSD(void) {
    return V5_SDK_CALL(0x7d0, FRESULT, (void))();
}

V5_SDK_FUNCTION FRESULT vexFileDirectoryGet(const char *path, char *buffer, uint32_t len) {
    return V5_SDK_CALL(0x7d4, FRESULT, (const char *, char *, uint32_t))(path, buffer, len);
}

V5_SDK_FUNCTION FIL *vexFileOpen(const char *filename, const char *mode) {
    return V5_SDK_CALL(0x7d8, FIL *, (const char *, const char *))(filename, mode);
}

V5_SDK_FUNCTION FIL *vexFileOpenWrite(const char *filename) {
    return V5_SDK_CALL(0x7dc, FIL *, (const char *))(filename);
}

V5_SDK_FUNCTION FIL *vexFileOpenCreate(const char *filename) {
    return V5_SDK_CALL(0x7e0, FIL *, (const char *))(filename);
}

V5_SDK_FUNCTION void vexFileClose(FIL *fdp) {
    V5_SDK_CALL(0x7e4, void, (FIL *))(fdp);
}

V5_SDK_FUNCTION int32_t vexFileWrite(char *buf, uint32_t size, uint32_t nItems, FIL *fdp) {
    return V5_SDK_CALL(0x7ec, int32_t, (char *, uint32_t, uint32_t, FIL *))(buf, size, nItems, fdp);
}

V5_SDK_FUNCTION int32_t vexFileSize(FIL *fdp) {
    return V5_SDK_CALL(0x7f0, int32_t, (FIL *))(fdp);
}

V5_SDK_FUNCTION FRESULT vexFileSeek(FIL *fdp, uint32_t offset, int32_t whence) {
    return V5_SDK_CALL(0x7f4, FRESULT, (FIL *, uint32_t, int32_t))(fdp, offset, whence);
}

V5_SDK_FUNCTION int32_t vexFileRead(char *buf, uint32_t size, uint32_t nItems, FIL *fdp) {
    return V5_SDK_CALL(0x7f8, int32_t, (char *, uint32_t, uint32_t, FIL *))(buf, size, nItems, fdp);
}

V5_SDK_FUNCTION bool vexFileDriveStatus(uint32_t drive) {
    return V5_SDK_CALL(0x7fc, bool, (uint32_t))(drive);
}

V5_SDK_FUNCTION int32_t vexFileTell(FIL *fdp) {
    return V5_SDK_CALL(0x800, int32_t, (FIL *))(fdp);
}

V5_SDK_FUNCTION void vexFileSync(FIL *fdp) {
    V5_SDK_CALL(0x804, void, (FIL *))(fdp);
}

V5_SDK_FUNCTION uint32_t vexFileStatus(const char *filename) {
    return V5_SDK_CALL(0x808, uint32_t, (const char *))(filename);
}

#ifdef __cplusplus
}
#endif
