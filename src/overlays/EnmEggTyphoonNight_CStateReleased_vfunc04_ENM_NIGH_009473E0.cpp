#include "common.h"
extern "C" char* func_00164070(void* a);
extern "C" void func_009431F0(char* p, s32 id, s32 fl, s32 a, s32 b, f32 k);
extern "C" void EnmEggTyphoonNight_CStateReleased_vfunc04_ENM_NIGH(char* self) {
    char* s = func_00164070(self);
    *(s32*)(self + 0x5C) = 0;
    *(s32*)(self + 0x60) = 0;
    *(s32*)(self + 0x68) = 1;
    switch (*(s32*)(s + 0xBE4)) {
    case 0:
        *(s32*)(self + 0x64) = 0;
        break;
    case 10:
        *(s32*)(self + 0x68) = 0;
    case 8:
    case 9:
        *(s32*)(self + 0x64) = 1;
        *(s32*)(s + 0xAD0) = 0;
        *(s32*)(s + 0xC30) = 1;
        break;
    case 6:
    case 4:
        *(s32*)(self + 0x64) = 3;
        *(s32*)(self + 0x68) = 0;
        *(s32*)(s + 0xAD0) = 0;
        func_009431F0(s, 0x16, 0, 1, 0, 1.0f);
        break;
    default:
        *(s32*)(self + 0x64) = 3;
        *(s32*)(self + 0x68) = 0;
        *(s32*)(s + 0xAD0) = 0;
        func_009431F0(s, 5, 0, 1, 0, 1.0f);
        break;
    }
    *(s32*)(s + 0xC34) = 1;
}
