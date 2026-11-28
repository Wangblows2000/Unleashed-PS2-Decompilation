// Family template: p = operator new(0x10) (func_000D6BD0) constructed by func_@A0@(p) when non-null, then
// func_@A1@(this, p, func_@A2@) (registration with a function pointer). Roles TENTATIVE.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_000D6BD0(u32 n);
extern "C" void* func_@A0@(void* p);
extern "C" void func_@A2@();
extern "C" void func_@A1@(void* self, void* p, void (*fn)());
extern "C" void func_@SELF@(void* self) {
    void* p = func_000D6BD0(0x10);
    if (p) p = func_@A0@(p);
    func_@A1@(self, p, func_@A2@);
}
