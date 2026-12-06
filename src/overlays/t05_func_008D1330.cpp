#include "common.h"
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    virtual ~CVector_ENM_DAY() {}
};
struct M8D1330 { f32 m[16]; };
struct O8D1330 {
    u8 pad0[0x9F0];
    s32 dir;
    f32 speed;
    s32 unk9F8;
};
struct CC_008DBE60 { u8 raw[0xE0]; CC_008DBE60(M8D1330* m, s32* p, f32 a, f32 b); };
extern "C" void func_008D10F0(O8D1330* self);
extern "C" void func_008D1230(M8D1330* out, O8D1330* self, f32 k);
extern "C" CVector_ENM_DAY func_001F9C80(M8D1330* m);
extern "C" void func_001F9D10(M8D1330* m, CVector_ENM_DAY* v);
extern "C" void func_001FA490(M8D1330* out, M8D1330* m);
extern "C" void func_008D1330(O8D1330* self, f32 a) {
    if (self->unk9F8 < 0) {
        func_008D10F0(self);
        M8D1330 m2;
        M8D1330 m;
        func_008D1230(&m, self, 0.6f);
        {
            CVector_ENM_DAY v = func_001F9C80(&m);
            v.y = 0.0f;
            func_001F9D10(&m, &v);
            func_001FA490(&m2, &m);
        }
        f32 s = 0.0f;
        if (self->dir == 1) {
            s = self->speed;
        } else if (self->dir == 2) {
            s = -self->speed;
        }
        new CC_008DBE60(&m2, &self->unk9F8, s, a);
    }
}
