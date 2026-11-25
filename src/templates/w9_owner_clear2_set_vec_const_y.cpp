// Family template (TENTATIVE): as w9_owner_clear2_set_vec_const, then func_@A4@(owner, 0, D_@A2@.y).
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
void func_@A4@(void* owner, s32 on, f32 y);
}
extern "C" void func_@SELF@(void* state) {
    u8* o = func_@A0@(state);
    *(u32*)(o + @N0@) = 0;
    *(u32*)(o + @N1@) = 0;
    func_@A1@(o + @N2@, D_@A2@);
    func_@A4@(o, 0, D_@A2@.y);
}
