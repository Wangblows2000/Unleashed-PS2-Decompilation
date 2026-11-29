#include "common.h"
class UnkVirt_00236040 {
public:
    long use_count_;
    long weak_count_;
    virtual ~UnkVirt_00236040();
    virtual void dispose();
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
struct SC {
    UnkVirt_00236040* pi_;
    ~SC() { if (pi_ != 0) pi_->release(); }
    SC& operator=(const SC& r) {
        UnkVirt_00236040* tmp = r.pi_;
        if (tmp != pi_) {
            if (tmp != 0) tmp->add_ref_copy();
            if (pi_ != 0) pi_->release();
            pi_ = tmp;
        }
        return *this;
    }
};
struct SP {
    void* px;
    SC pn;
};
struct Vec { s32 x0; s32 size; SP* data; };
extern "C" SP* func_00236040(Vec* v, SP* first, SP* last) {
    if (first == last) return first;
    SP* end = v->data + v->size;
    s32 n = end - last;
    if (n != 0) {
        SP* s;
        SP* d = first;
        for (s = last; s < end; s++, d++) *d = *s;
    }
    for (SP* p = first + n; p < end; p++) {
        p->~SP();
    }
    v->size -= last - first;
    return first;
}
