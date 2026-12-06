/* t10: ENM_NIGH 0x008EFAA0, 268 bytes. Once (when the shape at +0xC44 is unset): build a collision filter, allocate a capsule-like shape, register it, then attach a collision object named by a fixed string with a transform from a virtual getter; roles TENTATIVE. */
#include "common.h"
extern "C" void* func_00552A30(void* heap, u32 size, s32 tag);
extern void* D_00872F58;
struct V4 {
    f32 x, y, z, w;
    V4(f32 a, f32 b, f32 c, f32 d) : x(a), y(b), z(c), w(d) {}
};
struct CC_hkpCapsuleShape {
    u8 raw[0x40];
    CC_hkpCapsuleShape(f32 r, const V4& a, const V4& b);
    static void* operator new(unsigned int n) {
        void* p = func_00552A30(D_00872F58, n, 0x26);
        ((u16*)p)[2] = n;
        return p;
    }
};
struct CC_001FE730 { u8 b[0x10]; CC_001FE730(s32 a); };
struct CC_001FE6E0 { u8 b[0x10]; CC_001FE6E0(); };
extern "C" s32 func_001FEE70(const CC_001FE730& a, const CC_001FE6E0& b);
struct CO_008D6760_008D7720 {
    u32 w[3];
    CO_008D6760_008D7720(const char* s);
    ~CO_008D6760_008D7720();
};
class UnkVirt_008EFAA0 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void* v24();
    char pad2[0xC44 - 0x20];
    CC_hkpCapsuleShape* shape;
};
typedef UnkVirt_008EFAA0 O;
extern "C" void func_0023AD20(O* o);
extern "C" void func_0023AD70(O* o, const CO_008D6760_008D7720& name, CC_hkpCapsuleShape* shape, s32 f, void* xf);
extern "C" void func_0023B0A0(O* o, s32 a);
extern "C" char D_00975BC0[];
extern "C" void func_008EFAA0(O* o) {
    if (o->shape == 0) {
        s32 f = func_001FEE70(CC_001FE730(0x23), CC_001FE6E0());
        V4 a(0.0f, 0.6f, 0.0f, 0.0f);
        V4 b(0.0f, 0.6f, 0.0f, 0.0f);
        o->shape = new CC_hkpCapsuleShape(0.8f, a, b);
        func_0023AD20(o);
        func_0023AD70(o, CO_008D6760_008D7720(D_00975BC0), o->shape, f, o->v24());
        func_0023B0A0(o, 1);
    }
}
