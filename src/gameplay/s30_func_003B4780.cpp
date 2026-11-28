#include "common.h"
class UnkVirt_003B4780 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void* v10(); };
extern "C" UnkVirt_003B4780* D_00872CAC;
extern "C" void func_0029DDC0(void* a, void* out, void* in, int w, int h);
struct F2 { f32 x, y; };
extern "C" void func_003B4780(int, F2* out, void* in) {
    void* a = D_00872CAC->v10();
    if (a) {
        func_0029DDC0(a, out, in, 0x200, 0x1C0);
    } else {
        out->x = 0;
        out->y = 0;
    }
}
