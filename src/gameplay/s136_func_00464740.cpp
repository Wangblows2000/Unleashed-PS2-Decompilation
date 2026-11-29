#include "common.h"
struct W19B { u32 d[4]; };
struct S509 { u32 d[8]; };
extern S509 D_0087C600;
extern W19B D_00897E10;
extern S509* D_00873234;
extern s8 D_00872CEC;
extern "C" void func_002AF3C0(S509*);
extern "C" void func_002AF400();
extern "C" void func_00539F80(S509* m, void (*d)(), W19B* b);
extern "C" int func_002AF780(S509*, int, void*, int, int);
extern "C" void func_002AFBD0(S509*, int);
static inline S509* get() {
    if (!D_00873234) {
        if (!D_00872CEC) {
            func_002AF3C0(&D_0087C600);
            func_00539F80(&D_0087C600, func_002AF400, &D_00897E10);
            D_00872CEC = 1;
        }
        D_00873234 = &D_0087C600;
    }
    return D_00873234;
}
extern "C" void func_00464740(char* t, int f) {
    if (f) {
        if (*(int*)(t + 0x264) == -1) {
            *(int*)(t + 0x264) = func_002AF780(get(), 0x11E, t + 0xC0, 0, 0);
        }
    } else {
        if (*(int*)(t + 0x264) != -1) {
            func_002AFBD0(get(), *(int*)(t + 0x264));
            *(int*)(t + 0x264) = -1;
        }
    }
}
