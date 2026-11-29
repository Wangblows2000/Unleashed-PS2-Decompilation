#include "common.h"
extern "C" void func_001F94C0(void*);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0() { func_001F94C0(this); }
    virtual ~C_0084A2C0() {}
};
typedef C_0084A2C0 V;
struct M { f32 m[16]; };
struct Q {
    u8 p0[0x360]; M m360; M m3A0; u8 p1[0x420 - 0x3E0]; s32 u420;
    s32 u424; s32 u428; s32 u42C; f32 f430; f32 f434; u8 p2[0x47C - 0x438]; s32 u47C;
};
struct E { u8 p0[0x5C]; Q* u5C; u8 p1[0x200 - 0x60]; M m200; };
struct S { u8 p0[0xC]; E** uC; u32 u10; u8 p1[0x28 - 0x14]; Q* u28; u8 p2[0x34 - 0x2C]; s32 u34; s32 u38; u8 p3[0x44 - 0x3C]; f32 f44; };
extern "C" {
extern M D_007C2DE0;
void func_001FA490(M*, const M*);
V func_001F9D00(const M*);
void func_001F92E0(V*, const V*);
void func_001F94D0(V*, f32);
void func_001F9D70(M*, const V*);
M func_001FA500(const M*, const M*);
void func_0023B040(Q*, s32, const M&);
s32 func_0048E7E0(S*);
void func_0048AFC0(Q*);
}
static inline void Set1(Q* q, f32 a, f32 b, s32 c) {
    q->u424 = 0;
    q->u428 = 1;
    q->u42C = 0;
    q->f430 = a;
    q->f434 = b;
    q->u47C = c;
}
static inline void Set(Q* q, f32 a, f32 b, s32 c) {
    if (q) {
        q->u424 = 0;
        q->u428 = 1;
        q->u42C = 0;
        q->f430 = a;
        q->f434 = b;
        q->u47C = c;
    }
}
extern "C" void func_0048E110(S* s, s32 unused, f32* f) {
    u32 i;
    if (s->u28) {
        {
        M a;
        M b;
        func_001FA490(&a, &s->uC[0]->m200);
        Q* p = s->uC[0]->u5C;
        func_001FA490(&b, p ? &p->m3A0 : &D_007C2DE0);
        V c;
        for (i = 0; i < s->u10; i++) {
            Q* q = s->uC[i]->u5C;
            V t = func_001F9D00(q ? &q->m3A0 : &D_007C2DE0);
            func_001F92E0(&c, &t);
        }
        func_001F94D0(&c, 1.0f / (f32)s->u10);
        func_001F9D70(&b, &c);
        Q* o = s->u28;
        func_001FA490(&o->m360, &a);
        if (o->u420 >= 0) {
            func_0023B040(o, o->u420, func_001FA500(&o->m360, &o->m3A0));
        }
        o = s->u28;
        func_001FA490(&o->m3A0, &b);
        if (o->u420 >= 0) {
            func_0023B040(o, o->u420, func_001FA500(&o->m360, &o->m3A0));
        }
        }
        switch (s->u38) {
        case 0:
            for (i = 0; i < s->u10; i++) {
                Set(s->uC[i]->u5C, f[0], 0.0f, 0);
            }
            func_0048AFC0(s->u28);
            s->u38++;
            break;
        case 1:
            if (!func_0048E7E0(s)) {
                Set1(s->u28, 0.0f, f[1], 1);
                s->u38++;
            }
            break;
        default:
            if (!func_0048E7E0(s)) s->u34 = -1;
            break;
        }
    } else if (s->f44 == 0.0f) {
        for (i = 0; i < s->u10; i++) {
            Set(s->uC[i]->u5C, f[0], f[1], 1);
        }
    } else {
        if (!func_0048E7E0(s)) s->u34 = -1;
    }
}
