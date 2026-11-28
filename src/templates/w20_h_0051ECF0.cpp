// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@();
extern void* D_@A1@;
extern u8 D_@A2@[];
extern u8 D_@A3@[];
extern u8 D_@A4@[];
extern "C" void func_@SELF@() {
    void* t1 = *(void**)D_@A4@;
    if (t1) {
        void* t2 = D_@A1@;
        if (t2) {
            void* r1 = func_@A0@();
        }
        *(u32*)D_@A2@ = (u32)(void*)0;
        *(u32*)D_@A3@ = (u32)(void*)0;
        *(u32*)D_@A4@ = (u32)(void*)0;
    }
    return;
}
