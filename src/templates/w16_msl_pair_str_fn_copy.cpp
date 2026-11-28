// Family template: copy constructor of pair<string, boost::function> (function at
// +0xC: vtable whose first word is the manager, functor at +0x10; copy = manager(&src.functor, &functor, clone=0)). The MSL string copy constructor is inline: a short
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
struct W16FnVt {
    void (*manager)(const void* in, void* out, s32 op);
};
struct W16FnC {
    W16FnVt* vtable;
    u32 functor[4];
    bool empty() const { return !vtable; }
};
struct W16PairStrFn {
    W16TStr first;
    W16FnC second;
};
extern "C" W16PairStrFn* func_@SELF@(W16PairStrFn* self, const W16PairStrFn* o) {
    w16_str_copy_@A0@(&self->first, &o->first);
    self->second.vtable = 0;
    if (!o->second.empty()) {
        self->second.vtable = o->second.vtable;
        o->second.vtable->manager(&o->second.functor, &self->second.functor, 0);
    }
    return self;
}
