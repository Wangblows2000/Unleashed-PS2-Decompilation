#include "common.h"
struct Nd { u32 a; u32 b; u32 c; Nd* next; };
struct Pool { u32 n; u32 used; Nd* cur; Nd* head; Nd** slots; };
extern "C" void* func_0013EAD0(u32 sz);
extern "C" void func_0014A8D0(Pool* p, u32 n) {
    Nd** slots = (Nd**)func_0013EAD0(n * 4 + n * 16);
    Nd* nd = (Nd*)((char*)slots + n * 4);
    Nd* first = nd;
    u32 i = 0;
    for (; i < n - 1;) {
        slots[i] = 0;
        nd->c = 0;
        if (nd) {
            nd->a = 0x1000001;
            nd->b = 0;
        }
        Nd* nx = nd + 1;
        i++;
        nd->next = nx;
        nd = nx;
    }
    slots[i] = 0;
    nd->c = 0;
    if (nd) {
        nd->a = 0x1000001;
        nd->b = 0;
    }
    nd->next = 0;
    p->head = first;
    p->cur = first;
    p->slots = slots;
    p->used = 0;
    p->n = n;
}
