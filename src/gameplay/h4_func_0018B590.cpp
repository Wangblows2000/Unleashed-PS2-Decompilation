/*
 * func_0018B590 -- SLUS_218.46, 0x0018B590, 88 bytes. Names are placeholders.
 * Returns 0 when byte self+0x284 is nonzero. Otherwise calls func_000DCC90 on a local buffer
 * seeded from global D_00870B9C, func_0016E760(self, buffer), func_000D2760(buffer, -1), returns 1.
 * TENTATIVE: types; meaning of the buffer and global.
 */
#include "common.h"
extern "C" void* D_00870B9C;
extern "C" void func_000DCC90(u8* buf, void* a);
extern "C" void func_0016E760(u8* self, u8* buf);
extern "C" void func_000D2760(u8* buf, s32 flag);
extern "C" s32 func_0018B590(u8* self) {
    if (*(u8*)(self + 0x284) == 0) {
        u8 buf[0x10];
        func_000DCC90(buf, D_00870B9C);
        func_0016E760(self, buf);
        func_000D2760(buf, -1);
        return 1;
    }
    return 0;
}
