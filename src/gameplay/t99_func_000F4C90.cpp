#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
extern "C" CVector func_000DB420(void*, void*);
struct CB {
    long use;
    long weak;
    virtual ~CB();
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
extern "C" void func_000F4E20(void*, void*);
extern "C" void func_000E9D30(void* pn, void* p, void* q);
struct SC {
    CB* pi;
    SC(void* p) { func_000F4E20(this, p); }
    SC(const SC& r) : pi(r.pi) { if (pi != 0) pi->add_ref(); }
    ~SC() { if (pi != 0) pi->release(); }
};
struct CC_CShakeCameraPlugin {
    char pad[0x14];
    f32 f14;
    f32 f18;
    s32 w1C;
    CVector v20;
    f32 f30;
    char pad34[0xB0 - 0x34];
    CC_CShakeCameraPlugin();
};
typedef CC_CShakeCameraPlugin X;
struct SP {
    X* px;
    SC pn;
    SP(X* p) : px(p), pn(p) { func_000E9D30(&pn, p, p); }
    X* operator->() const { return px; }
};
struct A {
    char pad[0x10];
    f32 f10;
    f32 f14;
    s32 w18;
    char pad1c[4];
    CVector v20;
    f32 f30;
};
extern "C" void func_00168080(void*, SP);
extern "C" void func_000F4C90(char* self, A* a) {
    SP sp(new X);
    sp->f14 = a->f10;
    sp->f18 = a->f14;
    sp->w1C = a->w18;
    func_000DB420(&sp->v20, &a->v20);
    sp->f30 = a->f30;
    func_00168080(self + 0xE0, sp);
}
