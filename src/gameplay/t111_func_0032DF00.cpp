#include "common.h"
struct X178 { char b[0xC]; };
struct Q4 { char b[0x10]; };
struct B16 { u8 b[16]; B16() {} };
class C_0084A2C0;
extern "C" void func_00517E30(C_0084A2C0* v, const X178* s);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(const X178& s) { func_00517E30(this, &s); }
    virtual ~C_0084A2C0() {}
};
struct Qt;
extern "C" void func_00516E40(Qt* q, const Q4* s);
struct Qt { f32 v[4]; Qt(const Q4& s) { func_00516E40(this, &s); } };
class UnkVirt_0032DF00 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(void* k); };
class Self {
public:
    char pad[0x1C];
    virtual void v0();
    virtual f32 v1();
    char pad20[0xC0 - 0x20];
    char fC0[0x178 - 0xC0];
    X178 x178;
    Q4 x184;
    char pad194[0x19C - 0x194];
    s32 n19C;
};
struct E { char pad[0x14]; s32 a; s32 b; };
extern "C" {
extern s16 D_007D4BF0[];
extern char D_007C2DD0[];
extern void* D_00872FA0;
void* func_001F7D20(s32);
void* func_000FDA10(void*, s32);
void func_001095A0(Self*, s32, s32);
void func_00109110(Self*, s32, s32);
UnkVirt_0032DF00* func_00109970(Self*, s32);
UnkVirt_0032DF00* func_00109540(Self*, s32);
void func_00212DD0(void*, C_0084A2C0*);
void func_00211690(void*, Qt*);
void func_002119A0(void*, void*);
void func_0020F470(void*, f32);
void* func_001FEE70(void* a, void* b);
void* func_001FE690(B16*);
void* Bitset128_ConstructWithBit(B16*, s32);
void func_001FE260(void*, void*);
}
extern "C" void func_0032DF00(Self* self) {
    void* m = func_001F7D20(D_007D4BF0[self->n19C]);
    {
        C_0084A2C0 v(self->x178);
        Qt q(self->x184);
        s32 b = ((E*)func_000FDA10(func_000FDA10(m, 3), 0))->b;
        func_001095A0(self, ((E*)func_000FDA10(func_000FDA10(m, 3), 0))->a, b);
        func_00109970(self, 0)->v3(D_00872FA0);
        func_00212DD0(func_00109970(self, 0), &v);
        func_00211690(func_00109970(self, 0), &q);
        func_002119A0(func_00109970(self, 0), D_007C2DD0);
        void* o = func_00109970(self, 0);
        func_0020F470(o, self->v1());
    }
    s32 b = ((E*)func_000FDA10(func_000FDA10(m, 3), 1))->b;
    func_00109110(self, ((E*)func_000FDA10(func_000FDA10(m, 3), 1))->a, b);
    UnkVirt_0032DF00* u = func_00109540(self, 0);
    void* a = func_001FE690(&B16());
    u->v3(func_001FEE70(a, Bitset128_ConstructWithBit(&B16(), 0x10)));
    func_001FE260(func_00109540(self, 0), self->fC0);
}
