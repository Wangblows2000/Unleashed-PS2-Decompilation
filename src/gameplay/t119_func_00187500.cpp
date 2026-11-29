#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
extern "C" {
extern f32 D_00872E4C;
void func_001F94C0(void* v);
void func_001F92E0(void* d, const void* s);
C_0084A2C0 func_001835D0(void* s);
f32 func_001F9300(const void* a, const C_0084A2C0& b);
C_0084A2C0 func_0016F6E0(f32 k, const C_0084A2C0& v);
C_0084A2C0 func_000ED2F0(const void* a, const C_0084A2C0& b);
C_0084A2C0 func_0016FF70(const C_0084A2C0& v);
s32 func_00167510(void* m, void** out, f32* f, s32 n);
f32 func_00167660(void* o);
f32 func_0018AE20(void* s);
C_0084A2C0 func_0016F6D0(const void* v, f32 k);
C_0084A2C0 func_000ED300(const void* a, const void* b);
C_0084A2C0 func_000DB420(void* d, const C_0084A2C0& s);
C_0084A2C0 func_0018A850(void* s, const C_0084A2C0& t);
}
static inline void SetPos(char* s, const C_0084A2C0& v) {
    if (*(u8*)(s + 0x465)) {
        func_000DB420(s + 0x130, func_000ED300(s + 0x190, s + 0x1A0));
        *(u8*)(s + 0x465) = 0;
        *(u8*)(s + 0x464) = 0;
    }
    func_001F92E0(s + 0x130, &v);
    *(u8*)(s + 0x464) = 1;
}
static inline f32 Min(f32 a, f32 b) { return (a < b) ? a : b; }
static inline f32 Lim(char* s, void** out, f32* f) {
    if (func_00167510(*(void**)(s + 0x114), out, f, 0x23)) return *f * func_00167660(*out);
    return D_00872E4C;
}
extern "C" void func_00187500(char* s, f32 dt) {
    func_001F94C0(s + 0x650);
    func_001F92E0(s + 0x640, s + 0x670);
    func_001F94C0(s + 0x670);
    if (*(u8*)(s + 0x284)) {
        void* out;
        f32 f;
        C_0084A2C0 t1 = func_0016F6E0(func_001F9300(s + 0x640, func_001835D0(s)), func_001835D0(s));
        C_0084A2C0 t2 = func_000ED2F0(s + 0x640, t1);
        C_0084A2C0 t3 = func_0016F6E0(Min(func_0018AE20(s), Lim(s, &out, &f)), func_0016FF70(func_001835D0(s)));
        SetPos(s, func_0016F6D0(&t3, dt));
        func_000DB420(&t2, func_0018A850(s, t2));
        func_001F92E0(s + 0x650, &t2);
    } else {
        SetPos(s, func_0016F6D0(s + 0x640, dt));
    }
}
