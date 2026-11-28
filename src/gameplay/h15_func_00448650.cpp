#include "common.h"
extern "C" s32 func_001F8300(void*, void*);
extern "C" void func_004486A0(void*);
extern "C" void func_00448650(u8* a0) {
    if (func_001F8300(a0 + 0x1E0, a0 + 0xC0) != 0) {
        func_004486A0(a0);
        *(u16*)(a0 + 4) = *(u16*)(a0 + 4) | 1;
    }
}
