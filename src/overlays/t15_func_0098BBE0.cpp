#include "common.h"
struct C_0086CAC8 {
    f32 x, y, z;
    virtual ~C_0086CAC8() {}
};
struct M { u8 b[64]; };
struct Q { f32 x, y, z, w; };
struct S {
    u8 p0[0x530]; Q q530; u8 p540[0x9E0 - 0x540];
    C_0086CAC8 v9E0; u8 p9F0[0xCA0 - 0x9F0]; C_0086CAC8 vCA0;
};
extern "C" M func_001F8A30(const Q*);
extern "C" C_0086CAC8 func_001F9C80(const M*);
extern "C" C_0086CAC8 func_00985B10(const C_0086CAC8*, const C_0086CAC8*);
extern "C" void Vec3_Normalize(C_0086CAC8*);
extern "C" C_0086CAC8 func_0098BCC0(const C_0086CAC8*, const C_0086CAC8*);
extern "C" s32 func_0098BBE0(S* s) {
    C_0086CAC8 a = func_001F9C80(&func_001F8A30(&s->q530));
    C_0086CAC8 b = func_00985B10(&s->vCA0, &s->v9E0);
    Vec3_Normalize(&a);
    Vec3_Normalize(&b);
    C_0086CAC8 c = func_0098BCC0(&a, &b);
    if (c.y >= 0.0f) return 0;
    if (c.y < 0.0f) return 1;
    return 0;
}
