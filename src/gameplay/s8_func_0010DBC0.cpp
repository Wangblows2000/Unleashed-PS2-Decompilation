#include "common.h"
extern "C" void func_000D0230(void*);
extern "C" void func_000D02D0();
extern "C" void func_00539F80(void*, void*, void*);
extern "C" void func_000D0320(void*, int, int);
extern char D_00874500[];
extern char D_0087F898[];
extern void* D_00872C08;
extern char D_00872C04;
extern "C" int func_0010DBC0(char* self) {
    if (!D_00872C08) {
        if (!D_00872C04) {
            func_000D0230(D_00874500);
            func_00539F80(D_00874500, (void*)func_000D02D0, D_0087F898);
            D_00872C04 = 1;
        }
        D_00872C08 = D_00874500;
    }
    func_000D0320(D_00872C08, 0x1F, 0x13);
    *(int*)(self + 0xC4) = 1; return 1;
}
