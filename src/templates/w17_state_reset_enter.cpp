// Family template: state helper (state, owner): owner+@N0@=0; func_@A0@(owner,@N6@,0); owner+@N1@=0; owner+@N2@=0;
// state+4,+8,+0xC=0; func_@A1@(owner,0); func_@A2@(owner,0); func_@A3@(owner,0); owner u8 +@N3@=0; owner u8 +@N4@=0;
// owner word +@N5@=1. TENTATIVE roles (layout from the code). 136 bytes.
// SYMBOL: func_@SELF@
#include "common.h"
struct W17State_@SELF@ {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u32 unkC;
};
extern "C" {
void func_@A0@(void* o, s32 a, s32 b);
void func_@A1@(void* o, s32 a);
void func_@A2@(void* o, s32 a);
void func_@A3@(void* o, s32 a);
}
extern "C" void func_@SELF@(W17State_@SELF@* self, u8* o) {
    *(u32*)(o + @N0@) = 0;
    func_@A0@(o, @N6@, 0);
    *(u32*)(o + @N1@) = 0;
    *(u32*)(o + @N2@) = 0;
    self->unk4 = 0;
    self->unk8 = 0;
    self->unkC = 0;
    func_@A1@(o, 0);
    func_@A2@(o, 0);
    func_@A3@(o, 0);
    o[@N3@] = 0;
    o[@N4@] = 0;
    *(u32*)(o + @N5@) = 1;
}
