/* t10: ENM_NIGH 0x008F61B0, 176 bytes. Enter an idle state: reset the state record, arm a random 1..4 timer, request animation 0x16 and reset a vector of the tracked object; roles TENTATIVE. */
#include "common.h"
struct CVector_ENM_NIGH {
    f32 x; f32 y; f32 z;
    virtual ~CVector_ENM_NIGH() {}
};
extern "C" u8 D_007C2DD0[];
extern "C" u8* func_00164070();
extern "C" s32 func_00680488();
extern "C" void func_008F1960(u8* o, s32 a, s32 b, s32 c, f32 t);
extern "C" CVector_ENM_NIGH func_008D0250(void* a, void* b);
extern "C" void EnmKillerBee_CStateIdle_vfunc04_ENM_NIGH(u8* t) {
    u8* o = func_00164070();
    *(s32*)(t + 0x5C) = 0;
    *(s32*)(t + 0x60) = 0;
    *(s32*)(t + 0x64) = 0;
    *(f32*)(t + 0x68) = 1.0f + 3.0f * ((1.0f / 2147483648.0f) * (f32)func_00680488());
    func_008F1960(o, 0x16, 1, 0, 0.2f);
    func_008D0250(o + 0xA90, D_007C2DD0);
}
