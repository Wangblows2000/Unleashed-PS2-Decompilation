// Family template (TENTATIVE): owner = func_@A0@(state); owner->unk@N0@ = 0; state->unk60 = owner->unk@N1@;
// state->unk5C = 0; state->unk64 = 0; func_@A1@(owner, @N2@, 1, 0, 0.2f); func_@A2@(owner + @N3@, D_@A3@) (zero vector
// assign, result with vptr C_@A4@ discarded). Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
struct C_@A4@ {
    f32 x;
    f32 y;
    f32 z;
    virtual ~C_@A4@() {}
};
extern "C" {
extern C_@A4@ D_@A3@;
u8* func_@A0@(void* state);
void func_@A1@(void* owner, s32 id, s32 a, s32 b, f32 t);
C_@A4@ func_@A2@(void* dst, const C_@A4@& v);
}
extern "C" void func_@SELF@(u8* state) {
    u8* o = func_@A0@(state);
    *(u32*)(o + @N0@) = 0;
    *(u32*)(state + 0x60) = *(u32*)(o + @N1@);
    *(u32*)(state + 0x5C) = 0;
    *(u32*)(state + 0x64) = 0;
    func_@A1@(o, @N2@, 1, 0, 0.2f);
    func_@A2@(o + @N3@, D_@A3@);
}
