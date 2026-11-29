#include "common.h"
extern "C" void func_000D2F60(void* p);
extern "C" void func_00539F80(void* p, void (*f)(), void* o);
extern "C" void func_000D2F90();
extern "C" void func_000D3120(void* p, s32 n);
extern "C" void func_000DED30();
extern "C" void func_00218440(void* p, f32 a);
extern "C" f32 func_0067B168();
extern "C" void func_002184A0(void* p, f32 a, f32 b, f32 c);
extern "C" char D_008771D0[];
extern "C" char D_008977A0[];
extern "C" char D_00872C54;
extern "C" void* D_00872C64;
extern "C" f32 D_008709B0;
static inline void* inst422FA0() {
    if (D_00872C64 == 0) {
        if (D_00872C54 == 0) {
            func_000D2F60(D_008771D0);
            func_00539F80(D_008771D0, func_000D2F90, D_008977A0);
            D_00872C54 = 1;
        }
        D_00872C64 = D_008771D0;
    }
    return D_00872C64;
}
struct S422FA0 { char pad[0x68]; void* p68; };
struct O422FA0 { char pad[0x18]; S422FA0* p18; };
extern "C" void func_00422FA0(O422FA0* self) {
    if (self->p18->p68) {
        func_00218440(self->p18->p68, D_008709B0);
        func_002184A0(self->p18->p68, 1.17549435e-38f, 3.40282347e+38f, func_0067B168());
    }
    func_000D3120(inst422FA0(), 0xB);
    func_000DED30();
}
