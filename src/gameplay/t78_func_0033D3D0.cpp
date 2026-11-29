#include "common.h"
class UnkVirt_0033D3D0 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6();
};
struct S_0033D3D0 { UnkVirt_0033D3D0* p0; };
extern "C" s32 D_008709A4;
extern "C" int func_0033D4D0(S_0033D3D0* p);
extern "C" int func_0033D630(S_0033D3D0* p);
extern "C" void func_0033D700(S_0033D3D0* p);
extern "C" void* func_0043CDC0();
extern "C" void func_0043CDD0(void* p);
extern "C" void func_000D93D0(void* p);
extern "C" void func_000D0780();
extern "C" int func_000D06B0(int a);
extern "C" void func_000D0520();
extern "C" void func_000D9250(void* p, int a);
extern "C" int func_0033D3D0(S_0033D3D0* self) {
    int r = 0;
    self->p0->v6();
    for (u32 n = D_008709A4; (bool)n && r == 0; n--) {
        if (D_008709A4) {
            r = func_0033D4D0(self);
            D_008709A4--;
        } else {
            r = func_0033D630(self);
        }
        func_000D93D0(self->p0);
    }
    func_0033D700(self);
    func_000D0780();
    if (func_000D06B0(0) && r == 0) {
        func_0043CDD0(func_0043CDC0());
        r = 3;
        func_000D0520();
        func_000D9250(self->p0, 0xC);
    }
    return r;
}
