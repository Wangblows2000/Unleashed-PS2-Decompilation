#include "common.h"
extern "C" void func_001F94C0(void* p);
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    CVector_ENM_DAY() { func_001F94C0(this); }
    virtual ~CVector_ENM_DAY() {}
};
extern "C" s32 func_00680488();
extern "C" CVector_ENM_DAY func_001FA620(void* m, const CVector_ENM_DAY& v);
extern "C" CVector_ENM_DAY func_008CF260(CVector_ENM_DAY* a, const CVector_ENM_DAY& b);
extern "C" CVector_ENM_DAY func_001F9D00(void* m);
extern "C" CVector_ENM_DAY func_001F9C80(void* m);
extern "C" CVector_ENM_DAY func_008CF250(const CVector_ENM_DAY& v, f32 s);
extern "C" CVector_ENM_DAY func_008D0870(const CVector_ENM_DAY& a, const CVector_ENM_DAY& b);
extern "C" CVector_ENM_DAY func_008D0AE0(const CVector_ENM_DAY* a, const CVector_ENM_DAY* b);
extern "C" CVector_ENM_DAY func_001F93C0(const CVector_ENM_DAY* v);
extern "C" void func_001F94D0(CVector_ENM_DAY* v, f32 s);
extern "C" f32 func_001F93A0(const CVector_ENM_DAY* v);
struct E8DC760 {
    u8 state;
    u8 pad1[3];
    s32 unk4;
    f32 radius;
    u8 padC[4];
    CVector_ENM_DAY unk10;
    CVector_ENM_DAY unk20;
    CVector_ENM_DAY unk30;
    f32 unk40;
    f32 unk44;
};
extern "C" void func_008DC760(E8DC760* self, void* m) {
    CVector_ENM_DAY a;
    CVector_ENM_DAY b;
    a.x = 0.1f * (f32)(func_00680488() % 5 - 2);
    a.y = 0.1f * (f32)(func_00680488() % 5 - 2);
    a.z = 0.1f * (f32)(func_00680488() % 5 - 2);
    func_008CF260(&a, func_001FA620(m, a));
    func_008CF260(&b, func_008D0870(func_008D0870(func_001F9D00(m), func_008CF250(func_001F9C80(m), self->radius)), a));
    func_008CF260(&self->unk10, func_001F9D00(m));
    func_008CF260(&self->unk20, self->unk10);
    func_008CF260(&self->unk30, func_008CF250(func_001F93C0(&func_008D0AE0(&b, &self->unk10)), 0.05f * (f32)(func_00680488() % 5 + 1)));
    func_001F94D0(&self->unk30, 1.5f);
    if (func_001F93A0(&self->unk30) <= 0.0f) {
        func_008CF260(&self->unk30, func_008CF250(func_001F9C80(m), 0.1f));
    }
    self->unk4 = 0;
    self->unk40 = 1.0f;
    self->unk44 = 0.001f;
}
