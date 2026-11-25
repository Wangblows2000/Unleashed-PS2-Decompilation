// Family template: enemy state enter handler (TENTATIVE): owner = func_@A0@(state); state->unk70 = 0;
// func_@A1@(&state->unk60, owner + 0xCB0) returns a 16-byte object by value (vptr C_@A2@ at +0xC, trivially
// destroyed); func_@A3@(&state->unk60, owner->unk9E0); func_@A4@(&state->unk60, owner + 0x520);
// func_@A5@(owner, @N0@, 1, 0, 0, 0.2f). Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
struct C_@A2@ {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    virtual ~C_@A2@() {}
};
extern "C" {
u8* func_@A0@(void* state);
C_@A2@ func_@A1@(void* timer, void* src);
void func_@A3@(void* timer, f32 t);
void func_@A4@(void* timer, void* src);
void func_@A5@(void* owner, s32 id, s32 a, s32 b, s32 c, f32 t);
}
extern "C" void func_@SELF@(u8* state) {
    u8* owner = func_@A0@(state);
    *(u32*)(state + 0x70) = 0;
    func_@A1@(state + 0x60, owner + 0xCB0);
    func_@A3@(state + 0x60, *(f32*)(owner + 0x9E0));
    func_@A4@(state + 0x60, owner + 0x520);
    func_@A5@(owner, @N0@, 1, 0, 0, 0.2f);
}
