#include "common.h"
struct Q_0016C8C0 { f32 x, y, z, w; };
struct M_0016C8C0 { f32 m[16]; };
extern "C" void func_001F94C0(void* v);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0() { func_001F94C0(this); }
    virtual ~C_0084A2C0() {}
};
extern "C" C_0084A2C0 func_000DB420(C_0084A2C0* v, void* p);
extern "C" void func_001FA1B0(M_0016C8C0* out, Q_0016C8C0* q);
extern "C" void func_001FA410(M_0016C8C0* out, C_0084A2C0* v);
extern "C" void func_001FA500(M_0016C8C0* out, M_0016C8C0* a, M_0016C8C0* b);
extern "C" void func_001FA490(M_0016C8C0* a, M_0016C8C0* b);
class UnkVirt_0016C8C0 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10();
    virtual void v11(Q_0016C8C0* q);
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17();
    virtual void v18(s32 a);
};
static inline void build(M_0016C8C0* out, Q_0016C8C0* q, C_0084A2C0* v) {
    M_0016C8C0 m3, m2, m1;
    func_001FA1B0(&m1, q);
    func_001FA410(&m2, v);
    func_001FA500(&m3, &m2, &m1);
    func_001FA490(out, &m3);
}
struct In_0016C8C0 {
    u8 pad[0x10];
    s32 unk10;
    u8 pad14[0xC];
    u8 unk20[0x10];
    f32 qx, qy, qz, qw;
};
struct S_0016C8C0 { u8 pad[0x170]; UnkVirt_0016C8C0* obj; };
extern "C" s32 func_0016C8C0(S_0016C8C0* self, In_0016C8C0* in) {
    M_0016C8C0 m;
    C_0084A2C0 v;
    Q_0016C8C0 q;
    func_000DB420(&v, in->unk20);
    build(&m, &q, &v);
    q.x = in->qx;
    q.y = in->qy;
    q.z = in->qz;
    q.w = in->qw;
    build(&m, &q, &v);
    self->obj->v18(in->unk10);
    self->obj->v11(&q);
    return 1;
}
