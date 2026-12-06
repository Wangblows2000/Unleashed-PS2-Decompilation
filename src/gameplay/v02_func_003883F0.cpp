#include "common.h"
extern "C" u8 D_0084A2C0[];
struct CVector {
    f32 x, y, z;
    void* vt;
    CVector() { vt = D_0084A2C0; }
    CVector(f32 a, f32 b, f32 c) : x(a), y(b), z(c) { vt = D_0084A2C0; }
    CVector(const CVector&);
    ~CVector() { vt = D_0084A2C0; }
};
struct Mtx { f32 m[16]; Mtx() {} };
struct Sub {
    s32 mode0;
    char pad14[0xC];
    char p0[0x10];
    char p1[0x10];
    char q0[0x10];
    char q1[0x10];
    s32 mode2;
    char pad64[0xC];
    char r0[0x10];
    char r1[0x10];
};
struct Key { f32 time; char pad4[0xC]; Sub s; };
struct Obj {
    char pad0[0x10];
    char v10[0x10];
    char v20[0x10];
    char v30[0x10];
    char pad40[4];
    Key* keys;
    char pad48[8];
    char m50[0x40];
};
extern "C" void func_001FA490(Mtx* d, void* s);
extern "C" CVector func_001FA590(const Mtx& m, const CVector& v);
extern "C" CVector func_0016F6D0(void* v, f32 s);
extern "C" CVector func_000ED300(const CVector& a, const CVector& b);
extern "C" CVector func_000DB420(void* a, const CVector& b);
extern "C" void Vec3_Normalize(CVector* v);
extern "C" void func_003883F0(Obj* o, int idx, f32 t) {
    Key* k = &o->keys[idx];
    Sub* sb = &k->s;
    f32 u = t / k->time;
    Mtx mat;
    func_001FA490(&mat, o->m50);
    CVector a = func_001FA590(mat, CVector(0.0f, 0.0f, 0.0f));
    f32 w = 1.0f - u;
    CVector b = func_000ED300(func_0016F6D0(sb->p0, w), func_0016F6D0(sb->p1, u));
    if (sb->mode0 == 1) func_000DB420(&b, func_000ED300(b, a));
    if (sb->mode0 == 2) func_000DB420(&b, func_001FA590(mat, b));
    func_000DB420(o->v10, b);
    CVector c = func_000ED300(func_0016F6D0(sb->q0, w), func_0016F6D0(sb->q1, u));
    Vec3_Normalize(&c);
    func_000DB420(o->v20, c);
    CVector d = func_000ED300(func_0016F6D0(sb->r0, w), func_0016F6D0(sb->r1, u));
    if (sb->mode2 == 1) func_000DB420(&d, func_000ED300(d, a));
    if (sb->mode2 == 2) func_000DB420(&d, func_001FA590(mat, d));
    func_000DB420(o->v30, d);
}
