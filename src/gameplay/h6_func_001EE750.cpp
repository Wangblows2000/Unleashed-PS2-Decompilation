#include "common.h"
extern "C" void func_003AF6D0(void* p);
extern "C" void func_001EE750(u8* self, f32 f) {
    if (*(s32*)(self + 0x11B0) != 0) {
        *(f32*)(self + 0x11A4) = *(f32*)(self + 0x11A4) + f;
        func_003AF6D0(*(void**)(self + 0x180));
    }
}
