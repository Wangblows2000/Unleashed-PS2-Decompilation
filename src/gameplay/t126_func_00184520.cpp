#include "common.h"
class UnkVirt_00184520 {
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
struct SC {
    UnkVirt_00184520* pi_;
    ~SC() { if (pi_ != 0) pi_->release(); }
    SC& operator=(const SC& r) {
        UnkVirt_00184520* tmp = r.pi_;
        if (tmp != pi_) {
            if (tmp != 0) tmp->add_ref_copy();
            if (pi_ != 0) pi_->release();
            pi_ = tmp;
        }
        return *this;
    }
};
struct SP { void* px; SC pn; };
struct S { char p0[0x360]; SP a; SP b; SP c; s32 n378; };
extern "C" SP func_00237630(void* p, int n);
extern "C" void func_00238EC0(void* p, int n);
extern "C" void func_00238FC0(void* p, int n);
extern "C" void func_00184520(S* self, SP* sp, int x, int y, int u, int v) {
    self->a = *sp;
    self->b = func_00237630(sp->px, x);
    self->c = func_00237630(sp->px, y);
    func_00238EC0(self->b.px, u);
    func_00238FC0(self->b.px, v);
    func_00238EC0(self->c.px, u);
    func_00238FC0(self->c.px, v);
    self->n378 = x;
}
