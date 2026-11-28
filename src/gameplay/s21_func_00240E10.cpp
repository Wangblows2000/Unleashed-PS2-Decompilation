#include "common.h"
extern "C" void func_006584E0(s32 a);
extern "C" void func_00240410(s32 a, s32 b, s32 c);
extern "C" void func_000E1260(void* p, s32 i);
struct S240E10 { char pad0[0x10]; char pad1[0x64]; s32 arr[2]; s32 f7c; s32 f80; };
extern "C" void func_00240E10(S240E10* s, s32 a) {
    if (a) {
        s->f80 ^= 1;
        func_006584E0(0);
        func_00240410(s->arr[s->f80], a, s->f7c);
        func_000E1260((char*)s + 0x10, s->f80);
    }
}
