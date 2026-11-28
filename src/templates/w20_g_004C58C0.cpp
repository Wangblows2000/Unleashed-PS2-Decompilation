// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*);
extern "C" void* func_@A1@(void*);
extern "C" void* func_@A2@(void*);
extern "C" void* func_@A3@(void*);
extern "C" void func_@SELF@(void* p0) {
    void* r1 = func_@A0@((void*)((u8*)p0 + 496));
    void* r2 = func_@A1@((void*)((u8*)p0 + 472));
    void* r3 = func_@A2@((void*)((u8*)p0 + 440));
    void* r4 = func_@A3@((void*)((u8*)p0 + 592));
    void* r5 = func_@A1@((void*)((u8*)p0 + 568));
    void* r6 = func_@A2@((void*)((u8*)p0 + 536));
    *(u8*)((u8*)p0 + 610) = (u8)(u32)(void*)0;
}
