/*
 * hkBaseObject_Construct10 -- SLUS_218.46, 0x0053C890, 312 bytes.
 * Havok-style deleting destructor: stores vtable D_0085D6C0, returns the chunk at self+0x14 to the
 * thread-memory free list (D_00872F58) or func_00552630, frees the hkArray buffer at self+8 unless its
 * "don't deallocate" bit is set, then restores the base vtables D_0085D6E0, D_0085DB50, D_0084AE90 and,
 * when flags > 0, frees self with func_00552AF0(mem, self, memSize, 0x34).
 * Matches with mwcps2-3.0b38-030307 -O4,p (older Havok build).
 * STRONG HYPOTHESIS for the destructor shape (despite the "Construct" name); type names are placeholders.
 */
#include "common.h"

struct hkThreadMem {
    char pad00[0x20];
    s32 maxFree;      /* 0x20 */
    char pad24[8];
    void* freeList;   /* 0x2C */
    s32 numFree;      /* 0x30 */
};

struct hkArr {
    void* data;       /* 0x00 */
    s32 size;         /* 0x04 */
    s32 capAndFlags;  /* 0x08 */
};

struct Obj_0053C890 {
    void* vt;         /* 0x00 */
    u16 memSize;      /* 0x04 */
    s16 refCount;     /* 0x06 */
    hkArr arr;        /* 0x08 */
    void* chunk;      /* 0x14 */
};

extern "C" hkThreadMem* D_00872F58[];
extern "C" u8 D_0085D6C0[];
extern "C" u8 D_0085D6E0[];
extern "C" u8 D_0085DB50[];
extern "C" u8 D_0084AE90[];
extern "C" void func_00552630(hkThreadMem* m, s32 n, void* p);
extern "C" void func_00552AF0(hkThreadMem* m, void* p, s32 size, s32 cls);

static inline void freeChunk(void* p) {
    if (p) {
        hkThreadMem* m = D_00872F58[0];
        if (m->numFree >= m->maxFree) {
            func_00552630(m, 1, p);
        } else {
            m->numFree++;
            *(void**)p = m->freeList;
            m->freeList = p;
        }
    }
}

static inline void hkDealloc(void* p, s32 size, s32 cls) {
    func_00552AF0(D_00872F58[0], p, size, cls);
}

static inline void arrDtor(hkArr* a) {
    if (a) {
        if ((a->capAndFlags & 0x80000000) == 0) {
            hkDealloc(a->data, (*(volatile s32*)&a->capAndFlags & 0x3FFFFFFF) * 4, 0x16);
        }
    }
}

extern "C" Obj_0053C890* hkBaseObject_Construct10(Obj_0053C890* self, s16 flags) {
    if (self) {
        self->vt = D_0085D6C0;
        if (self->chunk) {
            freeChunk(self->chunk);
        }
        arrDtor(&self->arr);
        if (self) {
            self->vt = D_0085D6E0;
            if (self) {
                self->vt = D_0085DB50;
                if (self) {
                    self->vt = D_0084AE90;
                }
            }
        }
        if (flags > 0) {
            hkDealloc(self, self->memSize, 0x34);
        }
    }
    return self;
}
/* hkBaseObject_Construct10 was func_0053C890 (address 0x0053C890); evidence: analysis/naming/names.csv */
