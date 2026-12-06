#include "common.h"
struct CVector_ENM_NIGH {
    f32 x; f32 y; f32 z;
    CVector_ENM_NIGH(f32 a, f32 b, f32 c) { x = a; y = b; z = c; }
    virtual ~CVector_ENM_NIGH() {}
};
struct S {
    char pad0[0x9EC]; s32 f9EC;
    char pad1[0xA38 - 0x9F0]; s32 fA38;
    char pad2[0xAA0 - 0xA3C]; CVector_ENM_NIGH vAA0;
};
struct G { char pad[0x1C]; f32 f1C; };
extern "C" G* func_002EE590();
extern "C" G* func_002EE3E0();
extern "C" const CVector_ENM_NIGH D_007A7090;
extern "C" CVector_ENM_NIGH func_008D0250(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
extern "C" void func_0095F5D0(S* self, s32 a) {
    self->fA38 = a;
    if (a) {
        f32 h;
        if (self->f9EC) h = func_002EE590()->f1C;
        else h = func_002EE3E0()->f1C;
        func_008D0250(self->vAA0, CVector_ENM_NIGH(0.0f, h, 0.0f));
    } else {
        func_008D0250(self->vAA0, D_007A7090);
    }
}
