/* w17: ENM_NIGH 0x008F2270, 248 bytes. Reset a record at +0x10 of the argument, store an integer taken from one of four table slots selected by two owner flags, store a helper result; returns 1; roles TENTATIVE. */
#include "common.h"
extern "C" void func_002F3740(u8* p, s32 a);
extern "C" u8* func_002EE230();
extern "C" s32 func_002F37E0(u8* p);
extern "C" s32 func_008F2270(u8* self, u8* arg) {
    func_002F3740(*(u8**)(arg + 0x10), 0);
    *(s32*)(*(u8**)(arg + 0x10) + 4) = 0;
    if (*(s32*)(self + 0xB0C) == 1) {
        if (*(s32*)(self + 0xA00) == 0) {
            *(s32*)(*(u8**)(arg + 0x10) + 8) = (s32)*(f32*)(func_002EE230() + 0x2C);
        } else {
            *(s32*)(*(u8**)(arg + 0x10) + 8) = (s32)*(f32*)(func_002EE230() + 0x30);
        }
    } else {
        if (*(s32*)(self + 0xA00) == 0) {
            *(s32*)(*(u8**)(arg + 0x10) + 8) = (s32)*(f32*)(func_002EE230() + 0x34);
        } else {
            *(s32*)(*(u8**)(arg + 0x10) + 8) = (s32)*(f32*)(func_002EE230() + 0x38);
        }
    }
    *(s32*)(*(u8**)(arg + 0x10) + 0xC) = func_002F37E0(self + 0xBB0);
    return 1;
}
