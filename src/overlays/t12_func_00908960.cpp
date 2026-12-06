/* t12: ENM_NIGH 0x00908960, 276 bytes. Lazily create the capsule shape at +0xA6C (radius 2, half-heights 1 and 2.5), then register it as a collision body under the name from D_00978288; roles TENTATIVE. */
#include "common.h"
extern "C" void* D_00872F58;
extern "C" const void* const D_00978288[];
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
class UnkVirt_00908960 {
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
extern "C" void func_0023AD20(UnkVirt_00908960*);
extern "C" void* func_00552A30(void*, s32, s32);
extern "C" void* hkpCapsuleShape_Construct(void*, const V4&, const V4&, f32);
extern "C" void func_0023AD70(UnkVirt_00908960*, const CO_008D6760_008D7720&, void*, s32, s32);
extern "C" void func_0023B0A0(UnkVirt_00908960*, s32);
inline s32 GetK() {
    B16 t50;
    B16 t40;
    void* a = func_001FE730(&t50, 0x23);
    void* b = func_001FE6E0(&t40);
    return func_001FEE70(a, b);
}
inline void Create(u8* s) {
    V4 v60(0.0f, 1.0f, 0.0f);
    V4 v50(0.0f, 2.5f, 0.0f);
    void* m = func_00552A30(D_00872F58, 0x40, 0x26);
    *(u16*)((u8*)m + 4) = 0x40;
    if (m != 0) {
        m = hkpCapsuleShape_Construct(m, v60, v50, 2.0f);
    }
    *(void**)(s + 0xA6C) = m;
}
inline s32 GetK2() { return GetK(); }
extern "C" void func_00908960(UnkVirt_00908960* self) {
    u8* s = (u8*)self;
    if (*(void**)(s + 0xA6C) == 0) {
        s32 k = GetK2();
        Create(s);
        func_0023AD20(self);
        func_0023AD70(self, CO_008D6760_008D7720(D_00978288[0]), *(void**)(s + 0xA6C), k, self->v24());
        func_0023B0A0(self, 1);
    }
}
