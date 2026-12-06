#include "common.h"
struct Prm { u8 pad[0x3C]; f32 a0, a1, a2; };
struct Hld { u8 pad[0x40]; Prm* prm; };
extern "C" Hld* D_008732BC;
extern "C" void* D_00872F58;
extern "C" u8 D_00972C70[];
struct V4 {
    f32 x, y, z, w;
    V4(f32 a, f32 b, f32 c) : x(a), y(b), z(c), w(0.0f) {}
};
struct B16 { u8 b[16]; };
class CO_008D6760_008D7720 {
public:
    u8 pad[0x10];
    CO_008D6760_008D7720(const void*);
    ~CO_008D6760_008D7720();
};
class UnkVirt_008D0BB0 {
public:
    u8 pad0[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual s32 v24();
};
extern "C" void* func_001FE730(B16*, s32);
extern "C" void* func_001FE6E0(B16*);
extern "C" s32 func_001FEE70(void*, void*);
extern "C" void func_0023AD20(UnkVirt_008D0BB0*);
extern "C" void* func_00552A30(void*, s32, s32);
extern "C" void* hkpCapsuleShape_Construct(void*, const V4&, const V4&, f32);
extern "C" void func_0023AD70(UnkVirt_008D0BB0*, const CO_008D6760_008D7720&, void*, s32, s32);
extern "C" void func_0023B0A0(UnkVirt_008D0BB0*, s32);
inline s32 GetK() {
    B16 t50;
    B16 t40;
    void* a = func_001FE730(&t50, 0x23);
    void* b = func_001FE6E0(&t40);
    return func_001FEE70(a, b);
}
inline s32 GetK2() { return GetK(); }
inline void Create(u8* s) {
    Prm* p = D_008732BC->prm;
    V4 v70(0.0f, p->a0, 0.0f);
    V4 v60(0.0f, p->a1, 0.0f);
    f32 r = p->a2;
    if (*(void**)(s + 0xA70) == 0) {
        void* m = func_00552A30(D_00872F58, 0x40, 0x26);
        *(u16*)((u8*)m + 4) = 0x40;
        if (m != 0) {
            m = hkpCapsuleShape_Construct(m, v70, v60, r);
        }
        *(void**)(s + 0xA70) = m;
    }
}
extern "C" void func_008D0BB0(UnkVirt_008D0BB0* self) {
    u8* s = (u8*)self;
    s32 k = GetK2();
    func_0023AD20(self);
    Create(s);
    func_0023AD70(self, CO_008D6760_008D7720(D_00972C70), *(void**)(s + 0xA70), k, self->v24());
    func_0023B0A0(self, 1);
}
