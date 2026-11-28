#include "common.h"
extern "C" void func_002C5170(void*);
extern "C" void func_002C53B0(void*, int);
extern "C" void func_00697670(int);
extern "C" int func_006971E8(int, int, int, int);
extern "C" bool func_002C4C60(void* self, int a, int p) {
    func_002C5170(self);
    func_002C53B0(self, 0x64);
    int r = -1;
    if (p) {
        func_00697670(a);
        r = func_006971E8(a, p, 0, 0x30000);
    }
    return r >= 0;
}
