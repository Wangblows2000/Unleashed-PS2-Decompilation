// Map lookup returning a boost::shared_ptr by value: it = func_00165C60(&this->map, key); if (it != end) { t = BoostFunction_InvokeChecked_SelfArg(&it->second) (likely weak_ptr::lock); if (t) func_001643F0(t.get(), key); return t; } return an empty shared_ptr.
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
    void* get() const { return px; }
};
#endif
struct W8MapNode {
    u8 unk0[0x18];
    u8 weak[8];
};
struct W8MapIt {
    W8MapNode* node;
    W8MapIt(const W8MapIt& r) : node(r.node) {}
};
struct W8Self {
    u32 unk0;
    u8 map[4];
    u8 header[4];
};
extern "C" W8MapIt func_00165C60(void* map, u32 key);
extern "C" UnkSharedPtr BoostFunction_InvokeChecked_SelfArg(void* weak);
extern "C" void func_001643F0(void* p, u32 key);
extern "C" UnkSharedPtr func_00163D40(W8Self* self, u32 key) {
    W8MapIt it = func_00165C60(self->map, key);
    if (it.node != (W8MapNode*)self->header) {
        UnkSharedPtr t = BoostFunction_InvokeChecked_SelfArg(it.node->weak);
        if (t.px) func_001643F0(t.px, key);
        return t;
    }
    return UnkSharedPtr();
}
