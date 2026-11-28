// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*);
extern "C" void* func_@A1@(void*, void*);
extern "C" void func_@SELF@(void* p0) {
    void* t1 = *(void**)((u8*)p0 + 412);
    if (t1) {
        void* r1 = func_@A0@(t1);
        if (r1) {
            void* t2 = *(void**)((u8*)p0 + 420);
            void* r2 = func_@A1@(t2, (void*)((u8*)p0 + 192));
            u8 t3 = *(u8*)((u8*)p0 + 424);
            *(u8*)((u8*)p0 + 424) = (u8)(u32)(void*)((u8*)(void*)(u32)t3 + 1);
        }
    }
    return;
}
