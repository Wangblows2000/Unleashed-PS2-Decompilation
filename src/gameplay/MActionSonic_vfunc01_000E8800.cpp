#include "common.h"
class UnkVirt_000E8800 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual s32 v3(); virtual void v4(); virtual void v5(); virtual void v6(); };
struct Fl { char pad[0x40]; s32 f40; };
extern "C" s32 D_008709A4;
extern "C" s32 func_000E8A30(void*);
extern "C" void func_000D93D0(void*);
extern "C" void func_000D0780();
extern "C" s32 func_000D06B0(s32);
extern "C" void func_000E8910(void*);
extern "C" void func_000D0520();
extern "C" void func_000D9250(void*, s32);
static inline bool zero(s32 n) { bool b = n != 0; return b ^ 1; }
extern "C" s32 MActionSonic_vfunc01(UnkVirt_000E8800* self) {
    s32 r = 0;
    self->v6();
    s32 n = D_008709A4;
    while (!zero(n) && r == 0) {
        if (D_008709A4 != 0) {
            r = self->v3();
            D_008709A4--;
        } else {
            r = func_000E8A30(self);
        }
        func_000D93D0(self);
        n--;
    }
    self->v4();
    func_000D0780();
    if (func_000D06B0(0)) {
        func_000E8910(self);
        func_000D0520();
        if (r == 0) r = 3;
        func_000D9250(self, 0xC);
    }
    ((Fl*)self)->f40++;
    return r;
}
/* MActionSonic_vfunc01 was func_000E8800 (address 0x000E8800); evidence: analysis/naming/names.csv */
