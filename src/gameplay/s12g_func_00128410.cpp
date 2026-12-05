#include "common.h"
struct R8 { s32 a, b; };
struct Tok { u8 b0; u8 b1; u8 b2; char pad; s32 f4; };
struct P { s32 f0; void* f4; char pad[8]; char f10[0x54]; char f64[4]; };
extern "C" void func_00125290(P* p);
extern "C" Tok* func_00126490(void* p);
extern "C" void func_00124B60(P* p);
extern "C" void func_00126960(P* p, char* m);
extern "C" void func_00126AE0(P* p);
extern "C" R8 func_00125370(P* p, int c);
extern "C" R8 func_00126540(P* p, int c);
extern "C" R8 func_00124910(P* p);
extern "C" void func_00124980(P* p, s32 t, int b);
extern "C" void func_00124AC0(P* p, int k);
extern "C" s32 func_00137050(void* p);
extern "C" s32 func_00137030(void* p);
extern "C" s32 func_00136F20(void* p, s32 n);
extern "C" void func_00126930(void* p, int k, s32 a, s32 b, s32 c, s32 d);
extern "C" s32 func_00124970(void* p);
extern "C" void func_00124960(void* p);
extern "C" void func_00136CC0(void* p, s32 a, int b, s32 c);
extern "C" s32 func_0013C050(void* p);
extern "C" char D_007AB550[], D_007AB520[], D_007AB500[], D_007AB4D0[];
extern "C" void func_00128410(P* p);
static inline void sw(P* p, s32 t) {
    switch (t) {
    case 0x3D:
    case 0x119:
    case 0x122:
    case 0x121:
    case 0x13D:
    case 0x13E:
    case 0x13F: {
        s32 k = func_00126490(p->f64)->f4;
        u8 f = func_00126490(p->f64)->b2;
        if (k == -1) func_00126960(p, D_007AB550);
        func_00126AE0(p);
        func_00125370(p, 0);
        switch (t) {
        case 0x119:
            if (f) func_00126960(p, D_007AB520);
            if (k == -2) func_00124AC0(p, 0xB);
            else func_00126960(p, D_007AB500);
            break;
        case 0x3D:
            if (f) func_00126960(p, D_007AB4D0);
            if (k == -2) func_00124AC0(p, 0xD);
            else {
                s32 a = func_00137050(p->f4);
                func_00126930(p->f4, 0xA, func_00137030(p->f4), a, 0, 0);
            }
            break;
        case 0x122:
        case 0x121:
        case 0x13D:
        case 0x13E:
        case 0x13F:
            func_00124980(p, t, k == -2);
            break;
        }
        break;
    }
    case 0x3F: {
        func_00126AE0(p);
        func_00126930(p->f4, 0x1A, func_00137050(p->f4), 0, 0, 0);
        s32 a = func_00124970(p->f4);
        s32 c = func_00136F20(p->f4, -1);
        func_00125370(p, 0);
        s32 v = func_00137050(p->f4);
        if (c != v) func_00126930(p->f4, 0xA, c, v, 0, 0);
        s32 b = func_00124970(p->f4);
        func_00126930(p->f4, 0x18, 0, 0, 0, 0);
        func_00126540(p, 0x3A);
        s32 d = func_00124970(p->f4);
        func_00125370(p, 0);
        v = func_00137050(p->f4);
        if (c != v) func_00126930(p->f4, 0xA, c, v, 0, 0);
        func_00136CC0(p->f4, d, 1, func_00124970(p->f4) - d);
        func_00136CC0(p->f4, a, 1, b - a + 1);
        func_00124960(p->f4);
        break;
    }
    }
}
static inline void tail(P* p) {
    while (p->f0 == 0x2C) {
        func_00137050(p->f4);
        p->f0 = func_0013C050(p->f10);
        func_00125370(p, 0);
        while (p->f0 == 0x2C) {
            func_00137050(p->f4);
            func_00126AE0(p);
            func_00128410(p);
        }
    }
}
extern "C" void func_00128410(P* p) {
    func_00125290(p);
    func_00126490(p->f64)->b0 = 0;
    func_00126490(p->f64)->b1 = 0;
    func_00124B60(p);
    sw(p, p->f0);
    func_00124910(p);
    tail(p);
}
