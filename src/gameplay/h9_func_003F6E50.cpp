#include "common.h"
extern f32 D_00870064;
extern "C" f32 func_0067B168(u8* a0);
extern "C" void func_002184A0(u8* a0, f32 x, f32 k, f32 v);
extern "C" void func_003400B0(void* a0);
extern "C" s32 func_003F6E50(u8* self) {
    f32 v = func_0067B168(self);
    func_002184A0(self + 0x70, 1.1754944e-38f, D_00870064, v);
    func_003400B0(*(void**)(self + 0x6C));
    return 0;
}
