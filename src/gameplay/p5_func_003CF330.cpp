#include "common.h"
struct G { char p[0xC]; void* f; };
extern G* D_0077F760[];
extern char D_007B1F90[];
struct Bits003CF330 {
    u32 w[4];
} __attribute__((aligned(16)));
extern "C" void* func_001FE730(void*, int);
extern "C" void* func_001FE9D0(void*, int, int);
extern "C" int func_001FEE70(void*, void*);
extern "C" void func_00193BA0(void*);
extern "C" void func_00193B70(void*);
extern "C" void func_0067D008(void*, void*);
extern "C" void func_0067B560();
extern "C" void func_00192810(void*, int, int);
extern "C" int func_002A5FC0(Bits003CF330*);

struct Id003CF330 {
    s32 v;
    operator int() const { return v; }
};
extern Id003CF330 D_008731EC;

struct S003CF330 {
    char pad0[0x180];
    int f180;
    int f184;
};

struct Z003CF330 {};

static inline Bits003CF330 MakeBits(long n, Z003CF330) {
    Bits003CF330 r;
    func_00193BA0(&r);
    func_00193B70(&r);
    if ((unsigned)n >= 0x80) {
        func_0067D008(D_0077F760[0]->f, D_007B1F90);
        func_0067B560();
    }
    func_00192810(&r, n, 1);
    return r;
}

extern "C" void func_003CF330(S003CF330* s) {
    char b1[16];
    char b2[16];
    void* x = func_001FE730(b1, 1);
    s->f180 = func_001FEE70(x, func_001FE9D0(b2, 0, 3));
    Id003CF330 id = D_008731EC;
    Bits003CF330 a;
    func_00193BA0(&a);
    a = MakeBits(id, Z003CF330());
    s->f184 = func_002A5FC0(&a);
}
