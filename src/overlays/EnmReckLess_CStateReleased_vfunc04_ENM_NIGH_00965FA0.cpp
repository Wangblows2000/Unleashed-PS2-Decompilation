#include "common.h"
struct CVector_ENM_NIGH {
    f32 x; f32 y; f32 z;
    virtual ~CVector_ENM_NIGH() {}
};
struct O {
    char pad0[0x520]; CVector_ENM_NIGH v520;
    char pad1[0xA24 - 0x530]; s32 fA24; char pad2[8]; s32 fA30;
    char pad3[0xC04 - 0xA34]; s32 fC04;
};
struct Self { char pad[0x5C]; s32 f5C; s32 f60; s32 f64; };
extern "C" {
O* func_00164070();
void func_0095F0F0(O* o, s32 a);
void func_0095F2E0(O* o, s32 a);
void func_0095F6F0(O* o, s32 a, s32 b, s32 c, f32 f);
void func_0095F4D0(O* o, const CVector_ENM_NIGH* v, s32 a);
}
extern "C" CVector_ENM_NIGH func_0095ED10(O* o);
extern "C" CVector_ENM_NIGH func_008D2A00(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
extern "C" void EnmReckLess_CStateReleased_vfunc04_ENM_NIGH(Self* self) {
    O* o = func_00164070();
    self->f5C = 0;
    self->f60 = 0;
    func_0095F0F0(o, 2);
    switch (o->fC04) {
    case 0:
        self->f64 = 0;
        break;
    case 10:
    case 8:
    case 9:
        self->f64 = 1;
        func_0095F2E0(o, 0);
        o->fA30 = 1;
        break;
    case 6:
    case 4:
        self->f64 = 2;
        o->fA24 = 0;
        func_0095F6F0(o, 0x14, 0, 1, 1.0f);
        break;
    default:
        self->f64 = 2;
        func_0095F4D0(o, &func_008D2A00(func_0095ED10(o), o->v520), 0x7FFF);
        o->fA24 = 0;
        func_0095F2E0(o, 0);
        func_0095F6F0(o, 1, 0, 1, 1.0f);
        break;
    }
}
