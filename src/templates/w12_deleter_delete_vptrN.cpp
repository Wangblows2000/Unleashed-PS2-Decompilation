// Family template: deleter-style member `void operator()(T* p) const { delete p; }` (this unused) where T's
// vptr is at +N0 (N0 bytes of data before it) and its virtual destructor is the first virtual (vtable +8,
// flag 1). No relocations; real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W12_POLYN_@N0@
#define DEF_W12_POLYN_@N0@
struct W12PolyN_@N0@ { u8 unk0[@N0@]; virtual ~W12PolyN_@N0@(); };
#endif
extern "C" void func_@SELF@(void* self, W12PolyN_@N0@* p) {
    delete p;
}
