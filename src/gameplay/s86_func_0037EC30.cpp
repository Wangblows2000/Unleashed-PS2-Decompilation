#include "common.h"
struct R { char b[0x40]; };
struct S { char b[16]; };
extern "C" int func_0039CCF0(int, const char*, void*, int);
extern "C" void func_001F9D00(void*, void*);
extern "C" void func_001FA410(void*, void*);
extern "C" void func_001F9E60(void*);
extern "C" void func_001FA490(void*, void*);
extern "C" void func_001F9D70(void*, void*);
extern "C" void func_001FA500(void*, void*, void*);
extern "C" void func_00278B40(void*, void*);
extern "C" void func_001F8B90(void*, void*);
extern "C" void func_00278BB0(void*, void*);
extern char D_007ECEE0[];
extern char* D_00872F48;
extern f32 D_00870468;
extern char D_0084A2C0[];
struct Cv { char pad[12]; void* vp; };
extern "C" void func_0037EC30(char* a) {
    R r0;
    if (func_0039CCF0(*(int*)(a + 0x594), D_007ECEE0, &r0, 0)) {
        Cv p; func_001F9D00(&p, &r0);
        R q; func_001FA410(&q, &p);
        func_001F9E60(&q);
        Cv b; func_001F9D00(&b, a + 0xC60);
        R w; func_001FA490(&w, D_00872F48 + 0x120);
        ((f32*)&b)[1] += D_00870468;
        func_001F9D70(&w, &b);
        R e; func_001FA500(&e, &w, &q);
        Cv c; func_001F9D00(&c, &e);
        func_00278B40(a, &c);
        c.vp = D_0084A2C0;
        S f; func_001F8B90(&f, &e);
        func_00278BB0(a, &f);
        b.vp = D_0084A2C0;
        p.vp = D_0084A2C0;
    }
}
