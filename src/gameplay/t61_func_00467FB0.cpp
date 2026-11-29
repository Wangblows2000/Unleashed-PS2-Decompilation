#include "common.h"
extern "C" char D_007FCA00[];
extern "C" char D_007FCA30[];
extern "C" char D_007FCAD0[];
extern "C" char D_007FCAE8[];
extern "C" void* func_00420340();
extern "C" u8 func_00420500(void* p);
extern "C" int func_00681230(char* buf, const char* fmt, ...);
extern "C" void func_00218D20(void* a, const char* b, const char* c, char* d);
extern "C" void func_00467FB0(char* self) {
    const char* tab[2] = {D_007FCA00, D_007FCA30};
    char buf[40];
    for (u32 i = 0; i < 2; i++) {
        func_00681230(buf, D_007FCAD0, func_00420500(func_00420340()));
        func_00218D20(self + 0x430, tab[i], D_007FCAE8, buf);
    }
}
