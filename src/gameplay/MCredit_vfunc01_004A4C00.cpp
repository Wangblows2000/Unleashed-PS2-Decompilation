#include "common.h"
class UnkVirt_004A4C00 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual int v3(); virtual void v4(); virtual void v5(); virtual void v6();
};
extern "C" s32 D_008709A4;
extern "C" int func_004A4E50(UnkVirt_004A4C00* p);
extern "C" void func_004A4D00(UnkVirt_004A4C00* p);
extern "C" void func_000D93D0(void* p);
extern "C" void func_000D0780();
extern "C" int func_000D06B0(int a);
extern "C" void func_000D0520();
extern "C" void func_000D9250(void* p, int a);
extern "C" int MCredit_vfunc01(UnkVirt_004A4C00* self) {
    int r = 0;
    self->v6();
    for (u32 n = D_008709A4; (bool)n && r == 0; n--) {
        if (D_008709A4) {
            r = self->v3();
            D_008709A4--;
        } else {
            r = func_004A4E50(self);
        }
        func_000D93D0(self);
    }
    self->v4();
    func_000D0780();
    if (func_000D06B0(0)) {
        func_004A4D00(self);
        func_000D0520();
        if (r == 0) r = 3;
        func_000D9250(self, 0xC);
    }
    return r;
}
/* MCredit_vfunc01 was func_004A4C00 (address 0x004A4C00); evidence: analysis/naming/names.csv */
