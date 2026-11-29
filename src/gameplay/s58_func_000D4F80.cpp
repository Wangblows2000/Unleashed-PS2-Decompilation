#include "common.h"
struct E { int state; int f4; int f8; int fC; void* f10; u8 f14; char p15[0x8B]; int fA0; int fA4; E* fA8; };
struct Pl { char pad[0x20]; E* head; E* tail; E* arr; u32 cap; u32 cnt; };
extern "C" void func_000E4060(int);
extern "C" void func_000D6700(void*);
inline void unlink(Pl* t, E* e) {
    if (t->head == e) {
        if (e) {
            E* n = e->fA8;
            if (n) t->head = n;
            else { t->head = 0; t->tail = 0; }
            t->cnt--;
        }
    } else {
        t->cnt--;
    }
}
extern "C" void func_000D4F80(Pl* t, int idx) {
    E* e = &t->arr[idx];
    if (e) {
        switch (e->state) {
        case 1:
            e->state = 0;
            unlink(t, e);
            break;
        case 4:
            func_000E4060(e->fA4);
            e->fA4 = 0;
            if (e->f14) {
                if (e->f10) {
                    func_000D6700(e->f10);
                    e->f10 = 0;
                }
            }
            e->state = 0;
            unlink(t, e);
            break;
        }
    }
}
