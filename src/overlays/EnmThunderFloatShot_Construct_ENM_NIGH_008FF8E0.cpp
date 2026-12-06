#include "common.h"
extern "C" void func_001FA490(void* d, const void* s);
extern "C" void func_001F9760(void* d, const void* s);
struct M40 {
    f32 m[16];
    M40() {}
    M40(const M40& o) { func_001FA490(this, &o); }
};
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    CVector_ENM_NIGH(const CVector_ENM_NIGH& o) { func_001F9760(this, &o); }
    virtual ~CVector_ENM_NIGH() {}
};
typedef CVector_ENM_NIGH V;
struct Q { f32 x, y, z, w; };
struct X10 { u8 b[0x10]; };
struct CC_001FE730 { u8 b[0x10]; CC_001FE730(s32 a); };
struct CC_001FE9D0 { u8 b[0x10]; CC_001FE9D0(s32 a, s32 c); };
class CD_008D7720 { public: CD_008D7720(const CD_008D7720&); ~CD_008D7720(); char pad[0xC]; };
class UnkVirt_008FF8E0 {
public:
    u8 pad0[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual const M40& v24();
};
extern "C" {
extern u8 D_00867B10[];
extern u8 D_00867B40[];
extern u8 D_00866548[];
extern void* D_00872D88;
extern s8 D_00874138;
extern u8 D_00983230[];
extern u8 D_00983660[];
extern void* D_00873234;
extern s8 D_00874144;
extern u8 D_00983290[];
extern u8 D_00983650[];
extern void* D_00872F58;
extern u8 D_009773E0[];
void Enemy_Construct2(char* self, s32 a, f32 x, f32 y);
void func_001F94C0(void* p);
void DisplayerBase_Construct2(void* p);
void func_002F37A0(void* p);
void CMessageManager_Construct(void* p);
void CMessageManager_Destruct(void* p);
void func_00109F00(void* p, s32 a, char* b);
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
s32 func_002AF780(void* mgr, s32 a, M40* m, s32 b, s32 c);
V func_008D0250(void* a, const void* b);
void func_001FA0B0(void* m, const V& v);
void func_001F9E80(void* m, void* q);
void func_001FA090(void* m, f32 x, f32 y, f32 z);
void* func_00552A30(void* heap, u32 n, s32 tag);
void* hkpSphereShape_Construct(void* p, f32 r);
void func_0023AD20(char* self);
const X10& func_001FEE70(const CC_001FE730& a, const CC_001FE9D0& b);
}
extern "C" {
CD_008D7720 func_008D6760(void* p);
void func_0023AD70(char* self, CD_008D7720 t, void* p, const X10& x, M40* m);
}
inline void* GetMgr() {
    if (!D_00873234) {
        if (!D_00874144) {
            func_002AF3C0(D_00983290);
            func_00539F80(D_00983290, (void*)func_002AF400, D_00983650);
            D_00874144 = 1;
        }
        D_00873234 = D_00983290;
    }
    return D_00873234;
}
extern "C" char* EnmThunderFloatShot_Construct_ENM_NIGH(char* self, const u8* prm, s32 n, f32 fa, f32 fb) {
    Enemy_Construct2(self, 0, 1.0f, 0.0f);
    *(void**)(self + 0x1C) = D_00867B10;
    *(void**)(self + 0x48) = D_00867B40;
    *(u8*)(self + 0x590) = 0;
    u8* d = (u8*)self + 0x5A0;
    *(f32*)(d + 0x0) = *(f32*)(prm + 0x0);
    *(f32*)(d + 0x4) = *(f32*)(prm + 0x4);
    *(f32*)(d + 0x8) = *(f32*)(prm + 0x8);
    *(f32*)(d + 0xC) = *(f32*)(prm + 0xC);
    *(void**)(d + 0x1C) = D_00866548;
    func_001F9760(d + 0x10, prm + 0x10);
    func_001FA490(d + 0x20, prm + 0x20);
    *(void**)(d + 0x6C) = D_00866548;
    func_001F9760(d + 0x60, prm + 0x60);
    *(void**)(d + 0x7C) = D_00866548;
    func_001F9760(d + 0x70, prm + 0x70);
    *(f32*)(d + 0x80) = *(f32*)(prm + 0x80);
    *(f32*)(d + 0x84) = *(f32*)(prm + 0x84);
    *(f32*)(d + 0x88) = *(f32*)(prm + 0x88);
    *(s32*)(d + 0x8C) = *(s32*)(prm + 0x8C);
    *(s32*)(d + 0x90) = *(s32*)(prm + 0x90);
    *(s32*)(d + 0x94) = *(s32*)(prm + 0x94);
    *(void**)(self + 0x644) = 0;
    *(void**)(self + 0x65C) = D_00866548;
    func_001F94C0(self + 0x650);
    DisplayerBase_Construct2(self + 0x660);
    func_002F37A0(self + 0x68C);
    *(s32*)(self + 0x690) = 1;
    *(s32*)(self + 0x694) = n;
    *(void**)(self + 0x6AC) = D_00866548;
    func_001F94C0(self + 0x6A0);
    *(void**)(self + 0x6BC) = D_00866548;
    func_001F94C0(self + 0x6B0);
    *(void**)(self + 0x6CC) = D_00866548;
    func_001F94C0(self + 0x6C0);
    *(void**)(self + 0x6DC) = D_00866548;
    func_001F94C0(self + 0x6D0);
    *(void**)(self + 0x6EC) = D_00866548;
    func_001F94C0(self + 0x6E0);
    *(void**)(self + 0x6FC) = D_00866548;
    func_001F94C0(self + 0x6F0);
    *(s32*)(self + 0x704) = 0;
    *(f32*)(self + 0x708) = fa;
    *(f32*)(self + 0x70C) = fb;
    char* b = self;
    if (self) {
        b = self + 0x20;
    }
    if (!D_00872D88) {
        if (!D_00874138) {
            CMessageManager_Construct(D_00983230);
            func_00539F80(D_00983230, (void*)CMessageManager_Destruct, D_00983660);
            D_00874138 = 1;
        }
        D_00872D88 = D_00983230;
    }
    func_00109F00(D_00872D88, 1, b);
    V a(*(V*)(self + 0x5B0));
    f32 qw, qz, qy, qx;
    qx = *(f32*)(self + 0x5A0);
    qy = *(f32*)(self + 0x5A4);
    qz = *(f32*)(self + 0x5A8);
    qw = *(f32*)(self + 0x5AC);
    func_008D0250(self + 0x520, &a);
    *(f32*)(self + 0x530) = qx;
    *(f32*)(self + 0x534) = qy;
    *(f32*)(self + 0x538) = qz;
    *(f32*)(self + 0x53C) = qw;
    func_008D0250(self + 0x6C0, self + 0x600);
    func_001FA0B0(self + 0x4D0, a);
    func_001F9E80(self + 0x4D0, self + 0x530);
    func_001FA090(self + 0x4D0, *(f32*)(self + 0x70C), *(f32*)(self + 0x70C), *(f32*)(self + 0x70C));
    func_008D0250(self + 0x650, self + 0x600);
    f32 r = *(f32*)(self + 0x628) / 2.0f;
    void* p = func_00552A30(D_00872F58, 0x20, 0x26);
    *(u16*)((u8*)p + 4) = 0x20;
    if (p) p = hkpSphereShape_Construct(p, r);
    *(void**)(self + 0x644) = p;
    func_0023AD20(self);
    const X10& x = func_001FEE70(CC_001FE730(3), CC_001FE9D0(0x10, 0x1B));
    M40 m = ((UnkVirt_008FF8E0*)self)->v24();
    func_0023AD70(self, func_008D6760(D_009773E0), *(void**)(self + 0x644), x, &m);
    M40 m2 = ((UnkVirt_008FF8E0*)self)->v24();
    *(s32*)(self + 0x700) = func_002AF780(GetMgr(), 0x32, &m2, 0, 0);
    return self;
}
