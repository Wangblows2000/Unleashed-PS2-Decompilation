#include "common.h"
struct Chunk {
    u32 tag;
    u32 size;
    u32 off;
};
struct Reloc {
    u32 x0;
    u32 x4;
    s32 count;
    u32 xC;
    u32 offs[1];
};
struct Hdr {
    u32 magic;
    u32 x4;
    s32 count;
    u32 data;
    u32 x10;
    u32 reloc;
};
extern "C" void func_00108680(void** outA, void** outB, Hdr* h)
{
    if (outA == 0) return;
    if (outA) *outA = 0;
    if (outB) *outB = 0;
    if (h->magic != 0x4649534E) return;
    char* base;
    Chunk* c;
    s32 n;
    s32 i;
    s32 j;
    n = h->count;
    base = (char*)h + h->data;
    Reloc* r = (Reloc*)((char*)h + h->reloc);
    s32 m = r->count;
    u32* q = r->offs;
    c = (Chunk*)base;
    for (j = 0; j < m; j++) {
        u32* p = (u32*)(base + (*q++ & ~3));
        *p = *p + (u32)base;
    }
    for (i = 0; i < n; i++) {
        u32 t = c->tag;
        if (t == 0x4C54534E) {
            if (outB) *outB = base + c->off;
        } else if (t == 0x424F534E) {
            if (outA) *outA = base + c->off;
            return;
        } else if (t == 0x444E454E) {
            return;
        }
        c = (Chunk*)(c->size + (u32)c + 8);
    }
}
