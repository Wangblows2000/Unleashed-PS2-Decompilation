#include "common.h"
extern "C" void func_001F94C0(void* p);
extern "C" void func_001FA490(void*, const void*);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0() { func_001F94C0(this); }
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~C_0084A2C0() {}
};
typedef C_0084A2C0 C;
struct Q { f32 x, y, z, w; };
struct M { f32 m[16]; M() {} M& operator=(const M& o) { func_001FA490(this, &o); return *this; } };
struct O { s32 a; };
extern "C" {
C func_000DB420(C* d, const C& s);
C func_000ED300(const C& a, const C& b);
C func_001F9D00(const M& m);
M func_001FA500(const M& a, const M& b);
M func_001F8A30(const Q& q);
Q func_001F8BE0(const void* a, const C& b);
void func_001F9D70(M* m, const C& v);
s32 func_00260250(void* p, const char* s);
void func_00260890(void* p, M* m, s32 n);
s32 func_001ECFA0(void* p);
void func_00201E80(O* o, s32 n);
s32 func_00201E90(O* o, C* a, C* b, C* c, C* d, void* e);
C* func_001EF220(void* s);
extern void* D_00872F48;
extern void* D_00872FAC;
extern char D_007C7EF0[];
extern char D_00880F90[];
void func_002516D0(char* s, s32 mode, M* out) {
    M m;
    C a, b;
    if (mode == 0) {
        func_000DB420(&a, *(C*)(s + 0x1490));
        func_000DB420(&b, *(C*)(s + 0x14A0));
    } else if (mode == 1) {
        func_00260890(s + 0x860, &m, func_00260250(s + 0x860, D_007C7EF0));
        m = func_001FA500(*(M*)(s + 0x80), m);
        C c, d, e;
        func_000DB420(&d, func_000ED300(func_001F9D00(m), C(0.0f, 1.5f, 0.0f)));
        func_000DB420(&e, func_000ED300(d, C(0.0f, -10.0f, 0.0f)));
        O o;
        func_00201E80(&o, func_001ECFA0(D_00872F48));
        if (func_00201E90(&o, &c, &a, &d, &e, D_00872FAC)) {
            func_000DB420(&b, c);
        } else {
            func_000DB420(&b, *func_001EF220(s));
            func_000DB420(&a, *(C*)D_00880F90);
        }
    }
    Q q;
    q = func_001F8BE0(D_00880F90, a);
    m = func_001F8A30(q);
    func_001F9D70(&m, b);
    *out = m;
}
}
