#include "common.h"
class UnkVirt_004813F0 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual int v3(); virtual void v4(); virtual void v5(); virtual void v6();
};
extern "C" s32 D_008709A4;
extern "C" int func_00481590(UnkVirt_004813F0* p);
extern "C" void func_004814F0(UnkVirt_004813F0* p);
extern "C" void func_000D93D0(void* p);
extern "C" void func_000D0780();
extern "C" int func_000D06B0(int a);
extern "C" void func_000D0520();
extern "C" void func_000D9250(void* p, int a);
extern "C" int MSaveMain_vfunc01(UnkVirt_004813F0* self) {
    int r = 0;
    self->v6();
    for (u32 n = D_008709A4; (bool)n && r == 0; n--) {
        if (D_008709A4) {
            r = self->v3();
            D_008709A4--;
        } else {
            r = func_00481590(self);
        }
        func_000D93D0(self);
    }
    self->v4();
    func_000D0780();
    if (func_000D06B0(0)) {
        func_004814F0(self);
        func_000D0520();
        if (r == 0) r = 3;
        func_000D9250(self, 0xC);
    }
    return r;
}
/* MSaveMain_vfunc01 was func_004813F0 (address 0x004813F0); evidence: analysis/naming/names.csv */
