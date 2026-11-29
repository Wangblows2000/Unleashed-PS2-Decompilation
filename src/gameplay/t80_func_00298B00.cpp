#include "common.h"
struct V3 { f32 x, y, z; };
struct Raw40 { s32 w[16]; };
struct Blk { V3 a, b, c; f32 d; char pad[0x40 - 0x28]; };
struct Ent { s32 i0; s32 i4; char pad8[8]; Blk blk; char pad50[0x50 - 0x50]; };
struct Own { char pad0[0x200]; Ent e[1]; };
struct Own2 { char pad0[0x340]; s32 idx; };
struct S298B00 {
    char pad0[0x20]; char* own; char pad24[8]; s32 mode;
    char pad30[0x1D0 - 0x30]; s32 i1D0; s32 i1D4; char pad1D8[8];
    Blk blk;
};
extern "C" void func_00298B00(S298B00* s, const V3* a, const V3* b, const V3* c, f32 d) {
    V3 ta = *a;
    V3 tb = *b;
    V3 tc = *c;
    s->blk.a = ta;
    s->blk.b = tb;
    s->blk.c = tc;
    s->blk.d = d;
    if (s->mode == 4) {
        char* o = s->own;
        Ent* e = (Ent*)(o + 0x200 + *(s32*)(o + 0x340) * 0x50);
        e->i0 = s->i1D0;
        e->i4 = s->i1D4;
        *(Raw40*)&e->blk = *(Raw40*)&s->blk;
    }
}
