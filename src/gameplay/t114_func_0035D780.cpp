#include "common.h"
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
};
struct UnkSharedPtr {
    void* px;
    UnkSharedCount pn;
    UnkSharedPtr() : px(0), pn() {}
    UnkSharedPtr(const UnkSharedPtr& r) : px(r.px), pn(r.pn) {}
};
class C_0084A2C0 {
public:
    f32 x, y, z;
    virtual ~C_0084A2C0() {}
};
class CO_000DCC90_000D2760 {
public:
    char pad[0xC];
    CO_000DCC90_000D2760(char*);
    ~CO_000DCC90_000D2760();
};
struct O { char pad[0x114]; void* w114; };
struct S { char pad[0x68]; u8 b68; };
extern "C" {
extern char* D_00871AF0;
extern char* D_00871AEC;
extern f32 D_008733A4;
O* func_00164070(S*);
s32 func_00182E50(O*);
s32 func_00184920(O*);
s32 func_001DD5C0(O*);
s32 func_001DD0D0(O*, S*);
UnkSharedPtr func_00163F10(S*, const CO_000DCC90_000D2760&, f32);
s32 func_0016E010(O*, s32);
void func_001843F0(O*);
C_0084A2C0 func_00183250(O*);
C_0084A2C0 func_001835D0(O*);
f32 func_001F9300(const C_0084A2C0&, const C_0084A2C0&);
s32 func_00167510(void*, s32*, f32*, s32);
f32 func_00167660(s32);
void func_0016E2C0(O*, s32);
}
extern "C" void func_0035D780(S* self) {
    O* o = func_00164070(self);
    if (func_00182E50(o) != 0) {
        if (func_00184920(o) != 0 && func_001DD5C0(o) != 0) {
            func_00163F10(self, CO_000DCC90_000D2760(D_00871AF0), 0.0f);
        } else {
            func_00163F10(self, CO_000DCC90_000D2760(D_00871AEC), 0.0f);
        }
        return;
    }
    if (func_001DD0D0(o, self) != 0) return;
    if (func_0016E010(o, 1) != 0) func_001843F0(o);
    f32 d = func_001F9300(func_00183250(o), func_001835D0(o));
    s32 a;
    f32 b;
    f32 lim = func_00167510(o->w114, &a, &b, 0x1C) != 0 ? b * func_00167660(a) : D_008733A4;
    if (d < lim) {
        if (self->b68) {
            func_0016E2C0(o, 6);
            self->b68 = 0;
        }
    }
}
