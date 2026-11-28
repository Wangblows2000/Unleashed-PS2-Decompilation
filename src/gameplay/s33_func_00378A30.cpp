#include "common.h"
extern "C" char D_0087C600[];
extern "C" char D_00890C28[];
extern "C" void* D_00873234;
extern "C" s8 D_00872CEC;
extern "C" void func_002AF3C0(void*);
extern "C" void func_002AF400();
extern "C" void func_00539F80(void*, void (*)(), void*);
extern "C" void func_002AFA30(void*, s32, void*);
extern "C" void func_00378A30(char* self) {
    if (*(s32*)(self + 0x5E8) >= 0) {
        if (!D_00873234) {
            if (!D_00872CEC) {
                func_002AF3C0(D_0087C600);
                func_00539F80(D_0087C600, func_002AF400, D_00890C28);
                D_00872CEC = 1;
            }
            D_00873234 = D_0087C600;
        }
        func_002AFA30(D_00873234, *(s32*)(self + 0x5E8), self + 0x4D0);
    }
}
