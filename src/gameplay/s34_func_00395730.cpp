#include "common.h"
extern void* D_00873234;
extern s8 D_00872CEC;
extern "C" u8 D_0087C600[];
extern "C" u8 D_00890E60[];
extern "C" void func_002AF3C0(void* a);
extern "C" void func_002AF400();
extern "C" void func_00539F80(void* a, void* b, void* c);
extern "C" void func_002AF780(void* a, s32 b, void* c, s32 d, s32 e);
extern "C" void func_00395730(char* t) {
    if (D_00873234 == 0) {
        if (D_00872CEC == 0) {
            func_002AF3C0(D_0087C600);
            func_00539F80(D_0087C600, (void*)func_002AF400, D_00890E60);
            D_00872CEC = 1;
        }
        D_00873234 = D_0087C600;
    }
    func_002AF780(D_00873234, 0x10D, t + 0xC0, 0, 1);
}
