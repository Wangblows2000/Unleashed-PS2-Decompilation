#include "common.h"
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    CVector_ENM_DAY(f32 ax, f32 ay, f32 az) : x(ax), y(ay), z(az) {}
    virtual ~CVector_ENM_DAY() {}
};
struct O_00916E40 {
    u8 pad0[0x520];
    CVector_ENM_DAY v520;
    u8 pad530[0x994 - 0x530];
    s32 state;
    u8 pad998[0xBB8 - 0x998];
    f32 fBB8;
};
struct A_00916E40 { u8 pad0[0x10]; CVector_ENM_DAY* p10; };
extern "C" CVector_ENM_DAY func_008D0870(const CVector_ENM_DAY& a, const CVector_ENM_DAY& b);
extern "C" CVector_ENM_DAY func_008CF260(CVector_ENM_DAY* a, const CVector_ENM_DAY& b);
extern "C" CVector_ENM_DAY func_00912E50(O_00916E40* self);
extern "C" f32 func_001F94F0(const CVector_ENM_DAY& a, const CVector_ENM_DAY& b);
extern "C" s32 func_00916E40(O_00916E40* self, A_00916E40* arg) {
    if (self->state == 4) return 0;
    CVector_ENM_DAY t = func_008D0870(self->v520, CVector_ENM_DAY(0.0f, 2.0f, 0.0f));
    func_008CF260(arg->p10, t);
    if (func_001F94F0(t, func_00912E50(self)) >= self->fBB8) return 0;
    return 1;
}
