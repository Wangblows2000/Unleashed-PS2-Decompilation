#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    CVector_ENM_DAY(const CVector_ENM_DAY& o) { func_001F9760(this, &o); }
    virtual ~CVector_ENM_DAY() {}
};
struct O926620 {
    u8 pad0[0x520];
    u8 unk520[0x994 - 0x520];
    s32 unk994;
    u8 pad998[0x9EC - 0x998];
    f32 unk9EC;
    u8 pad9F0[0xA7C - 0x9F0];
    f32 unkA7C;
    u8 padA80[0xCC0 - 0xA80];
    s32 unkCC0;
    f32 unkCC4;
    f32 unkCC8;
};
extern "C" f32 fabsf(f32);
extern "C" void func_00923420(O926620* self);
extern "C" void func_00923A90(O926620* self);
extern "C" void func_009237A0(O926620* self);
extern "C" void func_00923F30(O926620* self);
extern "C" void func_00924270(O926620* self);
extern "C" void func_009245C0(O926620* self);
extern "C" CVector_ENM_DAY func_00920F40(O926620* self);
extern "C" CVector_ENM_DAY func_008D0AE0(const CVector_ENM_DAY& a, void* b);
extern "C" void func_0091FE20(O926620* self, CVector_ENM_DAY v, f32 f);
extern "C" void func_00920220(O926620* self, s32 a);
extern "C" void func_00924800(O926620* self);
extern "C" void func_00924B50(O926620* self);
extern "C" void func_00925820(O926620* self);
extern "C" void func_00925F60(O926620* self);
extern "C" void func_00926620(O926620* self) {
    switch (self->unk994) {
    case 0:
        break;
    case 1:
        func_00923420(self);
        break;
    case 2:
        func_00923A90(self);
        func_009237A0(self);
        break;
    case 3:
        func_00923F30(self);
        break;
    case 4:
        func_00924270(self);
        break;
    case 5:
        func_009245C0(self);
        break;
    case 6: {
        {
            CVector_ENM_DAY d = func_008D0AE0(func_00920F40(self), self->unk520);
            func_0091FE20(self, d, 8.0f);
        }
        self->unkCC0 = 0;
        self->unkCC4 = self->unk9EC;
        f32 step = 0.8f;
        f32 cur = self->unkCC8;
        f32 tgt = self->unkA7C;
        if (fabsf(cur + tgt) > step) {
            if (cur > -tgt) {
                self->unkCC8 = cur - step;
            } else {
                self->unkCC8 = cur + step;
            }
        } else {
            self->unkCC8 = -tgt;
        }
        func_00920220(self, 0);
        break;
    }
    case 7:
        func_00924800(self);
        break;
    case 8:
        func_00924B50(self);
        break;
    case 9:
        func_00925820(self);
        break;
    case 10:
        func_00925F60(self);
        break;
    }
}
