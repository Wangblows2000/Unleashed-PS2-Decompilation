#include "common.h"
struct W19B { u32 d[4]; };
struct W19M { u32 d[8]; };
extern W19M D_0087C600;
extern W19B D_008802C0;
extern W19M* D_00873234;
extern s8 D_00872CEC;
extern "C" void func_002AF3C0(W19M* m);
extern "C" void func_002AF400();
extern "C" void func_00539F80(W19M* m, void (*d)(), W19B* b);
extern "C" void func_002AF8B0(W19M* m, f32 a);
extern "C" void func_001ED9D0(u8* s, f32 a) {
    if (!s[0x174]) return;
    if (!D_00873234) {
        if (!D_00872CEC) {
            func_002AF3C0(&D_0087C600);
            func_00539F80(&D_0087C600, func_002AF400, &D_008802C0);
            D_00872CEC = 1;
        }
        D_00873234 = &D_0087C600;
    }
    func_002AF8B0(D_00873234, a);
}
