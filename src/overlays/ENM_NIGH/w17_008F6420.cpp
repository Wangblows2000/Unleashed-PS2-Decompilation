/* w17: ENM_NIGH 0x008F6420, 212 bytes. Initialise a state block: a float from a helper, random count 1..5 and random sign-ish value (rand % 2), zeroed words, a discarded vector helper, then a state call; roles TENTATIVE. */
#include "common.h"
struct CVector_ENM_NIGH {
    f32 x; f32 y; f32 z;
    virtual ~CVector_ENM_NIGH() {}
};
extern "C" f32 D_00870468;
extern "C" u8 D_007C2DD0[];
extern "C" u8* func_00164070();
extern "C" s32 func_00680488();
extern "C" f32 func_008F2990(u8* o, f32 a, f32 b);
extern "C" CVector_ENM_NIGH func_008D0250(void* a, void* b);
extern "C" void func_008F1960(u8* o, s32 a, s32 b, s32 c, f32 f);
extern "C" void EnmKillerBee_CStateChase_vfunc04_ENM_NIGH(u8* self) {
    u8* o = func_00164070();
    *(f32*)(self + 0x5C) = func_008F2990(o, *(f32*)(o + 0x9EC), *(f32*)(o + 0x9F0));
    *(f32*)(self + 0x60) = (f32)(func_00680488() % 5 + 1);
    *(u32*)(self + 0x64) = 0;
    *(u32*)(self + 0x68) = 0;
    *(u32*)(self + 0x6C) = 0;
    *(u32*)(self + 0x70) = 0;
    *(u32*)(self + 0x74) = 0;
    *(u32*)(self + 0x90) = 0;
    *(s32*)(self + 0x94) = func_00680488() % 2;
    func_008D0250(o + 0xA90, D_007C2DD0);
    func_008F1960(o, 0xB, 1, 0, D_00870468);
}
