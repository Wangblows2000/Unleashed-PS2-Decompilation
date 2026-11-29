#include "common.h"
struct V16 { char b[16]; } __attribute__((aligned(16)));
extern "C" int D_0087111C; extern "C" int D_00871124; extern "C" int D_00871120;
extern "C" int func_001856C0(void*, int);
extern "C" void func_000DCC90(void*, int);
extern "C" void func_000D2760(void*, int);
extern "C" void func_0016E600(void*, void*);
extern "C" void func_0016E580(void*, void*);
extern "C" void func_001E7150(void* s, int a) {
    if (func_001856C0(s, 0x30)) {
        if (a == 1) {
            { V16 t; func_000DCC90(&t, D_00871124); func_0016E600(s, &t); func_000D2760(&t, -1); }
            { V16 t; func_000DCC90(&t, D_00871120); func_0016E580(s, &t); func_000D2760(&t, -1); }
        } else {
            V16 t; func_000DCC90(&t, D_0087111C); func_0016E580(s, &t); func_000D2760(&t, -1);
        }
    }
}
