// Family template: MSL-like operator+(const string& a, const char* b) (TENTATIVE): local string t (zeroed),
// n = strlen-like func_@A1@(b); reserve-like func_@A2@(&t, a.size() + n); t.replace(0, 0, a.data, a.data +
// a.size, tag).replace(a.size, 0, b, b + n, tag) through the w16 replace func_@A0@ (two by-value tag locals, the second declared first); return
// copies t through the out-of-line copy constructor CC_@A3@ (MSL string), then t's inline destructor frees a long
// buffer. String layout: bit 0 of word 0 long flag, size word 1, data word 2 (short: size in byte 0 bits 7..1).
// SYMBOL: func_@SELF@
#include "common.h"
void operator delete(void* p);
struct W16FwdTag3 {
    W16FwdTag3() {}
};
struct W16CStrShort {
    u8 is_long : 1;
    u8 size : 7;
};
struct CC_@A3@ {
    union {
        W16CStrShort s;
        u32 w0;
    };
    u32 size_;
    char* data;
    CC_@A3@() {
        u32* w = (u32*)this;
        for (u32 i = 0; i < 3; i++) w[i] = 0;
    }
    CC_@A3@(const CC_@A3@& o);
    ~CC_@A3@() {
        if (w0 & 1) operator delete(data);
    }
};
extern "C" CC_@A3@* func_@A0@(CC_@A3@* self, u32 pos, u32 n1, const char* first, const char* last, W16FwdTag3 tag);
extern "C" u32 func_@A1@(const char* s);
extern "C" void func_@A2@(CC_@A3@* self, u32 n);
extern "C" CC_@A3@ func_@SELF@(const CC_@A3@& a, const char* b) {
    CC_@A3@ t;
    u32 n = func_@A1@(b);
    const char* d;
    u32 sz;
    if (!(a.w0 & 1)) {
        d = (const char*)&a + 1;
        sz = a.s.size;
    } else {
        d = a.data;
        sz = a.size_;
    }
    func_@A2@(&t, sz + n);
    W16FwdTag3 t2;
    W16FwdTag3 t1;
    CC_@A3@* r = func_@A0@(&t, 0, 0, d, d + sz, t1);
    func_@A0@(r, sz, 0, b, b + n, t2);
    return t;
}
