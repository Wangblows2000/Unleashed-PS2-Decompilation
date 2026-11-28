#include "common.h"
extern "C" int func_001856C0(void* p, int n);
extern "C" void func_001856E0(void* p, int n);
extern "C" void func_000DCC90(void* d, int a);
extern "C" void func_0016E570(void* p, void* q);
extern "C" void func_000D2760(void* p, int f);
extern int D_0087110C;
struct Bs { char pad[0x10]; Bs(int a) { func_000DCC90(this, a); } };
extern "C" int func_001E42E0(void* self) {
    if (func_001856C0(self, 0x57) != 0) {
        Bs b(D_0087110C);
        func_0016E570(self, &b);
        func_000D2760(&b, -1);
        func_001856E0(self, 0x57);
    }
    return 1;
}
