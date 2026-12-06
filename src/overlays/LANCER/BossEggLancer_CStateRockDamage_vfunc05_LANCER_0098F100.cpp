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
struct W21EBase { u8 unk0[0x1C]; };
struct W21E : W21EBase {
    virtual void unk_v0();
    virtual void unk_v1();
    virtual void unk_v2();
    virtual void unk_v3();
    virtual void unk_v4();
    virtual void unk_v5();
    virtual void unk_v6();
    virtual void unk_v7();
    virtual void unk_v8();
    virtual void unk_v9();
    virtual void unk_v10();
    virtual void unk_v11();
    virtual void unk_v12();
    virtual void unk_v13();
    virtual void unk_v14();
    virtual void unk_v15();
    virtual void unk_v16();
    virtual void unk_v17();
    virtual void unk_v18();
    virtual void unk_v19();
    virtual void unk_v20();
    virtual void unk_v21();
    virtual void unk_v22();
    virtual void unk_v23();
    virtual void unk_v24();
    virtual void unk_v25();
    virtual void unk_v26();
    virtual void unk_v27();
    virtual void unk_v28();
    virtual void unk_v29();
    virtual void unk_v30();
    virtual void unk_v31(f32 f);
    virtual f32 unk_v32();
    u8 pad20[0xA60 - 0x20];
    u8 unkA60[16];
    u8 padA70[0xB40 - 0xA70];
    u8 unkB40[16];
};
struct W21Self { u8 unk0[0x64]; s32 unk64; };
extern "C" W21E* func_00164070();
extern "C" void func_00987A70(void* e, s32 a);
extern "C" UnkSharedPtr func_001620C0(void* p, const CO_00993B40_009968C0& a, f32 f);
extern "C" void BossEggLancer_CStateRockDamage_vfunc05_LANCER(W21Self* self) {
    W21E* e = func_00164070();
    f32 f = e->unk_v32();
    f32 z = 0.0f;
    if (f != z && f >= 79.0f) {
        e->unk_v31(30.0f);
        self->unk64++;
    }
    if (self->unk64 > 5) {
        func_00987A70(e, 0);
        func_001620C0(e->unkA60, CO_00993B40_009968C0(e->unkB40), 0.0f);
    }
}
