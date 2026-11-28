// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*, void*);
extern "C" void* func_@A1@(void*, void*);
extern "C" void func_@SELF@(void* p0) {
    u16 t1 = *(u16*)((u8*)p0 + 26);
    if ((void*)((u32)(void*)(u32)t1 & 1)) {
        void* q1;
        if ((void*)((u32)(void*)(u32)t1 & 8)) {
            void* r1 = func_@A0@(p0, (void*)(u32)t1);
            q1 = r1;
        } else {
            void* r2 = func_@A1@(p0, (void*)(u32)t1);
            q1 = r2;
        }
    }
    return;
}
