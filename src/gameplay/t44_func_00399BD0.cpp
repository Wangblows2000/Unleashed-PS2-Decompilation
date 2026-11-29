#include "common.h"
extern "C" void func_00399CD0(void*, void*);
extern "C" void func_00399CF0(void*, void*);
extern "C" void func_00399D30(void*, void*);
struct S { char pad[8]; char* d; };
extern "C" S* func_00399BD0(S* s, char* d) {
    s->d = 0;
    if (d == 0) return s;
    s->d = d;
    if (*(int*)(d + 0x3C0)) func_00399CD0(s, d);
    func_00399CF0(s, s->d);
    if (*(int*)(s->d + 0x404)) func_00399D30(s, s->d);
    return s;
}
