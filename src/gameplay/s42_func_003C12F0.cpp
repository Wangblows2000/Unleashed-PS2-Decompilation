#include "common.h"
extern "C" f32 func_003D8470(void* p);
extern "C" void func_001F8130(void* p, int k);
extern "C" s32 func_003D8530(void* p);
extern "C" void func_003C18C0(void* t, int k);
extern "C" void func_003C12F0(char* t) {
    if (*(s32*)(t + 0x1A0) == 0) {
        if (!(func_003D8470(t + 0x1E8) < 0.3f)) func_001F8130(*(void**)(t + 0x1A8), 1);
    }
    if (func_003D8530(t + 0x1E8) == 0) {
        func_003C18C0(t, 0);
        t[0x210] = 2;
        t[0x211] = 0;
    }
}
