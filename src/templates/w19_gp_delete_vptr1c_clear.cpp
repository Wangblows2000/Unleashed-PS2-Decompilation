// Family template: if (G) { G->vfn0(1) [vptr at +0x1C]; G = 0; } with G a $gp pointer global. Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct C_@SELF@ { u32 unk[7]; virtual void unk_v0(s32 flags); };
extern C_@SELF@* D_@A0@;
extern "C" void func_@SELF@() {
    if (D_@A0@) {
        if (D_@A0@) D_@A0@->unk_v0(1);
        D_@A0@ = 0;
    }
}
