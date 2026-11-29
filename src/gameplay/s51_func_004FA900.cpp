#include "common.h"
extern "C" void func_004FAE10(void*);
extern "C" void func_004FB060(void*);
extern "C" void func_004FB4E0(void*);
extern "C" void func_004FB640(void*);
extern "C" void func_004FB940(void*);
extern "C" void func_004FBC40(void*);
struct S { int a; u32 k; };
extern "C" void func_004FA900(S* s) {
    switch (s->k) {
    case 0: func_004FAE10(s); break;
    case 1: func_004FB060(s); break;
    case 2: func_004FB4E0(s); break;
    case 3: func_004FB640(s); break;
    case 4: func_004FB940(s); break;
    case 5: func_004FBC40(s); break;
    }
}
