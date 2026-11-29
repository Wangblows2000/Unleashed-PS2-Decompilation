#include "common.h"
class C_0084A2C0;
extern "C" void func_001F94C0(C_0084A2C0*);
extern "C" C_0084A2C0 func_000DB420(C_0084A2C0*, const C_0084A2C0*);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0() { func_001F94C0(this); }
    virtual ~C_0084A2C0() {}
};
struct Q_0016C760 { f32 x, y, z, w; };
struct M_0016C760;
extern "C" void func_001FA490(M_0016C760*, const M_0016C760*);
struct M_0016C760 {
    f32 m[16];
    M_0016C760() {}
    M_0016C760& operator=(const M_0016C760& o) { func_001FA490(this, &o); return *this; }
};
extern "C" M_0016C760 func_001FA500(const M_0016C760&, const M_0016C760&);
inline M_0016C760 operator*(const M_0016C760& a, const M_0016C760& b) { return func_001FA500(a, b); }
extern "C" M_0016C760 func_001FA1B0(const Q_0016C760&);
extern "C" M_0016C760 func_001FA410(const C_0084A2C0&);

extern "C" void func_0016EA60(void*, Q_0016C760*);
extern "C" void func_0016DE50(void*, void*);
extern "C" void func_0016DF00(void*, void*);
struct P_0016C760 { char pad[0x10]; C_0084A2C0 v; Q_0016C760 q; };
extern "C" int func_0016C760(char* self, P_0016C760* p) {
    M_0016C760 mat;
    C_0084A2C0 v;
    Q_0016C760 q;
    func_000DB420(&v, &p->v);
    mat = func_001FA410(v) * func_001FA1B0(q);
    q.x = p->q.x;
    q.y = p->q.y;
    q.z = p->q.z;
    q.w = p->q.w;
    mat = func_001FA410(v) * func_001FA1B0(q);
    func_0016EA60(*(void**)(self + 0x170), &q);
    func_0016DE50(*(void**)(self + 0x170), &p->v);
    func_0016DF00(*(void**)(self + 0x170), &p->q);
    return 1;
}
