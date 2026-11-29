#include "common.h"
class CO_00286410_00286430 { public: CO_00286410_00286430(); ~CO_00286410_00286430(); };
extern "C" void func_002865A0(void* p, s32 v);
class C_00850390 : public CO_00286410_00286430 { public: C_00850390() { func_002865A0(this, 0); } C_00850390(const C_00850390&); virtual ~C_00850390() {} s32 a; };
class C_00850380 : public CO_00286410_00286430 { public: C_00850380() { func_002865A0(this, 0); } C_00850380(const C_00850380&); virtual ~C_00850380() {} s32 a; };
extern "C" {
C_00850390 func_002843D0(void* o, void* a);
C_00850380 func_00287870(void* v, void* b);
void func_00286620(void* d, const void* s);
s32 func_00286520(void* p);
void* func_002864C0(void* p);
void func_000D6480(s32 n);
void func_000D64A0();
void func_00282910(void* v, void* c);
}
extern "C" void func_00218D20(void** self, void* a, void* b, void* c) {
    C_00850390 p1;
    C_00850380 p2;
    if (*self == 0) return;
    {
        C_00850390 t = func_002843D0(*self, a);
        func_00286620(&p1, &t);
    }
    if (!func_00286520(&p1)) return;
    {
        C_00850380 t = func_00287870(func_002864C0(&p1), b);
        func_00286620(&p2, &t);
    }
    if (!func_00286520(&p2)) return;
    func_000D6480(4);
    func_00282910(func_002864C0(&p2), c);
    func_000D64A0();
}
