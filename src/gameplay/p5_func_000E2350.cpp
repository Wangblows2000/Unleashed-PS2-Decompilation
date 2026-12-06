/*
 * func_000E2350 -- SLUS_218.46, 0x000E2350, 16 bytes: forwards to func_000E2360 with the address of the
 * 16-byte slot a1 in the table at self+0x104.
 * func_000E2360 -- SLUS_218.46, 0x000E2360, 312 bytes (directly follows; the inventory row of 328 bytes
 * spans both). Calls func_000E24A0 with the incoming arguments, stores a header (flag, source pointer,
 * count), allocates count*28 bytes with Heap_Alloc, copies the source records into it with func_0067EB10
 * and converts the id fields of each record with func_000E1630 (minus one), padding unused slots with 0xFF.
 * TENTATIVE: record layout and types; names are placeholders.
 */
#include "common.h"

struct Rec_000E2360 {
    s32 id;          /* 0x00 */
    char pad04[4];
    u8 count;        /* 0x08 */
    char pad09[3];
    s32 sub[3];      /* 0x0C */
    u8 idx;          /* 0x18 */
    u8 subIdx[3];    /* 0x19 */
};

struct Hdr_000E2360 {
    u8 flag;               /* 0x00 */
    char pad01[3];
    void* src;             /* 0x04 */
    Rec_000E2360* recs;    /* 0x08 */
    s32 n;                 /* 0x0C */
};

extern "C" void func_000E24A0(void* self, Hdr_000E2360* h, void* src, s32 n);
extern "C" void* Heap_Alloc(u32 size, s32 a, s32 b, s32 c);
extern "C" void* func_0067EB10(void* dst, const void* src, u32 n);
extern "C" s32 func_000E1630(s32 id);

extern "C" s32 func_000E2360(void* self, Hdr_000E2360* h, void* src, s32 n);

extern "C" s32 func_000E2350(void* self, s32 slot, void* src, s32 n) {
    return func_000E2360(self, (Hdr_000E2360*)((char*)self + slot * 16 + 0x104), src, n);
}

extern "C" s32 func_000E2360(void* self, Hdr_000E2360* h, void* src, s32 n) {
    s32 i;
    s32 j;
    u32 size;
    func_000E24A0(self, h, src, n);
    h->flag = 1;
    h->n = n;
    h->src = src;
    size = n * sizeof(Rec_000E2360);
    h->recs = (Rec_000E2360*)Heap_Alloc(size, 0, 0, 0);
    func_0067EB10(h->recs, h->src, size);
    for (i = 0; i < h->n; i++) {
        h->recs[i].idx = func_000E1630(h->recs[i].id) - 1;
        for (j = 0; j < h->recs[i].count; j++) {
            h->recs[i].subIdx[j] = func_000E1630(h->recs[i].sub[j]) - 1;
        }
        for (; j < 3; j++) {
            h->recs[i].subIdx[j] = 0xFF;
        }
    }
    return 1;
}
