#include "common.h"
struct S { char p[0x1C]; int st; char q[0x5B0-0x20]; char o[0x7EC-0x5B0]; int f7ec; };
extern "C" {
void func_000E8C10(S*); void func_000E8DB0(S*); void func_000E9260(S*); void func_000EB480(S*);
void func_000EBA90(S*); void func_000EB8A0(S*); void func_000EBDA0(S*); void func_000EBE40(S*);
void func_000ED450(S*); void func_000EE6E0(S*); void func_000EEE70(S*); void func_000EF690(S*);
void func_00115950(void*, int);
int func_000E8AC0(S* s) {
    int r = 0; int f = 0;
    switch (s->st) {
    case 0: func_000E8C10(s); break;
    case 1: func_000E8DB0(s); break;
    case 2: func_000E9260(s); break;
    case 3: func_000EB480(s); break;
    case 5: func_000EBA90(s); break;
    case 4: func_000EB8A0(s); break;
    case 6: func_000EBDA0(s); break;
    case 7: func_000EBE40(s); break;
    case 8: func_000ED450(s); f = 2; break;
    case 9: func_000EE6E0(s); f = 4; break;
    case 10: func_000EEE70(s); f = 4; break;
    case 11: func_000EF690(s); r = 2; break;
    }
    if (f) {
        int b = (f & 2) != 0;
        if (b) b = s->f7ec != 0;
        func_00115950(s->o, b);
    }
    return r;
}
}
