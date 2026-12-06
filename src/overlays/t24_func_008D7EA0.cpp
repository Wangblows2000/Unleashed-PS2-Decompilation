#include "common.h"
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    CVector_ENM_DAY(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector_ENM_DAY() {}
};
extern "C" {
extern void* D_00873234;
extern s8 D_00873F90;
extern u8 D_00948170[];
extern u8 D_00948450[];
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
void func_002AF780(void* mgr, s32 a, void* m, s32 b, s32 c);
}
inline void* GetMgr2() {
    if (!D_00873234) {
        if (!D_00873F90) {
            func_002AF3C0(D_00948170);
            func_00539F80(D_00948170, (void*)func_002AF400, D_00948450);
            D_00873F90 = 1;
        }
        D_00873234 = D_00948170;
    }
    return D_00873234;
}
struct O8D7EA0 {
    u8 pad0[0x4D0];
    u8 unk4D0[0x50];
    u8 unk520[0x994 - 0x520];
    f32 unk994;
    s32 unk998;
    u8 pad99C[0x9F8 - 0x99C];
    f32 unk9F8;
    u8 pad9FC[0xA00 - 0x9FC];
    s32 unkA00;
    u8 padA04[0xA10 - 0xA04];
    s32 unkA10;
    u8 padA14[0xA48 - 0xA14];
    s32 unkA48;
    u8 padA4C[0xA70 - 0xA4C];
    u8 unkA70[0xAD0 - 0xA70];
    f32 unkAD0;
    f32 unkAD4;
    f32 unkAD8;
    u8 padADC[0xAEC - 0xADC];
    s32 unkAEC;
};
extern "C" CVector_ENM_DAY func_008D0AE0(const CVector_ENM_DAY& a, void* b);
extern "C" CVector_ENM_DAY func_001F93C0(void* a);
extern "C" CVector_ENM_DAY func_008CF260(void* a, const CVector_ENM_DAY& b);
extern "C" void func_001F94D0(void* a, f32 f);
extern "C" void func_008D7EA0(O8D7EA0* self) {
    switch (self->unkA00) {
    case 0:
        if (!self->unkA48) {
            CVector_ENM_DAY v(self->unkAD0, self->unkAD4 + 2.25f, self->unkAD8);
            CVector_ENM_DAY d = func_008D0AE0(v, self->unk520);
            func_008CF260(&d, func_001F93C0(&d));
            func_001F94D0(&d, self->unk9F8);
            func_008CF260(self->unkA70, d);
        }
        self->unk998 = 1;
        break;
    case 1:
        if (!self->unkA48) {
            self->unk994 += 1.0f;
            if (self->unk994 < (f32)self->unkA10) break;
            self->unk994 = 0.0f;
            self->unkAEC = 0;
            self->unk994 = 0.0f;
            func_002AF780(GetMgr2(), 0x63, self->unk4D0, 0, 1);
            self->unk998 = 1;
        } else {
            self->unk998 = 1;
        }
        break;
    }
}
