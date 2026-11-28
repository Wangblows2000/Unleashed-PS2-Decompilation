// Family template: copy constructor of CC_@SELF@ = {three C_@A2@ (vptr +0xC; data = CC_@A3@ with an
// out-of-line copy constructor) at 0, +0x10, +0x20; two MSL strings at +0x30, +0x3C (inline copy constructor:
// short form copied as 12 raw bytes, long form reserved through func_@A1@ and filled through the w16 replace
// func_@A0@)}. Roles TENTATIVE.
// SYMBOL: __ct__11CC_@SELF@FRC11CC_@SELF@
#include "common.h"
#ifndef DEF_W16STR_TAGFWD
#define DEF_W16STR_TAGFWD
struct W16TStrShort {
    u8 is_long : 1;
    u8 size : 7;
};
struct W16TStr {
    union {
        W16TStrShort s;
        u32 w0;
    };
    u32 size_;
    char* data;
    u32 size() const { return (w0 & 1) ? size_ : s.size; }
};
struct W16FwdTag {
    W16FwdTag() {}
};
#endif
#ifndef DEF_W16_STRCOPY
#define DEF_W16_STRCOPY
struct W16Raw12 {
    u32 w[3];
};
#endif
extern "C" W16TStr* func_@A0@(W16TStr* self, u32 pos, u32 n1, const char* first, const char* last, W16FwdTag tag);
extern "C" void func_@A1@(W16TStr* self, u32 n);
inline void w16_str_copy_@A0@(W16TStr* self, const W16TStr* o) {
    if (!(o->w0 & 1)) {
        *(W16Raw12*)self = *(const W16Raw12*)o;
    } else {
        u32* w = (u32*)self;
        for (u32 i = 0; i < 3; i++) w[i] = 0;
        func_@A1@(self, o->size_);
        func_@A0@(self, 0, 0, o->data, o->data + o->size_, W16FwdTag());
    }
}
struct W16CStrM {
    W16TStr s;
    W16CStrM(const W16CStrM& o) { w16_str_copy_@A0@(&s, &o.s); }
};
struct CC_@A3@ {
    u32 x;
    u32 y;
    u32 z;
    CC_@A3@(const CC_@A3@& o);
};
#ifndef DEF_W16_C_@A2@
#define DEF_W16_C_@A2@
struct C_@A2@ {
    CC_@A3@ v;
    virtual ~C_@A2@() {}
};
#endif
struct CC_@SELF@ {
    C_@A2@ a;
    C_@A2@ b;
    C_@A2@ c;
    W16CStrM s1;
    W16CStrM s2;
    CC_@SELF@(const CC_@SELF@& o);
};
CC_@SELF@::CC_@SELF@(const CC_@SELF@& o) : a(o.a), b(o.b), c(o.c), s1(o.s1), s2(o.s2) {}
