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
struct W21Sp { void* px; UnkSharedCount pn; };
struct W21Ent { u8 unk0[0x114]; void* unk114; };
extern f32 D_00873060;
extern "C" W21Ent* func_00164070();
extern "C" W21Sp func_00164440(void* self);
extern "C" s32 func_00176C10(void* p, s32 a);
extern "C" s32 func_00167510(void* p, u32* a, f32* b, s32 c);
extern "C" f32 func_00167660(u32 a);
extern "C" void func_0018FDB0(void* e, f32 f);
extern "C" void func_0016E510(void* e, s32 a);
extern "C" void func_0020A3D0(void* self);
extern "C" void func_0020B0F0(void* self) {
    W21Ent* e = func_00164070();
    void* p = func_00164440(self).px;
    if (p == 0 || !func_00176C10(p, 6)) {
        u32 a;
        f32 b;
        f32 f;
        if (func_00167510(e->unk114, &a, &b, 0x70)) f = b * func_00167660(a);
        else f = D_00873060;
        func_0018FDB0(e, f);
    }
    func_0016E510(e, 1);
    func_0020A3D0(self);
}
