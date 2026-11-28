#include "common.h"
struct M { char pad[0x2C]; s32 f; };
extern "C" char D_00874500[];
extern "C" char D_00890C18[];
extern "C" M* D_00872C08;
extern "C" s8 D_00872C04;
extern "C" void func_000D0230(void*);
extern "C" void func_000D02D0();
extern "C" void func_00539F80(void*, void (*)(), void*);
extern "C" void* func_003207B0();
extern "C" void func_00320790(void*, s32);
extern "C" void func_003686A0(void* self, s16 k) {
    if (!D_00872C08) {
        if (!D_00872C04) {
            func_000D0230(D_00874500);
            func_00539F80(D_00874500, func_000D02D0, D_00890C18);
            D_00872C04 = 1;
        }
        D_00872C08 = (M*)D_00874500;
    }
    D_00872C08->f = k;
    if (func_003207B0()) func_00320790(func_003207B0(), k);
}
