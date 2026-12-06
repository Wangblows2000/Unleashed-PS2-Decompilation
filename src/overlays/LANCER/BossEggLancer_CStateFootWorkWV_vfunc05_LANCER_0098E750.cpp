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
struct CO_00993B40_009968C0 {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    CO_00993B40_009968C0(void* a);
    ~CO_00993B40_009968C0();
};
struct W21Own {
    s32 tick();
    u8 unk0[0xA60]; u8 unkA60[16]; u8 padA70[0xAE0 - 0xA70]; u32 unkAE0; u8 padAE4[0xAF0 - 0xAE4]; f32 unkAF0; u8 padAF4[0xB00 - 0xAF4]; u8 unkB00[16]; };
struct O { u8 p[0x5C]; void* w5C; };
extern "C" W21Own* func_00164070();
extern "C" f32 func_001EC4E0(f32 a);
extern "C" void func_00447B60(void*);
inline s32 W21Own::tick() {
    if (!unkAE0) return 0;
    if (unkAF0 >= 0.0f) {
        unkAF0 = unkAF0 - func_001EC4E0(2.0f);
        if (unkAF0 <= 0.0f) {
            unkAF0 = 0.0f;
            return 1;
        }
    }
    return 0;
}
extern "C" UnkSharedPtr func_001620C0(void* p, const CO_00993B40_009968C0& a, f32 f);
extern "C" void BossEggLancer_CStateFootWorkWV_vfunc05_LANCER(O* s) {
    W21Own* e = func_00164070();
    func_00447B60(s->w5C);
    s32 r = e->tick();
    if (r) func_001620C0(e->unkA60, CO_00993B40_009968C0(e->unkB00), 0.0f);
}
