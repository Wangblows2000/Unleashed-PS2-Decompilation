// near miss: 30/71 (-O0), s-reg allocation and inline temp chain differ
#include "common.h"
extern "C" s32 func_002FB720(void* t, s32 k);
extern "C" s32 func_002FB880(void* p, s32 k);
extern "C" void func_00346050(void* self, s32 a, s32 b, f32 x, f32 y);
struct Ent { void* p; s32 x; };
struct Vec {
    Ent* b;
};
struct S {
    char pad0[0x20];
    char t20[0x34 - 0x20];
    Vec v34;
};
inline s32 Lookup(S* s, s32 k)
{
    return func_002FB720(s->t20, k);
}
inline s32 Clamp(s32 v)
{
    if (v < 0) v = 0;
    return v;
}
inline Ent& At(Vec& v, s32 i)
{
    return v.b[i];
}
inline s32 Find(Ent& e, s32 k)
{
    return func_002FB880(e.p, k);
}
extern "C" void func_003461A0(S* self, s32 key, s32 k2, f32 x, f32 y)
{
    s32 a = Lookup(self, key);
    s32 i = Clamp(Lookup(self, key));
    s32 r = Find(At(self->v34, i), k2);
    func_00346050(self, a, r, x, y);
}
