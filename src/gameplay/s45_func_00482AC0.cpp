#include "common.h"
extern "C" void* func_0047D8A0();
extern "C" s32 func_0047DB20(void* p);
extern "C" void* func_000E7FB0();
extern "C" void func_002C2780(void* p, int a);
extern "C" void func_00482AC0() {
    s8 k = func_0047DB20(func_0047D8A0());
    switch (k) {
    case 0:
        func_002C2780(func_000E7FB0(), 1);
        break;
    case 1:
        func_002C2780(func_000E7FB0(), 0);
        break;
    case 2:
        func_002C2780(func_000E7FB0(), 2);
        break;
    }
}
