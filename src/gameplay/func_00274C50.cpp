/*
 * func_00274C50 -- SLUS_218.46, 0x00274C50, 144 bytes. Names are placeholders; original source file unknown.
 * Picks a row by kind (switch, jump table at 0x007CA8D0) using globals D_0087F7B0/+4, returns
 * D_007CA870[row][index] (int[][4]).
 * NOT a tool-verified match: bytes and data symbols match (NORMALIZED) but the jump table is an anonymous
 * compiler symbol, which mwmatch cannot verify. All 7 table entries were checked by hand against the original
 * table (/tmp script, see report). Register-proven: kind=$a0, index=$a1.
 */
#include "common.h"
struct Unk87F7B0 { s32 unk0; s32 unk4; s32 unk8; };
extern "C" {
extern Unk87F7B0 D_0087F7B0;
extern s32 D_007CA870[][4];
}
extern "C" s32 func_00274C50(s32 kind, s32 index) {
    s32 row;
    switch (kind) {
    default:
    case 0: case 1: case 2: case 6:
        if (D_0087F7B0.unk4 == 4) row = 1; else row = 0;
        break;
    case 3:
        if (D_0087F7B0.unk0 == 0x30 || D_0087F7B0.unk0 == 0x31) row = 4; else row = 3;
        break;
    case 4: row = 5; break;
    case 5: row = 2; break;
    }
    return D_007CA870[row][index];
}
