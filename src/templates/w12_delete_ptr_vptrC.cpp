// Family template: `delete p;` (null-checked by the compiler) where the pointee's vptr is at +0xC and its virtual destructor is the
// first virtual (vtable +8, flags 1). No relocations. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W12_UNKPOLYC
#define DEF_W12_UNKPOLYC
struct W12UnkPolyC { u8 unk0[0xC]; virtual ~W12UnkPolyC(); };
#endif
extern "C" void func_@SELF@(W12UnkPolyC* p) {
    delete p;
}
