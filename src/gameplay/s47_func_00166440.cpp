#include "common.h"
extern "C" {
extern char D_0084B350[];
extern char D_0084B340[];
extern char D_0084A6A0[];
extern char D_007AD450[];
int func_00681AF0(void* s);
void* func_000D6BE0(int n);
void RefCountedPtr_ConstructFromRaw(void* p, void* q);
void func_006819D8(void* d, void* s);
void func_000D15C0(void* p);
void func_00160490(void* p, int f);
struct L { void* volatile vp; void* m; } __attribute__((aligned(16)));
static inline bool emp(int* t) { bool r = !*t; return r; }
typedef void (*VF2)(void*, void*);
void BoostFunction_InvokeChecked_SelfArg(int* self, int* t) {
    if (emp(t)) {
        L l;
        void** p = &l.m;
        l.vp = D_0084B350;
        int n = func_00681AF0(D_007AD450);
        RefCountedPtr_ConstructFromRaw(p, func_000D6BE0(n + 1));
        func_006819D8(*p, D_007AD450);
        l.vp = D_0084B340;
        func_000D15C0(&l);
        l.vp = D_0084B350;
        func_00160490(p, -1);
        l.vp = D_0084A6A0;
    }
    (*(VF2**)t)[1](self, t + 1);
}
}
/* BoostFunction_InvokeChecked_SelfArg was func_00166440 (address 0x00166440); evidence: analysis/naming/names.csv */
