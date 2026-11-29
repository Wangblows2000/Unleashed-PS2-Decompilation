#include "common.h"
struct W19B { u32 d[4]; };
struct S509 { u32 d[8]; };
struct V { char pad[0x40]; };
extern S509 D_0087C600;
extern W19B D_00898280;
extern S509* D_00873234;
extern s8 D_00872CEC;
extern "C" void func_002AF3C0(S509*);
extern "C" void func_002AF400();
extern "C" void func_00539F80(S509* m, void (*d)(), W19B* b);
extern "C" void func_002AFC50(S509*, int);
extern "C" int func_002AF780(S509*, int, V*, int, int);
extern "C" void func_0049F3B0(char*, V*);
static inline S509* get() {
    if (!D_00873234) {
        if (!D_00872CEC) {
            func_002AF3C0(&D_0087C600);
            func_00539F80(&D_0087C600, func_002AF400, &D_00898280);
            D_00872CEC = 1;
        }
        D_00873234 = &D_0087C600;
    }
    return D_00873234;
}
extern "C" void func_0049EB10(char* self, int a) {
    if (a) {
        V v;
        if (*(int*)(self + 0x140C) != -1) {
            func_002AFC50(get(), *(int*)(self + 0x140C));
            *(int*)(self + 0x140C) = -1;
        }
        func_0049F3B0(self, &v);
        int s = *(int*)(self + 0xD0);
        *(int*)(self + 0x140C) = func_002AF780(get(), 0xEE, &v, s, 0);
        *(int*)(self + 0x1414) = 0;
    } else {
        if (*(int*)(self + 0x140C) != -1) {
            func_002AFC50(get(), *(int*)(self + 0x140C));
            *(int*)(self + 0x140C) = -1;
        }
    }
}
