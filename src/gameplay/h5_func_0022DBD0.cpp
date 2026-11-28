/*
 * func_0022DBD0 -- SLUS_218.46, 0x0022DBD0, 88 bytes. Names are placeholders.
 * If a2 >= 0: v = *(float*)(*(self+0x14) + a2*4); loc.buf = out of func_0016F6E0(&loc.buf, a3, v);
 * func_001F92E0(a1, &loc.buf); loc.d = D_0084A2C0.
 * TENTATIVE: parameter types and names; meaning of the calls and the stored address.
 */
#include "common.h"
extern u8 D_0084A2C0[];
struct H5Obj22DBD0 {
    u8 pad0[0x14];
    u8* f14;
};
struct H5Loc22DBD0 {
    u32 buf[3];
    void* d;
};
extern "C" void func_0016F6E0(void* out, void* a1, f32 v);
extern "C" void func_001F92E0(void* a0, void* a1);
extern "C" void func_0022DBD0(H5Obj22DBD0* self, void* a1, s32 a2, void* a3) {
    H5Loc22DBD0 loc;
    if (a2 < 0) {
        return;
    }
    f32 v = *(f32*)(self->f14 + a2 * 4);
    func_0016F6E0(loc.buf, a3, v);
    func_001F92E0(a1, loc.buf);
    loc.d = D_0084A2C0;
}
