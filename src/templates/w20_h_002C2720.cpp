// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*);
extern "C" void* func_@A1@(void*);
extern "C" void* func_@A2@(void*);
extern "C" void func_@SELF@(void* p0) {
    u8 t1 = *(u8*)((u8*)p0 + 0);
    if ((void*)(u32)t1) {
        void* t2 = *(void**)((u8*)p0 + 4);
        void* r1 = func_@A0@(t2);
        void* t3 = *(void**)((u8*)p0 + 8);
        void* r2 = func_@A1@(t3);
        void* t4 = *(void**)((u8*)p0 + 12);
        void* r3 = func_@A2@(t4);
    }
    return;
}
