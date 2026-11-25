// p = func_00164070(this); func_00185C20(func_00164070(this)); q = func_00164440(this).get() (boost::shared_ptr temporary); if (!func_00176C10(q, 2)) func_001DCE50(p, 0); if (this->flag69) func_0016E5A0(p, CO(D_00871458)). CO: unknown 12-byte temporary (ctor 0x000DCC90, dtor 0x000D2760).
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
struct CO_000DCC90_000D2760 {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    CO_000DCC90_000D2760(u32 a);
    ~CO_000DCC90_000D2760();
};
extern u32 D_00871458;
extern "C" void* func_00164070(void* self);
extern "C" void func_00185C20(void* p);
extern "C" UnkSharedPtr func_00164440(void* self);
extern "C" s32 func_00176C10(void* q, s32 n);
extern "C" void func_001DCE50(void* p, s32 n);
extern "C" void func_0016E5A0(void* p, const CO_000DCC90_000D2760& a);
extern "C" void func_002A8FD0(u8* self) {
    void* p = func_00164070(self);
    func_00185C20(func_00164070(self));
    void* q = func_00164440(self).px;
    if (!func_00176C10(q, 2)) func_001DCE50(p, 0);
    if (self[0x69]) {
        func_0016E5A0(p, CO_000DCC90_000D2760(D_00871458));
    }
}
