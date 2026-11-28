/* w17: ENM_NIGH 0x0096AA70, 160 bytes. Reset a record at +0x10 of the argument, store an integer taken from one of two table rows selected by a flag, store a helper result; returns 1; roles TENTATIVE. */
#include "common.h"
extern "C" void func_002F3740(u8* p, s32 a);
extern "C" u8* func_002EE740();
extern "C" u8* func_002EE8F0();
extern "C" s32 func_002F37E0(u8* p);
extern "C" s32 func_0096AA70(u8* self, u8* arg) {
    func_002F3740(*(u8**)(arg + 0x10), 0);
    *(s32*)(*(u8**)(arg + 0x10) + 4) = 0;
    if (*(s32*)(self + 0x9E8) == 0) {
        *(s32*)(*(u8**)(arg + 0x10) + 8) = (s32)*(f32*)(func_002EE740() + 0x3C);
    } else {
        *(s32*)(*(u8**)(arg + 0x10) + 8) = (s32)*(f32*)(func_002EE8F0() + 0x3C);
    }
    *(s32*)(*(u8**)(arg + 0x10) + 0xC) = func_002F37E0(self + 0xBC0);
    return 1;
}
