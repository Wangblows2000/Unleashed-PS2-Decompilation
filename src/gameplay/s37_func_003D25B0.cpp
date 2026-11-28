#include "common.h"
extern "C" void* func_00164070();
extern "C" int func_001856C0(void* a, int b);
extern "C" int func_0016E260(void* a);
extern "C" void func_0016E760(void* a, void* b);
extern "C" void func_000DCC90(void* a, void* b);
extern "C" void func_000D2760(void* a, int b);
extern "C" void* D_00871EAC;
extern "C" void* D_00871EB0;
struct L { char b[16]; };
extern "C" void func_003D25B0() {
    void* s = func_00164070();
    if (func_0016E260(s) != 0) {
        L l;
        func_000DCC90(&l, D_00871EB0);
        func_0016E760(s, &l);
        func_000D2760(&l, -1);
    }
    if (func_001856C0(s, 0x36) == 0) {
        L l;
        func_000DCC90(&l, D_00871EAC);
        func_0016E760(s, &l);
        func_000D2760(&l, -1);
    }
}
