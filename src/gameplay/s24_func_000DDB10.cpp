#include "common.h"
extern "C" void func_000DCC90(void* l, int x);
extern "C" void BasicString_AssignCStr(void* self, int x);
extern "C" int func_000E3FD0(void* a, int b);
extern "C" int func_000E4140(int a);
extern "C" int func_00108500(int a);
extern "C" int func_000E40A0(int a, int b, int c);
extern "C" void func_001084F0(int a);
extern "C" void func_000E4060(int a);
extern "C" void func_00108680(void* a, int b, int c);
extern "C" void func_000D2760(void* a, int f);
struct L { int flags; int p4; int p8; int pC; L(int x) { func_000DCC90(this, x); } };
extern "C" void NepsModel_vfunc01(char* self, int x) {
    L l(x + 3);
    BasicString_AssignCStr(self, x);
    void* a = (l.flags & 1) ? (void*)l.p8 : (void*)((char*)&l + 1);
    int s1;
    int s0 = func_000E3FD0(a, 1);
    if (s0) {
        s1 = func_000E4140(s0);
        int v = func_00108500(s1);
        *(int*)(self + 0xC) = v;
        if (v) {
            if (func_000E40A0(v, s0, s1) != s1) {
                func_001084F0(*(int*)(self + 0xC));
                *(int*)(self + 0xC) = 0;
            }
        }
        func_000E4060(s0);
    }
    func_00108680(self + 0x10, 0, *(int*)(self + 0xC));
    func_000D2760(&l, -1);
}
/* NepsModel_vfunc01 was func_000DDB10 (address 0x000DDB10); evidence: analysis/naming/names.csv */
