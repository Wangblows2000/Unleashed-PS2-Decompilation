#include "common.h"
extern "C" void* func_000D6BD0(unsigned int n);
extern "C" void func_000D6BF0(void* p);
void* operator new(unsigned int n) { return func_000D6BD0(n); }
void operator delete(void* p) { func_000D6BF0(p); }
class UnkVirt_002E2220 {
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
    UnkVirt_002E2220* pi_;
    SC() : pi_(0) {}
    ~SC() { if (pi_ != 0) pi_->release(); }
    SC& operator=(const SC& r) {
        UnkVirt_002E2220* tmp = r.pi_;
        if (tmp != pi_) {
            if (tmp != 0) tmp->add_ref_copy();
            if (pi_ != 0) pi_->release();
            pi_ = tmp;
        }
        return *this;
    }
};
struct SP { void* px; SC pn; SP() : px(0) {} };
struct Node {
    void* owner;
    SP a;
    SP b;
    s32 n14;
    Node(void* o, const Node& s) { owner = o; a = s.a; n14 = s.n14; }
};
struct H {
    Node* p;
    H(const H& o) { p = new Node(this, *o.p); }
    ~H() { delete p; }
};
extern "C" void* func_002E2A80(H* h);
extern "C" s32 func_000FDA10(void* p, void* a);
extern "C" int func_002E2220(H* out, const H* in, void* a) {
    H t(*in);
    t.p->n14 = func_000FDA10(func_002E2A80(&t), a);
    out->p = new Node(out, *t.p);
    return 0;
}
