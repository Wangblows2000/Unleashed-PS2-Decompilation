#include "common.h"
extern "C" int func_000F6A30(int, int, void*, int, f32);
extern "C" void func_00299D20(char* p) {
    *(int*)(p + 0x30) = 1;
    *(int*)(p + 0x34) = 0;
    *(int*)(p + 0x38) = -1;
    int r = func_000F6A30(*(int*)(p + 0x20), 0, p + 0x460, 0, 0.0f);
    *(int*)(p + 0x4B0) = r;
    *(int*)(p + 0x4B0) = (r + 1) % 16;
}
