#include "common.h"
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    virtual ~CVector_ENM_DAY() {}
};
struct M8DB190 { f32 m[16]; };
struct Q8DB190 { f32 x, y, z, w; };
struct P8DB190 {
    u8 hdr[0x2C];
    s32 i2C;
    f32 f30;
    u8 pad34[4];
    f32 f38;
    s32 i3C;
    u8 pad40[8];
};
struct O8DB190 {
    u8 pad0[0x9DC];
    f32 unk9DC;
    u8 pad9E0[0x10];
    s32 dir;
    f32 speed;
    s32 unk9F8;
};
struct CC_008DCD20 { u8 raw[0x1140]; CC_008DCD20(P8DB190* p, s32* q, f32 a, f32 b); };
extern "C" void func_008D1230(M8DB190* out, O8DB190* self, f32 k);
extern "C" CVector_ENM_DAY func_001F9D00(M8DB190* m);
extern "C" Q8DB190 func_001F8B90(M8DB190* m);
extern "C" void func_00265B90(P8DB190* p, s32 size, u32 flags, const CVector_ENM_DAY& v, const Q8DB190& q);
extern "C" void func_008DB190(O8DB190* self, f32 a) {
    if (self->unk9F8 < 0) {
        M8DB190 m;
        func_008D1230(&m, self, 0.0f);
        f32 s = 0.0f;
        if (self->dir == 1) {
            s = self->speed;
        } else if (self->dir == 2) {
            s = -self->speed;
        }
        P8DB190 p;
        CVector_ENM_DAY v = func_001F9D00(&m);
        func_00265B90(&p, 0x48, 0x10030005, v, func_001F8B90(&m));
        p.i3C = 0;
        p.i2C = 1;
        p.f38 = 3.0f;
        p.f30 = self->unk9DC;
        new CC_008DCD20(&p, &self->unk9F8, s, a);
    }
}
