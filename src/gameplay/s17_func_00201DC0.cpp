#include "common.h"
class UnkVirt_00201DC0 {
public:
    virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3();
    virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7();
    virtual void d8();
    virtual void v9(int a);
};
class D : public UnkVirt_00201DC0 { public: char pad[0x10]; int f14; u8 f18; };
extern int D_00872F88;
extern "C" void func_00201DC0(D* o, u8 f) {
    if (o->f18 != f) {
        if (f) o->v9(o->f14);
        else o->v9(D_00872F88);
    }
    o->f18 = f;
}
