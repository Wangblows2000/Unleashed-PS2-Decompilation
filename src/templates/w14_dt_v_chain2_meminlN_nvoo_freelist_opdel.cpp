// Family template: MW C++ virtual destructor of C_@A3@ (vtable @A3@, vptr +0) : C_@A4@ (polymorphic, @N3@ bytes,
// inline empty destructor), with a member at +@N3@ whose class has an inline empty destructor and the base CD_@A5@
// (non-polymorphic, destructor out of line, flags 0). Class operator delete (inline): if the pointer is set, push it on the allocator's free list @N0@
// (D_@A0@; head +@N1@, count +@N2@, limit +0x20) or else free it with func_@A2@(allocator, @N0@, p).
// Interpretation TENTATIVE. Class names are placeholders.
// SYMBOL: __dt__10C_@A3@Fv
#include "common.h"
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
#ifndef DEF_C_@A4@
#define DEF_C_@A4@
struct C_@A4@ {
    virtual ~C_@A4@() {}
    u8 unk4[@N3@ - 4];
    W14_FL_OPDEL_@SELF@
};
#endif
#ifndef DEF_CD_@A5@
#define DEF_CD_@A5@
struct CD_@A5@ {
    u8 unk0[12];
    ~CD_@A5@();
};
#endif
struct UnkM_@SELF@ : CD_@A5@ {
    ~UnkM_@SELF@() {}
};
struct C_@A3@ : C_@A4@ {
    UnkM_@SELF@ m;
    virtual ~C_@A3@();
};
C_@A3@::~C_@A3@() {}
