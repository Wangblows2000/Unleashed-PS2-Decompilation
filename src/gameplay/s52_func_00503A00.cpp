#include "common.h"
extern "C" void func_00503F90(void* p);
extern "C" void func_00503D20(void* p);
extern "C" void func_00503AA0(void* p);
extern "C" void func_00503A00(char* t) {
    u8 k = (u8)(((u8)t[0x241]) >> 4);
    switch (k) {
    case 7:
        func_00503F90(t);
    case 5:
        func_00503D20(t);
    case 2:
    case 4:
    case 6:
    default:
        func_00503AA0(t);
    }
    *(s32*)(t + 4) = 0x10;
}
