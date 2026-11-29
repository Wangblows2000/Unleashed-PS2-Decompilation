#include "common.h"
class Cnt { public: long use; long weak; virtual void v0(); virtual void v1(); virtual void v2(); };
struct SC {
  Cnt* c;
  SC() {}
  SC(const SC& o) : c(o.c) { if (c) c->use++; }
  ~SC() { Cnt* x = c; if (x) { if (--x->use == 0) { x->v1(); if (--x->weak == 0) x->v2(); } } }
};
struct SP {
  void* p; SC sc;
  SP() {}
  SP(const SP& o) : p(o.p), sc(o.sc) {}
};
class C_0084A2C0 {
public:
    f32 x, y, z;
    virtual ~C_0084A2C0() {}
};
struct FILEX { u8 p[0xC]; void* err; };
extern FILEX* D_0077F760[];
extern "C" char D_007B1F90[];
extern "C" void func_0067D008(void*, const char*);
extern "C" void func_0067B560(void);
struct CC_00193BA0;
extern "C" void func_00193B70(CC_00193BA0*);
extern "C" void func_00192810(CC_00193BA0*, u32, s32);
struct CC_00193BA0 {
    u64 w[2];
    CC_00193BA0();
    void set(u32 n) {
        if (n >= 0x80) {
            func_0067D008(D_0077F760[0]->err, D_007B1F90);
            func_0067B560();
        }
        func_00192810(this, n, 1);
    }
} __attribute__((aligned(16)));
static inline CC_00193BA0 make1(long k) {
    u32 a[1];
    a[0] = k;
    CC_00193BA0 t;
    func_00193B70(&t);
    for (u32 i = 0; i < 1; i++) t.set(a[i]);
    return t;
}
struct Idx { s32 v; };
struct W1 {
    CC_00193BA0 b;
    W1(Idx k) { b = make1(k.v); }
};
extern Idx D_008731DC;
extern void* D_008731BC;
extern "C" void* D_00872F48;
extern "C" char D_00804C60[];
extern "C" u32 func_002A61B0(void*, const CC_00193BA0&);
extern "C" void func_0010BD30(void*, const void*, int, int, f32, SP);
extern "C" int func_001ED750(void*, int, int);
extern "C" void* func_001090D0(void*, int);
extern "C" C_0084A2C0 func_00214E20(void*);
extern "C" C_0084A2C0 func_00215030(void*);
extern "C" SP func_00328620(const u32&, const C_0084A2C0&, const C_0084A2C0&);
static inline u32 getMask(Idx k) { return func_002A61B0(D_008731BC, W1(k).b); }
extern "C" void func_004D4010(char* t) {
    u32 mask = getMask(D_008731DC);
    int s0 = func_001ED750(D_00872F48, 0, 0);
    func_0010BD30(t + 0x20, D_00804C60, 0x1EB, s0, 0.0f, SP((const SP&)func_00328620(mask, func_00214E20(func_001090D0(t, 0)), func_00215030(func_001090D0(t, 0)))));
}
