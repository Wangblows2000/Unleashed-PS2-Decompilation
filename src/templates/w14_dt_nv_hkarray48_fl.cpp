// Family template: MW C++ non-virtual destructor of CD_@SELF@, a Havok-style array {data +0, size +4,
// capacity-and-flags +8} of 48-byte elements: unless the don't-deallocate flag (bit 31) is set, free the buffer
// through func_@A1@(D_@A0@, data, capacity * 48, 0x16) (inline helpers). Class operator delete (inline): if the
// pointer is set, push it on the allocator's free list @N0@ (head +@N1@, count +@N2@, limit +0x20) or else free it
// with func_@A2@(allocator, @N0@, p). Interpretation TENTATIVE. Class and field names are placeholders.
// SYMBOL: __dt__11CD_@SELF@Fv
#include "common.h"
extern "C" void func_@A1@(void* mem, void* p, s32 size, s32 cls);
#ifndef DEF_W14_HKALLOC2
#define DEF_W14_HKALLOC2
struct W14HkAlloc2 {
    u8 unk0[0x20];
    s32 limit;
};
#endif
struct W14FreeList_@SELF@ {
    u8 unk0[@N1@];
    void* head;
#if @N2@ - @N1@ - 4 > 0
    u8 unk1[@N2@ - @N1@ - 4];
#endif
    s32 count;
};
extern W14HkAlloc2* D_@A0@;
extern "C" void func_@A2@(void* mem, s32 kind, void* p);
#define W14_FL_OPDEL_@SELF@ \
    static void operator delete(void* p) { \
        if (p) { \
            W14HkAlloc2* m = D_@A0@; \
            W14FreeList_@SELF@* f = (W14FreeList_@SELF@*)m; \
            if (f->count >= m->limit) { \
                func_@A2@(m, @N0@, p); \
            } else { \
                f->count++; \
                *(void**)p = f->head; \
                f->head = p; \
            } \
        } \
    }
struct W14Elem_@SELF@ {
    u8 unk[48];
};
static inline void W14DeallocChunk_@SELF@(W14Elem_@SELF@* p, s32 n, s32 cls) {
    func_@A1@(D_@A0@, p, n * (s32)sizeof(W14Elem_@SELF@), cls);
}
struct CD_@SELF@ {
    W14Elem_@SELF@* data;
    s32 size;
    u32 capFlags;
    s32 getCapacity() const { return capFlags & 0x3FFFFFFF; }
    ~CD_@SELF@();
    W14_FL_OPDEL_@SELF@
};
CD_@SELF@::~CD_@SELF@() {
    if ((capFlags & 0x80000000) == 0) {
        W14DeallocChunk_@SELF@(data, getCapacity(), 0x16);
    }
}
