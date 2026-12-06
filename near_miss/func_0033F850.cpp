// near miss: 50/78, -O0: s0/s2 swapped for inline locals m and r
// flags: -O0 -inline level=8 -Cpp_exceptions off, --symbol CConverse_vfunc02
#include "common.h"
struct W19B { u32 d[4]; };
struct I2 {
    char pad[0x28];
    s32 f28;
    int IsMode4() { int r; s32 m = f28; if (m == 4) r = 1; else r = 0; return r; }
};
extern I2 D_00874500;
extern W19B D_00886A70;
extern I2* D_00872C08;
extern s8 D_00872C04;
extern u8 D_007601B0[];
extern u8 D_007601C0[];
extern "C" void func_000D0230(I2*);
extern "C" void func_000D02D0();
extern "C" void func_00539F80(I2* m, void (*d)(), W19B* b);
extern "C" void func_000D2990(void*, void*, s32, void*, s32);
static inline I2* GetI2() {
    if (!D_00872C08) {
        if (!D_00872C04) {
            func_000D0230(&D_00874500);
            func_00539F80(&D_00874500, func_000D02D0, &D_00886A70);
            D_00872C04 = 1;
        }
        I2* p = &D_00874500;
        D_00872C08 = p;
    }
    return D_00872C08;
}
extern "C" void CConverse_vfunc02(char* self, f32 dt) {
    if (*(u8*)(self + 0x94)) {
        I2* mgr = GetI2();
        if (mgr->IsMode4()) {
            func_000D2990(self + 0x68, self, 0x10, D_007601B0, *(s32*)(self + 0xA4));
        } else {
            func_000D2990(self + 0x68, self, 0xB, D_007601C0, *(s32*)(self + 0xA4));
        }
    }
}
/* CConverse_vfunc02 was func_0033F850 (address 0x0033F850); evidence: analysis/naming/names.csv */
