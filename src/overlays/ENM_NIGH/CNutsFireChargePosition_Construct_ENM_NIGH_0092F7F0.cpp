/* w17: ENM_NIGH 0x0092F7F0, 160 bytes. Constructor on an out-of-line base, vtable pointer at +8, a three-element array of 16-byte members built by __construct_array, an argument stored at +0x40, then a vector helper called per element with a discarded vector temporary; roles TENTATIVE. */
#include "common.h"
struct CVector_ENM_NIGH {
    f32 x; f32 y; f32 z;
    virtual ~CVector_ENM_NIGH() {}
};
extern "C" u8 D_00869520[];
extern "C" u8 D_007C2DD0[];
extern "C" void func_002A34D0(u8* self);
extern "C" void __construct_array(void* p, void* ctor, void* dtor, s32 size, s32 n);
extern "C" void CVector_Construct2_ENM_NIGH(void* p);
extern "C" void CVector_vfunc00_ENM_NIGH(void* p, s32 a);
extern "C" CVector_ENM_NIGH func_008D0250(void* a, void* b);
extern "C" u8* CNutsFireChargePosition_Construct_ENM_NIGH(u8* self, s32 arg) {
    func_002A34D0(self);
    *(void**)(self + 8) = D_00869520;
    __construct_array(self + 0x10, (void*)CVector_Construct2_ENM_NIGH, (void*)CVector_vfunc00_ENM_NIGH, 0x10, 3);
    *(s32*)(self + 0x40) = arg;
    for (u32 i = 0; i < 3; i++) {
        func_008D0250(self + 0x10 + i * 16, D_007C2DD0);
    }
    return self;
}
