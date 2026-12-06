#include "common.h"
class UnkVirt_003D4800 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual s32 v3(); virtual void v4(); virtual void v5(); virtual void v6(); };
extern "C" s32 D_008709A4;
extern "C" s32 func_003D4A00(void*);
extern "C" void func_000D93D0(void*);
extern "C" void func_000D0780();
extern "C" s32 func_000D06B0(s32);
extern "C" void func_000D0520();
extern "C" void func_000D9250(void*, s32);
static inline bool zero(s32 n) { bool b = n != 0; return b ^ 1; }
extern "C" s32 MScenario_vfunc01(UnkVirt_003D4800* self) {
    s32 r = 0;
    self->v6();
    s32 n = D_008709A4;
    while (!zero(n) && r == 0) {
        if (D_008709A4 != 0) {
            r = self->v3();
            D_008709A4--;
        } else {
            r = func_003D4A00(self);
        }
        func_000D93D0(self);
        n--;
    }
    self->v4();
    func_000D0780();
    if (func_000D06B0(0)) {
        func_000D0520();
        if (r == 0) r = 3;
        func_000D9250(self, 0xC);
    }
    return r;
}
/* MScenario_vfunc01 was func_003D4800 (address 0x003D4800); evidence: analysis/naming/names.csv */
