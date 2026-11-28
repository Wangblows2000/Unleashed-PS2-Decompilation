#include "common.h"
extern "C" void func_002826D0(int*, int, int);
extern "C" int func_00281A90(char* self, int idx) {
    char* o = *(char**)(self + 0xC);
    if ((0x1000 << idx) & *(unsigned*)(o + 0x74)) return (*(int**)(o + 0x78))[idx + 0xC];
    if (*(int*)(o + 0x140)) return *(int*)((idx << 2) + (int)o + 0x58);
    int out;
    func_002826D0(&out, *(int*)(self + 0x10), idx + 0xC);
    return out;
}
