#include "common.h"
extern "C" {
extern char D_00874C40[];
extern char D_0087FD90[];
extern char* D_00872CC0;
extern char D_00872C34;
void func_000E1670(void* p);
void func_00539F80(void* a, void (*f)(), void* c);
void func_000E16E0();
void func_000E1890(void* p);
void func_000E18A0(void* p, int a, int b);
}
struct P { char pad[0x120]; int f120; int f124; };
struct O { char pad[0xD0]; P* fD0; unsigned char fD4; };
static inline char* inst() {
    if (!D_00872CC0) {
        if (!D_00872C34) {
            func_000E1670(D_00874C40);
            func_00539F80(D_00874C40, func_000E16E0, D_0087FD90);
            D_00872C34 = 1;
        }
        D_00872CC0 = D_00874C40;
    }
    return D_00872CC0;
}
extern "C" void func_0016E100(O* o) {
    if (!o->fD4) {
        func_000E1890(inst());
    } else {
        P* p = o->fD0;
        int a = p->f120;
        int b = p->f124;
        func_000E18A0(inst(), a, b);
    }
}
