// Family template: MSL-like basic_streambuf<char>::xsputn(s, n) (TENTATIVE identification): copy
// min(n, epptr - pptr) characters with memcpy-like func_0067EB10 and advance pptr, then write the rest one by
// one through an inline sputc() (pptr < epptr ? *p = c with p = pptr++, returning (unsigned char)*p : overflow(c), vtable slot 11) until
// EOF (-1); returns the count. Same class layout as w16_msl_streambuf_xsgetn. streamsize is 64-bit (`long`). Layout: vptr 0, eback 4, gptr 8, egptr 0xC, pbase 0x10, pptr 0x14,
// epptr 0x18 (virtual functions in a data-less base so the vptr is at 0). The function is a member of a class whose name is unknown; it is written as a free function.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W16_SBUF_P
#define DEF_W16_SBUF_P
extern "C" void* func_0067EB10(void* d, const void* s, u32 n);
struct W16SbufV {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual int uflow();
    virtual void v9();
    virtual void v10();
    virtual int overflow(int c);
};
struct W16Sbuf : W16SbufV {
    char* eback_;
    char* gptr_;
    char* egptr_;
    char* pbase_;
    char* pptr_;
    char* epptr_;
    int sputc(char c) {
        if (pptr_ < epptr_) {
            char* p = pptr_++;
            *p = c;
            return (unsigned char)*p;
        }
        return overflow((unsigned char)c);
    }
};
template <class T> inline const T& w16_min2(const T& a, const T& b) { return b < a ? b : a; }
#endif
extern "C" long func_@SELF@(W16Sbuf* self, const char* s, long n) {
    long avail = self->epptr_ - self->pptr_;
    long nput = w16_min2(n, avail);
    if (nput > 0) {
        func_0067EB10(self->pptr_, s, nput);
        s += nput;
        self->pptr_ += nput;
        n -= nput;
    }
    while (n > 0) {
        if (self->sputc(*s++) == -1) break;
        ++nput;
        --n;
    }
    return nput;
}
