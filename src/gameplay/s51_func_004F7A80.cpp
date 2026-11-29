#include "common.h"
extern "C" int func_004F8D90(void*, void*);
extern "C" int* func_004FA360(int);
extern "C" int func_004F7270(int);
extern "C" void func_004F88E0(void*);
struct S { int a; char p[4]; int st; char q[0xC]; char r[0x6FC]; int f714; u16 f718; char t[0x26]; int f740; };
extern "C" void func_004F7A80(S* s) {
    switch (s->st) {
    case 0:
        s->f740 = 1;
        if (func_004F8D90(s, (char*)s + 0x14)) s->st = 1;
        break;
    case 1:
        if (s->f718 & 0x40) {
            s->f714 = func_004F7270(*func_004FA360(s->a));
        } else {
            s->f714 = 0;
        }
    case 2:
        s->f740 = 0;
        func_004F88E0(s);
        break;
    }
}
