// Family template: func_@A2@(tmp, *a, func_@A0@(b)); func_@A1@(self, tmp); tmp.word3 = D_@A3@ (vptr at +0xC of a 16-byte stack temp); return 0.
// Names UNKNOWN (TENTATIVE).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u8 D_@A3@[];
extern "C" int func_@A0@(void* p);
extern "C" void func_@A2@(void* t, int a, int b);
extern "C" void func_@A1@(void* o, void* t);
extern "C" int func_@SELF@(void* self, int* a, void* b) {
    u32 t[4];
    func_@A2@(t, *a, func_@A0@(b));
    func_@A1@(self, t);
    t[3] = (u32)D_@A3@;
    return 0;
}
