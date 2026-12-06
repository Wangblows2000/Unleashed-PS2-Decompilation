#include "common.h"
extern "C" void func_001F94C0(void* p);
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    CVector_ENM_DAY() { func_001F94C0(this); }
    CVector_ENM_DAY(f32 ax, f32 ay, f32 az) : x(ax), y(ay), z(az) {}
    virtual ~CVector_ENM_DAY() {}
};
struct O_00912CB0 {
    u8 pad0[0xA84];
    f32 fA84;
    f32 fA88;
    u8 padA8C[0xAF0 - 0xA8C];
    CVector_ENM_DAY vAF0;
    u8 padB00[0xB80 - 0xB00];
    f32 fB80;
    u8 padB84[0xB90 - 0xB84];
    s32 iB90;
    u8 padB94[0xD1C - 0xB94];
    void* pD1C;
};
extern "C" s32 D_00872FAC;
extern "C" CVector_ENM_DAY func_008D0870(const CVector_ENM_DAY& a, const CVector_ENM_DAY& b);
extern "C" CVector_ENM_DAY func_00911040(O_00912CB0* s, const CVector_ENM_DAY& v);
extern "C" s32 func_00201E90(void* p, CVector_ENM_DAY* a, CVector_ENM_DAY* b, CVector_ENM_DAY* c, CVector_ENM_DAY* d, s32 e);
extern "C" void func_00912CB0(O_00912CB0* self) {
    if (self->iB90) {
        CVector_ENM_DAY a;
        CVector_ENM_DAY b;
        CVector_ENM_DAY c = func_008D0870(self->vAF0, CVector_ENM_DAY(0.0f, 0.5f, 0.0f));
        CVector_ENM_DAY d = func_008D0870(func_00911040(self, CVector_ENM_DAY(self->fB80, self->fA84 - 0.5f, self->fA88)), c);
        if (!func_00201E90(self->pD1C, &a, &b, &c, &d, D_00872FAC)) {
            self->iB90 = 0;
        }
    }
}
