// Family template: MW C++ non-virtual destructor of CD_@SELF@ : UnkB (at +0, inline destructor calling
// func_@A3@(this)). Class operator delete (inline): if the pointer is set, push it on the allocator's free list @N0@
// (D_@A0@; head +@N1@, count +@N2@, limit +0x20) or else free it with func_@A2@(allocator, @N0@, p).
// Interpretation TENTATIVE. Class names are placeholders.
// SYMBOL: __dt__11CD_@SELF@Fv
#include "common.h"
extern "C" void func_@A3@(void* self);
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
struct UnkB_@SELF@ {
    u32 unk0;
    ~UnkB_@SELF@() { func_@A3@(this); }
};
struct CD_@SELF@ : UnkB_@SELF@ {
    ~CD_@SELF@();
    W14_FL_OPDEL_@SELF@
};
CD_@SELF@::~CD_@SELF@() {}
