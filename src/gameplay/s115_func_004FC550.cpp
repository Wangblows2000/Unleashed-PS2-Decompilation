#include "common.h"
extern "C" void* func_004F73E0();
extern "C" s32 func_004FD360(void*, s32);
extern "C" void func_006FF040(s32);
extern "C" void func_004FDC90(void*, s32, s32);
extern "C" void func_004FDCE0(void*);
extern "C" s32 func_004FC550(void* s) {
    if (!func_004F73E0()) return -100;
    func_006FF040(func_004FD360(s, -1));
    func_004FDC90(s, 6, 1);
    func_004FDC90(s, 0, 1);
    func_004FDC90(s, 1, 1);
    func_004FDC90(s, 2, 1);
    func_004FDC90(s, 3, 1);
    func_004FDC90(s, 4, 1);
    func_004FDC90(s, 5, 1);
    func_004FDCE0(s);
    return 0;
}
