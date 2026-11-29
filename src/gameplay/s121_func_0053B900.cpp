#include "common.h"
extern "C" s32 func_0065D770(void* name, s32 mode);
extern "C" s32 func_0065DB78(s32 fd, s32 off, s32 whence);
extern "C" s32 func_0065DDB8(s32 fd, void* buf, s32 n);
extern "C" void func_0065DA00(s32 fd);
extern "C" s32 func_0053B900(void* name, void* buf) {
    s32 fd;
    s32 size = 0;
    void* b = buf;
    fd = func_0065D770(name, 1);
    if (fd >= 0) {
        size = func_0065DB78(fd, 0, 2);
        func_0065DB78(fd, 0, 0);
    }
    if (size > 0) {
        s32 n = size;
        size = func_0065DDB8(fd, b, n);
        if (size >= 0 && size != n) size = -1;
    }
    if (fd >= 0) func_0065DA00(fd);
    return size;
}
