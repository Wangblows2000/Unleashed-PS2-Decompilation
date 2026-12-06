/* w17: ENM_NIGH 0x009026A0, 252 bytes. Set an owner flag, run a discarded vector helper, clear four members, store a converted helper result at +0x5C, then pick between two state calls depending on an owner word at +0xCE0 (cleared when +0xA1C is set); roles TENTATIVE. */
#include "common.h"
struct CVector_ENM_NIGH {
    f32 x; f32 y; f32 z;
    virtual ~CVector_ENM_NIGH() {}
};
extern "C" f32 D_00870468;
extern "C" u8 D_007C2DD0[];
extern "C" u8* func_00164070();
extern "C" CVector_ENM_NIGH func_008D0250(void* a, void* b);
extern "C" f32 func_008E0170(u8* o, f32 a, f32 b);
extern "C" void func_002F37D0(void* p);
extern "C" void func_008FBF00(u8* o, s32 a, s32 b, s32 c, f32 f);
extern "C" void EnmThunderFloat_CStateAttack_vfunc04_ENM_NIGH(u8* self) {
    u8* o = func_00164070();
    *(s32*)(o + 0xBF4) = 1;
    func_008D0250(o + 0xB10, D_007C2DD0);
    *(u32*)(self + 0x64) = 0;
    *(u32*)(self + 0x68) = 0;
    *(u32*)(self + 0x6C) = 0;
    *(u32*)(self + 0x60) = 0;
    *(s32*)(self + 0x5C) = (s32)func_008E0170(o, (f32)*(s32*)(o + 0xA08), (f32)*(s32*)(o + 0xA0C));
    if (*(s32*)(o + 0xA1C) != 0) *(s32*)(o + 0xCE0) = 0;
    if (*(s32*)(o + 0xCE0) == 0) {
        *(s32*)(o + 0xD90) = 1;
        func_002F37D0(o + 0xD98);
        func_008FBF00(o, 5, 1, 0, D_00870468);
        *(s32*)(self + 0x64) = 2;
    } else {
        *(s32*)(self + 0x64) = 0;
        func_008FBF00(o, 4, 0, 0, 1.0f);
    }
}
