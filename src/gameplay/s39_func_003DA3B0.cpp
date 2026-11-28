#include "common.h"
struct O { char p0[0x248]; u8 b248; u8 b249; };
extern "C" void func_000D9530(void*);
extern "C" void func_000D9DD0(void*, void*, int, int);
extern "C" void func_003DA3B0(char* s) {
    func_000D9530(s + 0x208);
    func_000D9DD0(s + 0xC0, s + 0x1D0, 0x101, 0);
    if (((O*)s)->b248 == 1 && ((O*)s)->b249 == 2) {
        func_000D9530(s + 0x1F0);
        func_000D9DD0(s + 0xC0, s + 0x1B0, 0x101, 0);
    }
}
