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
struct Obj { char pad[0x114]; void* f114; };
struct Self { char pad[0x68]; u8 b68; };
extern u32 D_00870B74;
extern u32 D_00870B70;
extern "C" f32 D_00872E34;
extern "C" Obj* func_00164070(Self*);
extern "C" s32 func_00182E50(Obj* p);
extern "C" s32 func_0016E010(Obj* p, s32 n);
extern "C" void func_001843F0(Obj* p);
extern "C" s32 func_00167510(void* p, s32* id, f32* f, s32 n);
extern "C" f32 func_00167660(s32 id);
extern "C" f32 func_00164080(Self* s);
extern "C" f32 func_00188090(Obj* p);
extern "C" void func_00183660(Obj* p);
extern "C" UnkSharedPtr func_00163F10(void* p, const CO_000DCC90_000D2760& a, f32 f);
inline f32 getp(void* q, s32 n) {
    s32 id;
    f32 f;
    f32 k;
    if (func_00167510(q, &id, &f, n)) k = f * func_00167660(id);
    else k = D_00872E34;
    return k;
}
extern "C" void func_001778F0(Self* self) {
    Obj* p = func_00164070(self);
    if (func_00182E50(p)) func_00163F10(self, CO_000DCC90_000D2760(D_00870B74), 0.0f);
    if (func_0016E010(p, 1)) {
        func_001843F0(p);
        self->b68 = 0;
    }
    if (self->b68) {
        f32 k = getp(p->f114, 0xD);
        if (func_00164080(self) > k) {
            func_00163F10(self, CO_000DCC90_000D2760(D_00870B70), 0.0f);
            return;
        }
    }
    f32 k2 = getp(p->f114, 0xE);
    if (func_00188090(p) < k2) func_00183660(p);
}
