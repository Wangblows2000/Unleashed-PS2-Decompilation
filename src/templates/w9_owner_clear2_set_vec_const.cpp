// Family template (TENTATIVE): owner = func_@A0@(state); owner->unk@N0@ = 0; owner->unk@N1@ = 0;
// func_@A1@(owner + @N2@, D_@A2@) (constant vector; result, vptr C_@A3@ at +0xC, discarded). Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
struct C_@A3@ {
    f32 x;
    f32 y;
    f32 z;
    virtual ~C_@A3@() {}
};
extern "C" {
extern C_@A3@ D_@A2@;
u8* func_@A0@(void* state);
C_@A3@ func_@A1@(void* dst, const C_@A3@& v);
}
extern "C" void func_@SELF@(void* state) {
    u8* o = func_@A0@(state);
    *(u32*)(o + @N0@) = 0;
    *(u32*)(o + @N1@) = 0;
    func_@A1@(o + @N2@, D_@A2@);
}
