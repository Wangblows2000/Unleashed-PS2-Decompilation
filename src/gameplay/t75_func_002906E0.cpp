#include "common.h"
struct T {};
struct P8 { s32 a, b; };
class CO_001F5340_001F4700 { public: s32 h; P8 v; CO_001F5340_001F4700(void* a, void* b); ~CO_001F5340_001F4700(); };
extern "C" void* D_00872F70;
extern "C" void func_0011AAD0(void* o, P8 p);
extern "C" f32 func_001F4520(T t, void* a, s32 i);
extern "C" void func_00119B70(void* o);
inline s32 is_k(void* a, void* b) {
    CO_001F5340_001F4700 t(a, b);
    return t.v.a == 0x01000001;
}
extern "C" void func_002906E0(void* a, void* b, f32* out) {
    bool n = !is_k(a, b);
    if (n) {
        CO_001F5340_001F4700 u(a, b);
        func_0011AAD0(D_00872F70, u.v);
        f32 r = func_001F4520(T(), D_00872F70, -1);
        func_00119B70(D_00872F70);
        *out = r;
    }
}
