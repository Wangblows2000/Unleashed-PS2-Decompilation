#include "common.h"
extern "C" f32 D_00873410;
extern "C" void* D_00871B9C;
struct S16 { u32 w[4]; };
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_001F93C0(const C_0084A2C0& v);
extern "C" char* func_00164070();
extern "C" int func_00167510(void* a, int* i, f32* f, int k);
extern "C" f32 func_00167660(int i);
extern "C" f32 func_00164080(void* a);
extern "C" void func_000DCC90(void* t, void* s);
extern "C" void func_0016E760(void* a, void* t);
extern "C" void func_000D2760(void* t, int f);
extern "C" C_0084A2C0 func_0016E680(void* a);
extern "C" C_0084A2C0 func_0016F6D0(const C_0084A2C0& a, f32 f);
extern "C" void func_001832D0(void* a, const C_0084A2C0& b);
extern "C" void func_00176D90(void* a);
extern "C" void func_003930C0(void* self) {
    char* s0 = func_00164070();
    int i;
    f32 f;
    f32 lim;
    if (func_00167510(*(void**)(s0 + 0x114), &i, &f, 0x133)) {
        lim = f * func_00167660(i);
    } else {
        lim = D_00873410;
    }
    if (!(func_00164080(self) < lim)) {
        S16 t;
        func_000DCC90(&t, D_00871B9C);
        func_0016E760(s0, &t);
        func_000D2760(&t, -1);
        } else {
        {
        C_0084A2C0 a = func_0016E680(s0);
        C_0084A2C0 b = func_001F93C0(a);
        int i2;
        f32 f2;
        f32 g;
        if (func_00167510(*(void**)(s0 + 0x114), &i2, &f2, 0xB4)) {
            g = f2 * func_00167660(i2);
        } else {
            g = D_00873410;
        }
        C_0084A2C0 c = func_0016F6D0(b, g);
        func_001832D0(s0, c);
        }
        func_00176D90(self);
    }
}
