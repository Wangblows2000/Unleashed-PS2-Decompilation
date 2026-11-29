#include "common.h"
extern "C" char D_0087C3E0[];
extern "C" char D_007A6E18[];
extern "C" char D_007A6E20[];
extern "C" char* func_006819D8(char* d, const char* s);
extern "C" u32 func_00681AF0(const char* s);
extern "C" s32 func_00681DD8(const char* a, const char* b, u32 n);
extern "C" s32 func_00681230(char* d, const char* fmt, ...);
extern "C" char* func_00681700(const char* s, s32 c);
extern "C" char* func_000E3B60(char* self, char* path) {
    char* base = self + 0x4C;
    if (base == D_007A6E18) {
        func_006819D8(D_0087C3E0, path);
        return D_0087C3E0;
    }
    if (!func_00681DD8(path, base, func_00681AF0(base))) {
        func_006819D8(D_0087C3E0, path);
        return D_0087C3E0;
    }
    if (path[0] == '.' && path[1] == '/' && func_00681AF0(path) > 2) path += 2;
    if (func_00681AF0(base) + func_00681AF0(path) + 1 < 0x100) {
        func_00681230(D_0087C3E0, D_007A6E20, base, path);
    }
    char* p = D_0087C3E0;
    while (p != 0 && *(p + 1) != '\0') {
        while ((p = func_00681700(D_0087C3E0, '\\')) != 0) *p = '/';
    }
    return D_0087C3E0;
}
