#include "common.h"
extern "C" void func_002C5670(void*, int);
struct E { char p[8]; u16 h; char q[0x3C - 10]; };
struct T { char p0[4]; u8 b4; char p1[0x28 - 5]; E e[0x30]; };
extern "C" void func_002C5420(T* t, int flag) {
    int v = flag ? 0 : 100;
    E* p = t->e;
    for (int i = 0; i < 0x30; i++, p++) {
        if (flag) {
            if (p->h) p->h |= 0x4000;
            func_002C5670(p, v);
        } else if (*(volatile u16*)&p->h & 0x4000) {
            if (p->h) p->h ^= 0x4000;
            if (!t->b4 || (p->h & 0x8000)) func_002C5670(p, v);
        }
    }
}
