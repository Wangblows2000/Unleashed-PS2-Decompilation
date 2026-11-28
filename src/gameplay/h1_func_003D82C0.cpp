/*
 * func_003D82C0 -- SLUS_218.46, 0x003D82C0, 40 bytes. Names are placeholders.
 * Halfword at self+0x1A: flag==0 clears bit 1 (0xFFFD); flag!=0 sets bit 1 (0x2).
 * TENTATIVE: parameter types and names; meaning of bit 1.
 */
#include "common.h"
struct H1Obj3D82C0 {
    u8 unk0[0x1A];
    u16 unk1A;
};
extern "C" void func_003D82C0(H1Obj3D82C0* self, s32 flag) {
    if (flag != 0) {
        self->unk1A = self->unk1A | 2;
    } else {
        self->unk1A = self->unk1A & 0xFFFD;
    }
}
