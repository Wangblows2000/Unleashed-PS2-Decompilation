#include "common.h"
struct UnkSpCountedBase {
    long use_count_;
    long weak_count_;
    virtual ~UnkSpCountedBase();
    virtual void dispose() = 0;
    virtual void destroy();
    void add_ref_copy() { ++use_count_; }
    void release() {
        if (--use_count_ == 0) {
            dispose();
            weak_release();
        }
    }
    void weak_add_ref() { ++weak_count_; }
    void weak_release() {
        if (--weak_count_ == 0) destroy();
    }
};
struct UnkSharedCount {
    UnkSpCountedBase* pi_;
    UnkSharedCount() : pi_(0) {}
    UnkSharedCount(const UnkSharedCount& r) : pi_(r.pi_) {
        if (pi_ != 0) pi_->add_ref_copy();
    }
    ~UnkSharedCount() {
        if (pi_ != 0) pi_->release();
    }
    UnkSharedCount& operator=(const UnkSharedCount& r) {
        UnkSpCountedBase* tmp = r.pi_;
        if (tmp != pi_) {
            if (tmp != 0) tmp->add_ref_copy();
            if (pi_ != 0) pi_->release();
            pi_ = tmp;
        }
        return *this;
    }
    void swap(UnkSharedCount& r) {
        UnkSpCountedBase* tmp = r.pi_;
        r.pi_ = pi_;
        pi_ = tmp;
    }
};
template <class T> inline void unk_swap(T& a, T& b) {
    T tmp = a;
    a = b;
    b = tmp;
}
struct UnkSharedPtr {
    void* px;
    UnkSharedCount pn;
    UnkSharedPtr() : px(0), pn() {}
    UnkSharedPtr(const UnkSharedPtr& r) : px(r.px), pn(r.pn) {}
    UnkSharedPtr(void* p, const UnkSharedCount& c) : px(p), pn(c) {}
    UnkSharedPtr& operator=(const UnkSharedPtr& r) {
        px = r.px;
        pn = r.pn;
        return *this;
    }
    void swap(UnkSharedPtr& o) {
        unk_swap(px, o.px);
        pn.swap(o.pn);
    }
    void reset() { UnkSharedPtr().swap(*this); }
};
struct D { int f0; UnkSharedPtr sp; int fC; int f10; int f14; };
extern "C" void func_00224C80();
extern "C" int func_00119AD0(void*);
extern "C" void func_00118F20(void*);
extern "C" void func_00116C00(void*, void*, int);
extern "C" int func_0011A5C0(void*, int);
extern "C" void func_00119AE0(void*, int);
extern "C" void func_00119B80(void*, int);
extern "C" int func_0011AD00(void*, int, int, int);
extern "C" void func_001199F0(void*, int, void*, void*);
extern "C" int func_002E46D0(void* L, void* name, D** src) {
    int s0 = func_00119AD0(L);
    func_00118F20(L);
    func_00116C00(L, name, -1);
    int ok;
    if (func_0011A5C0(L, -2) < 0) { func_00119AE0(L, s0); ok = 0; }
    else {
        func_00119B80(L, -2);
        func_00118F20(L);
        if (func_0011AD00(L, 1, 1, 1) < 0) { func_00119AE0(L, s0); ok = 0; }
        else { func_00119B80(L, -2); ok = 1; }
    }
    if (!ok) return 0;
    D** p = 0;
    func_001199F0(L, -1, &p, (void*)func_00224C80);
    if (!p) return 0;
    D* s = *src;
    D* d = *p;
    d->sp = s->sp;
    d->f14 = s->f14;
    return 1;
}
