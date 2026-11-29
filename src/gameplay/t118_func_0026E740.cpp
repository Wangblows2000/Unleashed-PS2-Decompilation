#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); }
    virtual ~C_0084A2C0() {}
    void set(f32 a, f32 b, f32 c) { x = a; y = b; z = c; }
};
struct S {
    char p0[8]; s32 f8; char pC[0x4C - 0xC]; u8 b4C; char p4D[0x60 - 0x4D]; f32 f60; char p64[4]; f32 f68;
    char p6C[0x140 - 0x6C]; C_0084A2C0 v140; char p150[0x10]; C_0084A2C0 v160; char p170[0x6E0 - 0x170];
    C_0084A2C0 v6E0; char v6F0[0x10];
};
struct P {
    char p0[0x37C]; u8 b37C; char p37D[2]; u8 b37F; char p380[0x438 - 0x380]; u16 h438; u16 h43A;
    char p43C[0x860 - 0x43C]; char m860[0x12DC - 0x860]; f32 f12DC; f32 f12E0; char p12E4[0x1E00 - 0x12E4]; char m1E00[4];
};
extern "C" {
void func_0024BF30(P* p, int a, int b);
C_0084A2C0* func_001EF220(P* p);
C_0084A2C0 func_000ED2F0(const C_0084A2C0& a, const C_0084A2C0& b);
C_0084A2C0 func_0016F6F0(const C_0084A2C0& v, f32 f);
C_0084A2C0 func_000DB420(C_0084A2C0& a, const C_0084A2C0& b);
f32 func_002600C0(void* p);
s32 func_0024C300(P* p);
void func_002676B0(S* s, int n, P* p);
void func_00248520(P* p, C_0084A2C0* v, f32 f);
void func_00253AC0(void* a, int n, void* b);
}
extern "C" void func_0026E740(S* self, P* p) {
    s32 done = 0;
    s32 st = self->f8;
    if (st == 0) {
        func_0024BF30(p, 0x2E, 0);
        p->b37F = 1;
        p->b37C = 0;
        self->f68 = 2.0f;
        C_0084A2C0 v(*func_001EF220(p));
        func_000DB420(self->v140, func_0016F6F0(func_000ED2F0(self->v160, v), 0.016666668f));
        done = 1;
        self->f8++;
        self->b4C = 0;
    } else if (st == 1) {
        if (func_002600C0(p->m860) >= 0.24f) {
            self->f8++;
            self->f60 = p->f12E0;
            C_0084A2C0 v(self->v6E0);
            self->v140.set(v.x * p->f12E0, p->f12DC, v.z * p->f12E0);
            p->h438 &= 0xFFF9;
            return;
        } else {
            done = 1;
        }
    } else if (st == 2) {
        C_0084A2C0 v(self->v6E0);
        self->v140.x = v.x * p->f12E0;
        self->v140.z = v.z * p->f12E0;
        if (func_0024C300(p)) {
            p->b37F = 0;
            p->b37C = 0;
            self->f8++;
            func_002676B0(self, 3, p);
            p->h43A |= 2;
            C_0084A2C0 w(self->v6E0);
            func_00248520(p, &w, 1.0f);
            return;
        }
    }
    if (done) func_00253AC0(p->m1E00, 7, self->v6F0);
}
