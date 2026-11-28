/* w17: ENM_NIGH 0x00905D20, 180 bytes. Request a mode on the handler at +0x594 unless it already runs it, cache its current state, then pass a blend time (1.0 for states 7 and 8, else the sdata default); roles TENTATIVE. */
#include "common.h"
extern "C" f32 D_00870468;
extern "C" s32 func_0039CC40(u8* p);
extern "C" void func_00905DE0(u8* self, s32 a);
extern "C" void func_0039C9E0(u8* p, s32 a, s32 b, s32 c, f32 f);
extern "C" void func_00905D20(u8* self, s32 mode, s32 b, s32 force) {
    if (*(u8**)(self + 0x594) != 0) {
        if (force == 0) {
            if (mode == func_0039CC40(*(u8**)(self + 0x594))) return;
        }
        if (func_0039CC40(*(u8**)(self + 0x594)) != 0) {
            *(s32*)(self + 0xB94) = func_0039CC40(*(u8**)(self + 0x594));
        }
        func_00905DE0(self, mode);
        f32 f = D_00870468;
        if ((u32)(*(s32*)(self + 0xB94) - 7) < 2) f = 1.0f;
        func_0039C9E0(*(u8**)(self + 0x594), mode, b, 0, f);
    }
}
