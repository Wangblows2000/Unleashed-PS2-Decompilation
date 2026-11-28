#include "common.h"
extern "C" void func_001FA490(void*, void*);
struct S2995F0 { char p0[0x1B8]; int f1B8; int f1BC; u8 f1C0; char p1[0x6B]; u8 f22C; char p2[0xE3]; char f310[0x40]; int f350; int f354; };
extern "C" void func_00297BE0(S2995F0*, int);
extern "C" u8 D_007C2DE0[];
extern "C" void func_002995F0(S2995F0* p, int a1, u8 a2) {
    int eq = (p->f1BC == a1);
    if (eq) {
        u8 b = a2;
        if (b == 0 && eq) p->f1B8 = 0;
        if (p->f22C != b) {
            if (b == 0) {
                func_001FA490(p->f310, D_007C2DE0);
                p->f350 = 0;
                p->f354 = 0;
            }
            p->f22C = b;
            p->f1C0 = 0;
            func_00297BE0(p, 0);
        }
    }
}
