// near miss: 23/40, stack layout: original a at sp+0x50, b at sp+0x30, frame 0x70
#include "common.h"
struct F { char pad[0xC]; void* wC; };
struct Bits { char b[16]; } __attribute__((aligned(16)));
struct Id { s32 v; };
extern "C" F* D_0077F760[];
extern "C" char D_007B1F90[];
extern "C" void func_00193BA0(Bits*);
extern "C" void func_00193B70(Bits*);
extern "C" void func_0067D008(void*, char*);
extern "C" void func_0067B560();
extern "C" void func_00192810(Bits*, s32, s32);
extern "C" s32 func_002A5FC0(Bits*);
static inline void setbit(Bits* t, Id idx) {
    if ((u32)idx.v >= 0x80) {
        func_0067D008(D_0077F760[0]->wC, D_007B1F90);
        func_0067B560();
    }
    func_00192810(t, idx.v, 1);
}
static inline Bits mk(Id idx) {
    Bits b;
    func_00193BA0(&b);
    func_00193B70(&b);
    setbit(&b, idx);
    return b;
}
extern "C" void func_002F3870(s32* out, Id idx) {
    Bits a;
    func_00193BA0(&a);
    {
        Bits b;
        func_00193BA0(&b);
        func_00193B70(&b);
        setbit(&b, idx);
        a = b;
    }
    *out = func_002A5FC0(&a);
}
