#include "common.h"
struct M;
extern "C" void func_00520C30(M* m);
struct M { f32 m[16]; M() { func_00520C30(this); } };
struct St { s32 a; };
extern "C" St* D_00873080;
extern "C" int func_00222AB0(St* s);
extern "C" s8 D_00872C4C;
extern "C" St D_00872C50;
extern "C" char D_008988E0[];
extern "C" void func_00222930(St* s);
extern "C" void func_00222940(St* s);
extern "C" void* __register_global_object(void* o, void* d, void* n);
static inline St* Get() {
    if (!D_00873080) {
        if (!D_00872C4C) {
            func_00222930(&D_00872C50);
            __register_global_object(&D_00872C50, (void*)func_00222940, D_008988E0);
            D_00872C4C = 1;
        }
        D_00873080 = &D_00872C50;
    }
    return D_00873080;
}
extern "C" void func_00518850(M* d, M* s, f32 x, f32 y, f32 z);
struct P { char b[0x40]; };
extern "C" void func_005212E0(P* p, f32 l, f32 r, f32 b, f32 t, f32 n, f32 f);
extern "C" void func_00521B10(P* p, int a);
extern "C" void func_005182E0(M* d, M* s);
extern "C" int func_0038A810();
extern "C" u16 D_00873330;
extern "C" void func_004E51C0(char* s, M* m, char* p);
extern "C" void func_004E4930(char* s, M* m, char* p);
extern "C" void func_004E5A70(char* s, M* m);
extern "C" void func_004E5790(char* s, M* m, char* p);
extern "C" void func_004E54D0(char* s, M* m, char* p);
extern "C" void func_004E5E40(char* self) {
    M a, b, c, d, e;
    f32 k, k1, k2, k3;
    if (func_00222AB0(Get())) { k = 0.12f; k1 = k; k2 = k; k3 = k; }
    else { k = 0.04f; k1 = k; k2 = k; k3 = k; }
    func_00518850(&a, &a, k, k, k);
    func_00518850(&b, &b, k1, k1, k1);
    func_00518850(&c, &c, k2, k2, k2);
    func_00518850(&e, &e, k3, k3, k3);
    b.m[14] += -3.0f;
    c.m[13] += 2.0f;
    e.m[13] += 0.01f;
    f32 w, h;
    if (func_00222AB0(Get())) { w = 16.0f; h = 9.0f; } else { w = 4.0f; h = 3.0f; }
    P p;
    func_005212E0(&p, -w, w, -h, h, 1.0f, 100.0f);
    func_00521B10(&p, 1);
    func_005182E0(&d, &b);
    if (!func_00222AB0(Get())) d.m[14] += -9.915f;
    if (func_0038A810() == 1) {
        s32 busy = D_00873330 != 0;
        if (!busy) {
            func_004E51C0(self, &a, self + 0x2C4);
            func_004E4930(self, &b, self + 0x2A4);
            func_004E5A70(self, &d);
            if (*(s32*)(self + 0x54)) func_004E5790(self, &e, self + 0x304);
            func_004E54D0(self, &c, self + 0x2E4);
        }
    }
}
