#include "common.h"
extern "C" void func_0051A7E0(s32 a, s32 b, f32* c);
extern "C" void func_0051A4F0(s32 a, s32 b, f32* c);
extern "C" void func_0051B010(s32 a, s32 b, f32* c);
extern "C" void func_0051C500(s32 a, s32 b, f32* c);
struct S121In530520 { char pad0[0xC]; f32 v; char pad1[0x28]; f32 k; };
struct S121Ev530520 { char p0[4]; u32 type; char p1[0x14]; s32 b; char p2[4]; s32 a; };
struct S121Obj530520 { char p0[4]; S121In530520* in; };
extern "C" void func_00530520(S121Obj530520* self, S121Ev530520* ev) {
    S121In530520* s = self->in;
    s32 eb = ev->b; s32 ea = ev->a;
    *(u32*)((char*)s + 0x40) |= 0x40000000;
    switch (ev->type & 0xE77) {
    case 1: break;
    case 2: func_0051A7E0(ea, eb, &s->v); break;
    case 4: func_0051A4F0(ea, eb, &s->v); break;
    case 0x10: func_0051B010(ea, eb, &s->v); break;
    case 0x20: func_0051C500(ea, eb, &s->v); break;
    }
    f32 m = (s->v < 0.0f) ? 0.0f : s->k;
    s->v = s->v * m;
}
