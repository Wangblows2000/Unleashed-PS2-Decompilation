#include "common.h"
#ifndef DEF_W8_SP
#define DEF_W8_SP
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
#endif
class C_0084A2C0;
extern "C" void func_001F94C0(C_0084A2C0* v);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0() { func_001F94C0(this); }
    virtual ~C_0084A2C0() {}
};
struct M40;
extern "C" void func_001FA490(M40* d, const M40* s);
struct M40 {
    f32 m[16];
    M40() {}
    M40(const M40& o) { func_001FA490(this, &o); }
    M40& operator=(const M40& o) { func_001FA490(this, &o); return *this; }
};
struct Self { UnkSharedPtr sp; char pad8[8]; M40 m10; };
extern "C" void* D_00872F48;
extern "C" char D_007C2DE0[];
extern "C" UnkSharedPtr func_001EDAF0(void* g, void* k);
extern "C" const M40& func_00238EF0(void* p);
extern "C" void func_00238EC0(void* p, void* m);
extern "C" void func_002384E0(f32 f, void* p, C_0084A2C0* a, C_0084A2C0* b, C_0084A2C0* c);
extern "C" void func_001FA0B0(M40* m, C_0084A2C0* v);
extern "C" void func_001F9E60(M40* m);
extern "C" M40 func_001FA500(void* p, M40* m);
extern "C" void func_00322290(Self* self, void* k, void* q) {
    M40 m;
    C_0084A2C0 a;
    C_0084A2C0 b;
    C_0084A2C0 c;
    self->sp = func_001EDAF0(D_00872F48, k);
    if (self->sp.px) {
        m = func_00238EF0(self->sp.px);
        func_00238EC0(self->sp.px, D_007C2DE0);
        func_002384E0(0.0f, self->sp.px, &a, &b, &c);
        self->m10 = m;
        func_001FA0B0(&self->m10, &a);
        func_001F9E60(&self->m10);
        self->m10 = func_001FA500(q, &self->m10);
        func_00238EC0(self->sp.px, &m);
    }
}
