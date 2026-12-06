#include "common.h"
class CVector { public: f32 x, y, z; virtual ~CVector() {} };
struct M40 { char pad[0x40]; };
struct V4 { f32 a, b, c, d; };
extern "C" u8 D_007F4428[];
extern "C" void func_003D7DF0(void* a, void* s, M40* m, void* b);
extern "C" CVector func_001F9D00(M40* m);
extern "C" CVector func_000DB420(void* a, CVector* b);
extern "C" V4 func_001F8B90(M40* m);
struct S42H { char pad[0x260]; V4 f260; };
inline void set260(S42H* h, const V4& q) { h->f260.a = q.a; h->f260.b = q.b; h->f260.c = q.c; h->f260.d = q.d; }
extern "C" void func_003DA6A0(char* t) {
    M40 m;
    func_003D7DF0(t + 0x1D0, D_007F4428, &m, t + 0xC0);
    {
        CVector o1 = func_001F9D00(&m);
        CVector o2 = func_000DB420(t + 0x250, &o1);
    }
    set260((S42H*)t, func_001F8B90(&m));
}
