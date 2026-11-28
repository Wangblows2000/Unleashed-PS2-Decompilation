#include "common.h"
extern "C" s32 func_00681AF0(const char* s);
extern "C" char* func_0028DEF0(s32 n, const void* f, s32 l);
extern "C" void func_0028DF20(void* p);
extern "C" void func_006819D8(char* d, const char* s);
extern "C" char* func_00681700(const char* s, s32 c);
extern "C" u8 D_007CB7F8[];
extern "C" u8 D_007CB808[];
extern "C" void func_002893C0(char* s) {
    char* p = func_0028DEF0(func_00681AF0(s) + 1, D_007CB7F8, 0x2D3);
    if (!p) {
        func_006819D8(s, (const char*)D_007CB808);
    } else {
        func_006819D8(p, s);
        func_006819D8(s, func_00681700(s, '/') + 1);
        func_0028DF20(p);
    }
}
