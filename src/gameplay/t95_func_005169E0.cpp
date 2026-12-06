#include "common.h"
struct M { char b[0x40]; M(const M&); } __attribute__((aligned(16)));
struct T { u32 flags; char pad[8]; f32 x, y, z; s32 a, b, c; char pad2[0x30 - 0x24]; char m30[0x40]; };
struct S { char pad[0xC]; f32 scale; char pad2[0x30 - 0x10]; T* t; };
extern "C" M func_005182E0(void* p);
extern "C" void func_0051A0B0(M* m, f32 x, f32 y, f32 z);
extern "C" void func_00519A10(M* m, s32 a, s32 b, s32 c);
extern "C" void func_00519BD0(M* m, s32 a, s32 b, s32 c);
extern "C" void func_00519D90(M* m, s32 a, s32 b, s32 c);
extern "C" void Matrix4_Multiply(M* d, M* a, void* b);
extern "C" f32 func_00516C70(M* m);
extern "C" u32 func_005160C0(S* s, M* m, f32 f);
extern "C" u32 func_005169E0(S* s, void* p) {
    M m = func_005182E0(p);
    T* t = s->t;
    M* pm = &m;
    if (!(t->flags & 1)) func_0051A0B0(pm, t->x, t->y, t->z);
    if (!(t->flags & 2)) {
        switch (t->flags & 0xF00) {
        case 0: func_00519A10(pm, t->a, t->b, t->c); break;
        case 0x100: func_00519BD0(pm, t->a, t->b, t->c); break;
        case 0x400: func_00519D90(pm, t->a, t->b, t->c); break;
        default: func_00519A10(pm, t->a, t->b, t->c); break;
        }
    }
    if (!(t->flags & 8)) Matrix4_Multiply(pm, pm, t->m30);
    u32 r;
    f32 sc = s->scale;
    if (0.0f == sc) r = 0;
    else r = func_005160C0(s, pm, sc * func_00516C70(pm));
    if (r & 0x10) r |= 1;
    return r & 3;
}
