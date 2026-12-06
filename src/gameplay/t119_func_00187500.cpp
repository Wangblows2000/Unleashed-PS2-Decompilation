#include "common.h"
class CVector { public: f32 x, y, z; virtual ~CVector() {} };
extern "C" {
extern f32 D_00872E4C;
void func_001F94C0(void* v);
void func_001F92E0(void* d, const void* s);
CVector func_001835D0(void* s);
f32 func_001F9300(const void* a, const CVector& b);
CVector func_0016F6E0(f32 k, const CVector& v);
CVector func_000ED2F0(const void* a, const CVector& b);
CVector func_0016FF70(const CVector& v);
s32 func_00167510(void* m, void** out, f32* f, s32 n);
f32 func_00167660(void* o);
f32 func_0018AE20(void* s);
CVector func_0016F6D0(const void* v, f32 k);
CVector func_000ED300(const void* a, const void* b);
CVector func_000DB420(void* d, const CVector& s);
CVector func_0018A850(void* s, const CVector& t);
}
static inline void SetPos(char* s, const CVector& v) {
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
        CVector t1 = func_0016F6E0(func_001F9300(s + 0x640, func_001835D0(s)), func_001835D0(s));
        CVector t2 = func_000ED2F0(s + 0x640, t1);
        CVector t3 = func_0016F6E0(Min(func_0018AE20(s), Lim(s, &out, &f)), func_0016FF70(func_001835D0(s)));
        SetPos(s, func_0016F6D0(&t3, dt));
        func_000DB420(&t2, func_0018A850(s, t2));
        func_001F92E0(s + 0x650, &t2);
    } else {
        SetPos(s, func_0016F6D0(s + 0x640, dt));
    }
}
