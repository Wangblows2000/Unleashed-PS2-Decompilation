#include "common.h"
extern "C" u8 D_0086FF30[]; extern "C" u8 lbl_0086FF30[]; struct S { char pad[0xC]; void* a; void* b; }; extern "C" s32 func_0053B610(S* p) { p->a = D_0086FF30; p->b = lbl_0086FF30; return 1; }
