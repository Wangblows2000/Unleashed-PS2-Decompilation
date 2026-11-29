#include "common.h"
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~C_0084A2C0() {}
};
struct CB {
    long use;
    long weak;
    virtual ~CB();
    virtual void dispose();
    virtual void destroy();
    void release() {
        if (--use == 0) {
            dispose();
            if (--weak == 0) destroy();
        }
    }
};
struct SC {
    CB* pi;
    SC(const SC& r) : pi(r.pi) { if (pi) pi->use++; }
    ~SC() { if (pi) pi->release(); }
};
struct SP {
    void* px;
    SC pn;
};
struct T {
    char pad0[0x20]; char f20[0xA0]; char fC0[0xDC];
    f32 f19C, f1A0, f1A4; char f1A8[4]; int f1AC;
};
extern "C" int func_001F8300(C_0084A2C0* v, void* p);
extern "C" SP func_004F5DE0(void* p);
extern "C" void func_0010BEE0(void* a, const char* n, int b, int c, SP sp);
extern "C" char D_00815010[];
extern "C" void func_004F5C80(T* t) {
    C_0084A2C0 v(t->f19C, t->f1A0, t->f1A4);
    if (func_001F8300(&v, t->fC0)) {
        if (t->f1AC == 0) {
            t->f1AC = 1;
            SP sp = func_004F5DE0(t->f1A8);
            func_0010BEE0(t->f20, D_00815010, 0x4B, 6, sp);
        }
    } else {
        t->f1AC = 0;
    }
}
