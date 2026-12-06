/* w17: ENM_NIGH 0x00958B40, 184 bytes. Clear four members, run a discarded vector helper on the owner, call an owner state helper, record whether one owner counter is below another, set an owner flag and call a second state helper with id 0x333AE; roles TENTATIVE. */
#include "common.h"
struct CVector_ENM_NIGH {
    f32 x; f32 y; f32 z;
    virtual ~CVector_ENM_NIGH() {}
};
extern "C" f32 D_00870468;
extern "C" u8 D_007C2DD0[];
extern "C" u8* func_00164070();
extern "C" CVector_ENM_NIGH func_008D0250(void* a, void* b);
extern "C" void func_00932160(u8* o, s32 a, s32 b, s32 c, s32 d, f32 f);
extern "C" s32 func_00922D30(u8* o, s32 t, s32 flag, s32 id);
extern "C" void EnmThunderMaster_CStateAttack_vfunc04_ENM_NIGH(u8* self) {
    u8* o = func_00164070();
    *(s32*)(self + 0x5C) = 0;
    *(s32*)(self + 0x64) = 0;
    *(s32*)(self + 0x68) = 0;
    *(s32*)(self + 0x6C) = 0;
    func_008D0250(o + 0xCD0, D_007C2DD0);
    func_00932160(o, 7, 0, 0, 0, D_00870468);
    if (*(s32*)(o + 0xFE4) >= *(s32*)(o + 0xFE8)) {
        *(s32*)(self + 0x70) = 1;
    } else {
        *(s32*)(self + 0x70) = 0;
    }
    *(s32*)(o + 0xDA4) = 1;
    func_00922D30(o, 0x333AE, 0, -1);
}
