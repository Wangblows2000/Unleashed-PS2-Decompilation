#include "common.h"
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    CVector_ENM_DAY(const CVector_ENM_DAY* in);
    virtual ~CVector_ENM_DAY() {}
};
extern "C" void func_001F9760(CVector_ENM_DAY* out, const CVector_ENM_DAY* in);
inline CVector_ENM_DAY::CVector_ENM_DAY(const CVector_ENM_DAY* in) {
    func_001F9760(this, in);
}
struct O923F30 {
    u8 pad0[0x520];
    u8 unk520[0x9E0 - 0x520];
    f32 unk9E0;
    u8 pad9E4[0xA64 - 0x9E4];
    f32 unkA64;
    u8 padA68[0xA7C - 0xA68];
    f32 unkA7C;
    u8 padA80[0xCC0 - 0xA80];
    f32 unkCC0;
    f32 unkCC4;
    f32 unkCC8;
    u8 padCCC[0xD34 - 0xCCC];
    s32 unkD34;
};
extern "C" s32 func_00920220(O923F30* self, s32 a);
extern "C" f32 SetObjectCharacter_vfunc01(O923F30* self);
extern "C" s32 func_00680488(void);
extern "C" void func_00926350(O923F30* self, s32 a);
extern "C" CVector_ENM_DAY func_00920F40(O923F30* self);
extern "C" CVector_ENM_DAY func_008D0AE0(const CVector_ENM_DAY& a, void* b);
extern "C" void func_0091FE20(O923F30* self, const CVector_ENM_DAY& v, f32 s);
extern "C" void func_00923F30(O923F30* self) {
    if (!func_00920220(self, 1)) {
        s32 done = 0;
        if (self->unkA64 > 0.0f) {
            self->unk9E0 += SetObjectCharacter_vfunc01(self);
            if (self->unk9E0 >= self->unkA64) {
                self->unkD34 = func_00680488() % 2;
                func_00926350(self, 4);
                done = 1;
            }
        }
        if (!done) {
            self->unkCC0 = 0.0f;
            self->unkCC4 = 0.0f;
            self->unkCC8 = -self->unkA7C;
        }
        CVector_ENM_DAY d = func_008D0AE0(func_00920F40(self), self->unk520);
        func_0091FE20(self, CVector_ENM_DAY(&d), 4.0f);
    }
}
