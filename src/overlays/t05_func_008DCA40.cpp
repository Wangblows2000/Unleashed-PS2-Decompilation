#include "common.h"
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    virtual ~CVector_ENM_DAY() {}
};
extern "C" void func_001F92E0(CVector_ENM_DAY* d, const CVector_ENM_DAY* s);
extern "C" CVector_ENM_DAY func_001F93C0(const CVector_ENM_DAY* v);
extern "C" CVector_ENM_DAY func_008CF250(const CVector_ENM_DAY& v, f32 s);
extern "C" CVector_ENM_DAY func_008D0AE0(CVector_ENM_DAY* a, CVector_ENM_DAY* b);
extern "C" f32 func_001F93A0(const CVector_ENM_DAY* v);
struct E8DCA40 {
    u8 state;
    u8 pad1[7];
    f32 radius;
    u8 padC[4];
    CVector_ENM_DAY unk10;
    CVector_ENM_DAY unk20;
    CVector_ENM_DAY unk30;
    u8 pad40[4];
    f32 unk44;
    bool IsOutside() { return func_001F93A0(&func_008D0AE0(&unk20, &unk10)) >= radius; }
};
extern "C" void func_008DCA40(E8DCA40* self, f32 dt) {
    func_001F92E0(&self->unk20, &self->unk30);
    func_001F92E0(&self->unk30, &func_008CF250(func_008CF250(func_008CF250(func_001F93C0(&self->unk30), self->radius), 0.005f), dt));
    f32 t = self->unk44 + dt;
    self->unk44 = t;
    if (t >= 1.0f) {
        self->unk44 = 1.0f;
    }
    if (self->IsOutside()) {
        self->state = 2;
    }
}
