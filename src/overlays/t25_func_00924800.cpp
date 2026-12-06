#include "common.h"
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    CVector_ENM_DAY(const CVector_ENM_DAY& o);
    virtual ~CVector_ENM_DAY() {}
};
extern "C" void func_001F9760(CVector_ENM_DAY* d, const CVector_ENM_DAY* s);
inline CVector_ENM_DAY::CVector_ENM_DAY(const CVector_ENM_DAY& o) { func_001F9760(this, &o); }
struct V3 {
    f32 x, y, z;
    V3(const CVector_ENM_DAY& c) : x(c.x), y(c.y), z(c.z) {}
};
struct O924800 {
    u8 pad0[0x4D0];
    u8 unk4D0[0x50];
    u8 unk520[0x9A8 - 0x520];
    s32 unk9A8;
    u8 pad9AC[0x9EC - 0x9AC];
    f32 unk9EC;
    u8 pad9F0[0x9F8 - 0x9F0];
    f32 unk9F8;
    f32 unk9FC;
    u8 padA00[0xA7C - 0xA00];
    f32 unkA7C;
    u8 padA80[0xC84 - 0xA80];
    s32 unkC84;
    u8 padC88[0xC94 - 0xC88];
    s32 unkC94;
    u8 padC98[0xCC0 - 0xC98];
    f32 unkCC0;
    f32 unkCC4;
    f32 unkCC8;
};
extern "C" f32 fabsf(f32);
extern "C" CVector_ENM_DAY func_001F9D00(void* p);
extern "C" void func_002C5D30(s32 id, V3* v, s32 a, s32 b, f32 f);
extern "C" void func_00926350(O924800* self, s32 n);
extern "C" CVector_ENM_DAY func_00920F40(O924800* self);
extern "C" CVector_ENM_DAY func_008D0AE0(const CVector_ENM_DAY& a, void* b);
extern "C" void func_0091FE20(O924800* self, CVector_ENM_DAY v, f32 f);
inline void Turn(O924800* self) {
    CVector_ENM_DAY v = func_008D0AE0(func_00920F40(self), self->unk520);
    func_0091FE20(self, v, 8.0f);
}
extern "C" void func_00924800(O924800* self) {
    self->unkCC0 = 0.0f;
    switch (self->unk9A8) {
    case 0:
        if (fabsf(self->unkCC8 + self->unkA7C) > 0.8f) {
            if (self->unkCC8 > -self->unkA7C) {
                self->unkCC8 = self->unkCC8 - 0.8f;
            } else {
                self->unkCC8 = self->unkCC8 + 0.8f;
            }
        } else {
            self->unkCC8 = -self->unkA7C;
            self->unk9A8++;
        }
        break;
    default:
        self->unkCC8 = -self->unkA7C;
        if (self->unk9A8 < 3) {
            self->unkCC4 = self->unk9EC;
            if (self->unk9A8 >= 2) {
                self->unkC84 = 1;
                self->unkC94 = 1;
            }
            self->unk9A8++;
        } else {
            self->unk9F8 = self->unk9F8 - self->unk9FC;
            self->unk9EC = self->unk9EC + self->unk9F8;
            if (self->unk9EC < 0.0f) {
                self->unk9EC = 0.0f;
                if (self->unk9A8 == 3) {
                    V3 t(func_001F9D00(self->unk4D0));
                    func_002C5D30(0x32AE, &t, 0, 0, 0.0f);
                    self->unk9A8++;
                }
                func_00926350(self, 3);
            }
            self->unkCC4 = self->unk9EC;
        }
        break;
    }
    Turn(self);
}
