#include "common.h"
extern "C" void func_001FA490(void*, const void*);
struct M { f32 m[16]; M() {} M(const M& o) { func_001FA490(this, &o); } M& operator=(const M& o) { func_001FA490(this, &o); return *this; } };
struct V3 { f32 x, y, z; };
struct NP { const char* a; const char* b; };
struct S25 { char p0[0x80]; M f80; char pC0[0x860 - 0xC0]; char f860[4]; };
extern "C" NP D_0075DED0[];
extern "C" char D_007C8530[];
extern "C" int func_00260250(void*, const char*);
extern "C" void func_00260890(void*, M*, int);
extern "C" M func_001FA500(const M&, const M&);
extern "C" void func_00518040(void*, const M*, const V3*);
extern "C" void func_00251A00(S25* s, void* o1, void* o2, void* o3, void* o4, int idx, int row) {
    M base = s->f80;
    M m1;
    M m2;
    M m3;
    M m4;
    V3 tbl[2][6] = { { { 0.289999992f, -0.125f, -0.114999995f }, { 0.319999993f, -0.144999996f, 0.0f }, { 0.289999992f, -0.125f, 0.104999997f }, { 0.289999992f, -0.125f, 0.114999995f }, { 0.319999993f, -0.144999996f, 0.0f }, { 0.289999992f, -0.125f, -0.114999995f } }, { { -0.25f, -0.25f, 0.0f }, { 0.199999988f, 0.0f, 0.0f }, { -0.25f, 0.25f, 0.0f }, { -0.25f, 0.25f, 0.0f }, { 0.199999988f, 0.0f, 0.0f }, { -0.25f, -0.25f, 0.0f } } };
    func_00260890(s->f860, &m1, func_00260250(s->f860, D_0075DED0[idx].a));
    m1 = func_001FA500(base, m1);
    func_00260890(s->f860, &m2, func_00260250(s->f860, D_0075DED0[idx].a));
    m2 = func_001FA500(base, m2);
    func_00260890(s->f860, &m3, func_00260250(s->f860, D_0075DED0[idx].a));
    m3 = func_001FA500(base, m3);
    func_00260890(s->f860, &m4, func_00260250(s->f860, D_0075DED0[idx].b));
    m4 = func_001FA500(base, m4);
    func_00518040(o1, &m1, &tbl[row][idx * 3]);
    func_00518040(o2, &m2, &tbl[row][idx * 3 + 1]);
    func_00518040(o3, &m3, &tbl[row][idx * 3 + 2]);
    func_00518040(o4, &m4, (V3*)D_007C8530);
}
