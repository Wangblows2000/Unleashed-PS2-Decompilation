#include "common.h"
extern "C" void func_000D0230(void* p);
extern "C" void func_00539F80(void* p, void (*f)(), void* o);
extern "C" void func_000D02D0();
extern "C" void* func_00364F90(void);
extern "C" s32 func_0036CE50(void* p);
extern "C" char D_00874500[];
extern "C" char D_00897EE8[];
extern "C" char D_00872C04;
extern "C" char* D_00872C08;
extern "C" u8 func_0046DA20(u8* self) {
    if (D_00872C08 == 0) {
        if (D_00872C04 == 0) {
            func_000D0230(D_00874500);
            func_00539F80(D_00874500, func_000D02D0, D_00897EE8);
            D_00872C04 = 1;
        }
        D_00872C08 = D_00874500;
    }
    s32 isSix = *(s32*)(D_00872C08 + 0x28) == 6;
    if (isSix) {
        return func_0036CE50(func_00364F90()) != 0;
    }
    return self[0x70] != 0;
}
