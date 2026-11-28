// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*, void*);
extern "C" void* func_@A1@(void*, void*, void*);
extern "C" void* func_@A2@(void*, void*);
extern u8 D_@A3@[];
extern "C" void func_@SELF@(void* p0, void* p1) {
    void* r1 = func_@A0@(p0, p1);
    if (r1) {
        void* r2 = func_@A1@(p0, p1, (void*)D_@A3@);
        if (r2) {
            void* r3 = func_@A2@(p0, p1);
        }
    }
    return;
}
