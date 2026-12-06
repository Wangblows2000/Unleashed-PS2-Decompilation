#include "common.h"
struct H29c { u32 magic; s32 n4; s32 count; s32 dataOfs; s32 n10; s32 relOfs; };
struct R29c { s32 n0; s32 n4; s32 count; u32 done; u32 ofs[1]; };
struct C29c { u32 id; s32 size; s32 ofs; };
extern "C" void func_0029E6D0(void** out, C29c* c) {
    if (out == 0) return;
    *out = 0;
    H29c* h = (H29c*)c;
    if (h->magic != 0x4649534E) return;
    s32 count = h->count;
    char* base = (char*)h + h->dataOfs;
    R29c* r = (R29c*)((char*)h + h->relOfs);
    c = (C29c*)base;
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
        if (c->id == 0x414D534E) {
            if (out) *out = base + c->ofs;
            return;
        }
        if (c->id == 0x444E454E) return;
        s32 x = c->size;
        s32 sz = ((x & 0xFF) << 24) | (((x & 0xFF00) << 8) | (((x & 0xFF000000) >> 24) | ((x & 0xFF0000) >> 8)));
        c = (C29c*)(sz + (u32)c + 8);
    }
}
