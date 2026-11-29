#include "common.h"
extern "C" void func_006AE3B8(s32);
extern "C" void func_0031CDD0(char* self, s32 v) {
    switch (v) {
    case 1:
        func_006AE3B8(1);
        *(s32*)(self + 0x30) = 1;
        break;
    default:
        func_006AE3B8(0);
        *(s32*)(self + 0x30) = 0;
        break;
    }
}
