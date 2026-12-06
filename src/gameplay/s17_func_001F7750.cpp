#include "common.h"
struct E { char p0[0x50]; int id; char pad[0xA0 - 0x54]; };
struct S { E e[9]; int f; };
extern "C" void func_001F6C50();
extern "C" void func_001F6CA0();
extern "C" void __construct_array(void*, void*, void*, int, int);
extern "C" S* func_001F7750(S* s) {
    __construct_array(s, (void*)func_001F6C50, (void*)func_001F6CA0, 0xA0, 9);
    s->f = 0;
    for (int i = 0; i < 9; i++) s->e[i].id = i;
    return s;
}
