#include "common.h"
extern "C" void func_00431640(u8* self);
extern "C" void func_00430F00(u8* self) {
    *(u8*)(self + 0x22C) = 0;
    s32 i = 0;
    *(u8*)(self + 0x22D) = 0;
    *(s32*)(self + 0x230) = 0;
    while (i < 4) {
        if (*(s32*)(self + 0x1BC + (i << 2)) == -1) {
            break;
        }
        i++;
    }
    *(u8*)(self + 0x22E) = (u8)i;
    *(u8*)(self + 0x22F) = 0;
    func_00431640(self);
}
