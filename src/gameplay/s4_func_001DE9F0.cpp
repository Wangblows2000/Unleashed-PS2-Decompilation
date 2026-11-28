#include "common.h"
extern "C" char D_0084A2C0[];
struct O { f32 f; char pad[0xC]; int a; char pad2[0xC]; char sub[0x10]; void* vp; int b; int c; };
extern "C" void func_001F9760(void*, void*);
struct S { char pad[0x10]; int a; char pad2[0xC]; char sub[0x10]; int b; int c; };
extern "C" void func_001DE9F0(char* d, char* s, f32 f) {
    *(f32*)d = f;
    char* o = d + 0x10;
    *(int*)o = *(int*)s;
    *(void**)(d + 0x2C) = D_0084A2C0;
    func_001F9760(o + 0x10, s + 0x10);
    *(int*)(o + 0x20) = *(int*)(s + 0x20);
    *(int*)(o + 0x24) = *(int*)(s + 0x24);
}
