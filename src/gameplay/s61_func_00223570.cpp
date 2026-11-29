#include "common.h"
extern "C" void func_000FDEA0(void* d, void* a, void* s);
extern "C" int func_00223510(void* p, unsigned int i);
extern "C" int func_002233C0(int v);
extern "C" void func_00223330(void* d, int a, int b, int c);
extern "C" int func_00223460(void* p);
extern "C" void func_00222FC0(void* s, int v);
extern "C" void func_000D2760(void* d, int f);
extern "C" unsigned int func_00223300(void* p);
extern "C" void func_000D2030(void* d, int f);
extern "C" u8 D_007C5C20[];
extern "C" void func_00223570(void* self, void* a1) {
    char l[16];
    func_000FDEA0(l, a1, D_007C5C20);
    for (unsigned int i = 0; i < func_00223300(l); i++) {
        char t[16];
        int s0 = func_00223510(l, i);
        func_00223330(t, s0, 0, func_002233C0(func_00223510(l, i)) - 5);
        func_00222FC0(self, func_00223460(t));
        func_000D2760(t, -1);
    }
    func_000D2030(l, -1);
}
