// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*, void*);
extern "C" void* func_@A1@(void*, void*);
extern "C" void* func_@A2@(void*);
extern "C" void func_@SELF@(void* p0, void* p1) {
    void* r1 = func_@A0@(p0, p1);
    if (!p1) {
        void* r2 = func_@A1@(p0, (void*)0);
        void* t1 = *(void**)((u8*)p0 + 520);
        if ((u32)t1 == (u32)(void*)2) {
            void* r3 = func_@A2@(p0);
        }
    }
    return;
}
