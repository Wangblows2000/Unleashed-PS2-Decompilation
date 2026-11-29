#include "common.h"
struct D16 { int f0; int f4; f32 f8; int fC; f32 f10; f32 f14; f32 f18; };
struct P9 {
    int f0; int f4; f32 f8; int fC; f32 f10; f32 f14; f32 f18; int a; int b;
    P9(const D16& d, int a_, int b_) : f0(d.f0), f4(d.f4), f8(d.f8), fC(d.fC), f10(d.f10), f14(d.f14), f18(d.f18), a(a_), b(b_) {}
};
struct R16 { int k; P9 q; R16(int k_, P9 q_) : k(k_), q(q_) {} };
struct Ret8 { int a, b; };
struct X16 { char pad[8]; int f8; char padC[8]; int f14; int f18; };
struct CO_000DCC90_000D2760 { char pad[0xC]; CO_000DCC90_000D2760(int); ~CO_000DCC90_000D2760(); };
extern "C" char D_007AD470[];
extern "C" X16* func_000FDA10(void*, int);
extern "C" void func_00160B20(CO_000DCC90_000D2760*, void*, int);
extern "C" Ret8 func_00160E90(void*, const R16&);
extern "C" void func_00160980(void* self, void* o, D16* d) {
    if (!o) return;
    int a = func_000FDA10(o, d->f4)->f14;
    int b = func_000FDA10(o, d->f4)->f18;
    CO_000DCC90_000D2760 str(func_000FDA10(o, d->f4)->f8);
    func_00160B20(&str, D_007AD470, -1);
    func_00160E90(self, R16(d->f0, P9(*d, a, b)));
}
