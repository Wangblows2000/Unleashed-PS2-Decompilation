#include "common.h"
struct N { char pad[8]; N* prev; N* next; N* parent; N* child; };
extern "C" void func_000E4B00(N* n, N* np) {
    N* p = n->parent;
    if (p) {
        N* prev = n->prev;
        N** pc;
        if (prev == n) {
            p->child = 0;
        } else if (*(pc = &p->child) == n) {
            *pc = n->next;
            n->prev->next = 0;
            if (n->next) n->next->prev = n->prev;
        } else {
            prev->next = n->next;
            if (n->next) n->next->prev = n->prev;
            else n->parent->child->prev = n->prev;
        }
    }
    n->parent = np;
    if (np == 0) {
        n->prev = n;
        n->next = 0;
    } else {
        N* c = np->child;
        if (c != 0) {
            n->prev = c->prev;
            n->next = 0;
            c->prev->next = n;
            c->prev = n;
        } else {
            n->prev = n;
            np->child = n;
            n->next = 0;
        }
    }
}
