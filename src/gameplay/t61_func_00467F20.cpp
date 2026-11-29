#include "common.h"
extern "C" char D_007FCA00[];
extern "C" char D_007FCA30[];
extern "C" char D_007FCAD0[];
extern "C" char D_007FCAD8[];
extern "C" void* func_00420340();
extern "C" u8 func_004204F0(void* p);
extern "C" int func_00681230(char* buf, const char* fmt, ...);
extern "C" void func_00218D20(void* a, const char* b, const char* c, char* d);
extern "C" void func_00467F20(char* self) {
    const char* tab[2] = {D_007FCA00, D_007FCA30};
    char buf[40];
    for (u32 i = 0; i < 2; i++) {
        func_00681230(buf, D_007FCAD0, func_004204F0(func_00420340()));
        func_00218D20(self + 0x430, tab[i], D_007FCAD8, buf);
    }
}
