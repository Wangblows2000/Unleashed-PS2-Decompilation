#include "common.h"
extern "C" char D_00803060[];
extern "C" char D_00803098[];
extern "C" void func_00681230(char*, char*, ...);
extern "C" int func_00217440(char*, char*, char*);
extern "C" int func_004B7930(char* self) {
    char buf[0x10];
    for (int i = 0; i < 12; i++) {
        func_00681230(buf, D_00803060, i + 1);
        if (func_00217440(self + 0x1CC, buf, D_00803098)) return 0;
    }
    return 1;
}
