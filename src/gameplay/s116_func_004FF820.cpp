#include "common.h"
extern "C" {
int func_00672800(int);
void func_00672C90(void*, int, int, int);
void func_00672EF8(void*, int, int, int);
void func_006584E0(int);
void func_00673268(void*, int);
void func_004FF8F0(void*, int, int, int);
struct S116F { char pad[0x30]; u16 p0[4]; u16 u8_; u16 uA; u16 uC; };
void func_004FF820(char* s) {
    char* t = s + 0x30;
    bool b = func_00672800(0) != 0; int v = (u8)(b ^ 1);
    *(int*)(t + 0xE0) = v;
    if (*(u16*)(t + 0xC) <= 0x100) {
        func_00672C90((*(u32*)(s + 0x1500) & 1) ? t + 0x2D0 : t + 0x160, 0x800, 0x800, *(s16*)(t + 0xE0));
        func_00672EF8((*(u32*)(s + 0x1500) & 1) ? t + 0x350 : t + 0x1E0, 0x800, 0x800, *(s16*)(t + 0xE0));
        func_006584E0(0);
        func_00673268(t + 0x100, *(int*)(s + 0x1500));
    } else {
        func_004FF8F0(s, *(u16*)(t + 8), *(int*)(s + 0x1500), 0);
    }
}
}
