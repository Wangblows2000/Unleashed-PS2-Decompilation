#include "common.h"
extern "C" void func_0020EFB0(void* a0, void* a1, f32 f);
extern "C" void func_00531620(void* a0, void* a1, void* a2, f32 f);
extern "C" void func_0020EF40(u8* s1, u8* s0, f32 f) {
    s32 c = *(s32*)s1 != 0;
    if (c != 0) {
        func_0020EFB0(s1 + 8, *(void**)(s1 + 4), f);
        func_00531620(*(void**)s1, *(void**)(s0 + 4), *(void**)(s1 + 4), *(f32*)(s1 + 8));
    }
}
