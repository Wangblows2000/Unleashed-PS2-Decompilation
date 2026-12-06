/* w17: ENM_NIGH 0x00956190, 200 bytes. Reset a vector-like block at +0x80, evaluate three discarded vector helper calls, then call two owner helpers; roles TENTATIVE. */
#include "common.h"
struct CVector_ENM_NIGH {
    f32 x; f32 y; f32 z;
    virtual ~CVector_ENM_NIGH() {}
};
extern "C" u8 D_007C2DD0[];
extern "C" u8* func_00164070();
extern "C" CVector_ENM_NIGH func_008D0250(void* a, void* b);
extern "C" void func_00921BE0(u8* o, s32 a);
extern "C" void func_00922D30(u8* o, s32 a, s32 b, s32 c);
extern "C" void EnmSpookyMaster_CStateAvoid_vfunc04_ENM_NIGH(u8* self) {
    u8* o = func_00164070();
    *(u32*)(self + 0x80) = 0;
    *(u32*)(self + 0x88) = 0;
    *(f32*)(self + 0x84) = 1.5f;
    *(u32*)(self + 0x8C) = 0;
    func_008D0250(self + 0x60, o + 0x520);
    func_008D0250(self + 0x70, self + 0x60);
    func_008D0250(o + 0xCD0, D_007C2DD0);
    func_00921BE0(o, 3);
    *(u32*)(o + 0xD9C) = 0;
    *(u32*)(o + 0xDA0) = 0;
    func_00922D30(o, 0xA33AE, 0, -1);
}
