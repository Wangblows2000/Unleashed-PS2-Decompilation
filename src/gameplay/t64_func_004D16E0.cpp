#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
struct Q {
    f32 x, y, z, w;
    Q(const Q& o) { x = o.x; y = o.y; z = o.z; w = o.w; }
};
struct Mtx;
extern "C" void func_001FA490(Mtx* d, const Mtx* s);
struct Mtx {
    char b[0x40];
    Mtx& operator=(const Mtx& o) { func_001FA490(this, &o); return *this; }
};
class UnkVirt_004D16E0 {
public:
    char pad[0x1C];
    virtual void v0();
    virtual f32 v1();
};
class Obj : public UnkVirt_004D16E0 { public: char pad2[0xC0 - 0x20]; Mtx m; };
struct Src { char pad[0x10]; Q q; };
extern "C" C_0084A2C0 func_001F9D00(const Mtx* m);
extern "C" void func_001F88E0(Q* q);
extern "C" Mtx func_001FA1B0(const Q* q);
extern "C" void func_001F9D70(Mtx* m, const C_0084A2C0* v);
extern "C" void func_004D05A0(Obj* o, f32 v);
extern "C" s32 func_004D16E0(Obj* o, Src* s) {
    C_0084A2C0 pos = func_001F9D00(&o->m);
    Q q(s->q);
    func_001F88E0(&q);
    o->m = func_001FA1B0(&q);
    func_001F9D70(&o->m, &pos);
    func_004D05A0(o, o->v1());
    return 1;
}
