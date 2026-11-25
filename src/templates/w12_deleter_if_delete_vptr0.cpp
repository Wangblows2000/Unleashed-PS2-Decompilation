// Family template: deleter-style member `void operator()(T* p) const { if (p) delete p; }` (this unused) where
// T's vptr is at +0 and its virtual destructor is the first virtual (vtable +8, flag 1). The explicit check and
// the delete expression's own check both appear. No relocations; real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W12_POLY0
#define DEF_W12_POLY0
struct W12Poly0 { virtual ~W12Poly0(); };
#endif
extern "C" void func_@SELF@(void* self, W12Poly0* p) {
    if (p) delete p;
}
