#include "common.h"
extern "C" u8 D_007C7880[];
extern "C" u8 D_007C7890[];
extern "C" void func_00243490(void* s);
extern "C" void func_00243670(void* s);
extern "C" void func_00243730(void* s, int a);
extern "C" void func_002433E0(void* s, void* a);
extern "C" void func_00243400(void* s, void* a);
extern "C" void func_00520C30(void* s);
extern "C" void func_00106E70(void* s, void* a);
extern "C" void func_00242C80(char* s, void* a, void* b, void* c, u8 d, int e) {
    if (!b) b = D_007C7880;
    if (!c) c = D_007C7890;
    s[0x20] = 0;
    s[0x21] = 8;
    s[0x22] = 0;
    s[0x23] = d;
    *(int*)(s + 0x24) = 0;
    *(int*)(s + 0x28) = e;
    func_00243490(s);
    func_00243670(s);
    func_00243730(s, 1);
    func_002433E0(s, b);
    func_00243400(s, c);
    func_00520C30(s + 0x100);
    if (a) func_00106E70(s + 0xD0, a);
    s[0x184] = 0;
}
