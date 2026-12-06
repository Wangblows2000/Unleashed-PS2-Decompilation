#include "common.h"
struct L;
extern "C" s8 D_00872C2C;
extern "C" char* D_00873264;
extern "C" char D_00874A00[];
extern "C" char D_00886B40[];
extern "C" char D_007EAC80[];
extern "C" void func_002C2510(void*);
extern "C" void func_002C2570(void*, int);
extern "C" void func_00539F80(void*, void*, void*);
extern "C" int func_00119AD0(L*);
extern "C" int sq_throwerror(L*, void*);
extern "C" int func_0030A710(int*, L*, int);
extern "C" int func_0035EB50(void*, int);
extern "C" void func_002C0BE0(void*, int, int);
inline char* inst() {
    if (!D_00873264) {
        if (!D_00872C2C) {
            func_002C2510(D_00874A00);
            func_00539F80(D_00874A00, (void*)func_002C2570, D_00886B40);
            D_00872C2C = 1;
        }
        D_00873264 = D_00874A00;
    }
    return D_00873264;
}
extern "C" int CSoundSq_SqPlayBgm(void* s, L* l) {
    if (func_00119AD0(l) != 2) return sq_throwerror(l, D_007EAC80);
    int v;
    if (!func_0030A710(&v, l, 2)) return sq_throwerror(l, D_007EAC80);
    int id = func_0035EB50(s, v);
    if (id != -1) {
        if (*(void**)(inst() + 8)) func_002C0BE0(*(void**)(inst() + 8), id, 0);
    }
    return 0;
}
/* CSoundSq_SqPlayBgm was func_0035FF00 (address 0x0035FF00); evidence: analysis/naming/names.csv */
