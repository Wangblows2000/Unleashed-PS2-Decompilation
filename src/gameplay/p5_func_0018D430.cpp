#include "common.h"
extern "C" f32 func_0016EC60(void*);
extern "C" f32 func_0016E3B0(void*);

static inline u8 impl(char* self) {
    f32 t = *(f32*)(self + 0x50C);
    if (func_0016EC60(self) - t < 1.0f) {
        return (s32)!*(u8*)(self + 0x510);
    }
    f32 v = func_0016E3B0(self);
    if (v < 20.0f) return false;
    if (v < 60.0f) return true;
    return false;
}

extern "C" u8 func_0018D430(char* self) {
    return impl(self);
}
