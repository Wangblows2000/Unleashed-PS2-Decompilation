#include "common.h"
extern "C" char D_0087C1E0[];
extern "C" void func_00525EF0(void* p);
extern "C" void func_00525660(int a);
extern "C" void func_00526820(void* c, int n);
extern "C" void func_00526AE0(int a, void* v, int n);
extern "C" void func_00526EA0();
static inline void clr(char* p, u32 n) {
    if (p) {
        do {
            *p = 0;
            n--;
            p++;
        } while (n);
    }
}
static inline void clr2(u32 n, char* p) {
    if (p) {
        do {
            *p = 0;
            n--;
            p++;
        } while (n);
    }
}
struct Col { f32 r, g, b, a; Col() { clr((char*)this, sizeof(Col)); } };
struct Vt { f32 v[6]; Vt() { clr2(sizeof(Vt), (char*)this); } };
extern "C" void func_000D9F10(f32* p0, f32* p1, u32 a, u32 r, u32 g, u32 b) {
    Col c;
    c.r = (f32)r / 255.0f;
    c.g = (f32)g / 255.0f;
    c.b = (f32)b / 255.0f;
    c.a = (f32)a / 255.0f;
    Vt v;
    v.v[0] = p0[0];
    v.v[1] = p0[1];
    v.v[2] = p0[2];
    v.v[3] = p1[0];
    v.v[4] = p1[1];
    v.v[5] = p1[2];
    func_00525EF0(D_0087C1E0);
    func_00525660(1);
    func_00526820(&c, 1);
    func_00526AE0(0, &v, 2);
    func_00526EA0();
}
