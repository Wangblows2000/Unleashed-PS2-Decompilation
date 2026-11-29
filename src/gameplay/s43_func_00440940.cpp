#include "common.h"
struct A { char pad[0x10]; unsigned sz; int pad14; int** p18; int** p1C; };
extern "C" void func_00399FB0(void*);
extern "C" int func_0039A170(void*);
extern "C" void func_00440940(A* t, int i, char* o) {
    int j = i << 2;
    char* m = o + 0x1C;
    *(char**)((char*)t->p1C + j) = o;
    if (*(char**)(o + 0x68) != m) func_00399FB0(m);
    *(char**)((char*)t->p18 + j) = m;
    unsigned n = (func_0039A170(o + 0x1C) + 0xF) & ~0xFu;
    if (t->sz < n) t->sz = n;
}
