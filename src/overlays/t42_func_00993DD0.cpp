#include "common.h"
extern "C" void func_001F9760(void*, const void*);
struct CVector_MORAY {
    f32 x, y, z;
    CVector_MORAY(const CVector_MORAY& o) { func_001F9760(this, &o); }
    virtual ~CVector_MORAY() {}
};
struct CO_00990B00_00991A50 {
    char pad[12];
    CO_00990B00_00991A50(s32 a);

};
struct CC_002F3960 {
    char pad[1];
    CC_002F3960();
    void* operator new(unsigned int n);
};
extern "C" void* func_000D6BD0(unsigned int);
inline void* CC_002F3960::operator new(unsigned int n) { return func_000D6BD0(n); }
struct CO_00994070_00993500 {
    char pad[8];
    CO_00994070_00993500(CC_002F3960* p);

};
class UnkVirt_00993DD0 {
public:
    u8 p0[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18();
    virtual void v19(s32, s32);
    u8 p20[0x4D0 - 0x20]; u8 u4D0[0x5B0 - 0x4D0]; s32 u5B0; u8 p5B4[0x5D0 - 0x5B4]; char* u5D0;
    u8 p5D4[0x5E0 - 0x5D4]; CVector_MORAY u5E0; CVector_MORAY u5F0; u8 p600[0x638 - 0x600]; s32 u638; u8 p63C[4]; s32 u640; s32 u644;
    u8 p648[0x668 - 0x648]; void* u668;
};
extern "C" void func_00991A50(void*, s32);
extern "C" void func_00993500(void*, s32);
extern "C" void func_00993930(UnkVirt_00993DD0*, f32);
extern "C" void func_0023AD20(UnkVirt_00993DD0*);
extern "C" char* func_00552A30(void*, int, int);
extern "C" char* hkpSphereShape_Construct(char*, f32);
extern "C" s32 func_0023AD70(UnkVirt_00993DD0*, CO_00990B00_00991A50*, char*, s32, void*);
extern "C" void func_0023B070(UnkVirt_00993DD0*, s32, s32);
extern "C" void func_0023B100(UnkVirt_00993DD0*, s32, s32, s32);
extern "C" void func_00994040(CO_00994070_00993500*, void**);
extern "C" void func_002F39C0(void*);
extern "C" CVector_MORAY func_00984220(const CVector_MORAY*, const CVector_MORAY*);
extern "C" void func_002AF3C0(void*);
extern "C" void func_002AF400();
extern "C" void func_00539F80(void*, void*, void*);
extern "C" s32 func_002AF780(void*, s32, void*, s32, s32);
extern "C" void* D_00872F58;
extern "C" char* D_00872F48;
extern "C" const s32 D_009A42D8[];
extern "C" void* D_00873234;
extern "C" s8 D_00874350;
extern "C" u8 D_009A6450[];
extern "C" u8 D_009A64E0[];
static inline void* inst() {
    if (D_00873234 == 0) {
        if (D_00874350 == 0) {
            func_002AF3C0(D_009A6450);
            func_00539F80(D_009A6450, (void*)func_002AF400, D_009A64E0);
            D_00874350 = 1;
        }
        D_00873234 = D_009A6450;
    }
    return D_00873234;
}
extern "C" void func_00993DD0(UnkVirt_00993DD0* s) {
    func_00993930(s, 0.01f);
    func_0023AD20(s);
    char* q = func_00552A30(D_00872F58, 0x20, 0x26);
    *(s16*)(q + 4) = 0x20;
    if (q) q = hkpSphereShape_Construct(q, 1.4f);
    s->u5D0 = q;
    CO_00990B00_00991A50 a(D_009A42D8[0]);
    s->u638 = func_0023AD70(s, &a, s->u5D0, s->u5B0, s->u4D0);
    func_00991A50(&a, -1);
    func_0023B070(s, s->u638, 1);
    func_0023B100(s, 1, s->u638, 0);
    CO_00994070_00993500 b(new CC_002F3960());
    func_00994040(&b, &s->u668);
    func_00993500(&b, -1);
    func_002F39C0(s->u668);
    CVector_MORAY v(*(CVector_MORAY*)(D_00872F48 + 0xD0));
    v.y += 0.5f;
    func_00984220(&s->u5E0, &func_00984220(&s->u5F0, &v));
    s->u644 = func_002AF780(inst(), 0x90, s->u4D0, 0, 0);
    s->u640 = func_002AF780(inst(), 0x8F, s->u4D0, 0, 0);
    s->v19(4, 0x10003E8);
}
