#include "common.h"
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    virtual ~CVector_ENM_DAY() {}
};
struct M92CD10 { f32 m[16]; };
struct O92CD10 {
    u8 pad0[0x520];
    CVector_ENM_DAY unk520;
    u8 pad530[0xA7C - 0x530];
    void* unkA7C;
    u8 padA80[0xAA0 - 0xA80];
    s32 unkAA0;
    u8 padAA4[0xB04 - 0xAA4];
    f32 unkB04;
    f32 unkB08;
    f32 unkB0C;
};
extern "C" s32 func_00322280(void* p);
extern "C" f32 func_00322830(void* p);
extern "C" void func_003227C0(void* p, f32 t, M92CD10* m);
extern "C" CVector_ENM_DAY func_001F9D00(void* src);
extern "C" CVector_ENM_DAY func_008CF260(CVector_ENM_DAY* a, const CVector_ENM_DAY& b);
extern "C" void func_0092CD10(O92CD10* self) {
    if (func_00322280(self->unkA7C)) {
        f32 r = func_00322830(self->unkA7C);
        if (r > self->unkB08) {
            self->unkB04 = r * self->unkB08;
            M92CD10 m;
            func_003227C0(self->unkA7C, self->unkB08, &m);
            if (self->unkB08 < 1.0f) {
                self->unkB08 += self->unkB0C;
            }
            func_008CF260(&self->unk520, func_001F9D00(&m));
        } else {
            self->unkAA0 = 1;
        }
    }
}
