// Family template: MSL-like stringbuf helper (TENTATIVE): if the put area is active (pptr set and != pbase)
// call the virtual seekpos(pos_type(0), out = 0x10) (vtable slot 3, pos_type {64-bit offset; state word}
// returned through a hidden pointer, passed by address); then the same for the get area (gptr != eback,
// in = 8). Layout: vptr 0 (data-less polymorphic base), eback 4, gptr 8, egptr 0xC, pbase 0x10, pptr 0x14.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W16_FPOS
#define DEF_W16_FPOS
struct W16Fpos {
    long off;
    u32 st;
    W16Fpos(long o) : off(o), st(0) {}
};
struct W16SbufPV {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual W16Fpos seekpos(W16Fpos p, int which);
};
struct W16SbufP : W16SbufPV {
    char* eback_;
    char* gptr_;
    char* egptr_;
    char* pbase_;
    char* pptr_;
};
#endif
extern "C" void func_@SELF@(W16SbufP* self) {
    char* p = self->pptr_;
    char* b = self->pbase_;
    if (p && p != b) self->seekpos(W16Fpos(0), 0x10);
    char* g = self->gptr_;
    char* e = self->eback_;
    if (g && g != e) self->seekpos(W16Fpos(0), 8);
}
