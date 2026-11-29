#include "common.h"
struct V2 { f32 x, y; };
struct Vtx { V2 p; u32 c; f32 u, v; };
struct Q { f32 x, y; u32 c; Q(const V2& a, const u32& b) : x(a.x), y(a.y), c(b) {} };
struct Mesh { u8 pad[0x58]; u8 m58[0x88 - 0x58]; s32 n88; u8 pad8C[4]; Vtx* p90; s32* p94; };
class R { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(Vtx* v, s32 n, void* m, s32 k); virtual void v6(); virtual void v7(); virtual void v8(Q* q, s32 n, void* m, s32 k); };
extern "C" {
void func_0028C620(void* a, Mesh* m);
void* func_0028C810();
void func_0028CC00(void* p, s32 f);
void func_0028C8E0(void* p, void* a, s32 i);
void func_0028CA20(void* p);
R* func_0027F570();
}
extern "C" void func_0028C400(void* self, void* a, void* b, void* c, Mesh* m) {
    if (!m->p94) return;
    u8* mm = m->m58;
    func_0028C620(a, m);
    s32 v = 0;
    for (s32 i = 0; i < m->n88; i++) {
        if (m->p94[i] >= 0) {
            func_0028CC00(func_0028C810(), 1);
            func_0028C8E0(func_0028C810(), b, m->p94[i]);
            func_0028CA20(func_0028C810());
            func_0027F570()->v5(&m->p90[v], 4, mm, 3);
            v += 4;
        } else {
            Vtx* p = &m->p90[v];
            Q q[4] = { Q(m->p90[v].p, p[0].c), Q(m->p90[v + 1].p, p[1].c), Q(m->p90[v + 2].p, p[2].c), Q(m->p90[v + 3].p, p[3].c) };
            func_0028CC00(func_0028C810(), 0);
            func_0028CA20(func_0028C810());
            func_0027F570()->v8(q, 4, mm, 3);
            v += 4;
        }
    }
}
