#include "common.h"
struct N { char p0[0xC]; N* prev; N* next; int x; };
struct L { char p0[0x1C]; N* head; N* tail; };
extern "C" void func_000D2DB0(L* l, N* n) {
    if (l->head == n) {
        if (l->tail == n) {
            l->tail = 0;
            l->head = 0;
        } else {
            N* h = n->next;
            l->head = h;
            h->prev = 0;
        }
    } else {
        N* q = n->next;
        N* p = n->prev;
        if (n == l->tail) {
            l->tail = p;
        } else {
            q->prev = p;
        }
        p->next = q;
    }
    n->next = 0;
    n->prev = 0;
    n->x = 0;
}
