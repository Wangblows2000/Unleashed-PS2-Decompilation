// Family template: `if (p) delete p; return 0;` where the pointee's vptr is at +0x1C and its virtual destructor
// is the first virtual (vtable +8, flags 1). No relocations. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W3_UNKPOLY1C
#define DEF_W3_UNKPOLY1C
struct UnkPoly1C { u8 unk0[0x1C]; virtual ~UnkPoly1C(); };
#endif
extern "C" s32 func_@SELF@(UnkPoly1C* p) {
    if (p) delete p;
    return 0;
}
