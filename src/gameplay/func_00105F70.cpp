/*
 * func_00105F70 -- SLUS_218.46, 0x00105F70, 136 bytes. Names are placeholders; original source file unknown.
 * Copies a 0x2A0-byte block (4 floats, four [4][10] tables, 4 ints) from src into dst+0x620 element by
 * element in a nested 4x10 loop and sets dst->unk618 = 1.
 * Register-proven: dst=$a1, src=$a2; $a0 not read. Table layout (strides 4/40 bytes, offsets) is proven by the
 * addressing; element types follow lwc1/lw. TENTATIVE: field meaning, int vs float for the lw/sw fields.
 */
#include "common.h"
struct Unk105F70Data {
    f32 unk0[4];
    f32 unk10[4][10];
    s32 unkB0[4][10];
    f32 unk150[4][10];
    f32 unk1F0[4][10];
    s32 unk290[4];
};
struct Unk105F70 {
    u8 unk0[0x618];
    s32 unk618;
    s32 unk61C;
    Unk105F70Data unk620;
};
extern "C" void func_00105F70(void* self, Unk105F70* dst, Unk105F70Data* src) {
    s32 i, j;
    dst->unk618 = 1;
    for (i = 0; i < 4; i++) {
        dst->unk620.unk0[i] = src->unk0[i];
        for (j = 0; j < 10; j++) {
            dst->unk620.unk10[i][j] = src->unk10[i][j];
            dst->unk620.unkB0[i][j] = src->unkB0[i][j];
            dst->unk620.unk150[i][j] = src->unk150[i][j];
            dst->unk620.unk1F0[i][j] = src->unk1F0[i][j];
        }
        dst->unk620.unk290[i] = src->unk290[i];
    }
}
