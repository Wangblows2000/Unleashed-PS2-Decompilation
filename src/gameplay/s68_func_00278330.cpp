#include "common.h"
extern "C" void* func_000D6BD0(int);
extern "C" int func_0010BB70(int);
extern "C" void* EnmSearchEye_Construct(void*, int, int, int);
extern "C" void func_00278260(void*, void*);
extern "C" void func_00278230(void*, void*);
extern "C" void func_00277770(void*, int);
extern "C" void func_002AE970(int, f32, f32);
extern "C" void func_00278330(char* self, char* b, int c, int d, f32 x, f32 y) {
    void* p = func_000D6BD0(0x120);
    if (p) p = EnmSearchEye_Construct(p, func_0010BB70((int)b + 0x20), c, d);
    char loc[8];
    func_00278260(loc, p);
    func_00278230(loc, self + 0xD8);
    func_00277770(loc, -1);
    func_002AE970(*(int*)(self + 0xD8), x, y);
}
