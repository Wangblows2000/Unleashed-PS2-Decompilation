#include "common.h"
extern "C" void func_001F94C0(void* p);
extern "C" void func_001F9760(void* d, const void* s);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0() { func_001F94C0(this); }
    C_0084A2C0(const C_0084A2C0& s) { func_001F9760(this, &s); }
    virtual ~C_0084A2C0() {}
};
typedef C_0084A2C0 C;
class CB {
public:
    s64 use;
    s64 weak;
    virtual void v0();
    virtual void dispose();
    virtual void destroy();
    void add_ref() { use++; }
    void release() {
        if (--use == 0) {
            dispose();
            if (--weak == 0) destroy();
        }
    }
};
struct SC {
    CB* pi;
    SC(const SC& o) : pi(o.pi) { if (pi) pi->add_ref(); }
    ~SC() { if (pi) pi->release(); }
};
struct SP { void* px; SC pn; };
extern "C" {
s32 func_001ED750(void* p, s32 a, s32 b);
SP func_001E9100(C* v);
void InvokeTargetByIdWithFileLine(void* p, const char* s, s32 n, s32 h, SP sp);
extern void* D_00872F48;
extern char D_007ECBD0[];
C func_00378D00(char* o) {
    C v;
    s32 h = func_001ED750(D_00872F48, 0, 0);
    {
        SP sp = func_001E9100(&v);
        InvokeTargetByIdWithFileLine(o + 0x20, D_007ECBD0, 0x9D, h, sp);
    }
    v.y += 0.5f;
    return v;
}
}
