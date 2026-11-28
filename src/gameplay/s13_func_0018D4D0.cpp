#include "common.h"
extern "C" int D_00870BC0;
extern "C" void func_000DCC90(void*, int);
extern "C" void func_0016E760(void*, void*);
extern "C" void func_000D2760(void*, int);
extern "C" void func_00178790(int, int, int);
extern "C" void func_00178820(int, int);
extern "C" void func_0018D4D0(char* self, int a, int b, int c) {
    *(int*)(self + 0x688) = b;
    char buf[16];
    func_000DCC90(buf, D_00870BC0);
    func_0016E760(self, buf);
    func_000D2760(buf, -1);
    if (c) func_00178790(*(int*)(self + 0x37C), 0x1F, 1);
    else func_00178820(*(int*)(self + 0x37C), 0x1F);
}
