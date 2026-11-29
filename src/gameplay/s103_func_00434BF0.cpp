#include "common.h"
extern "C" f32 D_008702E8;
extern "C" int func_000D9530(char*);
extern "C" void func_001FA490(void*, char*);
extern "C" void func_001FA090(void*, f32, f32, f32);
extern "C" void func_000D9CF0(void*, char*, int, int);
struct V { char b[0x40]; };
extern "C" void func_00434BF0(char* self) {
    int n = **(int**)(self + 0x260);
    func_000D9530(self + 0x248);
    int i = 0;
    V v;
    goto test;
body:
    {
        int s;
        if (i == n - 1) s = 4; else s = i & 3;
        int off = i * 0x70;
        func_001FA490(&v, *(char**)(*(char**)(self + 0x260) + 0x80) + off + 0x20);
        func_001FA090(&v, D_008702E8, *(f32*)(*(char**)(*(char**)(self + 0x260) + 0x80) + off + 0x60), D_008702E8);
        func_000D9CF0(&v, self + (s << 5) + 0x1A8, 0x80000000, 0);
        i++;
    }
test:
    if (i < n) goto body;
}
