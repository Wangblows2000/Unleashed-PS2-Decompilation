#include "common.h"
extern "C" void func_001F8840(void* a, void* b, void* c);
extern "C" void func_0016DF00(void* a, void* b);
extern "C" void func_001841B0(u8* a, f32* b, s32 c) {
    u8 tmp[0x10];
    *(f32*)(a + 0x340) = b[0];
    *(f32*)(a + 0x344) = b[1];
    *(f32*)(a + 0x348) = b[2];
    *(f32*)(a + 0x34C) = b[3];
    if (c != 0) {
        func_001F8840(tmp, a + 0x330, a + 0x340);
        func_0016DF00(a, tmp);
    }
}
