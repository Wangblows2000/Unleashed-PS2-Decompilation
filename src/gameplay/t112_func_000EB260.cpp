#include "common.h"
struct CO_000FE1A0_000FD0C0 {
    char b[0x30];
    CO_000FE1A0_000FD0C0(const CO_000FE1A0_000FD0C0& o);
    ~CO_000FE1A0_000FD0C0();
};
typedef CO_000FE1A0_000FD0C0 J0EB260;
extern "C" J0EB260* func_000FDA10(const J0EB260* v, s32 i);
extern "C" void func_000FE160(J0EB260* d, const J0EB260* s);
extern "C" s32* func_000EA5D0(J0EB260* v);
extern "C" s32 func_000EA5C0(J0EB260* v);
extern "C" void func_00115630(void* p, s32* a, s32 n);
extern "C" void func_00115810(void* p, s32* a, s32 n);
extern "C" void func_002DAC20(void* p, s32 i, s32* a);
extern "C" void func_002DAD80(void* p, s32* a);
extern "C" void func_000EB470(void* p, s32 f);
extern "C" void* func_0042D1F0();
extern "C" void func_0042D210(void* m, const J0EB260& v, s32 n);
extern "C" void func_0042DB30(void* m);
extern "C" void func_00110290();
extern "C" char D_0087F7B0[];
struct S0EB260 { char pad[0x48]; s32 n48; char pad2[0x250 - 0x4C]; char a250[0x360]; char a5B0[0xC4]; char a674[4]; };
extern "C" void func_000EB260(S0EB260* self, J0EB260* src, J0EB260* opt) {
    J0EB260 a(*func_000FDA10(src, 5));
    J0EB260 b(*func_000FDA10(&a, 0));
    s32* x = func_000EA5D0(&b);
    func_00115630(self->a250, x, func_000EA5C0(&b));
    func_000FE160(&b, func_000FDA10(&a, 1));
    x = func_000EA5D0(&b);
    func_00115810(self->a5B0, x, func_000EA5C0(&b));
    for (s32 i = 0; i < 8; i++) {
        func_000FE160(&b, func_000FDA10(&a, i + 7));
        if (func_000EA5C0(&b) < 0x20) continue;
        func_002DAC20(self->a674, i, func_000EA5D0(&b));
    }
    func_000FE160(&b, func_000FDA10(&a, 6));
    if (func_000EA5C0(&b) > 0x20) func_002DAD80(self->a674, func_000EA5D0(&b));
    func_000FE160(&b, func_000FDA10(&a, 5));
    if (*func_000EA5D0(&b)) func_000EB470(D_0087F7B0, 1);
    else func_000EB470(D_0087F7B0, 0);
    func_0042D210(func_0042D1F0(), J0EB260(*opt), self->n48);
    func_0042DB30(func_0042D1F0());
    func_00110290();
}
