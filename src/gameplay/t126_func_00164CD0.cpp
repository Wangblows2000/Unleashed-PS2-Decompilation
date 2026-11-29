#include "common.h"
class UnkVirt_00164CD0_C {
public:
    long use_count_;
    long weak_count_;
    virtual void v0();
    virtual void dispose();
    virtual void destroy();
    void add_ref_copy() { ++use_count_; }
    void release() {
        if (--use_count_ == 0) {
            dispose();
            weak_release();
        }
    }
    void weak_release() { if (--weak_count_ == 0) destroy(); }
};
template<class Y> inline void sw(Y& a, Y& b) { Y t = a; a = b; b = t; }
struct SC {
    UnkVirt_00164CD0_C* pi_;
    SC() : pi_(0) {}
    ~SC() { if (pi_ != 0) pi_->release(); }
    SC& operator=(const SC& r) {
        UnkVirt_00164CD0_C* tmp = r.pi_;
        if (tmp != pi_) {
            if (tmp != 0) tmp->add_ref_copy();
            if (pi_ != 0) pi_->release();
            pi_ = tmp;
        }
        return *this;
    }
    void swap(SC& r) { sw(pi_, r.pi_); }
};
template<class X> struct SP {
    X* px;
    SC pn;
    SP() : px(0) {}
    void swap(SP& o) { sw(px, o.px); pn.swap(o.pn); }
    void reset() { SP().swap(*this); }
};
class UnkVirt_00164CD0 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    char pad4[0x20];
    f32 f24;
    char pad28[0x28];
    SP<UnkVirt_00164CD0> sp50;
};
typedef UnkVirt_00164CD0 O;
struct T {
    f32 w0;
    f32 dur4;
    f32 t8;
    s32 modeC;
    SP<T> child;
    SP<O> obj;
};
extern "C" int func_00164CD0(f32 dt, T* s, const SP<O>& o) {
    s->t8 += dt;
    f32 r;
    if (s->dur4 <= 0.0f) {
        r = 1.0f;
    } else {
        r = s->t8 / s->dur4;
        if (!(r < 1.0f)) r = 1.0f;
    }
    if (s->obj.px) s->obj.px->f24 = 0.0f;
    if (s->child.px) {
        s->child.px->w0 = (1.0f - r) * s->w0;
        if (!func_00164CD0(dt, s->child.px, s->obj)) s->child.reset();
    }
    if (s->obj.px) s->obj.px->f24 = s->obj.px->f24 + r * s->w0;
    if (s->w0 <= 0.0f) {
        if (s->modeC == 0) {
            O* p = s->obj.px;
            if (p) {
                p->sp50.px = o.px;
                p->sp50.pn = o.pn;
                s->obj.px->v6();
                s->obj.px->sp50.reset();
            }
        } else if (s->modeC == 1 && s->obj.px) {
            s->obj.px->v7();
        }
        return 0;
    }
    return 1;
}
