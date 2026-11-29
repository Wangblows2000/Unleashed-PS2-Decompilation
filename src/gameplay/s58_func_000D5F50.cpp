#include "common.h"
struct Blk { u32 a, b, c, d; unsigned f:1; unsigned sz:31; u32 e, g; char pad[0x20]; void* h; };
struct Hd { u32 base; u32 size; u32 rem; u32 c; Blk* first; Blk* last; };
extern "C" void* func_000D64E0(int);
extern "C" void func_000D55A0(u32, u32, void*);
extern "C" void func_000D5F50(Hd* t, u32 base, u32 size) {
    size &= ~0x3F;
    t->base = base;
    t->size = size;
    u32 s = 0;
    if (t == func_000D64E0(10)) s = size / 3;
    s &= ~0x3F;
    func_000D55A0((base + size - s + 0x3F) & ~0x3F, s, (char*)t + 0x18);
    t->rem = (size - s) & ~0x3F;
    if (s) t->rem -= 0x40;
    Blk* b = (Blk*)((base + 0x3F) & ~0x3F);
    b->a = 0; b->b = 0; b->c = 0; b->d = 0;
    b->f = 0;
    b->sz = t->rem;
    b->e = 0; b->g = 0;
    b->h = t;
    t->c = 0;
    t->first = b;
    t->last = b;
}
