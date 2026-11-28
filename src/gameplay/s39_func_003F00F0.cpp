#include "common.h"
struct O { char p0[0x1E5]; u8 b1E5; u16 f1E6; };
extern "C" void* D_00872F48;
extern "C" int D_0087F7B0[];
extern "C" int D_0087F7C4[];
extern "C" int func_0010D330(int*);
extern "C" void func_001EE020(void*, int);
extern "C" int func_003F00F0(O* s) {
    if (!func_0010D330(D_0087F7B0)) {
        if (D_0087F7C4[0] == 1) {
            s->b1E5 = 3;
            s->f1E6 = 5;
            func_001EE020(D_00872F48, s->f1E6);
            return 1;
        }
    }
    return 0;
}
