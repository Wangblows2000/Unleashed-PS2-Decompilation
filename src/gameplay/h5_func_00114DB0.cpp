/*
 * func_00114DB0 -- SLUS_218.46, 0x00114DB0, 48 bytes. Names are placeholders.
 * Initialises a 0x2C-byte object: two halfwords (0, -1), several words (0 / -1).
 * TENTATIVE: field names and types.
 */
#include "common.h"
struct H5Obj114DB0 {
    u16 f0;
    s16 f2;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    u8 pad18[8];
    s32 f20;
    s32 f24;
    s32 f28;
};
extern "C" void func_00114DB0(H5Obj114DB0* self) {
    self->f0 = 0;
    self->f2 = -1;
    self->f4 = 0;
    self->f8 = -1;
    self->fC = -1;
    self->f10 = 0;
    self->f14 = 0;
    self->f20 = 0;
    self->f24 = 0;
    self->f28 = 0;
}
