// Family template (TENTATIVE): owner = func_@A0@(state); owner->unk@N0@ = 1; func_@A1@(owner, &D_@A2@);
// func_@A3@(owner + @N1@, D_@A4@) (vector assign, zero vector constant; result discarded); func_@A5@(owner);
// state->unk80 = 0; state->unk88 = 0; state->unk8C = 1.5f; state->unk60 = state->unk70 = D_@A4@;
// func_@A6@(owner, @N2@, 1, 0, 0.2f). Vector class: vptr C_@A7@ at +0xC. Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
struct C_@A7@ {
    f32 x;
    f32 y;
    f32 z;
    virtual ~C_@A7@() {}
};
extern "C" {
extern u8 D_@A2@[];
extern C_@A7@ D_@A4@;
u8* func_@A0@(void* state);
void func_@A1@(void* owner, void* desc);
C_@A7@ func_@A3@(void* dst, const C_@A7@& v);
void func_@A5@(void* owner);
void func_@A6@(void* owner, s32 id, s32 a, s32 b, f32 t);
}
extern "C" void func_@SELF@(u8* state) {
    u8* o = func_@A0@(state);
    *(u32*)(o + @N0@) = 1;
    func_@A1@(o, D_@A2@);
    func_@A3@(o + @N1@, D_@A4@);
    func_@A5@(o);
    *(u32*)(state + 0x80) = 0;
    *(u32*)(state + 0x88) = 0;
    *(f32*)(state + 0x8C) = 1.5f;
    func_@A3@(state + 0x60, D_@A4@);
    func_@A3@(state + 0x70, D_@A4@);
    func_@A6@(o, @N2@, 1, 0, 0.2f);
}
