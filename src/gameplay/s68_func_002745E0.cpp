#include "common.h"
extern char D_0087C600[];
extern char D_00881230[];
extern "C" void func_002AF400();
extern void* D_00873234;
extern s8 D_00872CEC;
extern "C" void func_002AF3C0(void*);
extern "C" void func_00539F80(void*, void*, void*);
extern "C" int func_002AF780(void*, int, void*, void*, int);
extern "C" int func_00274C50(int, int);
extern "C" void func_001EF2E0(void*);
extern "C" void func_0024A870(void*, int, int);
struct T { char b[0x40]; };
extern "C" void func_002745E0(char* a, char* c) {
    char t[0x40];
    func_001EF2E0(t);
    int s = func_00274C50(*(int*)(c + 0x2774), 2);
    if (s) {
        if (!D_00873234) {
            if (!D_00872CEC) {
                func_002AF3C0(D_0087C600);
                func_00539F80(D_0087C600, (void*)func_002AF400, D_00881230);
                D_00872CEC = 1;
            }
            D_00873234 = D_0087C600;
        }
        func_002AF780(D_00873234, s, t, c, 1);
    }
    func_0024A870(c, 4, 0);
}
