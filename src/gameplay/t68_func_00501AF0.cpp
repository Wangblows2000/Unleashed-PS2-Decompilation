#include "common.h"
struct Blk { Blk* next; Blk* prev; Blk* m8; Blk* mC; u32 size; };
extern "C" char* func_00501AF0(u32 sz, Blk** head, Blk** tail) {
    for (Blk* b = *head; b; b = b->next) {
        if (b->size == sz || b->size == sz + 0x20) {
            Blk* n = b->next;
            Blk* p = b->prev;
            if (n) n->prev = p;
            else *tail = p;
            if (p) p->next = n;
            else *head = n;
            b->next = 0;
            b->prev = 0;
            return (char*)b + 0x40;
        }
        if (sz < b->size) {
            Blk* n = b->next;
            Blk* p = b->prev;
            Blk* nb = (Blk*)((char*)b + sz);
            nb->next = n;
            nb->prev = p;
            nb->m8 = b->m8;
            nb->mC = b;
            nb->size = b->size - sz;
            b->size = sz;
            if (b->m8) b->m8->mC = nb;
            b->m8 = nb;
            if (n) n->prev = nb;
            else *tail = nb;
            if (p) p->next = nb;
            else *head = nb;
            b->next = 0;
            b->prev = 0;
            return (char*)b + 0x40;
        }
    }
    return 0;
}
