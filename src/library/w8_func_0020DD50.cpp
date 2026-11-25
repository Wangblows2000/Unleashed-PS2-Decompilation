// func_00176D90(this); p = func_00164070(this); limit = func_00167510(p->unk114, &h, &scale, 0x106) ? scale * func_00167660(h) : D_00873074; if (func_00164080(this) > limit) func_00163F10(this, CO(D_008712D8), 0.0f) discarding its boost::shared_ptr result. CO: unknown 12-byte temporary (ctor 0x000DCC90, dtor 0x000D2760).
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
extern u32 D_008712D8;
extern f32 D_00873074;
extern "C" void func_00176D90(void* self);
extern "C" u8* func_00164070(void* self);
extern "C" s32 func_00167510(u32 a, u32* out, f32* scale, s32 id);
extern "C" f32 func_00167660(u32 a);
extern "C" f32 func_00164080(void* self);
extern "C" UnkSharedPtr func_00163F10(void* p, const CO_000DCC90_000D2760& a, f32 f);
extern "C" void func_0020DD50(u8* self) {
    func_00176D90(self);
    u8* p = func_00164070(self);
    u32 h;
    f32 scale;
    f32 limit;
    if (func_00167510(*(u32*)(p + 0x114), &h, &scale, 0x106)) {
        limit = scale * func_00167660(h);
    } else {
        limit = D_00873074;
    }
    if (func_00164080(self) > limit) {
        func_00163F10(self, CO_000DCC90_000D2760(D_008712D8), 0.0f);
    }
}
