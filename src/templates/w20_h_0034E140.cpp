// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*);
extern "C" void* func_@A1@(void*);
extern void* D_@A2@;
extern "C" void func_@SELF@() {
    void* t1 = D_@A2@;
    if (!t1) {
        void* r1 = func_@A0@((void*)129912);
        void* q1;
        if (r1) {
            void* r2 = func_@A1@(r1);
            q1 = r2;
        } else {
            q1 = r1;
        }
    }
    return;
}
