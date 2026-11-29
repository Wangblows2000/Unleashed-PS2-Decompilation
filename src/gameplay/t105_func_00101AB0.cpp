#include "common.h"
struct E { char p0[0x64]; s32 idx; char p1[0x8]; f32 a[4]; f32 b[4]; f32 c[4]; f32 d[4]; char p2[0xC0 - 0xB0]; };
struct S {
    char p0[0x8]; s32 v8; char p1[0x20 - 0xC]; char sub[0x84 - 0x20]; s32 v84; s32 v88; char p2[0x90 - 0x8C];
    f32 sc[4]; char p3[0xC0 - 0xA0]; f32 sc2[3]; char p4[0x124 - 0xCC]; char* tab; s32 count; E* ents;
};
extern "C" char D_0087F750[];
struct V4 { f32 f[4]; } __attribute__((aligned(16)));
extern "C" void func_000FF060();
extern "C" void func_000FF050();
extern "C" void func_000FEE90(void* p);
extern "C" void func_000FEDA0(void* p);
extern "C" void func_000FEE50(void* p);
extern "C" void func_00101590(void* a, f32* v, s32 b, s32 c, s32* out);
extern "C" void func_00101120(void* a, void* b, void* c, f32* v, f32* w, s32 d, s32 e);
extern "C" void func_00101AB0(void* a, S* s, void* b, void* c) {
    for (int i = 0; i < s->count; i++) {
        s32 out;
        V4 v;
        V4 w;
        func_000FF060();
        func_000FEE90(&s->ents[i]);
        func_000FEDA0(s->sub);
        func_000FEE90(s->tab + (s->ents[i].idx << 6));
        E* e = &s->ents[i];
        v.f[0] = e->b[0] + s->sc[0] * e->a[0];
        v.f[1] = e->b[1] + s->sc[1] * e->a[1];
        v.f[2] = e->b[2] + s->sc[2] * e->a[2];
        v.f[3] = e->b[3] + s->sc[3] * e->a[3];
        func_00101590(a, v.f, s->v84, s->v88, &out);
        e = &s->ents[i];
        w.f[0] = e->d[0] + s->sc2[0] * e->c[0];
        w.f[1] = e->d[1] + s->sc2[1] * e->c[1];
        w.f[2] = e->d[2] + s->sc2[2] * e->c[2];
        func_000FEE50(D_0087F750);
        func_00101120(a, b, c, v.f, w.f, s->v8, out);
        func_000FF050();
    }
}
