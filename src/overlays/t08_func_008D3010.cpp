#include "common.h"
extern "C" void func_008D3010(u8* self, s32 f) {
    if (f) {
        *(f32*)(self + 0xA64) = 10.0f;
    } else {
        *(f32*)(self + 0xA64) = 1.0f;
    }
}
