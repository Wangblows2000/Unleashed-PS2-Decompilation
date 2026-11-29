#include "common.h"
class C_008621F8;
extern "C" void func_001F94C0(C_008621F8* v);
extern "C" void func_001F9760(C_008621F8* v, const C_008621F8* s);
class C_008621F8 {
public:
    f32 x, y, z;
    C_008621F8() { func_001F94C0(this); }
    C_008621F8(const C_008621F8& s) { func_001F9760(this, &s); }
    virtual ~C_008621F8() {}
};
struct O91FBD0 {
    u8 pad0[0xCB0];
    C_008621F8 vCB0;
    u8 padCC0[0xCE0 - 0xCC0];
    C_008621F8 vCE0;
    C_008621F8 vCF0;
    u8 padD00[0xD10 - 0xD00];
    f32 fD10, fD14, fD18;
};
extern "C" {
f32 func_001F93A0(const C_008621F8& v);
f32 func_001F9300(const C_008621F8& a, const C_008621F8& b);
C_008621F8 func_008CF260(C_008621F8* d, const C_008621F8& s);
void func_001F94D0(C_008621F8* v, f32 f);
void func_001F92F0(C_008621F8* v, const C_008621F8* w);
C_008621F8 func_008D0870(const C_008621F8& a, const C_008621F8& b);
C_008621F8 func_0091F990(O91FBD0* o, C_008621F8 a, C_008621F8 b);
C_008621F8 func_0091FAB0(O91FBD0* o, C_008621F8 a, C_008621F8 b);
}
extern "C" void func_0091FBD0(O91FBD0* self) {
    C_008621F8 a(self->vCE0);
    C_008621F8 b(self->vCF0);
    C_008621F8 c(self->vCF0);
    f32 s = 0.25f;
    C_008621F8 d;
    if (func_001F93A0(a) < 0.4f) {
        func_001F94C0(&d);
        s += 0.05f;
    } else if (func_001F9300(a, self->vCF0) >= 0.0f) {
        func_008CF260(&d, a);
        func_001F94D0(&d, 0.08f);
    } else {
        func_008CF260(&d, a);
        func_001F94D0(&d, 0.1f);
        s += 0.1f;
    }
    func_001F94D0(&c, s);
    func_001F92F0(&d, &c);
    func_008CF260(&b, func_0091F990(self, func_008D0870(b, d), self->vCB0));
    b.x *= self->fD10;
    b.y *= self->fD14;
    b.z *= self->fD18;
    func_008CF260(&self->vCE0, func_0091FAB0(self, b, self->vCB0));
}
