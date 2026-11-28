// Family template: copy constructor of pair<string, boost::shared_ptr<T> > (px +0xC, pn
// +0x10; the copied count gets add_ref). The MSL string copy constructor is inline: a short
// string is copied as 12 raw bytes (FPU word copy); a long one is zeroed, reserved through func_@A1@(this, size)
// and filled through the w16_msl_str_replace_range_tag function func_@A0@(this, 0, 0, data, data + size, tag).
// Roles TENTATIVE.
// SYMBOL: func_@SELF@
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
#ifndef DEF_W16_SPCOUNT
#define DEF_W16_SPCOUNT
struct W16SpCnt {
    long use_count_;
};
#endif
struct W16PairStrSp {
    W16TStr first;
    void* px;
    W16SpCnt* pn;
};
extern "C" W16PairStrSp* func_@SELF@(W16PairStrSp* self, const W16PairStrSp* o) {
    w16_str_copy_@A0@(&self->first, &o->first);
    self->px = o->px;
    W16SpCnt* c = o->pn;
    self->pn = c;
    if (c) ++c->use_count_;
    return self;
}
