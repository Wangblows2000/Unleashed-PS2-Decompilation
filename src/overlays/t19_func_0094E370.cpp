#include "common.h"
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    virtual ~CVector_ENM_NIGH() {}
};
extern "C" u8 D_007C2DD0[];
extern "C" char* func_00164070();
extern "C" void func_0092C160(char* s, s32 a, s32 b, s32 c, s32 d, f32 e);
extern "C" CVector_ENM_NIGH func_008D0250(void* a, void* b);
extern "C" void EnmFireMaster_CStateAttack_vfunc04_ENM_NIGH(char* self) {
    char* s = func_00164070();
    *(s32*)(self + 0x5C) = 0;
    *(s32*)(self + 0x64) = 0;
    func_0092C160(s, 0x2A, 0, 0, 0, 0.2f);
    func_008D0250(s + 0xCD0, D_007C2DD0);
    *(f32*)(s + 0xCD0) = -10.0f * *(f32*)(s + 0xCB0);
    *(f32*)(s + 0xCD8) = -10.0f * *(f32*)(s + 0xCB8);
}
