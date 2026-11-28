#include "common.h"
struct M { char b[0x40]; };
extern "C" void func_001FA490(M*, void*);
extern "C" void func_001FA090(M*, f32, f32, f32);
extern "C" void func_000D9530(void*);
extern "C" void func_000D9DD0(M*, void*, int, int);
extern "C" void func_00401F00(char* s) {
    M m;
    func_001FA490(&m, s + 0xC0);
    if (*(u8*)(s + 0x220) != 5) {
        f32 x = *(f32*)(s + 0x224);
        func_001FA090(&m, x, x, x);
        func_000D9530(s + 0x1E0);
        func_000D9DD0(&m, s + 0x1C0, 0x101, 0);
    }
}
