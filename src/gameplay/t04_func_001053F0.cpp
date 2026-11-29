#include "common.h"
struct Nd { char pad[0x13C]; Nd* next; Nd* prev; s32 pri; };
struct Mgr { char pad[0x14]; Nd* head; Nd** buckets; };
extern "C" void func_001053F0(Mgr* m, Nd* n) {
    s32 pri = n->pri;
    Nd** b = m->buckets;
    Nd* prev = 0;
    if (b[pri]) {
        prev = b[pri];
    } else {
        for (pri--; pri >= 0; pri--) {
            if (b[pri]) {
                prev = b[pri];
                break;
            }
        }
    }
    if (prev) {
        n->next = prev->next;
        n->prev = prev;
        if (n->next) n->next->prev = n;
        n->prev->next = n;
    } else {
        n->next = m->head;
        n->prev = 0;
        if (n->next) n->next->prev = n;
        m->head = n;
    }
    m->buckets[n->pri] = n;
}
