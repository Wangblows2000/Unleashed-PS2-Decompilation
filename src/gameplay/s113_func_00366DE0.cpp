#include "common.h"
extern "C" int func_00100740(const char*, const char*);
extern "C" char D_007EB7B8[];
extern "C" char D_007EB7C0[];
extern "C" char D_007EB7C8[];
extern "C" char D_007EB7D0[];
extern "C" char D_007EB7D8[];
extern "C" char D_007EB7E0[];
extern "C" char D_007EB7E8[];
extern "C" char D_007EB7F0[];
extern "C" char D_007EB7F8[];
extern "C" char D_007EB800[];
extern "C" char D_007EB810[];
extern "C" void func_00366DE0(int a, const char* name, int* out) {
    if (!func_00100740(name, D_007EB7B8)) { *out = 0; }
    else if (!func_00100740(name, D_007EB7C0)) { *out = 1; }
    else if (!func_00100740(name, D_007EB7C8)) { *out = 2; }
    else if (!func_00100740(name, D_007EB7D0)) { *out = 3; }
    else if (!func_00100740(name, D_007EB7D8)) { *out = 4; }
    else if (!func_00100740(name, D_007EB7E0)) { *out = 5; }
    else if (!func_00100740(name, D_007EB7E8)) { *out = 6; }
    else if (!func_00100740(name, D_007EB7F0)) { *out = 7; }
    else if (!func_00100740(name, D_007EB7F8)) { *out = 8; }
    else if (!func_00100740(name, D_007EB800)) { *out = 9; }
    else if (!func_00100740(name, D_007EB810)) { *out = 10; }
    else { *out = 2; }
}
