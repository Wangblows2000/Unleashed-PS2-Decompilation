// Family template (TENTATIVE): owner = func_@A0@(state); state->unk5C = 0; func_@A1@(owner + @N0@, D_@A2@) (zero
// vector assign, result with vptr C_@A3@ discarded); owner->unk@N1@ = 1; func_@A4@(owner, 0, 0, 0, 0.2f).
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
void func_@A4@(void* owner, s32 a, s32 b, s32 c, f32 t);
}
extern "C" void func_@SELF@(u8* state) {
    u8* o = func_@A0@(state);
    *(u32*)(state + 0x5C) = 0;
    func_@A1@(o + @N0@, D_@A2@);
    *(u32*)(o + @N1@) = 1;
    func_@A4@(o, 0, 0, 0, 0.2f);
}
