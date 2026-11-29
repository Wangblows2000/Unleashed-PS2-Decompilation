#include "common.h"
struct G { u8 p0[0xC]; void* uC; };
struct Idx { s32 v; };
extern "C" G* D_0077F760[];
extern "C" u8 D_00975590[];
extern "C" Idx D_008731FC;
extern "C" Idx D_008731E8;
extern "C" void func_0067D008(void* f, const void* s);
extern "C" void func_0067B560();
struct CC_008EAFF0;
extern "C" void func_008EAFC0(CC_008EAFF0* b);
extern "C" void func_008EAC30(CC_008EAFF0* b, s32 n, s32 v);
struct CC_008EAFF0 {
    u64 w[2];
    CC_008EAFF0();
    void set(s32 n) {
        if ((unsigned long)n >= 0x80) {
            func_0067D008(D_0077F760[0]->uC, D_00975590);
            func_0067B560();
        }
        func_008EAC30(this, n, 1);
    }
} __attribute__((aligned(16)));
static inline CC_008EAFF0 make(Idx k) {
    s32 a[1];
    a[0] = k.v;
    CC_008EAFF0 t;
    func_008EAFC0(&t);
    for (u32 i = 0; i < 1; i++) t.set(a[i]);
    return t;
}
extern "C" u32 func_002A5FC0(const CC_008EAFF0& m);
inline u32 getmask(Idx k) {
    CC_008EAFF0 m;
    m = make(k);
    return func_002A5FC0(m);
}
extern "C" void func_00937B70(char* self) {
    if (*(s32*)(self + 0x1A0) != 1) {
        Idx k = D_008731E8;
        CC_008EAFF0 m;
        m = make(k);
        func_002A5FC0(m);
    } else {
        Idx k = D_008731FC;
        CC_008EAFF0 m;
        m = make(k);
        func_002A5FC0(m);
    }
}
