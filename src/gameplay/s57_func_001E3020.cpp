#include "common.h"
struct V16 { char b[16]; } __attribute__((aligned(16)));
extern "C" int D_00871068;
extern "C" int func_00184920(void*);
extern "C" int func_00182E50(void*);
extern "C" void func_001856D0(void*, int);
extern "C" void func_001856E0(void*, int);
extern "C" void func_000DCC90(void*, int);
extern "C" void func_0016E760(void*, void*);
extern "C" void func_000D2760(void*, int);
extern "C" void func_001E31E0(void*);
extern "C" int func_001E3020(char* s, f32 a, f32 b) {
    if (func_00184920(s)) {
        *(f32*)(s + 0xD80) = a;
        *(f32*)(s + 0xD84) = b;
        if (!func_00182E50(s)) {
            func_001856D0(s, 0x33);
            V16 t;
            func_000DCC90(&t, D_00871068);
            func_0016E760(s, &t);
            func_000D2760(&t, -1);
        } else {
            func_001856E0(s, 0x33);
            func_001E31E0(s);
        }
    }
    return 1;
}
