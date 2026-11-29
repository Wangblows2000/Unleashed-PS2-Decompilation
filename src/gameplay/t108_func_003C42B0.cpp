#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
struct V12 { int a, b, c; };
extern "C" f32 D_008734D0;
extern "C" void* D_00871D50;
extern "C" void* D_00871D54;
extern "C" void func_000DCC90(V12*, void*);
extern "C" void func_000D2760(V12*, int);
extern "C" char* func_00164070(void*);
extern "C" int func_00182E50(void*);
extern "C" void func_0016E760(void*, V12*);
extern "C" int func_0016E010(void*, int);
extern "C" void func_001843F0(void*);
extern "C" C_0084A2C0 func_00183250(void*);
extern "C" C_0084A2C0 func_001835D0(void*);
extern "C" f32 func_001F9300(const C_0084A2C0&, const C_0084A2C0&);
extern "C" int func_00167510(void*, int*, f32*, int);
extern "C" f32 func_00167660(int);
extern "C" f32 func_00164080(void*);
extern "C" int func_00178630(void*, int);
extern "C" void func_003C44E0(void*);
extern "C" void func_0016E2C0(void*, int);
extern "C" f32 func_00188090(void*);
extern "C" void func_00183660(void*);
extern "C" void func_003C42B0(char* self) {
    int i1;
    f32 f1;
    int i2;
    f32 f2;
    char* o = func_00164070(self);
    if (func_00182E50(o)) {
        if (*(u8*)(self + 0x6D)) {
            V12 t; func_000DCC90(&t, D_00871D50); func_0016E760(o, &t); func_000D2760(&t, -1);
        } else {
            V12 t; func_000DCC90(&t, D_00871D54); func_0016E760(o, &t); func_000D2760(&t, -1);
        }
        return;
    }
    if (func_0016E010(o, 1)) func_001843F0(o);
    if (*(u8*)(self + 0x6C) == 0) {
        f32 d = func_001F9300(func_00183250(o), func_001835D0(o));
        f32 lim;
        if (func_00167510(*(void**)(o + 0x114), &i1, &f1, 0x1C) != 0) {
            lim = f1 * func_00167660(i1);
        } else {
            lim = D_008734D0;
        }
        if (d < lim) {
            *(u8*)(self + 0x6C) = 1;
            *(f32*)(self + 0x68) = func_00164080(self);
        }
    }
    if (*(u8*)(self + 0x6C) != 0 && *(u8*)(self + 0x6D) != 0 && func_00178630(o + 0x120, 0xD) == 0) {
        *(u8*)(self + 0x6D) = 0;
        func_003C44E0(self);
        func_0016E2C0(o, 6);
    }
    f32 lim2;
    if (func_00167510(*(void**)(o + 0x114), &i2, &f2, 0xE) != 0) {
        lim2 = f2 * func_00167660(i2);
    } else {
        lim2 = D_008734D0;
    }
    if (func_00188090(o) < lim2) func_00183660(o);
}
