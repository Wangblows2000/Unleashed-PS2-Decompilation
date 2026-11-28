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
    virtual void unk_v35(const CO_000DCC90_000D2760& a);
};
extern u32 D_008712D4;
extern f32 D_00873064;
extern f32 D_008701CC;
struct W21E2 { u8 unk0[0x114]; void* unk114; };
struct W21Self { u8 unk0[0x70]; s32 unk70; u8 unk74; u8 unk75; };
extern "C" W21E2* func_00164070();
extern "C" void func_0020AB70(void* p);
extern "C" s32 func_0016E260(void* e);
extern "C" s32 func_00167510(void* a, s32* b, f32* c, s32 d);
extern "C" f32 func_00167660(s32 a);
extern "C" f32 func_00164080(void* p);
extern "C" f32 func_00184230(void* e);
extern "C" s32 func_00191D50(void* e, s32 a);
extern "C" void func_00191D90(void* e);
extern "C" void func_0020ACF0(void* p, s32 a);
extern "C" void func_0018FDB0(void* e, f32 f);
extern "C" UnkSharedPtr func_00163F10(void* p, const CO_000DCC90_000D2760& a, f32 f);
extern "C" void func_0020B2D0(W21Self* self) {
    W21E2* e = func_00164070();
    func_0020AB70(self);
    if (self->unk74) {
        s32 a;
        f32 b;
        f32 f;
        if (func_00167510(e->unk114, &a, &b, 0x30)) {
            f = b * func_00167660(a);
        } else {
            f = D_00873064;
        }
        if (!(func_00164080(self) <= f)) {
            if (func_0016E260(e)) {
                if (func_00184230(e) < D_008701CC) {
                    self->unk74 = 0;
                    if (func_00191D50(e, 2)) func_00191D90(e);
                    func_0020ACF0(self, self->unk70);
                }
            }
        }
    } else if (func_0016E260(e)) {
        self->unk75 = 1;
        s32 a2;
        f32 b2;
        f32 f2;
        if (func_00167510(e->unk114, &a2, &b2, 0x70)) {
            f2 = b2 * func_00167660(a2);
        } else {
            f2 = D_00873064;
        }
        func_0018FDB0(e, f2);
        func_00163F10(self, CO_000DCC90_000D2760(D_008712D4), 0.0f);
    }
}
