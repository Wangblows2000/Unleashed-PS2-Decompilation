#include "common.h"
struct Blk64 {
    u32 w[16];
};
struct Elem50 {
    char b[0x50];
};
extern "C" void func_002989F0(char* s) {
    if (*(s32*)(s + 0x2C) == 4) {
        Elem50* t = &((Elem50*)(*(char**)(s + 0x20) + 0x200))[*(s32*)(s + 0x228)];
        char* e = (char*)t - 0x200;
        *(u32*)(e + 0x200) = *(u32*)(s + 0x1D0);
        *(u32*)(e + 0x204) = *(u32*)(s + 0x1D4);
        *(Blk64*)(e + 0x210) = *(Blk64*)(s + 0x1E0);
    }
}
