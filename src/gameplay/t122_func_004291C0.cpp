#include "common.h"
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~C_0084A2C0() {}
    bool operator==(const C_0084A2C0& o) const { return x == o.x && y == o.y && z == o.z; }
};
struct Q { f32 x, y, z, w; Q() {} Q& operator=(const Q& o) { x = o.x; y = o.y; z = o.z; w = o.w; return *this; } };
struct M40 { char b[0x40]; };
class UnkVirt_004291C0 {
public:
    char p0[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28();
    virtual void v29(M40* m);
};
class Self : public UnkVirt_004291C0 { public: char p1[0xC0 - 0x20]; M40 mC0; char p2[0x210 - 0x100]; char m210[4]; };
extern "C" {
void func_001FA490(M40* d, const void* s);
void* func_0035CAE0(void* p);
C_0084A2C0 func_001F9D00(const M40* m);
C_0084A2C0 func_001F9C80(const M40* m);
void func_00426180(Self* s, s32 a);
void Vec3_Normalize(C_0084A2C0* v);
Q func_001F8E60(const C_0084A2C0& a, const C_0084A2C0& b, const C_0084A2C0& c);
Q func_001F8A70(const Q& a, const Q& b, f32 t);
M40 func_001FA1B0(const Q* q);
void func_001F9D70(M40* m, const C_0084A2C0& v);
void func_00429450(Self* s, M40* a, M40* b);
}
extern "C" void func_004291C0(Self* self) {
    M40 m1;
    func_001FA490(&m1, &self->mC0);
    M40 m2;
    func_001FA490(&m2, func_0035CAE0(self->m210));
    C_0084A2C0 a = func_001F9D00(&m1);
    C_0084A2C0 b = func_001F9D00(&m2);
    if (a == b) {
        func_00426180(self, 0);
        return;
    }
    func_00426180(self, 1);
    C_0084A2C0 c = func_001F9C80(&m1);
    C_0084A2C0 d = func_001F9C80(&m2);
    c.y = 0.0f;
    Vec3_Normalize(&c);
    d.y = 0.0f;
    Vec3_Normalize(&d);
    Q q1;
    q1 = func_001F8E60(C_0084A2C0(0.0f, 0.0f, 1.0f), c, C_0084A2C0(0.0f, 1.0f, 0.0f));
    Q q2;
    q2 = func_001F8E60(C_0084A2C0(0.0f, 0.0f, 1.0f), d, C_0084A2C0(0.0f, 1.0f, 0.0f));
    Q q3;
    q3 = func_001F8A70(q1, q2, 0.1f);
    func_001FA490(&m2, &func_001FA1B0(&q3));
    func_001F9D70(&m2, b);
    func_00429450(self, &m1, &m2);
    func_001FA490(&self->mC0, &m2);
    self->v29(&self->mC0);
}
