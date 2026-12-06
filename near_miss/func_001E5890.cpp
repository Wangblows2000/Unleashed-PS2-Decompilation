// near miss: 54/67, shared_ptr reset: original reloads px before pn swap
#include "common.h"
class CB_001E5890 {
public:
    s64 use;
    s64 weak;
    virtual void v0();
    virtual void dispose();
    virtual void destroy();
    void release() {
        if (--use == 0) {
            dispose();
            if (--weak == 0) destroy();
        }
    }
};
template <class T> inline void sw(T& a, T& b) {
    T t = a;
    a = b;
    b = t;
}
struct SC_001E5890 {
    CB_001E5890* pi;
    SC_001E5890() : pi(0) {}
    ~SC_001E5890() { if (pi != 0) pi->release(); }
    void swap(SC_001E5890& r) {
        CB_001E5890* t = r.pi;
        r.pi = pi;
        pi = t;
    }
};
struct SP_001E5890 {
    void* px;
    SC_001E5890 pn;
    SP_001E5890() : px(0), pn() {}
    void swap(SP_001E5890& o) {
        pn.swap(o.pn);
        sw(px, o.px);
    }
    void reset() { SP_001E5890().swap(*this); }
};
struct S_001E5890 {
    char pad0[0xDC8];
    SP_001E5890 sp;
    bool mDD0;
    char pad1[3];
    s32 mDD4;
    char pad2[0xEA4 - 0xDD8];
    s32 mEA4;
    bool active() { if (sp.px) return mDD0; return false; }
};
extern "C" void func_001E3810(S_001E5890*);
extern "C" s32 func_001E6A50(S_001E5890*);
extern "C" void func_001E5D20(S_001E5890*, f32);
extern "C" s32 func_00184920(S_001E5890*);
extern "C" void func_00184850(S_001E5890*, s32);
extern "C" void func_001E5890(S_001E5890* self, f32 v) {
    if (self->active()) func_001E3810(self);
    if (func_001E6A50(self)) func_001E5D20(self, v);
    if (self->sp.px) {
        if (self->sp.px) {
            self->sp.reset();
            func_00184850(self, func_00184920(self));
            self->mEA4 = 0;
            self->mDD4 = 0;
        }
    }
}
