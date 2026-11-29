#include "common.h"
struct T102SpCountedBase {
    long use_count_;
    long weak_count_;
    virtual ~T102SpCountedBase();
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
struct T102SharedCount {
    T102SpCountedBase* pi_;
    T102SharedCount() : pi_(0) {}
    T102SharedCount(const T102SharedCount& r) : pi_(r.pi_) {
        if (pi_ != 0) pi_->add_ref_copy();
    }
    ~T102SharedCount() {
        if (pi_ != 0) pi_->release();
    }
    T102SharedCount& operator=(const T102SharedCount& r) {
        T102SpCountedBase* tmp = r.pi_;
        if (tmp != pi_) {
            if (tmp != 0) tmp->add_ref_copy();
            if (pi_ != 0) pi_->release();
            pi_ = tmp;
        }
        return *this;
    }
    void swap(T102SharedCount& r) {
        T102SpCountedBase* tmp = r.pi_;
        r.pi_ = pi_;
        pi_ = tmp;
    }
};
template <class T> inline void unk_swap(T& a, T& b) {
    T tmp = a;
    a = b;
    b = tmp;
}
struct T102SharedPtr {
    void* px;
    T102SharedCount pn;
    T102SharedPtr() : px(0), pn() {}
    T102SharedPtr(const T102SharedPtr& r) : px(r.px), pn(r.pn) {}
    T102SharedPtr(void* p, const T102SharedCount& c) : px(p), pn(c) {}
    T102SharedPtr& operator=(const T102SharedPtr& r) {
        px = r.px;
        pn = r.pn;
        return *this;
    }
    void swap(T102SharedPtr& o) {
        unk_swap(px, o.px);
        pn.swap(o.pn);
    }
    void reset() { T102SharedPtr().swap(*this); }
};
// Creates a node via func_00238FE0 and stores it as a base-class shared pointer at self+0x12C (TENTATIVE roles).
struct T102Pad20 { char pad[0x20]; };
struct T102B20 { char padb[4]; };
struct T102PadD0 { char pad[0xD0]; };
struct T102BD0 { char padb[4]; };
struct T102D : T102PadD0, T102BD0 {};
struct T102SpD { T102D* px; T102SharedCount pn; };
struct T102SpB {
    T102BD0* px;
    T102SharedCount pn;
    T102SpB& operator=(const T102SpD& r) {
        px = r.px;
        pn = r.pn;
        return *this;
    }
};
struct T102Self : T102Pad20, T102B20 {
    char pad[0x11C - 0x24]; int h11C; char pad2[4]; void* h124; char pad3[4]; T102SpB sp; u8 b134; char pad4[3]; f32 f138;
};
extern "C" int D_00872FE8;
extern "C" int D_00872FEC;
extern "C" void func_001ED170(void* a, T102B20* b);
extern "C" void func_00238EC0(void* h, void* v);
extern "C" void func_00238FC0(void* h, void* v);
extern "C" int func_00239670(void* a, int h, int* out);
extern "C" T102SpD func_00238FE0(void* h, T102B20* b, int k, int r, int n, f32 f);
extern "C" void func_001EFBE0(T102D* d);
extern "C" void func_00231270(T102Self* self, void* a, void* b, void* c, void* d) {
    func_001ED170(a, self);
    func_00238EC0(self->h124, c);
    func_00238FC0(self->h124, d);
    int k = self->b134 ? D_00872FEC : D_00872FE8;
    int n;
    int m = func_00239670(b, self->h11C, &n);
    {
        T102SpD r = func_00238FE0(self->h124, self, k, m, *(volatile int*)&n, self->f138);
        self->sp = r;
    }
    func_001EFBE0(static_cast<T102D*>(self->sp.px));
}
