#include "common.h"
struct W19B { u32 d[4]; };
struct S509 { u32 d[8]; };
struct Loc { char b[0x40]; };
extern S509 D_0087C600;
extern W19B D_00898530;
extern S509* D_00873234;
extern s8 D_00872CEC;
extern "C" void func_002AF400();
extern "C" void func_002AF3C0(S509*);
extern "C" void func_00539F80(S509* m, void (*d)(), W19B* b);
extern "C" void func_001FA410(void*);
extern "C" int func_002AF780(S509*, int, void*, int, int);
extern "C" void func_002AFB80(S509*, int, int, int);
#define SING() if (!D_00873234) { if (!D_00872CEC) { func_002AF3C0(&D_0087C600); func_00539F80(&D_0087C600, func_002AF400, &D_00898530); D_00872CEC = 1; } D_00873234 = &D_0087C600; }
extern "C" void func_004C2480() {
    Loc l;
    func_001FA410(&l);
    SING();
    int s0 = func_002AF780(D_00873234, 0x10, &l, 0, 1);
    if (s0 != -1) {
        SING();
        func_002AFB80(D_00873234, s0, 0, 1);
    }
}
