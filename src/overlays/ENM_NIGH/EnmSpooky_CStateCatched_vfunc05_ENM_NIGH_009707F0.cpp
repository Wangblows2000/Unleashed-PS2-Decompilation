/* w17: ENM_NIGH 0x009707F0, 232 bytes. Discarded vector helper, then pick a state id (and optional flag or blend time) from a mode word through a jump table and call an owner helper; roles TENTATIVE. */
#include "common.h"
struct CVector_ENM_NIGH {
    f32 x; f32 y; f32 z;
    virtual ~CVector_ENM_NIGH() {}
};
extern "C" f32 D_00870468;
extern "C" u8 D_007C2DD0[];
extern "C" u8* func_00164070();
extern "C" CVector_ENM_NIGH func_008D0250(void* a, void* b);
extern "C" void func_00969BF0(u8* o, s32 id, s32 flag, s32 c, f32 t);
extern "C" void EnmSpooky_CStateCatched_vfunc05_ENM_NIGH() {
    u8* o = func_00164070();
    func_008D0250(o + 0xA70, D_007C2DD0);
    s32 id = -1;
    s32 flag = 0;
    f32 t = D_00870468;
    switch (*(u32*)(o + 0xBB4)) {
    case 0: id = 6; break;
    case 1: id = 0x11; break;
    case 2: id = 0x11; break;
    case 3: id = 0xC; flag = 1; break;
    case 4: t = 1.0f; id = 0x1A; break;
    case 5: id = 0x18; break;
    case 6: id = 0x17; break;
    case 7: id = 5; break;
    case 8: id = 2; break;
    case 9: id = 3; flag = 1; break;
    case 10: id = 4; break;
    }
    func_00969BF0(o, id, flag, 0, t);
}
