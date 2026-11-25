// Family template (TENTATIVE): owner = func_@A0@(state); owner->unk@N0@ = 1; state->unk5C = 0;
// func_@A1@(state + 0x60, owner + @N1@) (vector assign, result with vptr C_@A2@ discarded); owner->unk@N2@ = 0;
// owner->unk@N3@ = 0; func_@A3@(owner, @N4@, 1, 0, 0.2f). Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
struct C_@A2@ {
    f32 x;
    f32 y;
    f32 z;
    virtual ~C_@A2@() {}
};
extern "C" {
u8* func_@A0@(void* state);
C_@A2@ func_@A1@(void* dst, const void* src);
void func_@A3@(void* owner, s32 id, s32 a, s32 b, f32 t);
}
extern "C" void func_@SELF@(u8* state) {
    u8* o = func_@A0@(state);
    *(u32*)(o + @N0@) = 1;
    *(u32*)(state + 0x5C) = 0;
    func_@A1@(state + 0x60, o + @N1@);
    *(u32*)(o + @N2@) = 0;
    *(u32*)(o + @N3@) = 0;
    func_@A3@(o, @N4@, 1, 0, 0.2f);
}
