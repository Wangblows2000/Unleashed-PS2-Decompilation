// Family template: out-of-line non-virtual destructor of CD_@SELF@ (first word p0) whose body, when p0 is set and
// func_@A1@(D_@A0@) (D_@A0@: global manager pointer) returns non-zero, gets a boost::shared_ptr t =
// func_@A2@(D_@A3@, D_@A4@) and calls func_@A5@(func_@A1@(D_@A0@), D_@A6@, 0x121, D_@A0@->unk17C, t) (t passed by
// value: copy with add_ref, released after the call). The manager pointer is reloaded after the call in the
// original: declared volatile here to reproduce that (reconstruction device). Deleting path calls operator delete. Roles TENTATIVE.
// SYMBOL: __dt__11CD_@SELF@Fv
#include "common.h"
void operator delete(void* p);
#ifndef DEF_W16_SPC
#define DEF_W16_SPC
struct W16SpCountedBaseC {
    long use_count_;
    long weak_count_;
    virtual ~W16SpCountedBaseC();
    virtual void dispose() = 0;
    virtual void destroy();
    void add_ref_copy() { ++use_count_; }
    void release() {
        if (--use_count_ == 0) {
            dispose();
            weak_release();
        }
    }
    void weak_release() {
        if (--weak_count_ == 0) destroy();
    }
};
struct W16SharedCountC {
    W16SpCountedBaseC* pi_;
    W16SharedCountC(const W16SharedCountC& r) : pi_(r.pi_) {
        if (pi_ != 0) pi_->add_ref_copy();
    }
    ~W16SharedCountC() {
        if (pi_ != 0) pi_->release();
    }
};
struct W16SharedPtrC {
    void* px;
    W16SharedCountC pn;
    W16SharedPtrC(const W16SharedPtrC& r) : px(r.px), pn(r.pn) {}
};
#endif
struct W16Mgr_@A0@ {
    u8 unk0[0x17C];
    u32 unk17C;
};
extern W16Mgr_@A0@* volatile D_@A0@;
extern "C" char D_@A3@[];
extern "C" char D_@A4@[];
extern "C" char D_@A6@[];
extern "C" void* func_@A1@(W16Mgr_@A0@* m);
extern "C" W16SharedPtrC func_@A2@(const char* a, const char* b);
extern "C" void func_@A5@(void* o, const char* s, u32 n, u32 v, W16SharedPtrC p);
struct CD_@SELF@ {
    void* p0;
    ~CD_@SELF@();
};
CD_@SELF@::~CD_@SELF@() {
    if (p0 && func_@A1@(D_@A0@)) {
        W16SharedPtrC t = func_@A2@(D_@A3@, D_@A4@);
        func_@A5@(func_@A1@(D_@A0@), D_@A6@, 0x121, D_@A0@->unk17C, t);
    }
}
