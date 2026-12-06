#include "common.h"
struct CVector_MORAY {
    f32 x, y, z;
    virtual ~CVector_MORAY() {}
};
struct M { u8 b[64]; };
struct Q { f32 x, y, z, w; };
struct S {
    u8 p0[0x530]; Q q530; u8 p540[0x9E0 - 0x540];
    CVector_MORAY v9E0; u8 p9F0[0xCA0 - 0x9F0]; CVector_MORAY vCA0;
};
extern "C" M func_001F8A30(const Q*);
extern "C" CVector_MORAY func_001F9C80(const M*);
extern "C" CVector_MORAY func_00985B10(const CVector_MORAY*, const CVector_MORAY*);
extern "C" void Vec3_Normalize(CVector_MORAY*);
extern "C" CVector_MORAY func_0098BCC0(const CVector_MORAY*, const CVector_MORAY*);
extern "C" s32 func_0098BBE0(S* s) {
    CVector_MORAY a = func_001F9C80(&func_001F8A30(&s->q530));
    CVector_MORAY b = func_00985B10(&s->vCA0, &s->v9E0);
    Vec3_Normalize(&a);
    Vec3_Normalize(&b);
    CVector_MORAY c = func_0098BCC0(&a, &b);
    if (c.y >= 0.0f) return 0;
    if (c.y < 0.0f) return 1;
    return 0;
}
