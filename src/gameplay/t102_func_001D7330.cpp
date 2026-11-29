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
    void* get() const { return px; }
};
// Re-targets the current animation handle at 0x4A4 or 0x49C to the shared object at 0x114 (TENTATIVE roles).
inline bool operator!=(const T102SharedPtr& a, const T102SharedPtr& b) { return a.get() != b.get(); }
struct T102S { char pad[0x114]; T102SharedPtr sp; char pad2[0x49C - 0x11C]; void* h49C; char pad3[4]; void* h4A4; };
extern "C" int func_0018FD90(void* self);
extern "C" int func_00184920(void* self);
extern "C" void func_001675A0(void* h, T102SharedPtr p);
extern "C" void func_0016EB80(void* self, void* h, int f);
extern "C" void func_001E2680(void* self, f32 v);
extern "C" void func_001E0F30(void* self);
extern "C" void func_001E1440(void* self);
extern "C" void func_001E1910(void* self);
extern "C" void func_00182DB0(void* self);
extern "C" void func_001D7330(T102S* self) {
    if (func_0018FD90(self)) {
        if (func_00184920(self)) {
            if (self->h4A4 != *(void* volatile*)&self->sp.px) {
                func_001675A0(self->h4A4, self->sp);
                func_0016EB80(self, &self->h4A4, 0);
            }
        } else {
            if (self->h49C != *(void* volatile*)&self->sp.px) {
                func_001675A0(self->h49C, self->sp);
                func_0016EB80(self, &self->h49C, 0);
            }
        }
    }
    func_001E2680(self, 0.0f);
    func_001E0F30(self);
    func_001E1440(self);
    func_001E1910(self);
    func_00182DB0(self);
}
