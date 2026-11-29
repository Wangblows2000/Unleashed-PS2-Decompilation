#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" void* D_00873234;
extern "C" s8 D_00872CEC;
extern "C" char D_0087C600[];
extern "C" char D_00897840[];
extern "C" void func_001FA490(void*, void*);
extern "C" C_0084A2C0 func_0042A990(int);
extern "C" void func_001FA070(void*, C_0084A2C0*);
extern "C" void func_002AF3C0(void*);
extern "C" void func_002AF400();
extern "C" void func_00539F80(void*, void (*)(), void*);
extern "C" int func_002AF780(void*, int, void*, int, int);
extern "C" void func_002AFC50(void*, int);
static inline void* inst() {
    if (D_00873234 == 0) {
        if (D_00872CEC == 0) {
            func_002AF3C0(D_0087C600);
            func_00539F80(D_0087C600, func_002AF400, D_00897840);
            D_00872CEC = 1;
        }
        D_00873234 = D_0087C600;
    }
    return D_00873234;
}
extern "C" void func_0042B930(char* self, int f) {
    if (f) {
        if (*(u8*)(self + 0x224) == 0 && *(int*)(self + 0x220) == -1) {
            char b[0x40];
            func_001FA490(b, self + 0xC0);
            {
                C_0084A2C0 t = func_0042A990(*(int*)(self + 0x19C));
                func_001FA070(b, &t);
            }
            *(int*)(self + 0x220) = func_002AF780(inst(), 0xFF, b, 0, 0);
        }
    } else {
        if (*(int*)(self + 0x220) != -1) {
            func_002AFC50(inst(), *(int*)(self + 0x220));
            *(int*)(self + 0x220) = -1;
        }
    }
}
