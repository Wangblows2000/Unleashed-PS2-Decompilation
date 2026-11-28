#include "common.h"
extern "C" int func_001856C0(void* p, int n);
extern "C" void func_000DCC90(void* d, int a);
extern "C" void func_0016E5F0(void* p, void* q);
extern "C" void func_0016E580(void* p, void* q);
extern "C" void func_000D2760(void* p, int f);
extern int D_00871124;
extern int D_00871074;
struct Bs { char pad[0x10]; Bs(int a) { func_000DCC90(this, a); } };
extern "C" void func_001E7210(void* self, int k) {
    if (func_001856C0(self, 0x30) != 0) {
        if (k == 1) {
            Bs b(D_00871124);
            func_0016E5F0(self, &b);
            func_000D2760(&b, -1);
        }
        Bs c(D_00871074);
        func_0016E580(self, &c);
        func_000D2760(&c, -1);
    }
}
