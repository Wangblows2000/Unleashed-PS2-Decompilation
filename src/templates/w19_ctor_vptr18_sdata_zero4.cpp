// Family template: constructor of C_@A0@ (vptr at +0x18 after six words): unk0 = D_@A1@ (small-data word), then
// zeroes +4, +0x10, +0xC, +0x14 in that order; returns this. Names unknown.
// SYMBOL: __ct__10C_@A0@Fv
#include "common.h"
extern s32 D_@A1@;
struct C_@A0@ {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    C_@A0@();
    virtual void unk_v0();
};
C_@A0@::C_@A0@() {
    unk0 = D_@A1@;
    unk4 = 0;
    unk10 = 0;
    unkC = 0;
    unk14 = 0;
}
