#include "common.h"
struct I_0015F990 { char pad[0x24]; char sub[4]; };
struct S_0015F990 { char pad[0x1E8]; I_0015F990** arr; u32 n; };
struct P_0015F990 { s32 a; f32 b; P_0015F990(s32 x, f32 y) : a(x), b(y) {} };
struct R_0015F990 { f32 w[3]; };
extern "C" void func_001601D0(R_0015F990* r, void* sub, const P_0015F990& p);
inline I_0015F990* get_0015F990(S_0015F990* s, s32 i) {
    if (s->arr != 0 && i != -1 && i >= 0 && (u32)i < s->n) return s->arr[i];
    return 0;
}
extern "C" void func_0015F990(S_0015F990* s, s32 i, s32 a, f32 b) {
    I_0015F990* it = get_0015F990(s, i);
    if (it) {
        R_0015F990 r;
        P_0015F990 p(a, b);
        func_001601D0(&r, it->sub, p);
    }
}
