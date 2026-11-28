#include "common.h"
extern "C" void func_000D82A0(void* a, void* b, s32 c);
struct V3 { f32 x, y, z; };
struct S243400 { char pad[0x2C]; char o2c[0x10]; f32 f3c, f40, f44; char p1[4]; f32 f4c, f50, f54; char p2[4]; V3 v; char p3[0x48]; f32 fb0, fb4, fb8; char p4[4]; f32 fc0, fc4, fc8; };
extern "C" void func_00243400(S243400* s, void* b) {
    V3 t = s->v;
    func_000D82A0(&s->o2c, b, 1);
    s->v = t;
    s->fb0 = s->f4c; s->fb4 = s->f50; s->fb8 = s->f54;
    s->fc0 = s->f3c; s->fc4 = s->f40; s->fc8 = s->f44;
}
