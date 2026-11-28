// Family template: f(self, p): delete p through the virtual deleting destructor (vtable + 0xC, after one virtual),
// guarded by an explicit null check. Roles TENTATIVE.
// SYMBOL: func_@SELF@
#include "common.h"
struct W16DvObj {
    virtual void v0();
    virtual ~W16DvObj();
};
extern "C" void func_@SELF@(void* self, W16DvObj* p) {
    if (p) delete p;
}
