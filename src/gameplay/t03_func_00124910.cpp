#include "common.h"
struct Item { u8 a, b, c; s32 w; Item(const Item& o) : a(o.a), b(o.b), c(o.c), w(o.w) {} };
struct St { char pad[0x64]; Item* data; s32 n; };
extern "C" Item func_00124910(St* s) {
    Item r = s->data[*(volatile s32*)&s->n - 1];
    s->n--;
    return r;
}
