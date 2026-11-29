#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
typedef C_0084A2C0 V;
struct M { char b[0x40]; };
struct Q4 { f32 v[4]; };
struct K { f32 v[4]; };
class R {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(void* a);
};
class UnkVirt_0044A440 {
public:
    char pad[0x1C];
    virtual void v0();
    virtual f32 v1();
    char pad2[0xC0 - 0x20];
    M mC0;
    char pad3[0x1A0 - 0x100];
    s32 f1A0;
    s32 f1A4;
};
struct T { char pad[0x20]; s32 a[1]; };
extern T* D_008736EC;
extern s32 D_008731BC;
extern "C" {
void* func_0044A8E0(UnkVirt_0044A440* s);
void func_001F7D20(void* p);
void* func_001FE730(K* k, s32 a);
void* func_001FEA90(K* k, s32 a, s32 b, s32 c);
void* func_001FE6E0(K* k);
void* func_001FEE70(void* a, void* b);
void func_00108E40(UnkVirt_0044A440* s, s32 a, f32 x, f32 y, f32 z);
void func_001096B0(UnkVirt_0044A440* s, s32 a);
R* func_001090D0(UnkVirt_0044A440* s, int i);
R* func_00109970(UnkVirt_0044A440* s, int i);
void func_00215630(R* o, s32 a);
void func_002152F0(R* o, const M* m);
void func_002157C0(R* o, s32 g);
V func_001F9D00(const M& m);
Q4 func_001F8B90(const M& m);
void func_00212DD0(R* o, const V& v);
void func_00211690(R* o, const Q4& q);
void func_002119A0(R* o, const char* s);
void func_0020F470(R* o, f32 f);
void func_00201C50(R* o, s32 a, s32 g);
}
extern "C" char D_007C2DD0[];
extern "C" void func_0044A440(UnkVirt_0044A440* self) {
    func_001F7D20(func_0044A8E0(self));
    K ka;
    K kb;
    K kc;
    K kd;
    void* p = func_001FE730(&ka, 0x1C);
    void* s2 = func_001FEE70(p, func_001FEA90(&kb, 0x1C, 0xB, 0x13));
    void* q = func_001FE730(&kc, 0x1B);
    void* s1 = func_001FEE70(q, func_001FE6E0(&kd));
    s32 g = D_008731BC;
    if (self->f1A4 != 0) {
        func_00108E40(self, D_008736EC->a[self->f1A0], 10.0f, 0.5f, 0.4f);
        func_00108E40(self, D_008736EC->a[self->f1A0], 10.0f, 0.5f, 0.4f);
        func_00215630(func_001090D0(self, 0), 2);
        func_001090D0(self, 0)->v3(s2);
        func_002152F0(func_001090D0(self, 0), &self->mC0);
        func_001090D0(self, 1)->v3(s1);
        func_002152F0(func_001090D0(self, 1), &self->mC0);
        func_002157C0(func_001090D0(self, 1), g);
    } else {
        func_00108E40(self, D_008736EC->a[self->f1A0], 10.0f, 0.5f, 0.4f);
        func_001096B0(self, D_008736EC->a[self->f1A0]);
        func_00215630(func_001090D0(self, 0), 0);
        func_001090D0(self, 0)->v3(s2);
        func_002152F0(func_001090D0(self, 0), &self->mC0);
        func_00109970(self, 0)->v3(s1);
        R* o = func_00109970(self, 0);
        func_00211690(o, func_001F8B90(self->mC0));
        func_00212DD0(func_00109970(self, 0), func_001F9D00(self->mC0));
        func_002119A0(func_00109970(self, 0), D_007C2DD0);
        R* o2 = func_00109970(self, 0);
        func_0020F470(o2, self->v1());
        func_00201C50(func_00109970(self, 0), 0x2002, g);
    }
}
