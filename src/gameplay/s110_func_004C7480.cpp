#include "common.h"
extern "C" char D_0087C600[];
extern "C" char D_00898600[];
extern "C" void* D_00873234;
extern "C" s8 D_00872CEC;
extern "C" void func_002AF3C0(void*);
extern "C" void func_002AF400();
extern "C" void func_00539F80(void*, void (*)(), void*);
extern "C" s32 func_002AF780(void*, int, void*, int, int);
inline void* getS() {
    if (!D_00873234) {
        if (!D_00872CEC) {
            func_002AF3C0(D_0087C600);
            func_00539F80(D_0087C600, func_002AF400, D_00898600);
            D_00872CEC = 1;
        }
        D_00873234 = D_0087C600;
    }
    return D_00873234;
}
extern "C" void func_002AFAE0(void*, s32, bool);
extern "C" void func_004C7480(char* self, u32 on) {
    s32 i;
    bool off = !on;
    for (i = 0; i < 3; i++) {
        s32* p = (s32*)(self + (i << 2) + 0x1B0);
        if (*p != -1) {
            func_002AFAE0(getS(), *p, off);
        }
    }
}
