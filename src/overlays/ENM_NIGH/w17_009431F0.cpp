/* w17: ENM_NIGH 0x009431F0, 144 bytes. Request a mode on the handler at +0x594 unless it already runs it (or forced), store 0.5 at +0xB4C and forward the arguments; roles TENTATIVE. */
#include "common.h"
extern "C" s32 func_0039CC40(u8* p);
extern "C" void func_0039C9E0(u8* p, s32 a, s32 b, s32 c, f32 f);
extern "C" void func_009431F0(u8* self, s32 mode, s32 b, s32 force, s32 c, f32 f) {
    if (*(u8**)(self + 0x594) != 0) {
        if (force == 0) {
            if (mode == func_0039CC40(*(u8**)(self + 0x594))) return;
        }
        *(f32*)(self + 0xB4C) = 0.5f;
        func_0039C9E0(*(u8**)(self + 0x594), mode, b, c, f);
    }
}
