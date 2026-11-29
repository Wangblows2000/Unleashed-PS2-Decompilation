#include "common.h"
extern "C" void func_000D0230(void* p);
extern "C" void func_00539F80(void* p, void (*f)(), void* o);
extern "C" void func_000D02D0();
extern "C" void* func_00364F90(void);
extern "C" s32 func_0036CE50(void* p);
extern "C" s32 func_00217530(void* a, void* b, void* c);
extern "C" void func_00469E50(void* p);
extern "C" void func_0046B3D0(void* p);
extern "C" char D_00874500[];
extern "C" char D_00897EE8[];
extern "C" char D_00872C04;
extern "C" char D_007FCCA0[];
extern "C" char D_007FCD20[];
extern "C" char D_007FCD10[];
extern "C" char* D_00872C08;
extern "C" void func_0046DAD0(char* self) {
    const char* names[3] = { D_007FCD20, D_007FCD10, 0 };
    if (D_00872C08 == 0) {
        if (D_00872C04 == 0) {
            func_000D0230(D_00874500);
            func_00539F80(D_00874500, func_000D02D0, D_00897EE8);
            D_00872C04 = 1;
        }
        D_00872C08 = D_00874500;
    }
    s32 isSix = *(s32*)(D_00872C08 + 0x28) == 6;
    if (isSix) func_0036CE50(func_00364F90());
    for (int i = 0; names[i]; i++) {
        if (func_00217530(self + 0x24C, D_007FCCA0, (void*)names[i])) {
            func_00469E50(self);
            func_0046B3D0(self);
        }
    }
}
