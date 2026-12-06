#include "common.h"
struct Blk {
    Blk* next;
    Blk* prev;
    s32 used;
    void* addr;
    u32 size;
};
extern "C" Blk* D_0089F100[];
extern "C" u32 D_0089F108[];
extern "C" Blk D_0089F120;
extern "C" Blk* D_00873EF4;
extern "C" Blk* D_00873EF0;
static inline void release(Blk* b) {
    b->next = D_00873EF4;
    b->used = 0;
    b->prev = 0;
    b->addr = 0;
    b->size = 0;
    D_00873EF4 = b;
}
extern "C" void func_00535C90(void* p) {
    Blk* b = D_0089F100[0];
    Blk* q; while ((q = b->next) != 0 && b->addr != p) b = q;
    if (b->addr != p) return;
    b->used = 0;
    Blk* pr = b->prev;
    if (pr && !pr->used) {
        Blk* t = b;
        b = pr;
        pr->size += pr->next->size;
        pr->next = pr->next->next;
        pr->next->prev = pr;
        release(t);
    }
    Blk* n = b->next;
    if (n != &D_0089F120 && !n->used) {
        b->size += n->size;
        b->next = b->next->next;
        b->next->prev = b;
        release(n);
    }
    if (D_0089F108[0] <= b->size) {
        D_00873EF0 = b;
        D_0089F108[0] = b->size;
    }
}
