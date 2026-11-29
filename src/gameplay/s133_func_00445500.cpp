#include "common.h"
extern "C" char D_007FABE0[];
extern "C" char D_007FABE8[];
extern "C" char D_007FABF0[];
extern "C" char D_007FABF8[];
extern "C" int func_00681890(void* a, void* b);
extern "C" void func_002C5C30(int a, int b, int c, int d);
extern "C" void func_00445500(void* self, void* s) {
    if (!func_00681890(s, D_007FABE0)) {
        func_002C5C30(0x103EA9, 0x10, 1, 0);
        func_002C5C30(0x3A9, 0x10, 1, 0);
    }
    if (!func_00681890(s, D_007FABE8)) func_002C5C30(0x103A9, 0x10, 1, 0);
    if (!func_00681890(s, D_007FABF0)) func_002C5C30(0x203A9, 0x10, 1, 0);
    if (!func_00681890(s, D_007FABF8)) {
        func_002C5C30(0x113EA9, 0x10, 1, 0);
        func_002C5C30(0x303A9, 0x10, 1, 0);
    }
}
