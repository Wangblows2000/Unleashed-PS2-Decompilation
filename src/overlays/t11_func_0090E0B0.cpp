#include "common.h"
extern "C" void* func_00552A30(void* heap, u32 size, s32 tag);
extern void* D_00872F58;
extern "C" void* D_00872FCC;
struct V4 {
    f32 x, y, z, w;
    V4(f32 a, f32 b, f32 c, f32 d) : x(a), y(b), z(c), w(d) {}
};
struct CC_hkpBoxShape {
    u8 raw[0x30];
    CC_hkpBoxShape(f32 r, const V4& v);
    static void* operator new(unsigned int n) {
        void* p = func_00552A30(D_00872F58, n, 0x26);
        ((u16*)p)[2] = n;
        return p;
    }
};
struct CC_CVector_50 {
    u8 raw[0x90];
    CC_CVector_50();
};
struct CO_008D2510_008D3660 {
    char pad[0x10];
    CO_008D2510_008D3660(const char* s);
    ~CO_008D2510_008D3660();
};
class UnkVirt_0090E0B0 {
public:
    u8 pad0[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void* v24();
};
class O_0090E0B0 : public UnkVirt_0090E0B0 {
public:
    u8 pad20[0x990 - 0x20];
    CC_hkpBoxShape* p990;
    CC_CVector_50* p994;
    const char* p998;
    u8 pad99C[0x9A0 - 0x99C];
    s32 i9A0;
    u8 pad9A4[0x9B4 - 0x9A4];
    void* p9B4;
    void* p9B8;
};
extern "C" void func_002F7110(CC_CVector_50* a, const char* b, CC_hkpBoxShape* c, void* d);
extern "C" void func_002F7280(CC_CVector_50* a, void* b, const char* c);
extern "C" void func_0023AD20(O_0090E0B0* t);
extern "C" void* func_0023AD70(O_0090E0B0* t, CO_008D2510_008D3660* s, void* o, void* d, void* q);
extern "C" void func_0023B0A0(O_0090E0B0* t, s32 f);
extern "C" void func_0090E0B0(O_0090E0B0* self, void* a, void* b, f32 x, f32 y, f32 z) {
    self->p9B4 = a;
    self->p994 = new CC_CVector_50;
    self->p990 = new CC_hkpBoxShape(0.05f, V4(x, y, z, 0.0f));
    func_002F7110(self->p994, self->p998, self->p990, self->p9B4);
    func_002F7280(self->p994, b, self->p998);
    func_0023AD20(self);
    {
        CO_008D2510_008D3660 s(self->p998);
        self->p9B8 = func_0023AD70(self, &s, self->p990, D_00872FCC, self->v24());
    }
    func_0023B0A0(self, 1);
    self->i9A0 = 1;
}
