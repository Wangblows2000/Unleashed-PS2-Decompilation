// Family template: MW C++ non-virtual destructor of CD_@SELF@, a Havok-style array {data +0, size +4,
// capacity-and-flags +8} of 16-byte elements: unless the don't-deallocate flag (bit 31) is set, free the buffer
// through func_@A1@(D_@A0@, data, (capacity & 0x3FFFFFFF) * 16, @N0@). Class operator delete (inline): if the
// pointer is set, push it on the allocator's free list (count +0x38 < limit +0x20; head +0x34) or else free it with
// func_@A2@(allocator, 2, p). Interpretation TENTATIVE. Class and field names are placeholders.
// SYMBOL: __dt__11CD_@SELF@Fv
#include "common.h"
#ifndef DEF_W14_HKALLOC
#define DEF_W14_HKALLOC
struct W14HkAlloc {
    u8 unk0[0x20];
    s32 limit;
    u8 unk24[0x10];
    void* head;
    s32 count;
};
#endif
extern W14HkAlloc* D_@A0@;
extern "C" void func_@A1@(void* mem, void* p, s32 size, s32 cls);
extern "C" void func_@A2@(void* mem, s32 kind, void* p);
struct W14Elem16_@SELF@ {
    u8 unk[16];
};
static inline void W14DeallocChunk_@SELF@(W14Elem16_@SELF@* p, s32 n, s32 cls) {
    func_@A1@(D_@A0@, p, n * (s32)sizeof(W14Elem16_@SELF@), cls);
}
struct CD_@SELF@ {
    W14Elem16_@SELF@* data;
    s32 size;
    u32 capFlags;
    s32 getCapacity() const { return capFlags & 0x3FFFFFFF; }
    ~CD_@SELF@();
    static void operator delete(void* p) {
        if (p) {
            W14HkAlloc* m = D_@A0@;
            if (m->count >= m->limit) {
                func_@A2@(m, 2, p);
            } else {
                m->count++;
                *(void**)p = m->head;
                m->head = p;
            }
        }
    }
};
CD_@SELF@::~CD_@SELF@() {
    if ((capFlags & 0x80000000) == 0) {
        W14DeallocChunk_@SELF@(data, getCapacity(), @N0@);
    }
}
