#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
struct Cnt {
    long use_count_;
    long weak_count_;
    virtual ~Cnt();
    virtual void dispose();
    virtual void destroy();
    void release() {
        if (--use_count_ == 0) {
            dispose();
            if (--weak_count_ == 0) destroy();
        }
    }
};
struct SC {
    Cnt* pi_;
    SC(const SC& r) : pi_(r.pi_) { if (pi_ != 0) ++pi_->use_count_; }
    ~SC() { if (pi_ != 0) pi_->release(); }
};
struct SP {
    void* px;
    SC pn;
    void* get() const { return px; }
};
extern "C" {
SP func_001847F0(void* s);
SP func_00184820(void* s);
C_0084A2C0 func_0016DE60(void* s);
f32 func_00238B10(void* p, const C_0084A2C0& v, f32 k);
void func_002384D0(void* p, f32 f);
s32 func_00238B30(void* p);
f32 func_00238B40(void* p, s32 a, const C_0084A2C0& v);
}
static inline f32 W(void* cp, void* dp, const C_0084A2C0& w) { return func_00238B40(cp, func_00238B30(dp), w); }
extern "C" void func_00184930(void* self) {
    f32 f;
    {
        SP a = func_001847F0(self);
        f = func_00238B10(a.px, func_0016DE60(self), 1.0f);
    }
    {
        SP b = func_001847F0(self);
        func_002384D0(b.px, f);
    }
    {
        SP c = func_00184820(self);
        SP d = func_001847F0(self);
        f = func_00238B40(c.get(), func_00238B30(d.get()), func_0016DE60(self));
    }
    {
        SP e = func_00184820(self);
        func_002384D0(e.px, f);
    }
}
