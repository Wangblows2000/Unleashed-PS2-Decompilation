#include "common.h"
class UnkVirt_002C7FA0 {
public:
    s64 use;
    s64 weak;
    virtual void v0();
    virtual void dispose();
    virtual void destroy();
    void add_ref_copy() { ++use; }
    void weak_release() { if (--weak == 0) destroy(); }
    void release() { if (--use == 0) { dispose(); weak_release(); } }
};
struct SC {
    UnkVirt_002C7FA0* pi;
    SC& operator=(const SC& r) {
        UnkVirt_002C7FA0* tmp = r.pi;
        if (tmp != pi) {
            if (tmp != 0) tmp->add_ref_copy();
            if (pi != 0) pi->release();
            pi = tmp;
        }
        return *this;
    }
};
struct SP { void* px; SC pn; };
extern "C" void func_000FEAD0(void*, const void*);
struct M { u32 w; M& operator=(const M& o) { func_000FEAD0(this, &o); return *this; } };
struct T {
    s32 f0;
    SP a;
    f32 fC, f10, f14, f18;
    s32 f1C;
    SP b;
    u8 f28;
    M f2C;
};
extern "C" T* func_002C7FA0(T* t, const T* o) {
    *t = *o;
    return t;
}
