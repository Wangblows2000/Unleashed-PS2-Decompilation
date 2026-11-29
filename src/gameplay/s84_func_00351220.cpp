#include "common.h"
struct O { char pad[4]; u16 fl; };
extern "C" void* func_002A6730(s32 a, void* b);
extern "C" void func_002AF3C0(void* p);
extern "C" void func_00539F80(void* p, void* a, void* b);
extern "C" void func_002AF780(void* p, s32 a, void* b, s32 c, s32 d);
extern "C" void func_00350DB0(void* o, s32 k);
extern "C" u8 D_0087C600[];
extern "C" u8 D_002AF400[];
extern "C" u8 D_00886AC0[];
extern "C" void* D_00873234;
extern "C" s8 D_00872CEC;
static inline void* get() {
    if (!D_00873234) {
        if (!D_00872CEC) {
            func_002AF3C0(D_0087C600);
            func_00539F80(D_0087C600, D_002AF400, D_00886AC0);
            D_00872CEC = 1;
        }
        D_00873234 = D_0087C600;
    }
    return D_00873234;
}
extern "C" s32 func_00351220(O* o, void* b) {
    if (o->fl & 1) return 0;
    if (func_002A6730(0xB, *(void**)((u8*)b + 0x10))) {
        func_002AF780(get(), 0x11C, (u8*)o + 0xC0, 0, 1);
        func_00350DB0(o, 0);
        func_00350DB0(o, 2);
        o->fl |= 1;
    }
    return 1;
}
