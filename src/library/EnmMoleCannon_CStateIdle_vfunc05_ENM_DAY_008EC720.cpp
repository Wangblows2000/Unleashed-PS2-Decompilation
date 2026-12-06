// p = func_00164070(); r = (u8) func_00278970(p, p->f9D8, p->f9DC, p->f9E0); if (p->unkA40 != r) func_001620C0(p + 0x9E4, CO(D_0093ED98), 0.0f) discarding its boost::shared_ptr result. CO: unknown 12-byte temporary (ctor 0x008D2510, dtor 0x008D3660).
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
struct CO_008D2510_008D3660 {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    CO_008D2510_008D3660(u32 a);
    ~CO_008D2510_008D3660();
};
extern u32 D_0093ED98[];
extern "C" u8* func_00164070();
extern "C" u8 func_00278970(void* p, f32 a, f32 b, f32 c);
extern "C" UnkSharedPtr func_001620C0(void* p, const CO_008D2510_008D3660& a, f32 f);
extern "C" void EnmMoleCannon_CStateIdle_vfunc05_ENM_DAY() {
    u8* p = func_00164070();
    u8 r = func_00278970(p, *(f32*)(p + 0x9D8), *(f32*)(p + 0x9DC), *(f32*)(p + 0x9E0));
    if (*(u32*)(p + 0xA40) != r) {
        func_001620C0(p + 0x9E4, CO_008D2510_008D3660(D_0093ED98[0]), 0.0f);
    }
}
