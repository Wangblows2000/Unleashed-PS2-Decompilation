#include "common.h"
extern "C" u32 D_00870B94;
extern "C" u32 D_00870B9C;
extern "C" void func_000DCC90(void*, u32);
extern "C" void func_00183060(void*, void*);
extern "C" void func_0016E760(void*, void*);
extern "C" void func_000D2760(void*, int);
struct Str18D550 { int a, b, c, d; };
extern "C" void func_0018D550(char* s, int mode) {
    if (*(int*)(s + 0x688)) *(int*)(s + 0x688) = 0;
    switch (mode) {
    case 0: {
        Str18D550 t;
        func_000DCC90(&t, D_00870B9C);
        func_0016E760(s, &t);
        func_000D2760(&t, -1);
        break;
    }
    case 1: {
        Str18D550 t;
        func_000DCC90(&t, D_00870B94);
        func_00183060(s, &t);
        func_000D2760(&t, -1);
        break;
    }
    }
}
