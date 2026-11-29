#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); }
    virtual ~C_0084A2C0() {}
};
typedef C_0084A2C0 V;
extern "C" void func_001FA490(void* d, const void* s);
struct M {
    f32 m[16];
    M(const M& o);
    M& operator=(const M& o) { func_001FA490(this, &o); return *this; }
};
struct Q { f32 q[4]; Q(const Q& o); };
struct P { char pad[0xD0]; int fD0; };
struct S { char pad[0x20]; int f20; char pad2[4]; int f28; };
extern "C" const V D_007C2DD0;
extern "C" void* D_00873234;
extern "C" s8 D_00872CEC;
extern "C" char D_0087C600[];
extern "C" char D_008911A0[];
extern "C" P* func_002D6230(int a);
extern "C" M func_001EF2E0(int a);
extern "C" V func_001F9CF0(const M& m);
extern "C" Q func_001F8B20(const V& v, f32 a);
extern "C" M func_001F8A30(const Q& q);
extern "C" M func_001FA500(const M& a, const M& b);
extern "C" V func_0016DE60(P* p);
extern "C" V func_000ED300(const V& a, const V& b);
extern "C" void func_001F9D70(M* m, const V& v);
extern "C" void func_002AF3C0(void* p);
extern "C" void func_002AF400(void* p);
extern "C" void func_00539F80(void* o, void (*d)(void*), void* c);
extern "C" void func_002AFA30(void* m, int k, M* x);
static inline void* mgr() {
    if (!D_00873234) {
        if (!D_00872CEC) {
            func_002AF3C0(D_0087C600);
            func_00539F80(D_0087C600, func_002AF400, D_008911A0);
            D_00872CEC = 1;
        }
        D_00873234 = D_0087C600;
    }
    return D_00873234;
}
extern "C" void func_003CC540(S* s) {
    if (s->f28 == -1) return;
    P* p = func_002D6230(s->f20);
    M m = func_001EF2E0(p->fD0);
    M r = func_001F8A30(func_001F8B20(func_001F9CF0(m), 3.141592f));
    V w(D_007C2DD0);
    m = func_001FA500(r, m);
    func_001F9D70(&m, func_000ED300(func_0016DE60(p), w));
    func_002AFA30(mgr(), s->f28, &m);
}
