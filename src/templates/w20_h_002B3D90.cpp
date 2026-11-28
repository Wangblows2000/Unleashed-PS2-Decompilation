// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*, void*);
extern "C" void* func_@A1@(void*, void*);
extern "C" void* func_@A2@(void*);
extern u8 D_@A3@[];
extern "C" void func_@SELF@(void* p0) {
    if (p0) {
        *(u32*)((u8*)p0 + 0) = (u32)(void*)D_@A3@;
        void* r1 = func_@A0@((void*)((u8*)p0 + 60), (void*)(-1));
        void* r2 = func_@A1@((void*)((u8*)p0 + 32), (void*)(-1));
        void* r3 = func_@A2@(p0);
    }
    return;
}
