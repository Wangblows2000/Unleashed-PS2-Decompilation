#include "common.h"
class UnkVirt_00908E60 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void* v24();
};
class UnkVirt_00908E60_M {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(f32 k);
};
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    virtual ~CVector_ENM_NIGH() {}
};
struct Mtx { char b[0x40]; };
struct Ev { f32 a; s32 b; Ev() : a(0.0f), b(0) {} };
extern "C" {
extern u8* D_00872F48;
extern f32 D_008709B4;
extern char D_009782E0[];
s32 func_00681890(const char* a, const char* b);
void func_00909450(void* self, const char* s);
void func_00909910(void* self, f32 dt);
void func_00161D50(void* p, Ev* e);
void func_009099D0(void* self, f32 dt);
void func_00279180(void* self);
void func_002AEAF0(void* p, void* q);
void func_002AEB30(void* p, void* q);
void func_002AEB60(void* p);
void func_0023B010(void* p, void* q);
void func_002F72F0(void* a, s32 b, void* c);
void func_002F7670(void* a, void* b, void* c, void* d);
void func_002F74B0(void* a, s32 b, Mtx* c, void* d);
void func_001FA490(Mtx* d, void* s);
CVector_ENM_NIGH func_001F9D00(const Mtx* m);
CVector_ENM_NIGH func_001F9CF0(const Mtx* m);
CVector_ENM_NIGH func_001F9C80(const Mtx* m);
CVector_ENM_NIGH func_008D29B0(const CVector_ENM_NIGH& v, f32 k);
CVector_ENM_NIGH func_008D1D10(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
void func_001F9D70(Mtx* d, const CVector_ENM_NIGH& v);
void func_003BFB60(void* p, Mtx* m);
void func_00388EA0(void* p, void* q);
}
struct S : public UnkVirt_00908E60 {
    u8 pad20[0xB8];
    void* pD8;
    u8 padDC[0x448];
    f32 f524;
    u8 pad528[0x6C];
    UnkVirt_00908E60_M* p594;
    u8 pad598[0x4D8];
    char* pA70;
    u8 padA74[0x1EC];
    void* pC60;
    u8 padC64[0xA0];
    f32 fD04;
    u8 padD08[0xC];
    f32 fD14;
    u8 padD18[0x48];
    s32 fD60;
    u8 padD64[0xC];
    f32 fD70;
    u8 padD74[0x14];
    s32 fD88;
    s32 fD8C;
    s32 fD90;
    u8 padD94[0x4];
    s32 fD98[3];
    s32 fDA4;
};
extern "C" void func_00908E60(S* self, f32 dt) {
    if (self->f524 < *(f32*)(D_00872F48 + 0x168)) {
        if (func_00681890(self->pA70, D_009782E0)) func_00909450(self, D_009782E0);
    }
    self->fD60 = (s32)((f32)self->fD60 + dt);
    func_00909910(self, dt);
    Ev ev;
    ev.a = dt;
    ev.b = self->fD60;
    func_00161D50((u8*)self + 0xA04, &ev);
    if (self->fD90 != 0) {
        self->fD04 = self->fD14 * D_008709B4;
    } else {
        self->fD04 = self->fD04 + self->fD14 * D_008709B4;
    }
    if (self->fD8C) func_009099D0(self, dt);
    if (self->fD88) {
        func_00279180(self);
        self->p594->v13(dt * self->fD70);
        if (self->pD8) {
            func_002AEAF0(self->pD8, (u8*)self + 0x520);
            func_002AEB30(self->pD8, (u8*)self + 0x530);
            func_002AEB60(self->pD8);
        }
    }
    func_0023B010(self, self->v24());
    for (s32 i = 0; i < 3; i++) {
        if (self->fD98[i]) {
            u8* p = (u8*)self + i * 0x90 + 0xAB0;
            func_002F72F0(p, 1, self);
            if (i != 2) {
                func_002F7670(p, self->p594, self->v24(), self);
            } else {
                Mtx m;
                func_001FA490(&m, self->v24());
                func_002F74B0(p, 0, &m, self);
            }
        } else {
            func_002F72F0((u8*)self + i * 0x90 + 0xAB0, 0, self);
        }
    }
    if (self->fDA4) {
        Mtx m2;
        func_001FA490(&m2, self->v24());
        func_001F9D70(&m2, func_008D1D10(func_008D1D10(func_001F9D00(&m2), func_008D29B0(func_001F9CF0(&m2), 1.5f)), func_008D29B0(func_001F9C80(&m2), 0.5f)));
        func_003BFB60(self->pC60, &m2);
    }
    func_00388EA0((u8*)self + 0xA5C, (u8*)self + 0x520);
}
