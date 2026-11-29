#include "common.h"
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~C_0084A2C0() {}
};
struct Q { f32 x, y, z, w; Q(const Q&); };
struct M { Q r0, r1, r2, r3; M(const M&); };
struct S {
    char pad0[0x130];
    C_0084A2C0 v130;
    char pad140[0x190 - 0x140];
    C_0084A2C0 v190;
    C_0084A2C0 v1A0;
    char pad1b0[0x330 - 0x1B0];
    Q q330;
    Q q340;
    char pad350[0x464 - 0x350];
    u8 b464;
    u8 b465;
    char pad466[0x650 - 0x466];
    C_0084A2C0 v650;
};
extern f32 D_008700A8;
extern "C" {
C_0084A2C0 func_0016F6D0(const C_0084A2C0&, f32);
C_0084A2C0 func_000ED300(const C_0084A2C0&, const C_0084A2C0&);
C_0084A2C0 func_000DB420(C_0084A2C0&, const C_0084A2C0&);
void func_001F92E0(C_0084A2C0*, const C_0084A2C0*);
C_0084A2C0 func_00183250(S*);
s32 func_0018B300(S*);
f32 func_001F93B0(const C_0084A2C0*);
M func_001FA1B0(const Q&);
void func_001FA0E0(M*);
C_0084A2C0 func_0016E680(S*);
C_0084A2C0 func_001FA620(const M&, const C_0084A2C0&);
f32 func_0067B4B8(f32, f32);
void func_001F9A20(f32*, f32);
void func_001F97F0(f32*, f32, f32, f32);
Q func_001F8B20(f32, const C_0084A2C0&);
Q func_001F8840(const Q&, const Q&);
void func_0016DF00(S*, const Q&);
}
inline void upd(S* self, const C_0084A2C0& v) {
    if (self->b465) {
        func_000DB420(self->v130, func_000ED300(self->v190, self->v1A0));
        self->b465 = 0;
        self->b464 = 0;
    }
    func_001F92E0(&self->v130, &v);
    self->b464 = 1;
}
extern "C" void func_00187760(S* self, f32 a, f32 b) {
    upd(self, func_0016F6D0(self->v650, a));
    C_0084A2C0 p = func_00183250(self);
    if (!func_0018B300(self) && !(func_001F93B0(&self->v650) <= D_008700A8) && !(func_001F93B0(&p) <= D_008700A8)) {
    M m = func_001FA1B0(self->q330);
    func_001FA0E0(&m);
    C_0084A2C0 b0 = func_001FA620(m, func_0016E680(self));
    f32 h = func_0067B4B8(b0.x, b0.z);
    C_0084A2C0 a0 = func_001FA620(m, p);
    f32 r = func_0067B4B8(a0.x, a0.z);
    func_001F9A20(&r, h);
    f32 q = h;
    func_001F97F0(&q, r, b, a);
    {
        Q qq = func_001F8B20(q, C_0084A2C0(0.0f, 1.0f, 0.0f));
        self->q340 = qq;
    }
    func_0016DF00(self, func_001F8840(self->q330, self->q340));
    }
}
