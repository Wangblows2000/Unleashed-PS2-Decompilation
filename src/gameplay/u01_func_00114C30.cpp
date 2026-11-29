#include "common.h"
struct S{char pad[0x18]; s32 n;};
extern "C" S* D_00872CE8;
extern "C" void func_00114C30() { if (D_00872CE8->n) return; }
