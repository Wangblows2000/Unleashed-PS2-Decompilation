#include "common.h"
struct M_0051DB40 { f32 m[16]; };
struct V4_0051DB40 { f32 v[4]; };
struct J { char p0[0x10]; char m10[0x10]; f32 f20, f24, f28; char p2C[4]; };
struct N { u32 flags; char p4[4]; s16 parent; char pA[0x84 - 0xA]; f32 f84; char p88[8]; };
struct X { char p0[0x30]; N* nodes; };
extern "C" void func_00520C60(M_0051DB40*, void*);
extern "C" void func_00518850(M_0051DB40*, M_0051DB40*, f32, f32, f32);
extern "C" V4_0051DB40 func_00518230(void*, J*);
extern "C" void func_00518910(M_0051DB40*, const V4_0051DB40&);
extern "C" void func_005294F0(void*, M_0051DB40*, M_0051DB40*, f32);
extern "C" void func_00518AB0(M_0051DB40*, void*);
extern "C" void func_0051DB40(void* o, M_0051DB40* out, X* x, J* js, void* t, s32 idx) {
    N* nodes = x->nodes;
    N* e = idx + nodes;
    s16 par = e->parent;
    f32 w = e->f84;
    J* j = &js[idx];
    J* pj = &js[par];
    M_0051DB40 m;
    func_00520C60(&m, j->m10);
    func_00518850(&m, &m, j->f20, 1.0f, 1.0f);
    func_00520C60(out, pj->m10);
    func_00518850(out, out, pj->f20, pj->f24, pj->f28);
    func_00518910(out, func_00518230(t, pj));
    func_005294F0(o, &m, out, w);
    if (nodes[par].flags & 0x1000) func_00518AB0(out, t);
}
