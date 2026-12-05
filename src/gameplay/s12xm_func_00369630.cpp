#include "common.h"
extern "C" u16 func_0010CF30(u16 a);
extern "C" void func_0036CA30(void* p, u16 a, s32 b);
extern "C" void func_003696F0(void* p, u16 a);
extern "C" void func_00369630(void* p, u16 a) {
    if (a != 0) {
        a = func_0010CF30(a);
        switch (a) {
        case 0x6C:
            break;
        case 0x6D:
            func_0036CA30(p, 0x6C, 2);
            func_003696F0(p, 0x6C);
            func_0036CA30(p, 0x6D, 2);
            func_003696F0(p, 0x6D);
            break;
        default:
            func_0036CA30(p, a, 2);
            func_003696F0(p, a);
            break;
        }
    }
}
