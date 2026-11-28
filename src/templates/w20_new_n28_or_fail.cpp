// Family template: p = operator new(n * 28); if (!p) { func_@A2@(D_@A0@[0]->h, D_@A1@); func_@A3@(); } return p.
// Out-of-memory report through a runtime object with a handle at +0xC. Names UNKNOWN (TENTATIVE).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_000D6BD0(unsigned n);
struct W20Rt_@SELF@ { u8 pad[0xC]; void* h; };
extern "C" W20Rt_@SELF@* D_@A0@[3];
extern "C" u8 D_@A1@[];
extern "C" void func_@A2@(void* h, void* s);
extern "C" void func_@A3@();
extern "C" void* func_@SELF@(int unused, int n) {
    void* p = func_000D6BD0(n * 28);
    if (!p) { func_@A2@(D_@A0@[0]->h, D_@A1@); func_@A3@(); }
    return p;
}
