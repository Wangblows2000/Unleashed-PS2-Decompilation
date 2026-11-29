#include "common.h"
struct Heap;
struct Blk {
    Blk* prev; Blk* next; Blk* fprev; Blk* fnext;
    u32 used : 1; u32 size : 31;
    u32 x14; u32 x18; char pad1C[0x3C - 0x1C]; Heap* owner;
};
struct Heap { char pad[0xC]; int count; int pad10; Blk* free; };
extern "C" void* func_000D5BE0(Heap* h, u32 n) {
    u32 sz = (n + 0x7F) & ~0x3F;
    Blk* best = 0;
    Blk* b = h->free;
    u32 i = 0;
    for (; b != 0 && i < 8; i++) {
        u32 s = b->size;
        if (s >= sz) {
            if (best == 0 || s < best->size) {
                best = b;
                if (s == sz) break;
            }
        }
        b = b->fnext;
    }
    if (best == 0) {
        for (; b != 0; b = b->fnext) {
            if (!(b->size < sz)) { best = b; break; }
        }
    }
    if (best == 0) return 0;
    if (best->size <= sz + 0x40) {
        if (h->free == best) h->free = best->fnext;
        if (best->fprev) best->fprev->fnext = best->fnext;
        if (best->fnext) best->fnext->fprev = best->fprev;
    } else {
        Blk* nb = (Blk*)((char*)best + sz);
        nb->owner = h;
        nb->used = 0;
        nb->size = best->size - sz;
        nb->x14 = 0;
        nb->x18 = 0;
        nb->prev = best;
        nb->next = best->next;
        if (best->next) best->next->prev = nb;
        best->next = nb;
        best->size = sz;
        nb->fprev = best->fprev;
        nb->fnext = best->fnext;
        if (h->free == best) h->free = nb;
        if (best->fprev) best->fprev->fnext = nb;
        if (best->fnext) best->fnext->fprev = nb;
    }
    best->used = 1;
    best->fprev = 0;
    best->fnext = 0;
    h->count++;
    return (char*)best + 0x40;
}
