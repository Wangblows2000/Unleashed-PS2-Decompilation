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
    CO_000DCC90_000D2760(const void* a);
    ~CO_000DCC90_000D2760();
};
struct C_0084A2C0 {
    f32 x, y, z;
    virtual ~C_0084A2C0() {}
};
struct W21E {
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
    virtual void unk_v31();
    virtual void unk_v32();
    virtual void unk_v33();
    virtual void unk_v34();
    virtual void unk_v35();
    virtual void unk_v36();
    virtual void unk_v37();
    virtual void unk_v38();
    virtual void unk_v39();
    virtual void unk_v40();
    virtual void unk_v41(s32 a);
    u8 pad[0x114 - 4];
    void* unk114;
    u8 pad118[0x3FC - 0x118];
    u8 unk3FC[16];
};
extern u32 D_00870B50;
extern u32 D_00870B54;
extern f32 D_00872E2C;
extern "C" W21E* func_00164070();
extern "C" s32 func_001856C0(void* e, s32 a);
extern "C" void func_0016E760(void* e, const CO_000DCC90_000D2760& a);
extern "C" void func_0016E590(void* e, const CO_000DCC90_000D2760& a);
extern "C" void func_00191E20(void* e);
extern "C" void func_002D62C0(void* p, s32 a);
extern "C" s32 func_00167510(void* a, s32* b, f32* c, s32 d);
extern "C" f32 func_00167660(s32 a);
extern "C" f32 func_00184230(void* e);
extern "C" void func_0016E2C0(void* e, s32 a);
extern "C" void func_00176D50(void* p);
extern "C" UnkSharedPtr func_00163F10(void* p, const CO_000DCC90_000D2760& a, f32 f);
extern "C" void func_001764E0(void* self) {
    W21E* e = func_00164070();
    if (func_001856C0(e, 0x30)) {
        func_0016E760(e, CO_000DCC90_000D2760(D_00870B50));
    } else {
        func_0016E590(e, CO_000DCC90_000D2760(D_00870B54));
        func_00191E20(e);
        func_002D62C0(e->unk3FC, 0xA);
        e->unk_v41(3);
        s32 a;
        f32 b;
        f32 f;
        if (func_00167510(e->unk114, &a, &b, 0x3E)) {
            f = b * func_00167660(a);
        } else {
            f = D_00872E2C;
        }
        if (func_00184230(e) > f) {
            func_00163F10(self, CO_000DCC90_000D2760(D_00870B50), 0.0f);
        } else {
            func_0016E2C0(e, 0xA);
            func_00176D50(self);
        }
    }
}
