// Family template: MSL vector<{u32, boost::shared_ptr count}> resize(n): grow via insert(end, n - size, T()), shrink via erase(begin + n, end);
// size at +4, data at +8, 8-byte elements; accessors inline (reloads). Roles UNKNOWN (TENTATIVE).
// SYMBOL: func_@SELF@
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
struct W21Elem { u32 unk0; UnkSharedCount pn; W21Elem() : unk0(0), pn() {} };
struct W21Vec;
extern "C" void func_@A0@(W21Vec* v, W21Elem* pos, u32 n, const W21Elem& val);
extern "C" void func_@A1@(W21Vec* v, W21Elem* first, W21Elem* last);
struct W21Vec {
    u32 unk0; u32 size_; W21Elem* data_;
    u32 size() const { return size_; }
    W21Elem* begin() { return data_; }
    W21Elem* end() { return data_ + size_; }
    void resize(u32 n) {
        if (size() < n) func_@A0@(this, end(), n - size(), W21Elem());
        else if (n < size()) func_@A1@(this, begin() + n, end());
    }
};
extern "C" void func_@SELF@(W21Vec* self, u32 n) { self->resize(n); }
