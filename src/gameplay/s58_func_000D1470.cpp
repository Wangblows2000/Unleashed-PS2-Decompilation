#include "common.h"
struct B1 { u32 d[4]; };
struct S1 { u32 d[10]; int f28; };
extern S1 D_00874500;
extern B1 D_00877218;
extern S1* D_00872C08;
extern s8 D_00872C04;
extern "C" void func_000D0230(S1*);
extern "C" void func_000D02D0();
extern "C" void func_000D0320(S1*, int, int);
extern "C" void func_000D8640(int);
extern "C" void func_00539F80(S1* m, void (*d)(), B1* b);
inline S1* getS() {
    if (!D_00872C08) {
        if (!D_00872C04) {
            func_000D0230(&D_00874500);
            func_00539F80(&D_00874500, func_000D02D0, &D_00877218);
            D_00872C04 = 1;
        }
        D_00872C08 = &D_00874500;
    }
    return D_00872C08;
}
extern "C" void func_000D1470(int a, int n) {
    S1* p = getS();
    func_000D0320(getS(), 0x20, p->f28);
    func_000D0320(getS(), 0x1E, n);
    func_000D8640(n);
}
