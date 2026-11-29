#include "common.h"
struct F { char pad[0xC]; void* wC; };
extern "C" F* D_0077F760[];
extern "C" char D_007B1F90[];
extern "C" void func_00193BA0(void*);
extern "C" void func_0067D008(void*, char*);
extern "C" void func_0067B560();
extern "C" void func_00192810(void*, u32, s32);
static inline void setbit(void* t, u32 x) {
    if (x >= 0x80) {
        func_0067D008(D_0077F760[0]->wC, D_007B1F90);
        func_0067B560();
    }
    func_00192810(t, x, 1);
}
extern "C" void* func_001FECE0(void* t, u32 a, u32 b, u32 c, u32 d, u32 e) {
    func_00193BA0(t);
    setbit(t, a);
    setbit(t, b);
    setbit(t, c);
    setbit(t, d);
    setbit(t, e);
    return t;
}
