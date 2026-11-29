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
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
struct Obj { char pad[0x114]; void* f114; };
struct Self { char pad[0x70]; char f70[0x10]; char f80[0x10]; u8 b90; };
extern u32 D_00870EE4;
extern "C" f32 D_00872EA8;
extern "C" char D_007C2DD0[];
extern "C" Obj* func_00164070();
extern "C" f32 func_0016E3B0(Obj* p);
extern "C" s32 func_00167510(void* p, s32* id, f32* f, s32 n);
extern "C" f32 func_00167660(s32 id);
extern "C" C_0084A2C0 func_0016F6D0(f32 k, void* p);
extern "C" void func_001832D0(Obj* p, void* v);
extern "C" void func_001859B0(Obj* p, void* v);
extern "C" s32 func_001DB6B0(Obj* p, Self* s);
extern "C" C_0084A2C0 func_00183250(Obj* p);
extern "C" f32 func_0017F480(Obj* p);
extern "C" void func_001F9840(f32 a, f32 b, C_0084A2C0* v, void* d);
extern "C" s32 func_0016E260(Obj* p);
extern "C" void func_00176D90(Self* s);
extern "C" UnkSharedPtr func_00163F10(void* p, const CO_000DCC90_000D2760& a, f32 f);
extern "C" void func_001B3340(Self* self) {
    Obj* p = func_00164070();
    f32 d = func_0016E3B0(p);
    if (6.0f < d && !self->b90) {
        s32 id;
        f32 f;
        f32 k;
        if (func_00167510(p->f114, &id, &f, 0xA9)) k = f * func_00167660(id);
        else k = D_00872EA8;
        C_0084A2C0 v = func_0016F6D0(k, self->f70);
        func_001832D0(p, &v);
        self->b90 = 1;
        func_001859B0(p, self->f80);
    }
    if (d < 20.0f || !func_001DB6B0(p, self)) {
        if (d > 17.0f) {
            C_0084A2C0 w = func_00183250(p);
            func_001F9840(25.0f, func_0017F480(p), &w, D_007C2DD0);
            func_001832D0(p, &w);
        }
        if (func_0016E260(p)) {
            func_001832D0(p, D_007C2DD0);
            func_00163F10(self, CO_000DCC90_000D2760(D_00870EE4), 0.0f);
        }
        func_00176D90(self);
    }
}
