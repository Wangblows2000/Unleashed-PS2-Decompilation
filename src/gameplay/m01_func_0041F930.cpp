#include "common.h"
extern "C" s32 func_001F8160(char* p);
extern "C" f32 func_001F7DE0();
extern "C" void func_0041B7E0(char* s);
extern "C" void func_0041F930(char* s) {
    char* p = *(char**)(s + 0x1A4);
    if (!p || func_001F8160(p + 0xBB8)) return;
    *(f32*)(s + 0x214) = *(f32*)(s + 0x210);
    *(f32*)(s + 0x210) = func_001F7DE0();
    func_0041B7E0(s);
}
