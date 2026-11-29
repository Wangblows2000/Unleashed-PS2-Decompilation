#include "common.h"
struct V3 { f32 x, y, z; };
extern V3 D_0075DEC0;
class UnkVirt_0024BAA0 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual int v7();
};
struct G { u8 p[0x60]; void* f60; };
struct O { u8 p0[0x387]; u8 f387; u8 p1[0x15]; u8 f39D; u8 p2[3]; u8 f3A1; u8 p3[0x4CE]; int f870; };
extern G* D_00872D94;
extern UnkVirt_0024BAA0* D_00872CAC;
extern "C" void func_00508D80(void* a, int b);
extern "C" void func_00508CC0(void* a, int b, int c, int d, V3* e, int f);
extern "C" void func_0024BAA0(O* o) {
    if (o->f387) {
        if (o->f39D) {
            void* s = D_00872D94->f60;
            if (s) {
                if (o->f3A1) {
                    V3 v = D_0075DEC0;
                    func_00508D80(s, D_00872CAC->v7());
                    func_00508CC0(s, 2, o->f870, 0, &v, 0);
                }
            }
        }
    }
}
