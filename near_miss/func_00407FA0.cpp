// near miss: 57/66, float quad copy store order x..w vs register assignment
#include "common.h"
class C_0084A2C0 {
public:
    f32 x, y, z;
    virtual ~C_0084A2C0() {}
};
struct Q407FA0 { f32 x, y, z, w;
    Q407FA0& operator=(const Q407FA0& o) {
        f32 a = o.x;
        f32 e = o.w;
        f32 b = o.y;
        f32 c = o.z;
        w = e;
        y = b;
        z = c;
        x = a;
        return *this;
    }
};
struct E407FA0 { s32 a, b; };
struct A407FA0 { E407FA0 e[0x28]; };
struct S407FA0 {
    s32 m0, m4, m8, mC;
    Q407FA0 q10;
    s32 m20;
    u8 m24;
    char pad25[0xB];
    C_0084A2C0 v30;
    C_0084A2C0 v40;
    char m50[0x40];
    f32 m90;
    u8 m94;
    char pad95[3];
    A407FA0 a98;
    s32 m1D8;
};
extern "C" C_0084A2C0 func_000DB420(C_0084A2C0*, const C_0084A2C0*);
extern "C" void func_001FA490(void*, const void*);
extern "C" S407FA0* func_00407FA0(S407FA0* d, const S407FA0* s) {
    d->m0 = s->m0;
    d->m4 = s->m4;
    d->m8 = s->m8;
    d->mC = s->mC;
    d->q10 = s->q10;
    d->m20 = s->m20;
    d->m24 = s->m24;
    func_000DB420(&d->v30, &s->v30);
    func_000DB420(&d->v40, &s->v40);
    func_001FA490(d->m50, s->m50);
    d->m90 = s->m90;
    d->m94 = s->m94;
    d->a98 = s->a98;
    d->m1D8 = s->m1D8;
    return d;
}
