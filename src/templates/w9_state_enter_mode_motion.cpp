// Family template (TENTATIVE): owner = func_@A0@(state); v = owner->unk@N0@; state->unk60 = v; if v == 1 then
// owner->unk@N1@ = D_@A1@[0]; state->unk5C = 0; func_@A2@(owner, @N2@, 1, 0); func_@A3@(owner + @N3@, D_@A4@) (zero
// vector assign, result with vptr C_@A5@ discarded). Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
struct C_@A5@ {
    f32 x;
    f32 y;
    f32 z;
    virtual ~C_@A5@() {}
};
extern "C" {
extern u32 D_@A1@[4];
extern C_@A5@ D_@A4@;
u8* func_@A0@(void* state);
void func_@A2@(void* owner, s32 id, s32 a, s32 b);
C_@A5@ func_@A3@(void* dst, const C_@A5@& v);
}
extern "C" void func_@SELF@(u8* state) {
    u8* o = func_@A0@(state);
    s32 v = *(s32*)(o + @N0@);
    *(s32*)(state + 0x60) = v;
    if (v == 1) {
        *(u32*)(o + @N1@) = D_@A1@[0];
    }
    *(u32*)(state + 0x5C) = 0;
    func_@A2@(o, @N2@, 1, 0);
    func_@A3@(o + @N3@, D_@A4@);
}
