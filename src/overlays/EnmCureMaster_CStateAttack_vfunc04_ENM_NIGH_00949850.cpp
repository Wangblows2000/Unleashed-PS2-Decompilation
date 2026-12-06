#include "common.h"
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    virtual ~CVector_ENM_NIGH() {}
};
extern "C" u8 D_007C2DD0[];
extern "C" char* func_00164070(void* a);
extern "C" void func_002F37D0(void* p);
extern "C" CVector_ENM_NIGH func_008D0250(void* a, void* b);
extern "C" void func_00921CA0(char* s, s32 a);
extern "C" void func_0091D790(char* s, s32 a, s32 b, s32 c, s32 d, f32 e);
extern "C" CVector_ENM_NIGH func_00922820(char* s);
extern "C" f32 func_00922960(char* s, const CVector_ENM_NIGH& v);
extern "C" void EnmCureMaster_CStateAttack_vfunc04_ENM_NIGH(char* self) {
    char* s = func_00164070(self);
    *(s32*)(self + 0x5C) = 0;
    *(s32*)(self + 0x60) = 0;
    func_002F37D0(s + 0xA94);
    func_008D0250(s + 0xCD0, D_007C2DD0);
    func_00921CA0(s, 3);
    func_0091D790(s, 4, 0, 0, 0, 0.2f);
    f32 d = func_00922960(s, func_00922820(s));
    if (d > 5.0f) {
        *(f32*)(s + 0xCD0) = 15.0f * *(f32*)(s + 0xCB0);
        *(f32*)(s + 0xCD8) = 15.0f * *(f32*)(s + 0xCB8);
    } else if (d > 4.0f) {
        *(f32*)(s + 0xCD0) = 10.0f * *(f32*)(s + 0xCB0);
        *(f32*)(s + 0xCD8) = 10.0f * *(f32*)(s + 0xCB8);
    } else {
        *(f32*)(s + 0xCD0) = 5.0f * *(f32*)(s + 0xCB0);
        *(f32*)(s + 0xCD8) = 5.0f * *(f32*)(s + 0xCB8);
    }
}
