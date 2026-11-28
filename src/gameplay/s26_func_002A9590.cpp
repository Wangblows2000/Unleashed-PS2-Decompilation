#include "common.h"
extern "C" void* func_00168CE0();
extern "C" int func_001856C0(void*, int);
extern "C" void func_002A9600(void*);
extern "C" void func_002A9630(void*);
extern "C" void func_002A9590(u8* a0) {
    if (func_001856C0(func_00168CE0(), 0x14)) {
        if (a0[0x14] == 0) {
            func_002A9600(a0);
            a0[0x14] = 1;
        }
    } else {
        if (a0[0x14] != 0) {
            func_002A9630(a0);
            a0[0x14] = 0;
        }
    }
}
