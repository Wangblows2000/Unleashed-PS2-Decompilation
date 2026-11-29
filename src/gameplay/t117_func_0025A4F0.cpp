#include "common.h"
class CB {
public:
    s64 use;
    s64 weak;
    virtual void v0();
    virtual void dispose();
    virtual void destroy();
    void add_ref_copy() { ++use; }
    void weak_release() { if (--weak == 0) destroy(); }
    void release() {
        if (--use == 0) {
            dispose();
            weak_release();
        }
    }
};
struct SC {
    CB* pi;
    SC() : pi(0) {}
    SC(const SC& r) : pi(r.pi) { if (pi != 0) pi->add_ref_copy(); }
    ~SC() { if (pi != 0) pi->release(); }
    SC& operator=(const SC& r) {
        CB* tmp = r.pi;
        if (tmp != pi) {
            if (tmp != 0) tmp->add_ref_copy();
            if (pi != 0) pi->release();
            pi = tmp;
        }
        return *this;
    }
};
struct R {
    s32 v;
    SC pn;
    R() : v(0) {}
};
extern "C" R func_0025A8A0(void* e, void* x);
struct Arr { u32 n; char* data; };
extern "C" R func_0025A4F0(Arr* arr, void* x) {
    R res;
    for (u32 i = 0; i < arr->n; i++) {
        res = func_0025A8A0(arr->data + i * 0x90, x);
        if (res.v) return res;
    }
    return res;
}
