#include "common.h"
struct E { char p[8]; u16 f8; char pA[0x32]; };
struct T { char p0[2]; u8 f2; char p3; u8 f4; s8 f5; u8 f6; char p7[0xD]; s32 f14; char p18[4]; s32 f1C; s32 f20; char p24[4]; E e[0x30]; };
extern "C" void func_002C6430();
extern "C" void func_002C53B0(T*, s8);
extern "C" void func_002C5670(E*, s8);
extern "C" void func_002C5740(E*);
extern "C" void func_002C5200(T* t) {
    E* e = t->e;
    if (!t->f2) {
        if (t->f4) {
            if (t->f5 > 0) {
                t->f5 -= 15;
                if (t->f5 <= 0) t->f5 = 0;
            }
        } else {
            if (t->f5 < 100) {
                t->f5 += 15;
                if (t->f5 > 100) t->f5 = 100;
            }
        }
    }
    func_002C6430();
    switch (t->f14) {
    case 0:
        t->f20 += t->f1C;
        if (t->f20 > 100) t->f20 = 100;
        func_002C53B0(t, t->f20);
        break;
    case 1:
        t->f20 += t->f1C;
        if (t->f20 < 0) t->f20 = 0;
        func_002C53B0(t, t->f20);
        break;
    }
    bool any = false;
    for (s32 i = 0; i < 0x30; i++, e++) {
        if (!(e->f8 & 0x8000) && !(e->f8 & 0x4000)) func_002C5670(e, t->f5);
        if ((e->f8 & 0x8000) || !t->f2) func_002C5740(e);
        if (e->f8 & 8) any = true;
    }
    t->f6 = any;
}
