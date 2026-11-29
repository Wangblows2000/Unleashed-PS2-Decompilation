#include "common.h"
extern "C" void func_001F9760(void*, const void*);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); }
    virtual ~C_0084A2C0() {}
};
typedef C_0084A2C0 V;
struct Self {
    char pad0[8];
    s32 f8;
    char padC[0x140 - 0xC];
    V m140;
    char pad150[0x718 - 0x150];
    char m718;
    u8 f719;
    char pad71A[0x7F0 - 0x71A];
    char m7F0[4];
};
struct P {
    char pad0[0x37C];
    u8 f37C;
    u8 pad37D;
    u8 f37E;
    u8 f37F;
    char pad380[0x39F - 0x380];
    u8 f39F;
    char pad3A0[0x3E8 - 0x3A0];
    f32 f3E8;
    char pad3EC[0x438 - 0x3EC];
    u16 f438;
    char pad43A[0x860 - 0x43A];
    char m860[0x1620 - 0x860];
    char m1620[0x10];
    V m1630;
    char pad1640[0x1672 - 0x1640];
    u8 f1672;
    char pad1673[0x1E00 - 0x1673];
    u32 m1E00;
    char pad1E04[0x2A90 - 0x1E04];
    char m2A90[4];
};
extern "C" {
void func_003EC8A0(void*, s32);
void func_003EC890(void*);
void func_0024C2C0(P*, f32);
void func_0024BF30(P*, s32, s32);
void func_0024ADA0(P*, s32);
f32 func_00260100(void*);
f32 func_002600C0(void*);
void func_002485E0(P*, s32, s32);
s32 func_0024C300(P*);
void func_002676B0(Self*, s32, P*);
void func_003ED2F0(void*, f32, void*);
V* func_001EF220(P*);
V func_000ED300(const V&, const V&);
V func_0016F6E0(f32, const V&);
V func_000ED2F0(const V&, const V&);
s32 func_003EDEC0(void*, const V&, V, f32);
void func_00253AA0(void*);
void func_00253AC0(void*, s32, void*);
V func_000DB420(const V&, const V&);
}
extern "C" V D_007C2DD0;
extern "C" void func_0026A780(Self* self, P* p) {
    s32 r = 0;
    s32 st = self->f8;
    if (st == 0) {
        s32 anim;
        f32 t;
        if (p->f1672 != 0) {
            anim = 0x85;
            func_003EC8A0(&self->m718, 0);
            t = 0.03f;
        } else {
            anim = 0x15;
            func_003EC890(&self->m718);
            t = 0.1f;
        }
        func_0024C2C0(p, t);
        func_0024BF30(p, anim, 0);
        p->f37F = 1;
        p->f37C = 0;
        self->f8++;
        p->f3E8 = 1.3f;
        p->f37E = 0;
        func_0024ADA0(p, 0x5306A9);
    } else if (st == 1) {
        f32 d = func_00260100(p->m860);
        if (func_002600C0(p->m860) / d > 0.7f) func_002485E0(p, 0, 0);
        if (func_0024C300(p)) {
            p->f37F = 0;
            p->f37C = 0;
            if (self->f719 == 1) {
                func_002676B0(self, 0xB, p);
            } else {
                func_003ED2F0(p->m2A90, 3.0f, p->m1620);
                V b0 = func_000ED300(*func_001EF220(p), V(0.0f, 1.0f, 0.0f));
                V a0 = func_000ED2F0(b0, func_0016F6E0(1.0f, p->m1630));
                bool ok = func_003EDEC0(self->m7F0, b0, a0, 0.14999999f) == 0;
                if (ok) {
                    self->f8 = 2;
                    func_0024BF30(p, 2, 0);
                    p->f438 |= 2;
                } else {
                    func_002676B0(self, 0, p);
                }
            }
            func_00253AA0(&p->m1E00);
        } else {
            r = 1;
        }
    } else if (st == 2) {
        f32 d = func_00260100(p->m860);
        if (func_002600C0(p->m860) / d > 0.25f) {
            func_002676B0(self, 0, p);
            p->f39F = 1;
        }
    }
    if (r == 1) {
        func_00253AC0(&p->m1E00, 2, p->m1620);
    } else {
        s32 b = (p->m1E00 & 2) != 0;
        if (b) func_00253AA0(&p->m1E00);
    }
    func_000DB420(self->m140, D_007C2DD0);
}
