#include "common.h"
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    CVector_ENM_DAY(const CVector_ENM_DAY& o);
    virtual ~CVector_ENM_DAY() {}
};
extern "C" void func_001F9760(CVector_ENM_DAY* d, const CVector_ENM_DAY* s);
inline CVector_ENM_DAY::CVector_ENM_DAY(const CVector_ENM_DAY& o) { func_001F9760(this, &o); }
struct M4 { u8 b[0x40]; };
struct O926390 {
    u8 pad0[0xCC];
    f32 unkCC;
    u8 padD0[0x520 - 0xD0];
    u8 unk520[0x594 - 0x520];
    void* unk594;
    u8 pad598[0x994 - 0x598];
    s32 unk994;
    u8 pad998[0x9A0 - 0x998];
    s32 unk9A0;
    s32 unk9A4;
    s32 unk9A8;
    u8 pad9AC[0x9D0 - 0x9AC];
    f32 unk9D0;
    u8 pad9D4[0x9E0 - 0x9D4];
    f32 unk9E0;
    u8 pad9E4[0x9EC - 0x9E4];
    f32 unk9EC;
    f32 unk9F0;
    f32 unk9F4;
    f32 unk9F8;
    f32 unk9FC;
    u8 padA00[0xA80 - 0xA00];
    void* unkA80;
    u8 padA84[0xC80 - 0xA84];
    s32 unkC80;
    s32 unkC84;
    u8 padC88[0xC94 - 0xC88];
    s32 unkC94;
    u8 padC98[0xCC0 - 0xC98];
    f32 unkCC0;
    f32 unkCC4;
    f32 unkCC8;
};
extern "C" u32 D_0093C050[];
extern "C" f32 func_00238390(void* a);
extern "C" s32 func_00920030(O926390* self, s32 a, s32 b);
extern "C" void func_009236A0(O926390* self);
extern "C" void func_0039C9E0(void* p, s32 a, s32 b, s32 c, f32 f);
extern "C" void func_00924050(O926390* self);
extern "C" void func_0039CCF0(void* p, u32 id, M4* m, s32 a);
extern "C" CVector_ENM_DAY func_001F9D00(const M4* m);
extern "C" f32 func_001EC4E0(f32 f);
extern "C" CVector_ENM_DAY func_00920F40(O926390* self);
extern "C" CVector_ENM_DAY func_008D0AE0(const CVector_ENM_DAY& a, void* b);
extern "C" void func_0091FE20(O926390* self, CVector_ENM_DAY v, f32 f);
extern "C" f32 func_0039C0D0(void* p);
extern "C" void func_009249E0(O926390* self);
extern "C" void func_00925560(O926390* self);
extern "C" void func_00925E20(O926390* self);
inline void Turn(O926390* self) {
    CVector_ENM_DAY v = func_008D0AE0(func_00920F40(self), self->unk520);
    func_0091FE20(self, v, 180.0f);
}
extern "C" void func_00926390(O926390* self) {
    switch (self->unk994) {
    case 0:
        break;
    case 1:
        self->unkC80 = 0;
        self->unkC84 = 0;
        if (self->unkA80) {
            self->unk9A0 = func_00920030(self, 0, (s32)func_00238390(self->unkA80));
        } else {
            self->unk9A0 = -1;
        }
        self->unk9A4 = 1;
        break;
    case 2:
        func_009236A0(self);
        break;
    case 3:
        self->unk9E0 = 0.0f;
        if (self->unk594) {
            func_0039C9E0(self->unk594, 7, 1, 0, 0.2f);
            self->unkCC = 1.0f;
        }
        break;
    case 4:
        func_00924050(self);
        break;
    case 5: {
        M4 m;
        func_0039CCF0(self->unk594, D_0093C050[0], &m, 0);
        self->unk9F4 = func_001F9D00(&m).y;
        self->unk9A8 = 0;
        self->unk9F0 = self->unkCC8;
        self->unk9D0 = func_001EC4E0(10.0f);
        if (self->unk594) {
            func_0039C9E0(self->unk594, 7, 1, 0, 0.2f);
            self->unkCC = 1.0f;
        }
        break;
    }
    case 6:
        self->unk9EC = 30.0f;
        self->unkC84 = 0;
        self->unkC94 = 0;
        if (self->unk594) {
            func_0039C9E0(self->unk594, 7, 1, 0, 0.2f);
            self->unkCC = 1.0f;
        }
        break;
    case 7: {
        self->unk9A8 = 0;
        self->unk9EC = 30.0f;
        self->unkC84 = 0;
        self->unkCC0 = 0.0f;
        self->unkCC4 = self->unk9EC;
        self->unkC94 = 0;
        Turn(self);
        self->unkCC = func_0039C0D0(self->unk594) / 35.0f;
        self->unk9FC = (2.0f * self->unk9EC) / 625;
        self->unk9F8 = 0.0f;
        break;
    }
    case 8:
        func_009249E0(self);
        break;
    case 9:
        func_00925560(self);
        break;
    case 10:
        func_00925E20(self);
        break;
    }
}
