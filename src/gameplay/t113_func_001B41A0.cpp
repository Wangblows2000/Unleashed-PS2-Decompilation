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
extern u32 D_00870F04;
extern u32 D_00870F00;
extern u32 D_00870EFC;
extern "C" u8* func_00164070(void* self);
extern "C" s32 func_001DD110(void* e, void* self);
extern "C" f32 func_00184230(void* e);
extern "C" void func_0016E760(void* e, const CO_000DCC90_000D2760& a);
extern "C" bool func_001DC7A0(void* e);
extern "C" s32 func_0016DFC0(void* e, s32 f);
extern "C" s32 func_00182E50(void* e);
extern "C" s32 func_001DB6B0(void* e, void* self);
extern "C" s32 func_001E0840(void* e);
extern "C" void func_00176D90(void* self);
extern "C" UnkSharedPtr func_00163F10(void* p, const CO_000DCC90_000D2760& a, f32 f);
static inline bool clear(void* e, s32 f) { bool r = false; if (!func_0016DFC0(e, f)) r = true; return r; }
extern "C" void func_001B41A0(u8* self) {
    u8* e = func_00164070(self);
    if (func_001DD110(e, self)) return;
    if (func_00184230(e) > 0.2f) {
        func_0016E760(e, CO_000DCC90_000D2760(D_00870F04));
    }
    bool b = func_001DC7A0(e);
    bool c = clear(e, 0x1000);
    if (c && b) {
        func_00163F10(self, CO_000DCC90_000D2760(D_00870F00), 0.0f);
    } else {
        if (b && func_00182E50(e) && func_001DB6B0(e, self)) return;
        if (func_001E0840(e)) {
            func_00163F10(self, CO_000DCC90_000D2760(D_00870EFC), 0.0f);
        } else {
            func_00176D90(self);
        }
    }
}
