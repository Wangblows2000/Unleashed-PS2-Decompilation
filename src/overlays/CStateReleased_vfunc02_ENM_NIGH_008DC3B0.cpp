/* t10: ENM_NIGH 0x008DC3B0, 80 bytes. When a global mode word equals 0x14, run the turn-to-target helper and two reset calls on the owner; roles TENTATIVE. */
#include "common.h"
extern "C" u16 D_0087F838[];
extern "C" void func_008DC400(void* out, u8* o, s32 k);
extern "C" void func_008D2480(u8* o, s32 a);
extern "C" void func_008D22E0(u8* o, s32 a);
extern "C" void CStateReleased_vfunc02_ENM_NIGH(void* out, u8* o) {
    if (D_0087F838[0] == 0x14) {
        func_008DC400(out, o, 0);
        func_008D2480(o, 0);
        func_008D22E0(o, 0);
    }
}
