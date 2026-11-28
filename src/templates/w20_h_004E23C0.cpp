// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*);
extern "C" void* func_@A1@(void*);
extern "C" void func_@SELF@(void* p0) {
    void* t1 = *(void**)((u8*)p0 + 880);
    void* q2;
    if (t1) {
        void* t2 = *(void**)((u8*)p0 + 884);
        void* q1;
        if (t2) {
            void* r1 = func_@A0@(t2);
            q1 = r1;
        } else {
            q1 = t1;
        }
        q2 = q1;
    } else {
        void* r2 = func_@A1@(p0);
        q2 = r2;
    }
    return;
}
