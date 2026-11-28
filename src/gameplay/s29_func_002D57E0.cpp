#include "common.h"
extern char D_0087C600[];
extern char D_00885B00[];
extern "C" void func_002AF400();
extern void* D_00873234;
extern s8 D_00872CEC;
extern "C" void func_002AF3C0(void*);
extern "C" void func_00539F80(void*, void*, void*);
extern "C" void func_002AF780(void*, int, void*, int, int);
extern "C" void func_002D57E0(void* a, void* b) {
    if (!D_00873234) {
        if (!D_00872CEC) {
            func_002AF3C0(D_0087C600);
            func_00539F80(D_0087C600, (void*)func_002AF400, D_00885B00);
            D_00872CEC = 1;
        }
        D_00873234 = D_0087C600;
    }
    func_002AF780(D_00873234, 9, b, 0, 1);
}
