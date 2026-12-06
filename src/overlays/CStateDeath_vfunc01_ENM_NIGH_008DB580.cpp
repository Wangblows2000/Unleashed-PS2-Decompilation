#include "common.h"
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    virtual ~CVector_ENM_NIGH() {}
};
extern "C" void func_001FA490(void* d, const void* s);
struct Mtx { char b[0x40]; Mtx(const void* s) { func_001FA490(this, s); } };
struct M40 { char b[0x40]; };
class UnkVirt_008DB580 {
public:
    char pad0[4];
    u16 h4;
    char pad[0x1C - 6];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void* v24();
};
struct O : public UnkVirt_008DB580 {
    u8 p20[0xC4 - 0x20];
    s32 iC4;
    u8 pC8[0x594 - 0xC8];
    void* p594;
    u8 p598[0x99C - 0x598];
    u8 m99C[0x9A8 - 0x99C];
    u8 m9A8[0x9E0 - 0x9A8];
    s32 i9E0;
    s32 i9E4;
    s32 i9E8;
    u8 p9EC[0xA04 - 0x9EC];
    s32 iA04;
    u8 pA08[0xA0D - 0xA08];
    u8 bA0D;
    u8 bA0E;
    u8 pA0F[0xA1C - 0xA0F];
    u8 bA1C;
    u8 pA1D[0xA1F - 0xA1D];
    u8 bA1F;
    u8 pA20[0xA44 - 0xA20];
    s32 iA44;
    u8 pA48[0xA54 - 0xA48];
    f32 fA54;
    u8 pA58[0xCC0 - 0xA58];
    f32 fCC0;
    f32 fCC4;
    f32 fCC8;
    u8 pCCC[0x10B0 - 0xCCC];
    s32 i10B0;
};
struct T { u8 p0[4]; f32 f4; f32 f8; };
struct Cfg { u8 p0[0x68]; f32 f68; };
extern "C" {
extern const char* D_009719B0[];
s32 func_00680488();
s32 func_0039CCF0(void* a, const char* n, M40* out, Mtx* m);
CVector_ENM_NIGH func_001F9D00(const void* m);
void func_008D4B80(O* o, s32 a, s32 b, const CVector_ENM_NIGH& v);
void func_008D1AD0(O* o, s32 a);
Cfg* func_002ED320();
void func_00405E10(Mtx* m);
void func_001FA090(void* m, f32 x, f32 y, f32 z);
void func_008D4420(O* o);
void func_002F9530(O* o);
void func_008D0CF0(O* o);
void func_008D4910(O* o, s32 a);
void func_008D0720(O* o);
void func_00278B20(O* o, void* p);
void func_00278B80(O* o, void* p);
}
extern "C" void CStateDeath_vfunc01_ENM_NIGH(T* self, O* o) {
    o->fCC0 *= 0.92f;
    o->fCC8 *= 0.92f;
    f32 dt = o->fA54;
    self->f8 = self->f8 - dt;
    if (self->f8 <= 0.0f) {
        M40 out;
        Mtx m(o->v24());
        if (func_0039CCF0(o->p594, D_009719B0[(s32)(4.0f * (4.656613e-10f * (f32)func_00680488()))], &out, &m)) {
            func_008D4B80(o, 0x2A, 1, func_001F9D00(&out));
        }
        self->f8 = 0.3f + 0.5f * (4.656613e-10f * (f32)func_00680488());
        func_008D1AD0(o, 0x11CAE);
    }
    self->f4 = self->f4 + dt;
    if (self->f4 <= func_002ED320()->f68) return;
    if (o->iA04 == 1) {
        Mtx m2(o->v24());
        func_00405E10(&m2);
    }
    Mtx m3(o->v24());
    if (o->i9E8 == 1) func_001FA090(&m3, 2.0f, 2.0f, 2.0f);
    func_008D4B80(o, 0x2A, 1, func_001F9D00(&m3));
    func_008D4420(o);
    func_008D1AD0(o, 0x11CAE);
    o->bA0D = 0;
    s32 n = o->iA44;
    if (n == 0) {
        if (o->i9E4) func_002F9530(o);
        func_008D0CF0(o);
        o->h4 |= 1;
    } else {
        if (n > 0) {
            o->iA44 = n - 1;
            if (o->i9E0 == 2) o->i9E0 = 2;
        }
        func_008D4910(o, 0);
        o->bA1C = 0;
        func_008D0CF0(o);
        func_008D0720(o);
        o->bA1F = 0;
        func_00278B20(o, o->m99C);
        func_00278B80(o, o->m9A8);
        if (o->iC4) o->bA0E = 1;
        o->i10B0 = 0;
    }
}
