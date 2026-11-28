#include "common.h"
extern void* D_00873234;
extern s8 D_00872CEC;
extern "C" u8 D_0087C600[];
extern "C" u8 D_00890EC0[];
extern "C" void func_002AF3C0(void* a);
extern "C" void func_002AF400();
extern "C" void func_00539F80(void* a, void* b, void* c);
extern "C" void func_002AFA30(void* a, s32 b, void* c);
extern "C" void func_00398170(char* t) {
    if (*(s32*)(t + 0x2AC) == -1) return;
    if (D_00873234 == 0) {
        if (D_00872CEC == 0) {
            func_002AF3C0(D_0087C600);
            func_00539F80(D_0087C600, (void*)func_002AF400, D_00890EC0);
            D_00872CEC = 1;
        }
        D_00873234 = D_0087C600;
    }
    func_002AFA30(D_00873234, *(s32*)(t + 0x2AC), t + 0x1F0);
}
