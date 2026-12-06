#include "common.h"
extern "C" s32 func_00421CD0(void* obj, void* key, const char* name);
extern "C" int func_00681230(char* buf, const char* fmt, ...);

static inline s32 impl(char* self, void* key, const char* fmt, u32 n) {
    s32 r;
    void* obj = *(void**)(self + 0x4C);
    if (n == 0) {
        if ((u8)func_00421CD0(obj, key, fmt)) {
            r = 0;
        } else {
            r = -1;
        }
    } else {
        u32 i;
        for (i = 0; i < n; i++) {
            char buf[32];
            func_00681230(buf, fmt, i + 1);
            if ((u8)func_00421CD0(obj, key, buf)) return i;
        }
        r = -1;
    }
    return r;
}

extern "C" s32 func_004224E0(char* self, void* key, const char* fmt, u32 n) {
    return impl(self, key, fmt, n);
}
