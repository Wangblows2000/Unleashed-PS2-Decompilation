#include "common.h"
extern "C" f32 fabsf(f32);
extern "C" void func_001F94C0(void* p);

class CVector_ENM_DAY {
public:
    f32 x, y, z;
    CVector_ENM_DAY() { func_001F94C0(this); }
    virtual ~CVector_ENM_DAY() {}
};
struct O_00912B90 {
    u8 pad0[0xA8C];
    void* pA8C;
    u8 padA90[0xAF0 - 0xA90];
    CVector_ENM_DAY vAF0;
    u8 padB00[0xB10 - 0xB00];
    f32 fB10;
    f32 fB14;
    f32 fB18;
    u8 padB1C[0xB28 - 0xB1C];
    f32 fB28;
    u8 padB2C[0xB8C - 0xB2C];
    s32 iB8C;
    s32 iB90;
};
extern "C" f32 func_00238420(void* p);
extern "C" void func_00238560(void* p, f32 f, CVector_ENM_DAY* v);
extern "C" CVector_ENM_DAY func_008D0AE0(const CVector_ENM_DAY& a, const CVector_ENM_DAY& b);
extern "C" CVector_ENM_DAY func_00910FA0(O_00912B90* s, const CVector_ENM_DAY& v);
extern "C" CVector_ENM_DAY func_001F93C0(const CVector_ENM_DAY& v);
extern "C" CVector_ENM_DAY func_008CF250(const CVector_ENM_DAY& v, f32 k);
extern "C" CVector_ENM_DAY func_008CF260(CVector_ENM_DAY* a, const CVector_ENM_DAY& b);
extern "C" void func_00912B90(O_00912B90* self) {
    if (!self->iB90) {
        if (!self->iB8C) return;
        if (fabsf(self->fB18 - self->fB28) < 2.0f) return;
        self->iB90 = 1;
    }
    CVector_ENM_DAY a;
    func_00238560(self->pA8C, func_00238420(self->pA8C) - self->fB18, &a);
    CVector_ENM_DAY v = func_00910FA0(self, func_008D0AE0(a, self->vAF0));
    v.y = 0.0f;
    func_008CF260(&v, func_008CF250(func_001F93C0(v), 10.0f));
    self->fB10 = v.x;
    self->fB18 = v.z;
}
