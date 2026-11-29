#include "common.h"
extern "C" void func_001FA490(void*, void*);
extern "C" void func_001FA090(void*, float, float, float);
extern "C" void func_002AF3C0(void*);
extern "C" void func_00539F80(void*, void*, void*);
extern "C" void func_002AF780(void*, int, void*, int, int);
extern "C" void func_002AF400();
extern char D_0087C600[];
extern char D_00890C28[];
extern char D_00872CEC;
extern void* D_00873234;
extern "C" void func_00378EC0(char* a) {
    char v[0x40];
    func_001FA490(v, a + 0x4D0);
    func_001FA090(v, 3.0f, 3.0f, 3.0f);
    if (D_00873234 == 0) {
        if (D_00872CEC == 0) {
            func_002AF3C0(D_0087C600);
            func_00539F80(D_0087C600, (void*)func_002AF400, D_00890C28);
            D_00872CEC = 1;
        }
        D_00873234 = D_0087C600;
    }
    func_002AF780(D_00873234, 0, v, 0, 1);
    *(unsigned short*)(a + 4) |= 1;
}
