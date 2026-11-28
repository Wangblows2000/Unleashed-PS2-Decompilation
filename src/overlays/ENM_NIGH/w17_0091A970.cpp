/* w17: ENM_NIGH 0x0091A970, 176 bytes. Reset: free the owned buffers at +0x10, +0x18..+0x24 and +0x38 (clearing their pointers), clear the paired words at +0x14, +0x28..+0x34 and +0x3C, then zero the 0x80-byte block at +0x40; roles TENTATIVE. */
#include "common.h"
extern "C" void func_000D6700(void* p);
extern "C" void func_0067ECC8(void* d, s32 v, s32 n);
extern "C" void func_0091A970(u8* self) {
    *(s32*)(self + 0xC) = 0;
    if (*(void**)(self + 0x10)) {
        func_000D6700(*(void**)(self + 0x10));
        *(void**)(self + 0x10) = 0;
    }
    *(s32*)(self + 0x14) = 0;
    for (s32 i = 0; i < 4; i++) {
        if (*(void**)(self + 0x18 + i * 4)) {
            func_000D6700(*(void**)(self + 0x18 + i * 4));
            *(void**)(self + 0x18 + i * 4) = 0;
        }
        *(s32*)(self + 0x28 + i * 4) = 0;
    }
    if (*(void**)(self + 0x38)) {
        func_000D6700(*(void**)(self + 0x38));
        *(void**)(self + 0x38) = 0;
    }
    *(s32*)(self + 0x3C) = 0;
    func_0067ECC8(self + 0x40, 0, 0x80);
}
