// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*, void*, void*, void*, void*);
extern "C" void func_@SELF@(void* p0, void* p1) {
    u8 t1 = *(u8*)((u8*)p0 + 148);
    *(u8*)((u8*)p0 + 149) = (u8)(u32)(void*)(u32)t1;
    *(u8*)((u8*)p0 + 148) = (u8)(u32)p1;
    *(u8*)((u8*)p0 + 150) = (u8)(u32)(void*)0;
    if ((u32)(void*)((u32)p1 & 255) == (u32)(void*)23) {
        void* r1 = func_@A0@(p0, (void*)15, (void*)1, (void*)7, (void*)(-1));
    }
    return;
}
