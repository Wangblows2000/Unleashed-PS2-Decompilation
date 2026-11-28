// Family template: state helper (state, owner): owner+@N0@=0; func_@A0@(owner,@N1@,0); discarded vector temporary
// func_@A1@(state+0x10, owner+0x520) (vptr C_00866548); state+4,+8,+0xC=0; func_@A2@(owner,0); func_@A3@(owner,0);
// func_@A4@(owner,0); owner u8 +@N2@=0; owner u8 +@N3@=0. TENTATIVE roles. 148 bytes.
// SYMBOL: func_@SELF@
#include "common.h"
struct C_00866548 {
    f32 x;
    f32 y;
    f32 z;
    virtual ~C_00866548() {}
};
struct W17State_@SELF@ {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u32 unkC;
};
extern "C" {
void func_@A0@(void* o, s32 a, s32 b);
C_00866548 func_@A1@(void* a, void* b);
void func_@A2@(void* o, s32 a);
void func_@A3@(void* o, s32 a);
void func_@A4@(void* o, s32 a);
}
extern "C" void func_@SELF@(u8* self, u8* o) {
    *(u32*)(o + @N0@) = 0;
    func_@A0@(o, @N1@, 0);
    func_@A1@(self + 0x10, o + 0x520);
    W17State_@SELF@* s = (W17State_@SELF@*)self;
    s->unk4 = 0;
    s->unk8 = 0;
    s->unkC = 0;
    func_@A2@(o, 0);
    func_@A3@(o, 0);
    func_@A4@(o, 0);
    o[@N2@] = 0;
    o[@N3@] = 0;
}
