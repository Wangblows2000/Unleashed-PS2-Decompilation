// Family template: MSL-like basic_streambuf<char>::xsgetn(s, n) (TENTATIVE identification): copy
// min(n, egptr - gptr) characters with memcpy-like func_0067EB10 and advance gptr, then read the rest one by
// one through an inline sbumpc() (gptr < egptr ? *gptr++ : uflow(), vtable slot 8) until EOF (-1); returns the
// count. streamsize is 64-bit (`long`). Layout: vptr 0, eback 4, gptr 8, egptr 0xC, pbase 0x10, pptr 0x14,
// epptr 0x18 (virtual functions in a data-less base so the vptr is at 0). The function is a member of a class whose name is unknown; it is written as a free function.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W16_SBUF
#define DEF_W16_SBUF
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
    int sbumpc() {
        if (gptr_ < egptr_) return (unsigned char)*gptr_++;
        return uflow();
    }
};
template <class T> inline const T& w16_min2(const T& a, const T& b) { return b < a ? b : a; }
#endif
extern "C" long func_@SELF@(W16Sbuf* self, char* s, long n) {
    long avail = self->egptr_ - self->gptr_;
    long nread = w16_min2(n, avail);
    if (nread > 0) {
        func_0067EB10(s, self->gptr_, nread);
        s += nread;
        self->gptr_ += nread;
        n -= nread;
    }
    while (n > 0) {
        int c = self->sbumpc();
        if (c == -1) break;
        *s = c;
        ++nread;
        ++s;
        --n;
    }
    return nread;
}
