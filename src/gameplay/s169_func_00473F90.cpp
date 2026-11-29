#include "common.h"
extern "C" u8 D_007FDA10[];
extern "C" void func_004E20C0(void*, void*, int*, int, void*);
extern "C" void func_00473F90(void* a, void* b) {
    int t[30] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19,
                  20, 21, 22, 23, 24, 25, 26, 27, 28, 29 };
    func_004E20C0(a, b, t, 30, D_007FDA10);
}
