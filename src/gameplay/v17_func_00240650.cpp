/*
 * func_00240650 -- SLUS_218.46, 0x00240650, 832 bytes. Names are placeholders.
 * Buffer/surface setup: rounds height to 16, fills two local parameter blocks,
 * allocates two w*h*4 buffers. Inlined singleton getter for the object at 0x00874500.
 */
#include "common.h"
extern "C" char D_00874500[];
extern "C" char D_00880F00[];
extern "C" char* D_00872C08;
extern "C" s8 D_00872C04;
extern "C" s32 D_007C77B8[];
extern "C" void func_000D0230(void* p);
extern "C" void func_000D02D0(void* p);
extern "C" void func_00539F80(void* o, void (*d)(void*), void* chain);
extern "C" void func_000D6700(void* p);
extern "C" void func_00240590();
extern "C" void func_006A59A8(void (*f)(), int a);
extern "C" void func_0067ECC8(void* p, int v, int n);
extern "C" void func_006D7B58(void* p);
extern "C" s32 func_006D3F08(void* p);
extern "C" void func_000D6480(int a);
extern "C" void* func_000D6550(int n, int a, int b, int c);
extern "C" void func_000D64A0();
extern "C" s32 func_006D4F08(void* p);
extern "C" s32 func_000E0CC0(void* p, void* q);
extern "C" void func_00240990(void* p);
extern "C" s32 func_00240E80(void* p, int w, int h, int z);
extern "C" s32 func_000E1120(void* p, int i, int k);
extern "C" void func_00240EA0(void* p, int a, int k, int w, int h, int z, void* buf, int x);
extern "C" void func_002410E0(void* p);

static inline char* inst() {
    if (D_00872C08 == 0) {
        if (!D_00872C04) {
            func_000D0230(D_00874500);
            func_00539F80(D_00874500, func_000D02D0, D_00880F00);
            D_00872C04 = 1;
        }
        D_00872C08 = D_00874500;
    }
    return D_00872C08;
}

struct A { f32 rate; s32 f4; s32 f8; s32 fC; char pad[0x10]; };
struct B { s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; s32 f14; s32 f18; s32 f1C; s32 f20; s32 f24; char pad[0x14]; };
struct C {
    s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; s32 f14; s32 f18; s32 f1C; u8 b20, b21, b22, b23; u8 b24; char p25[3]; s32 f28;
    C() : f0(0), f4(0), f8(7), f14(-1), f18(-1), f1C(0), b20(1), b21(0), b22(0), b23(0), b24(1), f28(2) {}
};

struct S {
    s32 f0;
    void* f4;
    char pad8[0x8];
    char f10[0x4C];
    s32 f5C;
    char pad60[0x10];
    s32 f70;
    void* f74;
    void* f78;
    s32 f7C;
    s32 f80;
};

extern "C" s32 func_00240650(S* s, int idx, int fmt, int a3, int w, int h, int t2, int t3) {
    int r = h % 16;
    if (r != 0) h += 16 - r;
    if (s->f4) func_000D6700(s->f4);
    func_006A59A8(func_00240590, 0);
    A a;
    func_0067ECC8(&a, 0, 0x20);
    switch (inst()[9]) {
    case 0: a.rate = 59.94f; break;
    case 3: a.rate = 50.0f; break;
    case 2: a.rate = 59.94f; break;
    default: a.rate = 60.0f; break;
    }
    a.fC = 0;
    func_006D7B58(&a);
    B b;
    func_0067ECC8(&b, 0, 0x3C);
    b.f4 = fmt << 20;
    b.f10 = a3;
    b.f14 = t2;
    b.f20 = 0;
    b.f8 = w;
    b.fC = h;
    b.f0 = D_007C77B8[idx];
    b.f1C = func_006D3F08(&b);
    b.f24 = 0;
    func_000D6480(t3);
    s->f4 = func_000D6550(b.f1C, 0, 0, 0);
    func_000D64A0();
    b.f18 = (s32)s->f4;
    s->f0 = func_006D4F08(&b);
    s->f80 = 0;
    C c;
    c.fC = w;
    c.f10 = h;
    if (!(u8)func_000E0CC0(s->f10, &c)) {
        func_00240990(s);
        return 0;
    }
    int sz = w * h * 4;
    s->f7C = sz;
    s->f74 = func_000D6550(sz, 0, 0, 0);
    s->f78 = func_000D6550(s->f7C, 0, 0, 0);
    s32 k = func_00240E80(s, w, h, 0);
    func_00240EA0(s, func_000E1120(s->f10, 0, k), k, w, h, 0, s->f74, s->f5C);
    func_00240EA0(s, func_000E1120(s->f10, 1, k), k, w, h, 0, s->f78, s->f5C);
    s->f70 = 0;
    func_002410E0(s);
    return 1;
}
