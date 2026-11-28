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
struct CO_000DCC90_000D2760 {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    CO_000DCC90_000D2760(u32 a);
    ~CO_000DCC90_000D2760();
};
extern f32 D_00870190;
extern u32 D_00871EA8;
extern u32 D_00871EA0;
struct W21Self { u8 unk0[0x68]; f32 unk68; };
extern "C" void* func_00164070();
extern "C" void func_00360EB0(void* p);
extern "C" s32 func_00182E50(void* e);
extern "C" void func_001871F0(void* e);
extern "C" void func_00185C20(void* e);
extern "C" s32 func_001DBA90(void* e, void* p);
extern "C" s32 func_001856C0(void* e, s32 a);
extern "C" void func_0016E760(void* e, const CO_000DCC90_000D2760& a);
extern "C" UnkSharedPtr func_00163F10(void* p, const CO_000DCC90_000D2760& a, f32 f);
extern "C" void func_003D23B0(W21Self* self) {
    void* e = func_00164070();
    func_00360EB0(self);
    if (self->unk68 > D_00870190 && func_00182E50(e)) {
        func_001871F0(e);
        func_00185C20(e);
        func_00163F10(self, CO_000DCC90_000D2760(D_00871EA8), 0.0f);
    } else if (!(func_00182E50(e) && func_001DBA90(e, self))) {
        if (!func_001856C0(e, 0x36)) {
            func_0016E760(e, CO_000DCC90_000D2760(D_00871EA0));
        }
    }
}
