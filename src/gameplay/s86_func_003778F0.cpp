#include "common.h"
extern "C" void* func_00164070();
extern "C" int func_0016E260(void*);
extern "C" float func_0016E3B0(void*);
extern "C" void func_000DCC90(void*, int);
extern "C" void func_0016E760(void*, void*);
extern "C" void func_000D2760(void*, int);
extern "C" void func_001832D0(void*, void*);
extern "C" void func_00176D90(void*);
extern int D_00871B5C;
extern char D_007C2DD0[];
extern "C" void func_003778F0(unsigned char* a) {
    char t[16];
    char u[16];
    void* s = func_00164070();
    if (a[0x74]) {
        if (func_0016E260(s)) {
            func_000DCC90(t, D_00871B5C);
            func_0016E760(s, t);
            func_000D2760(t, -1);
            return;
        }
    } else {
        if (!(func_0016E3B0(s) < 52.0f)) func_001832D0(s, D_007C2DD0);
        if (func_0016E260(s)) {
            func_000DCC90(u, D_00871B5C);
            func_0016E760(s, u);
            func_000D2760(u, -1);
            return;
        }
    }
    func_00176D90(a);
}
