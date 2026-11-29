#include "common.h"
struct Hdr29E220 { u32 magic; s32 pad4; s32 count; s32 dataOff; s32 pad10; s32 relocOff; };
struct Rel29E220 { s32 pad0; s32 pad4; s32 n; u32 done; u32 offs[1]; };
struct Chk29E220 { u32 magic; s32 size; s32 off; };
extern "C" void func_0029E220(void** outObj, void** outList, Hdr29E220* h) {
    if (outObj == 0 && outList == 0) return;
    if (outObj) *outObj = 0;
    if (outList) *outList = 0;
    if (h->magic != 0x4649534E) return;
    Rel29E220* rel = (Rel29E220*)((char*)h + h->relocOff);
    s32 count = h->count;
    char* base = (char*)h + h->dataOff;
    Chk29E220* c = (Chk29E220*)base;
    if (rel->done != 0x23456789) {
        s32 n = rel->n;
        s32 i;
        u32* p = rel->offs;
        for (i = 0; i < n; i++) {
            u32* q = (u32*)(base + (*p & ~3));
            p++;
            *q += (u32)base;
        }
        rel->done = 0x23456789;
    }
    for (s32 i = 0; i < count; i++) {
        u32 m = c->magic;
        if (m == 0x4C54534E) {
            if (outList) *outList = base + c->off;
        } else if (m == 0x424F534E) {
            if (outObj) *outObj = base + c->off;
            return;
        } else if (m == 0x444E454E) {
            return;
        }
        c = (Chk29E220*)((char*)&c->off + c->size);
    }
}
