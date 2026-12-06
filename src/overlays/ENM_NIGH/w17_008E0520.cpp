/* w17: ENM_NIGH 0x008E0520, 220 bytes. Set an owner flag, call two owner helpers around a discarded vector helper, set three members, run two more discarded vector helpers on members at +0x60 and +0x70 and call a state helper; roles TENTATIVE. */
#include "common.h"
struct CVector_ENM_NIGH {
    f32 x; f32 y; f32 z;
    virtual ~CVector_ENM_NIGH() {}
};
extern "C" u8 D_007C2DD0[];
extern "C" u8 D_009744A8[];
extern "C" u8* func_00164070();
extern "C" CVector_ENM_NIGH func_008D0250(void* a, void* b);
extern "C" void func_008DFAE0(u8* o, void* p);
extern "C" void func_008DF280(u8* o);
extern "C" void func_00905D20(u8* o, s32 a, s32 b, s32 c);
extern "C" void EnmDarkFloatNormal_CStateSpawn_vfunc04_ENM_NIGH(u8* self) {
    u8* o = func_00164070();
    *(s32*)(o + 0xBC8) = 1;
    func_008D0250(o + 0xB10, D_007C2DD0);
    func_008DFAE0(o, D_009744A8);
    func_008DF280(o);
    *(s32*)(self + 0x88) = 0;
    *(s32*)(self + 0x80) = 0;
    *(f32*)(self + 0x8C) = 1.5f;
    *(s32*)(self + 0x84) = -1;
    func_008D0250(self + 0x60, D_007C2DD0);
    func_008D0250(self + 0x70, D_007C2DD0);
    func_00905D20(o, 2, 1, 0);
}
