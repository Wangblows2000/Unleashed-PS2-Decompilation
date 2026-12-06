#include "common.h"
class CVector_ENM_DAY;
extern "C" void func_001F94C0(CVector_ENM_DAY* v);
extern "C" void func_001F9760(CVector_ENM_DAY* v, const CVector_ENM_DAY* s);
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    CVector_ENM_DAY() { func_001F94C0(this); }
    CVector_ENM_DAY(const CVector_ENM_DAY& s) { func_001F9760(this, &s); }
    virtual ~CVector_ENM_DAY() {}
};
struct O91FBD0 {
    u8 pad0[0xCB0];
    CVector_ENM_DAY vCB0;
    u8 padCC0[0xCE0 - 0xCC0];
    CVector_ENM_DAY vCE0;
    CVector_ENM_DAY vCF0;
    u8 padD00[0xD10 - 0xD00];
    f32 fD10, fD14, fD18;
};
extern "C" {
f32 func_001F93A0(const CVector_ENM_DAY& v);
f32 func_001F9300(const CVector_ENM_DAY& a, const CVector_ENM_DAY& b);
CVector_ENM_DAY func_008CF260(CVector_ENM_DAY* d, const CVector_ENM_DAY& s);
void func_001F94D0(CVector_ENM_DAY* v, f32 f);
void func_001F92F0(CVector_ENM_DAY* v, const CVector_ENM_DAY* w);
CVector_ENM_DAY func_008D0870(const CVector_ENM_DAY& a, const CVector_ENM_DAY& b);
CVector_ENM_DAY func_0091F990(O91FBD0* o, CVector_ENM_DAY a, CVector_ENM_DAY b);
CVector_ENM_DAY func_0091FAB0(O91FBD0* o, CVector_ENM_DAY a, CVector_ENM_DAY b);
}
extern "C" void func_0091FBD0(O91FBD0* self) {
    CVector_ENM_DAY a(self->vCE0);
    CVector_ENM_DAY b(self->vCF0);
    CVector_ENM_DAY c(self->vCF0);
    f32 s = 0.25f;
    CVector_ENM_DAY d;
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
