// Family template (TENTATIVE): owner = func_@A0@(state); state->unk5C = 0; func_@A1@(state + 0x60, owner + @N0@)
// (vector assign, result with vptr C_@A2@ discarded); func_@A3@(owner, @N1@, 1, 0). Names UNKNOWN.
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
void func_@A3@(void* owner, s32 id, s32 a, s32 b);
}
extern "C" void func_@SELF@(u8* state) {
    u8* o = func_@A0@(state);
    *(u32*)(state + 0x5C) = 0;
    func_@A1@(state + 0x60, o + @N0@);
    func_@A3@(o, @N1@, 1, 0);
}
