#include "common.h"
struct W19B { u32 d[4]; };
struct S { u32 d[8]; };
extern S D_0087C600;
extern W19B D_00898810;
extern S* D_00873234;
extern s8 D_00872CEC;
extern "C" void func_001F8120(void*);
extern "C" void func_002AF3C0(S*);
extern "C" void func_002AF400();
extern "C" void func_00539F80(S* m, void (*d)(), W19B* b);
extern "C" int func_002AF780(S*, int, void*, int, int);
extern "C" void func_002AFC50(S*, int);
static inline S* get() {
    if (!D_00873234) {
        if (!D_00872CEC) {
            func_002AF3C0(&D_0087C600);
            func_00539F80(&D_0087C600, func_002AF400, &D_00898810);
            D_00872CEC = 1;
        }
        D_00873234 = &D_0087C600;
    }
    return D_00873234;
}
extern "C" void func_004DED10(char* self, int f) {
    func_001F8120(self);
    if (f) {
        if (*(u8*)(self + 0x204) == 2) {
            if (*(int*)(self + 0x208) == -1) {
                *(int*)(self + 0x208) = func_002AF780(get(), 0x131, self + 0xC0, 0, 0);
            }
        }
    } else {
        if (*(int*)(self + 0x208) != -1) {
            func_002AFC50(get(), *(int*)(self + 0x208));
            *(int*)(self + 0x208) = -1;
        }
    }
}
