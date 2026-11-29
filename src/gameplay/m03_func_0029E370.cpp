#include "common.h"
struct H29b { u32 magic; s32 n4; s32 count; s32 dataOfs; s32 n10; s32 relOfs; };
struct R29b { s32 n0; s32 n4; s32 count; u32 done; u32 ofs[1]; };
struct C29b { u32 id; s32 size; s32 ofs; };
extern "C" void func_0029E370(void** out, H29b* h) {
    if (out == 0) return;
    *out = 0;
    if (h->magic != 0x4649534E) return;
    R29b* r = (R29b*)((char*)h + h->relOfs);
    s32 count = h->count;
    char* base = (char*)h + h->dataOfs;
    C29b* c = (C29b*)base;
    if (r->done != 0x23456789) {
        s32 n = r->count;
        s32 i;
        u32* p = r->ofs;
        for (i = 0; i < n; i++) {
            u32* q = (u32*)(base + (*p++ & ~3));
            *q += (u32)base;
        }
        r->done = 0x23456789;
    }
    for (s32 i = 0; i < count; i++) {
        if (c->id == 0x4F4D534E || c->id == 0x434D534E) {
            if (out) *out = base + c->ofs;
            return;
        }
        if (c->id == 0x444E454E) return;
        c = (C29b*)(c->size + (u32)c + 8);
    }
}
