#include "common.h"
struct Obj { char pad[0x10]; };
struct F { s32 a; s32 b; s32 flags; };
struct S { s32 a; s32 i4; s32 i8; s32 iC; };
extern Obj D_00874C40[];
extern void* D_00872CC0;
extern s8 D_00872C34;
extern char D_0087C598[];
extern "C" void func_000E1670(void* o);
extern "C" void func_00539F80(void* o, void* f, void* d);
extern "C" void func_000E16E0();
extern "C" F* func_000E1830(void* p, s32 n);
extern "C" s32 func_000E7110(S* s) {
    if (!D_00872CC0) {
        if (!D_00872C34) {
            func_000E1670(D_00874C40);
            func_00539F80(D_00874C40, (void*)func_000E16E0, D_0087C598);
            D_00872C34 = 1;
        }
        D_00872CC0 = D_00874C40;
    }
    F* f = func_000E1830(D_00872CC0, 0);
    if (f->flags & 0x1000) {
        s->i4 = s->i4 - 1;
        if (s->i4 < 0) s->i4 = 2;
    } else if (f->flags & 0x4000) {
        s->i4 = s->i4 + 1;
        if (s->i4 > 2) s->i4 = 0;
    }
    if (f->flags & 0x20) {
        s->iC = 1;
    } else if (f->flags & 0x40) {
        s->iC = 2;
    }
    return 0;
}
