/*
 * func_004D1660 -- SLUS_218.46, 0x004D1660, 128 bytes. Names are placeholders; original source file unknown.
 * Calls func_001F8B90(self+0xC0) which returns a 16-byte value through the hidden return pointer, passes
 * a copy to func_001F88E0 (in-place, e.g. normalise) and stores the 4 floats into *arg->unk10; returns 1.
 * Register-proven: self=$a0, arg=$a1. Matching needs 'Vec4 q; q = f();' (declare, then assign); direct
 * initialisation 'Vec4 q = f();' elides the copy and does not match. TENTATIVE: names, Vec4 meaning.
 */
#include "common.h"
struct Vec4 { f32 x, y, z, w; };
struct Unk4D1660 { u8 unk0[0xC0]; u8 unkC0[0x10]; };
struct Unk4D1660Arg { u8 unk0[0x10]; Vec4* unk10; };
extern "C" {
Vec4 func_001F8B90(void* src);
void func_001F88E0(Vec4* v);
}
extern "C" s32 func_004D1660(Unk4D1660* self, Unk4D1660Arg* arg) {
    Vec4 q;
    q = func_001F8B90(self->unkC0);
    func_001F88E0(&q);
    *arg->unk10 = q;
    return 1;
}
