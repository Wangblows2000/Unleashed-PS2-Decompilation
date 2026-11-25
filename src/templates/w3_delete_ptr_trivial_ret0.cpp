// Family template: `if (p) delete p; return 0;` for a class with an inline empty destructor (hence the double
// null test) and no virtual destructor: operator delete (__dl__FPv) called directly. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W3_UNKPLAIN
#define DEF_W3_UNKPLAIN
struct UnkPlainDtor { u32 unk0; ~UnkPlainDtor() {} };
#endif
extern "C" s32 func_@SELF@(UnkPlainDtor* p) {
    if (p) delete p;
    return 0;
}
