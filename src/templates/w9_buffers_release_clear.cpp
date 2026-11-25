// Family template (TENTATIVE): reset of a buffer set: unkC = 0; free(unk10) and clear it; unk14 = 0; for both of
// unk18[2]: free and clear, unk20[i] = 0; free(unk28) and clear; unk2C = 0; func_@A1@(unk30, 0, 0x80) (memset-like).
// func_@A0@ is a free-like release. Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
struct W9Buffers {
    u8 unk0[0xC];
    u32 unkC;
    void* unk10;
    u32 unk14;
    void* unk18[2];
    u32 unk20[2];
    void* unk28;
    u32 unk2C;
    u8 unk30[0x80];
};
extern "C" {
void func_@A0@(void* p);
void func_@A1@(void* p, s32 v, u32 n);
}
extern "C" void func_@SELF@(W9Buffers* self) {
    s32 i;
    self->unkC = 0;
    if (self->unk10) {
        func_@A0@(self->unk10);
        self->unk10 = 0;
    }
    self->unk14 = 0;
    for (i = 0; i < 2; i++) {
        if (self->unk18[i]) {
            func_@A0@(self->unk18[i]);
            self->unk18[i] = 0;
        }
        self->unk20[i] = 0;
    }
    if (self->unk28) {
        func_@A0@(self->unk28);
        self->unk28 = 0;
    }
    self->unk2C = 0;
    func_@A1@(self->unk30, 0, 0x80);
}
