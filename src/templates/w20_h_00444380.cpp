// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*, void*, void*, void*);
extern u8 D_@A1@[];
extern u8 D_@A2@[];
extern u8 D_@A3@[];
extern u8 D_@A4@[];
extern "C" void func_@SELF@(void* p0, void* p1) {
    void* t1 = *(void**)D_@A4@;
    if (!t1) {
        void* r1 = func_@A0@((void*)((u8*)p0 + 2060), (void*)D_@A3@, (void*)D_@A2@, p1);
    } else {
        void* r2 = func_@A0@((void*)((u8*)p0 + 2060), (void*)D_@A1@, (void*)D_@A2@, p1);
    }
    return;
}
