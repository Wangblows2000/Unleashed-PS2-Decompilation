#include "common.h"
extern "C" char D_0084A2C0[];
class CVector {
public:
    f32 x, y, z;
    void* vt;
    ~CVector() { vt = D_0084A2C0; }
};
class P00465B80 {
public:
    u32 a;
    s32 b, c, d;
    s8 e;
    u8 f1, f2, f3, f4, f5;
    s8 g;
    u8 h;
    struct { f32 x, y; } xy;
    P00465B80();
};
struct T00465B80 { s16 h0; s16 h2; char pad[4]; };
struct D00465B80 { P00465B80 p; char v[0x10]; };
struct O00465B80 { char pad[0x10]; D00465B80* d; };
struct S00465B80 { char pad[0x1A0]; s32 idx; };
extern "C" T00465B80 D_007FC5D4[];
extern "C" void CVector_Construct49(P00465B80*);
inline P00465B80::P00465B80() { CVector_Construct49(this); }
extern "C" void func_002F3740(P00465B80*, s32);
extern "C" CVector func_000DB420(void*, CVector*);
extern "C" s32 func_00465B80(S00465B80* s, O00465B80* o) {
    CVector v;
    P00465B80 p;
    func_002F3740(&p, 1);
    p.b = D_007FC5D4[s->idx].h2;
    p.c = D_007FC5D4[s->idx].h0;
    D00465B80* d = o->d;
    d->p = p;
    func_000DB420(d->v, &v);
    return 1;
}
