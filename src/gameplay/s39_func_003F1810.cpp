#include "common.h"
struct O { char p0[0x244]; u8 b244; };
extern "C" void func_000D9530(void*);
extern "C" void func_000D9DD0(void*, void*, int, int);
extern "C" void func_000D9CF0(void*, void*, int, int);
extern "C" void func_003F1810(char* s) {
    func_000D9530(s + 0x1E8);
    func_000D9DD0(s + 0xC0, s + 0x1A8, 0x101, 0);
    if (((O*)s)->b244 == 1) {
        func_000D9530(s + 0x200);
        func_000D9CF0(s + 0xC0, s + 0x1C8, 0x101, 0);
    }
}
