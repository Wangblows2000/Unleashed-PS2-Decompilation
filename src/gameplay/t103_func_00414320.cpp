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
    UnkSharedPtr(const UnkSharedPtr& r) : px(r.px), pn(r.pn) {}
};
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
struct M { char b[0x40]; M(const M& o); };
extern "C" void* D_00872F48;
extern "C" char D_007F75D0[];
struct S { char pad[0x20]; char o20[0x28C - 0x20]; f32 f28C; f32 f290; };
extern "C" s32 func_001ED750(void* o, s32 a, s32 b);
extern "C" M func_004145C0(S* s);
extern "C" C_0084A2C0 func_001F9C80(const M& m);
extern "C" C_0084A2C0 func_001F93C0(const C_0084A2C0& v);
extern "C" C_0084A2C0 func_0016F6D0(const C_0084A2C0& v, f32 t);
extern "C" C_0084A2C0 func_0016FF70(const C_0084A2C0& v);
extern "C" C_0084A2C0 func_000DB420(void* out, const C_0084A2C0& src);
extern "C" UnkSharedPtr func_004151B0(const C_0084A2C0& v);
extern "C" void InvokeTargetByIdWithFileLine(void* o, const char* f, s32 line, s32 x, UnkSharedPtr p);
extern "C" void func_00414320(S* s) {
    s32 k = func_001ED750(D_00872F48, 0, 0);
    M m = func_004145C0(s);
    C_0084A2C0 v = func_0016F6D0(func_001F93C0(func_001F9C80(m)), s->f290);
    if (s->f28C <= 0.0f) {
        func_000DB420(&v, func_0016FF70(v));
    }
    UnkSharedPtr r = func_004151B0(v);
    InvokeTargetByIdWithFileLine(s->o20, D_007F75D0, 0x19D, k, r);
}
