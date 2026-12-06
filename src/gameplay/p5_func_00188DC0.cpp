#include "common.h"
struct G { char p[0xC]; void* f; };
extern G* D_0077F760[];
extern char D_007B1F90[];
struct Bits00188DC0 {
    u32 w[4];
} __attribute__((aligned(16)));
extern "C" void func_00178790(void*, s32, s32);
extern "C" void func_00193BA0(void*);
extern "C" void func_00193B70(void*);
extern "C" void func_0067D008(void*, void*);
extern "C" void func_0067B560();
extern "C" void func_00192810(void*, int, int);
extern "C" u32 func_002A61B0(u32, Bits00188DC0*);

struct S00188DC0 {
    char pad0[0x37C];
    void* f37C;
    char pad380[0x390 - 0x380];
    u32 f390;
};

struct Id00188DC0 {
    s32 v;
    Id00188DC0(s32 x) : v(x) {}
    operator int() const { return v; }
};

struct Z00188DC0 {};

static inline Bits00188DC0 MakeBits(long n, Z00188DC0) {
    Bits00188DC0 r;
    func_00193BA0(&r);
    func_00193B70(&r);
    if ((unsigned)n >= 0x80) {
        func_0067D008(D_0077F760[0]->f, D_007B1F90);
        func_0067B560();
    }
    func_00192810(&r, n, 1);
    return r;
}

extern "C" void func_00188DC0(S00188DC0* s, Id00188DC0 id) {
    func_00178790(s->f37C, 0xD, 1);
    Bits00188DC0 a;
    func_00193BA0(&a);
    a = MakeBits(id, Z00188DC0());
    s->f390 = func_002A61B0(s->f390, &a);
}
