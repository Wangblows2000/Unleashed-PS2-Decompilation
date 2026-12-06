#include "common.h"
struct CVector_ENM_NIGH {
    f32 x; f32 y; f32 z;
    CVector_ENM_NIGH(f32 a, f32 b, f32 c) { x = a; y = b; z = c; }
    virtual ~CVector_ENM_NIGH() {}
};
struct S {
    char pad0[0x9E8]; s32 f9E8;
    char pad1[0xA24 - 0x9EC]; s32 fA24;
    char pad2[0xA80 - 0xA28]; CVector_ENM_NIGH vA80;
};
struct G { char pad[0x20]; f32 f20; };
extern "C" G* func_002EE740();
extern "C" G* func_002EE8F0();
extern "C" const CVector_ENM_NIGH D_007A7090;
extern "C" CVector_ENM_NIGH func_008D0250(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
extern "C" void func_00969A90(S* self, s32 a) {
    self->fA24 = a;
    if (a) {
        if (!self->f9E8) {
            CVector_ENM_NIGH v(0.0f, func_002EE740()->f20, 0.0f);
            func_008D0250(self->vA80, v);
        } else {
            CVector_ENM_NIGH v(0.0f, func_002EE8F0()->f20, 0.0f);
            func_008D0250(self->vA80, v);
        }
    } else {
        func_008D0250(self->vA80, D_007A7090);
    }
}
