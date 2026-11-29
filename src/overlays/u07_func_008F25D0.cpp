#include "common.h"
struct G { u8 p0[0xC]; void* uC; };
struct Idx { s32 v; };
extern "C" G* D_0077F760[];
extern "C" u8 D_0093CC60[];
extern "C" Idx D_008731CC;
extern "C" Idx D_008731D0;
extern "C" void func_0067D008(void* f, const void* s);
extern "C" void func_0067B560();
struct CC_008D38C0;
extern "C" void func_008D3890(CC_008D38C0* b);
extern "C" void func_008D24C0(CC_008D38C0* b, s32 n, s32 v);
struct CC_008D38C0 {
    u64 w[2];
    CC_008D38C0();
    void set(s32 n) {
        if ((unsigned long)n >= 0x80) {
            func_0067D008(D_0077F760[0]->uC, D_0093CC60);
            func_0067B560();
        }
        func_008D24C0(this, n, 1);
    }
} __attribute__((aligned(16)));
static inline CC_008D38C0 make(Idx k0, Idx k1) {
    s32 a[2];
    a[0] = k0.v;
    a[1] = k1.v;
    CC_008D38C0 t;
    func_008D3890(&t);
    for (u32 i = 0; i < 2; i++) t.set(a[i]);
    return t;
}
extern "C" u32 func_002A5FC0(const CC_008D38C0& m);
extern "C" s32 func_002A66B0(void* a, u32 b);
inline u32 getmask(Idx k0, Idx k1) {
    CC_008D38C0 m;
    m = make(k0, k1);
    return func_002A5FC0(m);
}
extern "C" u8 func_008F25D0(void* self, void* o) {
    return func_002A66B0(o, getmask(D_008731D0, D_008731CC));
}
