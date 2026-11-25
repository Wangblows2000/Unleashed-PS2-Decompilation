// Family template: `if (p) delete p; return 0;` where the pointee's vptr is at +N0 (N0 bytes of data before
// it) and its virtual destructor is the first virtual (vtable +8, flag 1). Generalises
// w3_delete_ptr_vptr1C_ret0. No relocations; real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W12_POLYNR_@N0@
#define DEF_W12_POLYNR_@N0@
struct W12PolyNR_@N0@ { u8 unk0[@N0@]; virtual ~W12PolyNR_@N0@(); };
#endif
extern "C" s32 func_@SELF@(W12PolyNR_@N0@* p) {
    if (p) delete p;
    return 0;
}
