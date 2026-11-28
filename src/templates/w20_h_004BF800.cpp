// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*);
extern "C" void* func_@A1@(void*);
extern "C" void* func_@A2@(void*);
extern "C" void* func_@A3@(void*);
extern "C" void func_@SELF@(void* p0) {
    u8 t1 = *(u8*)((u8*)p0 + 615);
    if (!(void*)(u32)t1) {
        void* r1 = func_@A0@((void*)((u8*)p0 + 596));
        void* r2 = func_@A1@((void*)((u8*)p0 + 572));
        void* r3 = func_@A2@((void*)((u8*)p0 + 540));
    }
    void* r4 = func_@A3@((void*)((u8*)p0 + 500));
    void* r5 = func_@A1@((void*)((u8*)p0 + 476));
    void* r6 = func_@A2@((void*)((u8*)p0 + 444));
    return;
}
